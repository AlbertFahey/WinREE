"""
WINREE - Tkinter version of the MFC application (WINREE.CPP, MAINFRM.CPP,
WINREVW.CPP, AnalysisDialog.cpp, DiagnosticDialog.cpp).

Each opened ".REE" file is analysed and shown in its own tab (the MDI child
windows of the original).
"""
import os
import shutil
import subprocess
import tkinter as tk
import tkinter.font as tkfont
from tkinter import filedialog, messagebox, ttk

from . import common
from .common import find_data_file
from .document import (PRINT_SIZE, SCREEN_SIZE, GetProfileString, WinreeDoc,
                       WriteProfileString)
from .drawing import (DC, TA_BASELINE, TA_BOTTOM, TA_CENTER, TA_LEFT,
                      TA_RIGHT, TA_TOP, draw_page, render_postscript,
                      render_svg)

APP_TITLE = "WinREE SIMS REE Deconvolution and Quantitation"


class TkUI:
    """AfxMessageBox() replacement used while the GUI is running."""

    def __init__(self, root):
        self.root = root

    def message(self, text):
        messagebox.showinfo("WINREE", text.strip("\n"), parent=self.root)

    def ask_yes_no(self, text):
        return messagebox.askyesno("WINREE", text.strip("\n"), parent=self.root)


class TkCanvasDC(DC):
    """Draws MM_HIENGLISH logical coordinates onto a Tk canvas."""

    _ANCHOR = {
        (TA_LEFT, TA_TOP): "nw", (TA_CENTER, TA_TOP): "n", (TA_RIGHT, TA_TOP): "ne",
        (TA_LEFT, TA_BOTTOM): "sw", (TA_CENTER, TA_BOTTOM): "s", (TA_RIGHT, TA_BOTTOM): "se",
        (TA_LEFT, TA_BASELINE): "sw", (TA_CENTER, TA_BASELINE): "s", (TA_RIGHT, TA_BASELINE): "se",
    }

    def __init__(self, canvas, scale):
        super().__init__()
        self.canvas = canvas
        self.s = scale
        self._fonts = {}

    def _tkfont(self, font):
        px = max(1, round(font.height * 0.85 * self.s))
        key = (font.symbol, px)
        if key not in self._fonts:
            family = "Symbol" if font.symbol else "Helvetica"
            self._fonts[key] = tkfont.Font(root=self.canvas, family=family, size=-px)
        return self._fonts[key]

    def _line(self, x0, y0, x1, y1):
        s = self.s
        self.canvas.create_line(x0 * s, -y0 * s, x1 * s, -y1 * s, fill="black")

    def _ellipse(self, left, top, right, bottom):
        s = self.s
        self.canvas.create_oval(left * s, -top * s, right * s, -bottom * s,
                                fill="black", outline="black")

    def _text(self, x, y, text, font, halign, valign):
        f = self._tkfont(font)
        px, py = x * self.s, -y * self.s
        if font.escapement:
            self.canvas.create_text(px, py, text=text, font=f, anchor="center",
                                    angle=font.escapement / 10, fill="black")
            return
        if valign == TA_BASELINE:
            py += f.metrics("descent")
        self.canvas.create_text(px, py, text=text, font=f,
                                anchor=self._ANCHOR[(halign, valign)], fill="black")


def screen_scale(widget):
    """Pixels per MM_HIENGLISH unit (0.001 inch)."""
    return widget.winfo_fpixels("1i") / 1000.0


def print_postscript(doc, parent):
    """Send the page to the default printer with lpr, or save it to a file."""
    ps = render_postscript(doc)
    lpr = shutil.which("lpr")
    if lpr:
        try:
            subprocess.run([lpr, "-T", doc.m_BaseName], input=ps.encode("latin-1"),
                           check=True, timeout=60)
            return True
        except (subprocess.SubprocessError, OSError) as exc:
            if parent is None:
                common.message_box("Printing failed: %s" % exc)
                return False
            if not messagebox.askyesno("Print", "Printing failed (%s).\nSave as PostScript instead?"
                                       % exc, parent=parent):
                return False
    if parent is None:
        common.message_box("No lpr command found; cannot print.")
        return False
    path = filedialog.asksaveasfilename(parent=parent, defaultextension=".ps",
                                        initialfile=doc.m_BaseName + ".ps",
                                        filetypes=[("PostScript", "*.ps")])
    if path:
        with open(path, "w", encoding="latin-1") as fh:
            fh.write(ps)
    return bool(path)


