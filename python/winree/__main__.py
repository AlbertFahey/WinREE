"""
Command line for WINREE.

    python -m winree                    start the GUI
    python -m winree FILE.REE           start the GUI and analyse FILE.REE
    python -m winree -p FILE.REE        analyse, print the page with lpr, exit
    python -m winree --batch FILE...    analyse without the GUI (writes
                                        FILE.cnt, FILE.ppm and FILE.nrm)
    python -m winree --batch -o page.svg FILE.REE
                                        ... and save the page (.svg or .ps)

Analysis options (the Edit > Analysis Options settings; in GUI mode they
apply to the files named on the command line):

    --no-pass2, --no-pass3              skip deconvolution pass 2 / pass 3
    --no-cnt, --no-ppm, --no-nrm        do not keep that output file
    --norm FILE                         normalization file (default CI.ABU)
"""
import argparse
import sys

from .common import find_data_file
from .document import WinreeDoc
from .drawing import render_postscript, render_svg


def doc_options(args):
    """The WinreeDoc attributes set by the analysis-option flags."""
    opts = {
        "m_DoPass2": not args.no_pass2,
        "m_DoPass3": not args.no_pass3,
        "m_WriteCountsData": not args.no_cnt,
        "m_WritePPMData": not args.no_ppm,
        "m_WriteNormData": not args.no_nrm,
    }
    if args.norm:
        opts["m_StdFile"] = args.norm
    return opts


def analyse(path, verbose=False, options=None):
    doc = WinreeDoc()
    if verbose:
        doc.m_pDiag = lambda s: print("  " + s)
    doc.open(path)
    for key, value in (options or {}).items():
        setattr(doc, key, value)
    ok = doc.AnalyzeData()
    return doc, ok


def main(argv=None):
    ap = argparse.ArgumentParser(prog="winree", description="WinREE SIMS REE deconvolution and quantitation")
    ap.add_argument("files", nargs="*", metavar="FILE", help="raw REE data file(s)")
    ap.add_argument("-p", dest="print_plot", action="store_true",
                    help="analyse FILE, print the page with lpr and exit")
    ap.add_argument("--batch", action="store_true", help="analyse without starting the GUI")
    ap.add_argument("-o", "--output", metavar="PAGE",
                    help="with --batch: write the page to PAGE (.svg or .ps)")
    ap.add_argument("-v", "--verbose", action="store_true", help="show diagnostic messages")
    opt = ap.add_argument_group("analysis options")
    opt.add_argument("--no-pass2", action="store_true",
                     help="skip pass 2 (no oxide factor, so pass 3 subtracts no oxides)")
    opt.add_argument("--no-pass3", action="store_true",
                     help="skip pass 3 (Yb, Lu, Hf, DyO keep their pass-1 values)")
    opt.add_argument("--no-cnt", action="store_true", help="do not keep the .cnt file")
    opt.add_argument("--no-ppm", action="store_true", help="do not keep the .ppm file")
    opt.add_argument("--no-nrm", action="store_true", help="do not keep the .nrm file")
    opt.add_argument("--norm", metavar="FILE",
                     help="normalization abundance file (default CI.ABU); a name found "
                          "by the data-file search, or a path")
    args = ap.parse_args(argv)
    if args.norm and find_data_file(args.norm) is None:
        ap.error('cannot find normalization file "%s"' % args.norm)
    options = doc_options(args)

    if args.print_plot or args.batch:
        if not args.files:
            ap.error("a data file is required")
        if args.output and len(args.files) != 1:
            ap.error("-o needs exactly one data file")
        status = 0
        for path in args.files:
            doc, ok = analyse(path, args.verbose, options)
            if not ok:
                status = 1
                continue
            print("%s: reduced chi squared = %.4f, oxide factor = %.4f"
                  % (path, doc.m_Chi, doc.m_OxideFactor))
            kept = [f for f, keep in ((doc.m_CountsFile, doc.m_WriteCountsData),
                                      (doc.m_ppmFile, doc.m_WritePPMData),
                                      (doc.m_NormFile, doc.m_WriteNormData)) if keep]
            if kept:
                print("  wrote %s" % ", ".join(kept))
            if args.output:
                if args.output.lower().endswith(".ps"):
                    with open(args.output, "w", encoding="latin-1") as fh:
                        fh.write(render_postscript(doc))
                else:
                    with open(args.output, "w", encoding="utf-8") as fh:
                        fh.write(render_svg(doc))
                print("  wrote %s" % args.output)
            if args.print_plot:
                from .gui import print_postscript
                if not print_postscript(doc, None):
                    status = 1
        return status

    from .gui import WinreeApp
    app = WinreeApp()
    for path in args.files:
        app.root.after_idle(app.open_document, path, options)
    app.run()
    return 0


if __name__ == "__main__":
    sys.exit(main())
