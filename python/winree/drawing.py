"""
Drawing of the WINREE page: the normalized-abundance plot (DRAWREE.CPP) and
the annotation/table (TABLEREE.CPP).

The drawing code is written against a tiny subset of the Windows CDC API
(MoveTo, LineTo, TextOut, Ellipse, SelectObject, SetTextAlign) in the
MM_HIENGLISH mapping mode: logical units are 0.001 inch, x increases to the
right and y increases upward (so the page runs from y=0 down to y=-height).
Back ends render this to a Tk canvas, to SVG, or to PostScript.
"""
import math
import os
import time
from dataclasses import dataclass
from xml.sax.saxutils import escape

# Windows SetTextAlign() flags.
TA_LEFT = 0
TA_RIGHT = 2
TA_CENTER = 6
TA_TOP = 0
TA_BOTTOM = 8
TA_BASELINE = 24
_H_MASK = 6
_V_MASK = 24


@dataclass(frozen=True)
class Font:
    """A logical font, as passed to CFont::CreateFont()."""
    height: int                 # cell height, logical units
    width: int                  # average character width, logical units
    escapement: int = 0         # tenths of a degree, counter-clockwise
    face: str = "Helvetica"     # "Switzerland" in the original
    symbol: bool = False        # the Windows "Symbol" font


class DC:
    """Base device context; subclasses implement the primitives."""

    def __init__(self):
        self.x = 0
        self.y = 0
        self.font = Font(100, 40)
        self.align = TA_LEFT | TA_TOP

    def MoveTo(self, x, y):
        self.x, self.y = x, y

    def LineTo(self, x, y):
        self._line(self.x, self.y, x, y)
        self.x, self.y = x, y

    def SelectObject(self, font):
        old = self.font
        self.font = font
        return old

    def SetTextAlign(self, flags):
        self.align = flags

    def TextOut(self, x, y, text):
        if text:
            self._text(x, y, text, self.font, self.align & _H_MASK, self.align & _V_MASK)

    def Ellipse(self, l, t, r, b):
        self._ellipse(min(l, r), max(t, b), max(l, r), min(t, b))

    def GetOutputTextMetrics(self):
        """(tmHeight, tmMaxCharWidth, tmAveCharWidth) of the current font."""
        f = self.font
        return f.height, int(f.width * 2.2), f.width

    # --- primitives -------------------------------------------------------
    def _line(self, x0, y0, x1, y1):
        raise NotImplementedError

    def _text(self, x, y, text, font, halign, valign):
        raise NotImplementedError

    def _ellipse(self, left, top, right, bottom):
        raise NotImplementedError


# ---------------------------------------------------------------------------
#   DRAWREE.CPP
# ---------------------------------------------------------------------------
theElement = ("Cr", "Ba", "V", "Sr", "Nb", "Ti", "Y", "Sc", "Hf", "Zr",
              "", "La", "Ce", "Pr", "Nd", "", "Sm", "Eu", "Gd", "Tb",
              "Dy", "Ho", "Er", "Tm", "Yb", "Lu")
N_ElementsToPlot = 26