class DiagnosticDialog(tk.Toplevel):
    def __init__(self, view):
        super().__init__(view.app.root)
        self.view = view
        self.title("Diagnostics - %s" % view.doc.m_BaseName)
        self.geometry("380x260")
        top = ttk.Frame(self)
        top.pack(fill="x")
        ttk.Button(top, text="Cancel", command=self.OnCancel).pack(side="right", padx=6, pady=4)
        frame = ttk.Frame(self)
        frame.pack(fill="both", expand=True, padx=6, pady=(0, 6))
        self.m_DiagnosticList = tk.Listbox(frame)
        sy = ttk.Scrollbar(frame, orient="vertical", command=self.m_DiagnosticList.yview)
        sx = ttk.Scrollbar(frame, orient="horizontal", command=self.m_DiagnosticList.xview)
        self.m_DiagnosticList.configure(yscrollcommand=sy.set, xscrollcommand=sx.set)
        sy.pack(side="right", fill="y")
        sx.pack(side="bottom", fill="x")
        self.m_DiagnosticList.pack(fill="both", expand=True)
        self.protocol("WM_DELETE_WINDOW", self.OnCancel)

    def AddString(self, s):
        self.m_DiagnosticList.insert("end", s)
        self.m_DiagnosticList.see("end")
        self.update_idletasks()

    def OnCancel(self):
        self.view.DiagnosticsDone()
        self.destroy()


class AnalysisDialog(tk.Toplevel):
    """Edit > Analysis Options ("Change Analysis Options")."""

    def __init__(self, view):
        super().__init__(view.app.root)
        self.title("Change Analysis Options")
        self.resizable(False, False)
        self.transient(view.app.root)
        doc = view.doc
        self.result = None
        self.v = {k: tk.BooleanVar(value=bool(getattr(doc, k))) for k in (
            "m_DoPass1", "m_DoPass2", "m_DoPass3", "m_WritePPMData",
            "m_WriteCountsData", "m_WriteNormData")}
        self.v["m_DoOpenDiagnosticDialog"] = tk.BooleanVar(value=bool(doc.m_ShowDiagnostics))
        self.m_NormFileName = tk.StringVar(value=doc.m_StdFile)
        self.m_StartupDataDir = tk.StringVar(value=doc.m_StartupDataDir)

        body = ttk.Frame(self, padding=10)
        body.pack(fill="both", expand=True)
        left = ttk.Frame(body)
        left.grid(row=0, column=0, sticky="n")
        passes = ttk.LabelFrame(left, text="Iteration Control", padding=6)
        passes.pack(fill="x")
        # Pass 1 is the starting fit the other passes refine: always on.
        self.v["m_DoPass1"].set(True)
        ttk.Checkbutton(passes, text="Pass #1 (always)", variable=self.v["m_DoPass1"],
                        state="disabled").pack(anchor="w")
        ttk.Checkbutton(passes, text="Pass #2 (oxide factor)",
                        variable=self.v["m_DoPass2"]).pack(anchor="w")
        ttk.Checkbutton(passes, text="Pass #3 (Yb, Lu, Hf)",
                        variable=self.v["m_DoPass3"]).pack(anchor="w")
        outputs = ttk.LabelFrame(left, text="Output Files", padding=6)
        outputs.pack(fill="x", pady=(8, 0))
        for key, text in (("m_WritePPMData", "ppm data"), ("m_WriteCountsData", "Counts Data"),
                          ("m_WriteNormData", "Normalized Data")):
            ttk.Checkbutton(outputs, text=text, variable=self.v[key]).pack(anchor="w")

        right = ttk.Frame(body, padding=(12, 0, 0, 0))
        right.grid(row=0, column=1, sticky="n")
        ttk.Label(right, text="Normalization").grid(row=0, column=0, sticky="w")
        ttk.Entry(right, textvariable=self.m_NormFileName, width=18).grid(row=1, column=0)
        ttk.Button(right, text="Browse", command=self._browse_norm).grid(row=1, column=1)
        ttk.Label(right, text="Startup Data Directory").grid(row=2, column=0, sticky="w", pady=(8, 0))
        ttk.Entry(right, textvariable=self.m_StartupDataDir, width=18).grid(row=3, column=0)
        ttk.Button(right, text="Browse", command=self._browse_dir).grid(row=3, column=1)
        ttk.Checkbutton(right, text="Diagnostics Dialog",
                        variable=self.v["m_DoOpenDiagnosticDialog"]).grid(
            row=4, column=0, sticky="w", pady=(12, 0))

        buttons = ttk.Frame(body)
        buttons.grid(row=1, column=0, columnspan=2, sticky="e", pady=(10, 0))
        ttk.Button(buttons, text="Cancel", command=self.destroy).pack(side="right")
        ttk.Button(buttons, text="OK", command=self.OnOK).pack(side="right", padx=6)
        self.bind("<Return>", lambda e: self.OnOK())
        self.bind("<Escape>", lambda e: self.destroy())
        self.grab_set()

    def _browse_norm(self):
        found = find_data_file(self.m_NormFileName.get()) if self.m_NormFileName.get() else None
        path = filedialog.askopenfilename(
            parent=self, title="Normalization file",
            initialdir=os.path.dirname(found) if found else None)
        if path:
            # Keep the short name when the data-file search finds this same file.
            short = os.path.basename(path)
            hit = find_data_file(short)
            if hit is not None and os.path.samefile(hit, path):
                self.m_NormFileName.set(short)
            else:
                self.m_NormFileName.set(path)

    def _browse_dir(self):
        path = filedialog.askdirectory(parent=self, title="Startup data directory",
                                       initialdir=self.m_StartupDataDir.get() or None)
        if path:
            self.m_StartupDataDir.set(path)

    def OnOK(self):
        norm = self.m_NormFileName.get().strip()
        if not norm or find_data_file(norm) is None:
            messagebox.showerror(APP_TITLE, 'Cannot find normalization file "%s".' % norm,
                                 parent=self)
            return
        startup = self.m_StartupDataDir.get().strip()
        if startup and not os.path.isdir(startup):
            messagebox.showerror(APP_TITLE, 'No such directory: "%s".' % startup, parent=self)
            return
        self.result = {k: v.get() for k, v in self.v.items()}
        self.result["m_StdFile"] = norm
        self.result["m_StartupDataDir"] = startup
        self.destroy()


class WinreeView(ttk.Frame):
    """CWinreeView: a scrolling view of one analysed document."""

    def __init__(self, app, doc):
        super().__init__(app.notebook)
        self.app = app
        self.doc = doc
        self.diag = None
        self.zoom = 1.5     # Tk's core X fonts are illegible at true page size.
        self.canvas = tk.Canvas(self, background="white", highlightthickness=0)
        sy = ttk.Scrollbar(self, orient="vertical", command=self.canvas.yview)
        sx = ttk.Scrollbar(self, orient="horizontal", command=self.canvas.xview)
        self.canvas.configure(yscrollcommand=sy.set, xscrollcommand=sx.set)
        sy.pack(side="right", fill="y")
        sx.pack(side="bottom", fill="x")
        self.canvas.pack(fill="both", expand=True)

    def OnInitialUpdate(self):
        doc = self.doc
        if doc.m_ShowDiagnostics:
            self.open_diagnostics()
        doc.m_sizeDoc = SCREEN_SIZE
        if doc.m_FileOpen:
            self.app.set_status("Analyzing %s ..." % doc.m_BaseName)
            self.update_idletasks()
            doc.AnalyzeData()
            self.app.set_status("Ready")
        self.OnDraw()

    def open_diagnostics(self):
        doc = self.doc
        if self.diag is None:
            self.diag = DiagnosticDialog(self)
            doc.m_pDiag = self.diag.AddString
        else:
            self.diag.lift()
        self.diag.AddString(doc.m_RunMessage)

    def DiagnosticsDone(self):
        self.diag = None
        self.doc.m_pDiag = None
        self.doc.m_ShowDiagnostics = False

    def OnDraw(self):
        c = self.canvas
        c.delete("all")
        s = screen_scale(c) * self.zoom
        w, h = self.doc.m_sizeDoc
        c.configure(scrollregion=(0, 0, w * s, h * s))
        draw_page(self.doc, TkCanvasDC(c, s))

    def OnZoom(self, factor):
        self.zoom = min(4.0, max(0.5, self.zoom * factor))
        self.OnDraw()

    def OnCopyChi(self):
        if not self.doc.m_FileOpen:
            return
        self.app.root.clipboard_clear()
        self.app.root.clipboard_append(self.doc.chi_table())

    def OnEditAnalysisoptions(self):
        dlg = AnalysisDialog(self)
        self.app.root.wait_window(dlg)
        if dlg.result is None:
            return
        doc = self.doc
        r = dlg.result
        # Settings that change the analysis; the outputs need recomputing.
        analysis_keys = ("m_DoPass1", "m_DoPass2", "m_DoPass3", "m_StdFile")
        changed = any(getattr(doc, k) != r[k] for k in analysis_keys)
        # Turning a file on also needs a rerun, so that the file is written.
        for key in ("m_WritePPMData", "m_WriteCountsData", "m_WriteNormData"):
            if r[key] and not getattr(doc, key):
                changed = True
        for key in analysis_keys + ("m_WritePPMData", "m_WriteCountsData", "m_WriteNormData"):
            setattr(doc, key, r[key])

        # The startup directory belongs to the application: remember it.
        if r["m_StartupDataDir"] != doc.m_StartupDataDir:
            doc.m_StartupDataDir = r["m_StartupDataDir"]
            WriteProfileString("Settings", "StartupDataDir", doc.m_StartupDataDir)

        # Are we showing Diagnostics?
        if r["m_DoOpenDiagnosticDialog"]:
            doc.m_ShowDiagnostics = True
            self.open_diagnostics()
        elif self.diag is not None:
            self.diag.OnCancel()
        else:
            doc.m_ShowDiagnostics = False

        if changed and doc.m_RawFile:
            self.Reanalyze()

    def Reanalyze(self):
        doc = self.doc
        self.app.set_status("Analyzing %s ..." % doc.m_BaseName)
        self.update_idletasks()
        if not doc.AnalyzeData():
            doc.m_FileOpen = False
        self.app.set_status("Ready")
        self.OnDraw()

    def OnFilePrint(self):
        return print_postscript(self.doc, self.app.root)

    def OnFilePrintPreview(self):
        top = tk.Toplevel(self.app.root)
        top.title("Print Preview - %s" % self.doc.m_BaseName)
        canvas = tk.Canvas(top, background="white", width=8.5 * 72, height=11 * 72)
        canvas.pack(fill="both", expand=True)
        old = self.doc.m_sizeDoc
        self.doc.m_sizeDoc = PRINT_SIZE
        try:
            draw_page(self.doc, TkCanvasDC(canvas, 0.072))
        finally:
            self.doc.m_sizeDoc = old
        bar = ttk.Frame(top)
        bar.pack(fill="x")
        ttk.Button(bar, text="Print...", command=lambda: (top.destroy(), self.OnFilePrint())).pack(
            side="left", padx=4, pady=4)
        ttk.Button(bar, text="Close", command=top.destroy).pack(side="left", pady=4)

    def OnExportPage(self):
        path = filedialog.asksaveasfilename(
            parent=self.app.root, initialfile=self.doc.m_BaseName + ".svg",
            defaultextension=".svg",
            filetypes=[("SVG image", "*.svg"), ("PostScript", "*.ps")])
        if not path:
            return
        if path.lower().endswith(".ps"):
            with open(path, "w", encoding="latin-1") as fh:
                fh.write(render_postscript(self.doc))
        else:
            with open(path, "w", encoding="utf-8") as fh:
                fh.write(render_svg(self.doc))

    def close(self):
        if self.diag is not None:
            self.diag.destroy()
            self.diag = None
        self.doc.close()