def DrawREE(doc, dc):
    cx, cy = doc.m_sizeDoc
    names = doc.m_NormName
    abund = doc.m_NormAbund
    error = doc.m_NormError
    n_el = len(names)

    # These are the "logical" limits of the graph region.
    xLogicalLow = int(cx / 8.5)
    xLogicalHigh = int(cx * 7.0 / 8.5)
    yLogicalLow = int(cy * (-5.0) / 11.0)
    yLogicalHigh = int(cy * (-1.0) / 11.0)

    # Find/Set the limits of the data to be shown.
    xDataLow = -1.0
    xDataHigh = 26.0
    yDataHigh = yDataLow = 1.0
    flag = 0
    for i in range(N_ElementsToPlot):
        for j in range(n_el):
            if theElement[i] == names[j] and abund[j] > 0.0:
                Tmp1 = math.log10(abund[j] + error[j])
                Tmp2 = math.log10(abund[j])
                if flag == 0:
                    yDataHigh = Tmp1
                    yDataLow = Tmp2
                    flag = 1
                if Tmp1 > yDataHigh:
                    yDataHigh = Tmp1
                if Tmp2 < yDataLow:
                    yDataLow = Tmp2
    yDataHigh = math.ceil(yDataHigh)
    yDataLow = math.floor(yDataLow)
    if abs(yDataHigh - yDataLow) <= 1.0:    # Check to span at least two decades.
        yDataHigh += 1.0
        yDataLow -= 1.0

    # Now calculate the transformation.
    mx = (xLogicalHigh - xLogicalLow) / (xDataHigh - xDataLow)
    bx = xLogicalHigh - mx * xDataHigh
    my = (yLogicalHigh - yLogicalLow) / (yDataHigh - yDataLow)
    by = yLogicalHigh - my * yDataHigh

    # Draw the frame.
    dc.MoveTo(xLogicalLow, yLogicalLow)
    dc.LineTo(xLogicalHigh, yLogicalLow)        # Bottom Side
    dc.LineTo(xLogicalHigh, yLogicalHigh)       # Right Side
    dc.LineTo(xLogicalLow, yLogicalHigh)        # Top Side
    dc.LineTo(xLogicalLow, yLogicalLow)         # Left Side
    dc.MoveTo(int(mx * 10 + bx), yLogicalLow)   # Center Divide.
    dc.LineTo(int(mx * 10 + bx), yLogicalHigh)

    # Draw the X-axis ticks.
    FontWidth = (yLogicalHigh - yLogicalLow) // 64
    FontHeight = int(FontWidth * 2.5)
    theBigFont = Font(FontHeight, FontWidth)
    p_theOldFont = dc.SelectObject(theBigFont)
    dc.SetTextAlign(TA_CENTER | TA_TOP)
    xTickLength = (yLogicalHigh - yLogicalLow) // 40
    for i in range(N_ElementsToPlot):
        X = int(mx * i + bx)
        dc.MoveTo(X, yLogicalLow)
        if theElement[i]:
            dc.LineTo(X, yLogicalLow + xTickLength)
            dc.TextOut(X, yLogicalLow - xTickLength // 2, theElement[i])

    # Axis labels and tick marks
    yTickLength = (xLogicalHigh - xLogicalLow) // 100
    theSmallFont = Font(FontHeight * 3 // 4, FontWidth * 3 // 4)
    # Create the Y-axis label text
    theVFont = Font(FontHeight * 2, FontWidth * 2, 2700)
    dc.SelectObject(theVFont)
    dc.SetTextAlign(TA_CENTER | TA_BASELINE)
    dc.TextOut(xLogicalLow // 2, int((yLogicalLow + yLogicalHigh) / 2), "Normalized Abundance")

    # The log axis (Y) tick marks.
    def major_label(Y, exponent):
        dc.SelectObject(theBigFont)
        dc.SetTextAlign(TA_RIGHT | TA_TOP)
        dc.TextOut(xLogicalLow - yTickLength * 2, Y, "10")
        dc.SelectObject(theSmallFont)
        dc.SetTextAlign(TA_LEFT | TA_BASELINE)
        dc.TextOut(xLogicalLow - yTickLength * 2, Y, "%.0f" % exponent)

    yMajorTick = yDataLow
    while yMajorTick < yDataHigh:
        Y = int(my * yMajorTick + by)
        major_label(Y, yMajorTick)
        for yMinorTick in range(1, 10):
            y = math.log10(yMinorTick) + yMajorTick
            Y = int(my * y + by)
            tick = yTickLength * 2 if yMinorTick < 2.0 else yTickLength
            dc.MoveTo(xLogicalLow, Y)
            dc.LineTo(xLogicalLow + tick, Y)
            dc.MoveTo(xLogicalHigh, Y)
            dc.LineTo(xLogicalHigh - tick, Y)
        yMajorTick += 1
    major_label(int(my * yMajorTick + by), yMajorTick)  # The top-most tick label.

    # Plot the data
    SymbolSize = (xLogicalHigh - xLogicalLow) // 100
    thisElement = [False] * N_ElementsToPlot
    thisPosition = [0] * N_ElementsToPlot
    floor_value = 10.0 ** yDataLow
    for i in range(N_ElementsToPlot):
        for j in range(n_el):
            if theElement[i] != names[j] or not abund[j] > 0.0:
                continue
            # The point itself.
            X = int(mx * i + bx)
            Y = int(my * math.log10(abund[j]) + by)
            dc.MoveTo(X, Y)
            dc.Ellipse(X - SymbolSize, Y + SymbolSize, X + SymbolSize, Y - SymbolSize)
            thisElement[i] = True
            thisPosition[i] = Y
            # The error bars.
            xBarLeft = int(mx * (i - 0.25) + bx)
            xBarRight = int(mx * (i + 0.25) + bx)
            if abund[j] - error[j] >= floor_value:
                yBarLow = int(my * math.log10(abund[j] - error[j]) + by)
                yBarHigh = int(my * math.log10(abund[j] + error[j]) + by)
                dc.MoveTo(xBarLeft, yBarLow)        # The lower cross-bar.
                dc.LineTo(xBarRight, yBarLow)
            elif abund[j] >= floor_value:
                yBarLow = int(my * yDataLow + by)
                yBarHigh = int(my * math.log10(abund[j] + error[j]) + by)
            else:
                yBarLow = int(my * yDataLow + by)
                yBarHigh = int(my * math.log10(error[j]) + by)
            dc.MoveTo(X, yBarLow)                   # The main vertical bar.
            dc.LineTo(X, yBarHigh)
            dc.MoveTo(xBarLeft, yBarHigh)           # The upper cross-bar.
            dc.LineTo(xBarRight, yBarHigh)

    # Now draw the lines between the points.
    for i in range(1, N_ElementsToPlot):
        if thisElement[i] and thisElement[i - 1]:
            dc.MoveTo(int(mx * i + bx), thisPosition[i])
            dc.LineTo(int(mx * (i - 1) + bx), thisPosition[i - 1])
        if theElement[i] == "Sm" and thisElement[i] and thisElement[i - 2]:  # Bridge over Pm.
            dc.MoveTo(int(mx * i + bx), thisPosition[i])
            dc.LineTo(int(mx * (i - 2) + bx), thisPosition[i - 2])

    dc.SelectObject(p_theOldFont)


# ---------------------------------------------------------------------------
#   TABLEREE.CPP
# ---------------------------------------------------------------------------
theREE = ("La", "Ce", "Pr", "Nd", "", "Sm", "Eu", "Gd",
          "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu")


def TableREE(doc, dc, now=None):
    cx, cy = doc.m_sizeDoc
    FontWidth = int((4.0 / 11.0 * cy) / 32)
    FontHeight = int(FontWidth * 2.5)
    theBigFont = Font(FontHeight, FontWidth)
    theMedFont = Font(FontHeight // 2, FontWidth // 2)
    theSymbolFont = Font(FontHeight // 2, FontWidth // 2, symbol=True)

    # Initialize variables.
    yScale = cy / 11.0
    xScale = cx / 8.5

    def at(xInches, yInches):
        return int(xScale * xInches), int(yScale * yInches)

    p_theOldFont = dc.SelectObject(theBigFont)

    # The Graph Label
    dc.SetTextAlign(TA_CENTER | TA_BASELINE)
    dc.TextOut(*at(4.25, -0.75), doc.m_SampleDesc)
    # The Page Label
    dc.SetTextAlign(TA_RIGHT | TA_TOP)
    dc.TextOut(*at(7.75, -0.25), doc.m_BaseName)
    # The Page footers.
    dc.SelectObject(theMedFont)
    dc.SetTextAlign(TA_LEFT | TA_BOTTOM)
    dc.TextOut(*at(1.0, -10.0), "National Institute of Standards and Technology")
    dc.SetTextAlign(TA_LEFT | TA_TOP)
    dc.TextOut(*at(1.0, -10.05), "REE Program V1.2(32) by A.J. Fahey")
    dc.SetTextAlign(TA_RIGHT | TA_BOTTOM)
    dc.TextOut(*at(7.75, -10.0), time.ctime(now)[:24])

    # Print the information on the measurement.
    tmHeight, tmMaxCharWidth, tmAveCharWidth = dc.GetOutputTextMetrics()
    yNextLine = int(tmHeight * 1.2)
    xCharWidth = tmMaxCharWidth

    def label(X, Y, left, right):
        dc.SetTextAlign(TA_RIGHT | TA_TOP)
        dc.TextOut(X, Y, left)
        dc.SetTextAlign(TA_LEFT | TA_TOP)
        dc.TextOut(X, Y, right)

    # The Date, the Reference Element and the Mineral Type
    X, Y = at(2.5, -5.5)
    label(X, Y, "Date of Measurement: ", doc.m_Date)
    Y -= yNextLine
    label(X, Y, "Referenced to %s " % doc.m_Reference, "at %.2f ppm wt." % doc.m_ppmRefAbund)
    Y -= yNextLine
    label(X, Y, "Mineral Type: ", doc.m_MineralType)

    # Oxide Factor
    X, Y = at(5.75, -5.5)
    label(X, Y, "Oxide Factor = ", "%.3f" % doc.m_OxideFactor)
    # Chi squared of fit
    Y -= yNextLine
    dc.SelectObject(theSymbolFont)
    dc.SetTextAlign(TA_RIGHT | TA_TOP)
    dc.TextOut(X - int(tmAveCharWidth * 2.4), Y, "χ")  # chi
    dc.SelectObject(theMedFont)
    dc.TextOut(X + tmAveCharWidth, Y, "² = ")
    dc.SetTextAlign(TA_LEFT | TA_TOP)
    dc.TextOut(X + tmAveCharWidth, Y, "%.3f" % doc.m_Chi)
    # The Normalization file
    Y -= yNextLine
    label(X, Y, "Normalization File: ", os.path.basename(doc.m_StdFile))

    # Draw two separator lines
    for yIn in (-5.35, -6.25):
        dc.MoveTo(*at(2.5, yIn))
        dc.LineTo(*at(6.0, yIn))

    # Print the Data: REE in the right-hand column, everything else in the
    # left-hand column.
    names = doc.m_ElementName
    WasPrinted = [False] * len(names)

    def row(X, Y, j):
        dc.SetTextAlign(TA_RIGHT | TA_BASELINE)
        dc.TextOut(X, Y, "%s   " % names[j])                    # The element name
        dc.TextOut(X + xCharWidth * 8, Y, "%.3f" % doc.m_ppmAbund[j])  # ppm
        dc.SetTextAlign(TA_LEFT | TA_BASELINE)
        dc.TextOut(X + xCharWidth * 8, Y, " ± %.3f" % doc.m_ppmError[j])  # error
        WasPrinted[j] = True

    X, Y = at(4.75, -6.5)
    for ree in theREE:
        for j in range(len(names)):
            if ree == names[j] and not WasPrinted[j]:
                row(X, Y, j)
                Y -= yNextLine
    X, Y = at(1.5, -6.5)
    for j in range(len(names)):
        if not WasPrinted[j]:
            row(X, Y, j)
            Y -= yNextLine

    dc.SelectObject(p_theOldFont)


def draw_page(doc, dc, now=None):
    """CWinreeView::OnDraw()."""
    if doc.m_FileOpen:
        DrawREE(doc, dc)        # Draw the graph
        TableREE(doc, dc, now)  # Annotate the page and graph.


# ---------------------------------------------------------------------------
#   Back ends
# ---------------------------------------------------------------------------
_EM = 0.85      # em size as a fraction of a Windows font's cell height


class SvgDC(DC):
    """Renders the page to SVG (logical units, y flipped)."""

    def __init__(self, size):
        super().__init__()
        self.size = size
        self.items = []

    def _line(self, x0, y0, x1, y1):
        self.items.append('<line x1="%d" y1="%d" x2="%d" y2="%d"/>' % (x0, -y0, x1, -y1))

    def _ellipse(self, left, top, right, bottom):
        self.items.append('<ellipse cx="%g" cy="%g" rx="%g" ry="%g" fill="black"/>' % (
            (left + right) / 2, -(top + bottom) / 2, (right - left) / 2, (top - bottom) / 2))

    def _text(self, x, y, text, font, halign, valign):
        anchor = {TA_LEFT: "start", TA_CENTER: "middle", TA_RIGHT: "end"}[halign]
        baseline = {TA_TOP: "text-before-edge", TA_BOTTOM: "text-after-edge",
                    TA_BASELINE: "alphabetic"}[valign]
        family = "Symbol, serif" if font.symbol else "Helvetica, Arial, sans-serif"
        rot = ""
        if font.escapement:
            rot = ' transform="rotate(%g %d %d)"' % (-font.escapement / 10, x, -y)
        self.items.append(
            '<text x="%d" y="%d" font-family="%s" font-size="%g" text-anchor="%s" '
            'dominant-baseline="%s" stroke="none"%s>%s</text>'
            % (x, -y, family, font.height * _EM, anchor, baseline, rot, escape(text)))

    def getvalue(self):
        w, h = self.size
        return ('<?xml version="1.0" encoding="UTF-8"?>\n'
                '<svg xmlns="http://www.w3.org/2000/svg" width="%gin" height="%gin" '
                'viewBox="0 0 %d %d">\n<rect width="100%%" height="100%%" fill="white"/>\n'
                '<g stroke="black" stroke-width="8" fill="black" xml:space="preserve">\n%s\n</g>\n</svg>\n'
                % (w / 1000, h / 1000, w, h, "\n".join(self.items)))


class PostScriptDC(DC):
    """Renders the page to PostScript, for printing with lpr."""

    def __init__(self, size):
        super().__init__()
        self.size = size
        self.items = []

    def _line(self, x0, y0, x1, y1):
        self.items.append("%d %d moveto %d %d lineto stroke" % (x0, y0, x1, y1))

    def _ellipse(self, left, top, right, bottom):
        self.items.append("newpath %g %g %g 0 360 arc fill" % (
            (left + right) / 2, (top + bottom) / 2, (right - left) / 2))

    @staticmethod
    def _ps_string(text):
        out = []
        for ch in text:
            code = ord(ch)
            if ch == "χ":
                code = ord("c")                 # chi in the Symbol font
            if ch in "()\\":
                out.append("\\" + ch)
            elif 32 <= code < 127:
                out.append(chr(code))
            elif code < 256:
                out.append("\\%03o" % code)     # ISO Latin-1
            else:
                out.append("?")
        return "(" + "".join(out) + ")"

    def _text(self, x, y, text, font, halign, valign):
        size = font.height * _EM
        face = "/Symbol" if font.symbol else "/Helvetica-L1"
        dx = {TA_LEFT: "0", TA_CENTER: "dup stringwidth pop -2 div",
              TA_RIGHT: "dup stringwidth pop neg"}[halign]
        dy = {TA_TOP: -0.8 * size, TA_BOTTOM: 0.2 * size, TA_BASELINE: 0}[valign]
        self.items.append(
            "gsave %s findfont %g scalefont setfont %d %d translate %g rotate "
            "%s %s %g moveto show grestore"
            % (face, size, x, y, font.escapement / 10, self._ps_string(text), dx, dy))

    def getvalue(self):
        w, h = self.size
        return "\n".join([
            "%!PS-Adobe-3.0",
            "%%%%BoundingBox: 0 0 %d %d" % (w * 72 // 1000, h * 72 // 1000),
            "%%Pages: 1",
            "%%EndComments",
            "/Helvetica findfont dup length dict begin {1 index /FID ne {def} {pop pop} ifelse} forall",
            "/Encoding ISOLatin1Encoding def currentdict end /Helvetica-L1 exch definefont pop",
            "%%Page: 1 1",
            "72 1000 div dup scale 0 %d translate 8 setlinewidth 1 setlinecap" % h,
        ] + self.items + ["showpage", "%%EOF", ""])


def render_svg(doc, size=None, now=None):
    old = doc.m_sizeDoc
    doc.m_sizeDoc = size or (8500, 11000)
    try:
        dc = SvgDC(doc.m_sizeDoc)
        draw_page(doc, dc, now)
        return dc.getvalue()
    finally:
        doc.m_sizeDoc = old


def render_postscript(doc, now=None):
    """CWinreeView::OnBeginPrinting() switches to a letter-size page."""
    old = doc.m_sizeDoc
    doc.m_sizeDoc = (8500, 11000)
    try:
        dc = PostScriptDC(doc.m_sizeDoc)
        draw_page(doc, dc, now)
        return dc.getvalue()
    finally:
        doc.m_sizeDoc = old