class WinreeApp:
    """CWinreeApp + CMainFrame."""

    def __init__(self):
        self.root = tk.Tk()
        self.root.title(APP_TITLE)
        self.root.geometry("960x1000")
        common.set_ui(TkUI(self.root))
        self._build_menu()
        self._build_toolbar()
        self.notebook = ttk.Notebook(self.root)
        self.notebook.pack(fill="both", expand=True)
        self.status = ttk.Label(self.root, text="Ready", anchor="w", relief="sunken")
        self.status.pack(fill="x", side="bottom")
        self.root.protocol("WM_DELETE_WINDOW", self.OnAppExit)

    def _build_menu(self):
        m = tk.Menu(self.root)
        f = tk.Menu(m, tearoff=False)
        f.add_command(label="Open...", accelerator="Ctrl+O", command=self.OnFileOpen)
        f.add_command(label="Close", command=self.OnFileClose)
        f.add_separator()
        f.add_command(label="Print...", accelerator="Ctrl+P",
                      command=lambda: self._view_cmd("OnFilePrint"))
        f.add_command(label="Print Preview", command=lambda: self._view_cmd("OnFilePrintPreview"))
        f.add_command(label="Export Page...", command=lambda: self._view_cmd("OnExportPage"))
        f.add_separator()
        f.add_command(label="Exit", command=self.OnAppExit)
        m.add_cascade(label="File", menu=f)
        e = tk.Menu(m, tearoff=False)
        e.add_command(label="Copy Individual Chi^2", command=lambda: self._view_cmd("OnCopyChi"))
        e.add_separator()
        e.add_command(label="Analysis Options", command=lambda: self._view_cmd("OnEditAnalysisoptions"))
        m.add_cascade(label="Edit", menu=e)
        v = tk.Menu(m, tearoff=False)
        v.add_command(label="Zoom In", accelerator="Ctrl++",
                      command=lambda: self._view_cmd("OnZoom", 1.25))
        v.add_command(label="Zoom Out", accelerator="Ctrl+-",
                      command=lambda: self._view_cmd("OnZoom", 0.8))
        m.add_cascade(label="View", menu=v)
        h = tk.Menu(m, tearoff=False)
        h.add_command(label="About WINREE...", command=self.OnAppAbout)
        m.add_cascade(label="Help", menu=h)
        self.root.config(menu=m)
        self.root.bind_all("<Control-o>", lambda e: self.OnFileOpen())
        self.root.bind_all("<Control-p>", lambda e: self._view_cmd("OnFilePrint"))
        for key in ("<Control-plus>", "<Control-equal>"):
            self.root.bind_all(key, lambda e: self._view_cmd("OnZoom", 1.25))
        self.root.bind_all("<Control-minus>", lambda e: self._view_cmd("OnZoom", 0.8))

    def _build_toolbar(self):
        bar = ttk.Frame(self.root)
        bar.pack(fill="x")
        ttk.Button(bar, text="Open", command=self.OnFileOpen).pack(side="left", padx=2, pady=2)
        ttk.Button(bar, text="Print", command=lambda: self._view_cmd("OnFilePrint")).pack(side="left", padx=2)
        ttk.Button(bar, text="About", command=self.OnAppAbout).pack(side="left", padx=2)

    def set_status(self, text):
        self.status.configure(text=text)

    def active_view(self):
        current = self.notebook.select()
        return self.notebook.nametowidget(current) if current else None

    def _view_cmd(self, name, *args):
        view = self.active_view()
        if view is not None:
            getattr(view, name)(*args)

    def OnFileOpen(self):
        startup = GetProfileString("Settings", "StartupDataDir", "")
        path = filedialog.askopenfilename(
            parent=self.root, title="Open",
            initialdir=startup if startup and os.path.isdir(startup) else None,
            filetypes=[("REE data files", "*.ree *.REE"), ("All files", "*")])
        if path:
            self.open_document(path)

    def open_document(self, path, options=None):
        doc = WinreeDoc()
        doc.open(path)
        for key, value in (options or {}).items():
            setattr(doc, key, value)
        view = WinreeView(self, doc)
        self.notebook.add(view, text=doc.m_BaseName)
        self.notebook.select(view)
        view.OnInitialUpdate()
        return view

    def OnFileClose(self):
        view = self.active_view()
        if view is not None:
            view.close()
            self.notebook.forget(view)
            view.destroy()

    def OnAppExit(self):
        for tab in self.notebook.tabs():
            self.notebook.nametowidget(tab).close()
        self.root.destroy()

    def OnAppAbout(self):
        messagebox.showinfo(
            "About WINREE",
            "WINREE Application Version 1.2 (32)\n"
            "By Albert J. Fahey\n\n"
            "National Institute of Standards and Technology\n"
            "Analytical Microscopy Group\n\n"
            "Copyright © 1994, 1996\n\n"
            "Python translation of the original MFC application.",
            parent=self.root)

    def run(self):
        self.root.mainloop()
