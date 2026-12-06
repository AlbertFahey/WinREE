"""
ree_anal - RARE EARTH ELEMENT ANALYSIS PROGRAM   (DECONV.SRC)

Does the least squares deconvolution of the masses from FIRST_REE_MASS to
LAST_REE_MASS into as many components and oxides that it can.

The basic algorithm and most of the data given here are from publications
by Dr. Ernst Zinner and others (including myself).

This set of programs was originally written under Ultrix-11 (Modified Unix
Version-7), modified for C++ and MS-Windows in June 1993, and translated
to Python from that C++ source.

Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.

This notice must be embedded in or attached to all copies, including
partial copies, of the software or any revisions thereof.

By Albert J. Fahey		Oct. 1986
	WASHINGTON UNIVERSITY ION PROBE GROUP
"""
import math
import os
from dataclasses import dataclass, field

from .common import (EOF, CFile, ask_yes_no, cchar, f32, find_data_file,
                     message_box, sq, sscanf)

# --- DCNVDEFS.H ------------------------------------------------------------
FIRST_REE_MASS = 133    # Default first REE mass
LAST_REE_MASS = 180     # Default last REE mass
N_REE = 17              # The number of REE
N_REE_O = 9             # The number of REE Oxides
N_COLS = 27             # Number of Columns in a[][] matrix
N_ROWS = 48             # Number of Rows in a[][] matrix
ABUND_CUTOFF = 0.099

P2_LOMASS = 155         # Definitions for the second iteration.
P2_HIMASS = 169
La_OER = 0.282          # Oxide to element ratios
Ce_OER = 0.320
Pr_OER = 0.239
Nd_OER = 0.189
Sm_OER = 0.078
Eu_OER = 0.050

P3_LOMASS = 170         # Definitions for the third iteration.
P3_HIMASS = 180
Gd_OER = 0.163          # Oxide to element ratios
Tb_OER = 0.140

N_COM_LINES = 11        # Number of comment lines in file

FILE_OK = 1
FILE_ERROR = -4
COUNTS_OK = 1
COUNTS_ERROR = -3
DCNV_ERROR = -1.0

MAX_1 = 100
MAX_2 = 100

MATRIX = "iso_REE"      # was "C:\DATA\REE_pro\iso_REE"


@dataclass
class Data:             # Raw data.
    C: float = 0.0
    sigma: float = 0.0
    mass: float = 0.0


@dataclass
class Results:          # Computed species intensities.
    counts: float = 0.0
    error: float = 0.0
    name: str = ""


@dataclass
class Header:           # Other needed information.
    file_name: str = ""
    ref_name: str = ""
    date: str = ""
    sample: str = ""
    ref: str = ""
    type: str = ""
    ref_abund: float = 0.0
    chi_sqr: float = 0.0
    F: float = 0.0
    columns: int = 0
    ErrorFlag: int = FILE_OK


@dataclass
class Oxide:            # Oxide to element ratios.
    La: float = La_OER
    Ce: float = Ce_OER
    Pr: float = Pr_OER
    Nd: float = Nd_OER
    Sm: float = Sm_OER
    Eu: float = Eu_OER
    Gd: float = Gd_OER
    Tb: float = Tb_OER
    ErrorFlag: int = FILE_OK


@dataclass
class ChiDetail:        # Per-mass chi squared from the final pass.
    ind_chi: list = field(default_factory=list)
    mass: list = field(default_factory=list)


# ---------------------------------------------------------------------------
#   DCNVMAIN.CPP
# ---------------------------------------------------------------------------
def DcnvMain(doc):
    """
    Deconvolve doc.m_RawFile and write doc.m_CountsFile.
    Sets doc.m_Chi, doc.m_OxideFactor and the per-mass chi squared.
    """
    R = []
    T = []
    I = [Results() for _ in range(N_COLS + 1)]
    a = [[0.0] * (N_COLS + 1) for _ in range(N_ROWS)]

    doc.ShowDiag("In dcvnmain!")

    fp = CFile.open(doc.m_RawFile)
    if fp is None:
        message_box('Cannot open file "%s"\n' % doc.m_RawFile)
        return COUNTS_ERROR

    doc.ShowDiag("Reading the raw data!")
    info, a = GetRawData(fp, R, T, I)
    if info.ErrorFlag != FILE_OK:
        return COUNTS_ERROR
    n_r_masses = len(R)
    n_t_masses = len(T)
    n_cols = info.columns

    doc.ShowDiag("Reading the oxide to element ratios!")
    O = getoxides(info)             # Read Oxide to Element ratios.
    if O.ErrorFlag != FILE_OK:
        return COUNTS_ERROR

    # Do the deconvolution in up to three iterations (Edit > Analysis
    # Options).  Pass 1 is the starting fit that the others refine, so it
    # always runs.  Without pass 2 the oxide factor F stays 0, so pass 3
    # makes no SmO/GdO/TbO subtraction.
    doc.ShowDiag("1st pass deconvolution!")
    chi = dcnv_1(n_r_masses, n_cols, R, a, I, O)
    if chi > 0:
        chi_sqr = chi
    else:
        return COUNTS_ERROR

    if getattr(doc, "m_DoPass2", True):
        doc.ShowDiag("2nd pass deconvolution!")
        chi = dcnv_2(n_r_masses, n_cols, R, a, I, O)
        if chi > 0:
            chi_sqr = chi
        else:
            return COUNTS_ERROR
    else:
        doc.ShowDiag("2nd pass skipped.")

    detail = ChiDetail()
    if getattr(doc, "m_DoPass3", True):
        doc.ShowDiag("3rd pass deconvolution!")
        chi = dcnv_3(n_r_masses, n_cols, R, a, I, O, detail)
        if chi > 0:
            chi_sqr = chi
        else:
            return COUNTS_ERROR
    else:
        doc.ShowDiag("3rd pass skipped.")
        chi_sqr = _chi_sqr(n_r_masses, n_cols, R, a, I, detail)
    doc.m_theNChi = len(detail.ind_chi)
    doc.m_theIndChi = list(detail.ind_chi)
    doc.m_theMass = list(detail.mass)

    # Write the results into a file for the next program.
    try:
        fp = open(doc.m_CountsFile, "w")
    except OSError:
        message_box('Cannot create output file "%s"\n' % doc.m_CountsFile)
        return COUNTS_ERROR

    with fp:
        fp.write("File: %s\n" % os.path.basename(doc.m_RawFile))
        fp.write("Type: %s\n" % info.type)
        fp.write("%.1f ppmw %s\n" % (info.ref_abund * 10000, info.ref))
        fp.write("%s\n" % info.date)
        fp.write("%s\n" % info.sample)

        for i in range(n_t_masses):
            fp.write("%.0f\t%10.2f\t%7.2f\n" % (T[i].mass, T[i].C, T[i].sigma))
        for i in range(n_cols):
            fp.write("%-4s\t%10.2f\t%7.2f\n" % (I[i].name, I[i].counts, I[i].error))

        doc.m_Chi = f32(f32(chi_sqr) / (n_r_masses - n_cols))
        doc.m_OxideFactor = f32(I[n_cols].counts)
        fp.write("Reduced Chi Squared =\t%g\n" % (chi_sqr / (n_r_masses - n_cols)))
        fp.write("Oxide Factor =\t%g\n" % I[n_cols].counts)
    return COUNTS_OK


# ---------------------------------------------------------------------------
#   Shared least-squares step used by all three passes (and select_dcnv).
#
#   rows/cols select the sub-matrix of a[][] to fit; the solution and its
#   errors are written to I[cols[j]].  Returns False if b[][] is singular.
# ---------------------------------------------------------------------------
def _least_squares(a, C, sigma, rows, cols):
    n = len(cols)
    b = [[0.0] * n for _ in range(n)]
    for i in range(n):              # Form the b[][] matrix (see REE notes.)
        for j in range(n):
            s = 0.0
            for k in rows:
                s += a[k][cols[i]] * a[k][cols[j]] / sq(sigma[k])
            b[i][j] = s

    if matinv(n, b) == 0.0:         # puts inv(b[*][*]) into b[*][*]
        return None

    B = [0.0] * n
    for j in range(n):              # Form the B[] vector (again see notes.)
        s = 0.0
        for k in rows:
            s += C[k] * a[k][cols[j]] / sq(sigma[k])
        B[j] = s

    counts = [0.0] * n
    errors = [0.0] * n
    for j in range(n):
        s = 0.0
        for k in range(n):          # Compute the species intensities.
            s += b[k][j] * B[k]
        counts[j] = s
        dummy = 0.0
        for i in rows:              # Compute the errors.
            sum_ab = 0.0
            for k in range(n):
                sum_ab += b[k][j] * a[i][cols[k]]
            dummy += sq(sum_ab) / sq(sigma[i])
        errors[j] = math.sqrt(dummy)
    return counts, errors


def _chi_sqr(n_rows, n_cols, R, a, I, detail=None, truncate=False, round_mass=True):
    chi_sqr = 0.0
    for i in range(n_rows):
        sum_aI = 0.0
        for j in range(n_cols):
            sum_aI += a[i][j] * I[j].counts
        term = sq((R[i].C - sum_aI) / R[i].sigma)
        if detail is not None:
            detail.ind_chi.append(float(int(term)) if truncate else term)
            detail.mass.append(int(R[i].mass + 0.5) if round_mass else int(R[i].mass))
        chi_sqr += term
    return chi_sqr


def _fit(n_rows, R, a, I, rows, cols):
    sol = _least_squares(a, [r.C for r in R], [r.sigma for r in R], rows, cols)
    if sol is None:
        return False
    counts, errors = sol
    for j, c in enumerate(cols):
        I[c].counts = counts[j]
        I[c].error = errors[j]
    return True


# ---------------------------------------------------------------------------
#   DCNV_1.CPP
#
#   Computes the 1st deconvolution of the REE signals.  It does the direct
#   inversion of the entire matrix without any oxide corrections for GdO
#   and TbO.  Function returns the chi squared of the fit.
#
#   Albert J. Fahey				Sept. 1987
# ---------------------------------------------------------------------------
def dcnv_1(n_rows, n_cols, R, a, I, O):
    if not _fit(n_rows, R, a, I, list(range(n_rows)), list(range(n_cols))):
        message_box("1st pass: ERROR, zero determinant of b[*][*]\n")
        return DCNV_ERROR
    return _chi_sqr(n_rows, n_cols, R, a, I)


# ---------------------------------------------------------------------------
#   DCNV_2.CPP		second pass REE deconvolution.
#
#	This function inverts the matrix from mass 155 -> 169 and for the
#	species Gd, Tb, Dy, Er, Ho, Tm, F (oxide factor).  The oxide factor
#	(F) is fit to the oxide/element ratio pattern of LaO, CeO, PrO, NdO,
#	SmO, EuO.
#
#	This step in the deconvolution allows a better determination of Gd
#	and Tb so that their oxide contributions (computed in dcnv_3) can be
#	better assessed.
#
#   AUTHOR:	Albert J. Fahey		Oct. 1987
# ---------------------------------------------------------------------------
def dcnv_2(n_rows, n_cols, R, a, I, O):
    # Search through the data for the species of interest for `F'.
    C = dict.fromkeys(("La", "Ce", "Pr", "Nd", "Sm", "Eu"), 0.0)
    S = dict.fromkeys(("La", "Ce", "Pr", "Nd", "Sm", "Eu"), 0.0)
    for i in range(n_cols):
        if I[i].name in C:
            C[I[i].name] = I[i].counts
            S[I[i].name] = I[i].error
    C_La, C_Ce, C_Pr, C_Nd, C_Sm, C_Eu = (C[k] for k in ("La", "Ce", "Pr", "Nd", "Sm", "Eu"))

    # Find the matrix elements for the inversion (i.e. where to put the
    # results.)
    col = [i for i in range(n_cols)
           if I[i].name in ("Gd", "Tb", "Tm", "Dy", "Ho", "Er")]
    col.append(n_cols)              # Column for the oxide factor.

    # Find the correct rows.
    row = [i for i in range(n_rows) if P2_LOMASS <= R[i].mass <= P2_HIMASS]

    # Form the matrix elements for the oxide factor column.
    for i in range(n_rows):
        m = int(R[i].mass)
        if m == 155:
            a[i][n_cols] = O.La * 0.9991 * C_La
        elif m == 156:
            a[i][n_cols] = O.Ce * 0.8850 * C_Ce
        elif m == 157:
            a[i][n_cols] = O.Pr * 1.0000 * C_Pr
        elif m == 158:
            a[i][n_cols] = O.Ce * 0.111 * C_Ce + O.Nd * 0.271 * C_Nd
        elif m == 159:
            a[i][n_cols] = O.Nd * 0.122 * C_Nd
        elif m == 160:
            a[i][n_cols] = O.Nd * 0.238 * C_Nd + O.Sm * 0.031 * C_Sm
        elif m == 161:
            a[i][n_cols] = O.Nd * 0.083 * C_Nd
        elif m == 162:
            a[i][n_cols] = O.Nd * 0.172 * C_Nd
        elif m == 163:
            a[i][n_cols] = O.Sm * 0.150 * C_Sm
        elif m == 164:
            a[i][n_cols] = O.Sm * 0.112 * C_Sm + O.Nd * 0.057 * C_Nd
        elif m == 165:
            a[i][n_cols] = O.Sm * 0.138 * C_Sm
        elif m == 166:
            a[i][n_cols] = O.Sm * 0.074 * C_Sm + O.Nd * 0.056 * C_Nd
        elif m == 167:
            a[i][n_cols] = O.Eu * 0.478 * C_Eu
        elif m == 168:
            a[i][n_cols] = O.Sm * 0.267 * C_Sm
        elif m == 169:
            a[i][n_cols] = O.Eu * 0.522 * C_Eu

    # Compute the least squares solution.
    if not _fit(n_rows, R, a, I, row, col):
        message_box("2nd pass: ERROR, zero determinant of b[*]\n")
        return DCNV_ERROR

    if I[n_cols].counts < 0:
        I[n_cols].counts = 0
    F = I[n_cols].counts
    F_sigma = I[n_cols].error

    # Now replace the oxide results in the I[] structure.
    ratio = {"La": O.La, "Ce": O.Ce, "Pr": O.Pr, "Nd": O.Nd, "Sm": O.Sm, "Eu": O.Eu}
    for i in range(n_cols):
        nm = I[i].name
        if cchar(nm, 2) == "O" and nm[:2] in ratio:
            el = nm[:2]
            r = ratio[el]
            I[i].counts = r * F * C[el]
            I[i].error = math.sqrt(sq(r * F_sigma * C[el]) + sq(r * F * S[el]))

    return _chi_sqr(n_rows, n_cols, R, a, I)


# ---------------------------------------------------------------------------
#   DCNV_3.CPP		Third pass for the REE deconvolution.
#
#	This function does the final iteration for the determination of the
#	REE.  It subtracts the contributions from SmO, GdO, and TbO from the
#	masses 170 -> 176, employing the `F' factor previously calculated.
#	Then it deconvolves the matrix from mass 170 -> 179 into the species
#	Yb, Lu, Hf, and DyO.  (ErO is neglected.)
#
#   AUTHOR: Albert J. Fahey		Oct, 1987
# ---------------------------------------------------------------------------
def dcnv_3(n_rows, n_cols, R, a, I, O, detail=None):
    if detail is None:
        detail = ChiDetail()
    F = I[n_cols].counts

    # Find the intensities for the species to be subtracted.
    C_Gd = C_Tb = C_Sm = 0.0
    for i in range(n_cols):
        if I[i].name == "Gd":
            C_Gd = I[i].counts
        elif I[i].name == "Tb":
            C_Tb = I[i].counts
        elif I[i].name == "Sm":
            C_Sm = I[i].counts

    # Find the columns that contain the species to be deconvolved.
    col = [i for i in range(n_cols)
           if I[i].name in ("Yb", "Lu", "Hf") or I[i].name[:3] == "DyO"]

    # Find the correct rows.
    row = [i for i in range(n_rows) if P3_LOMASS <= R[i].mass <= P3_HIMASS]

    if not col or not row:
        # 3rd pass not done.  (The C++ code truncated the individual chi
        # squared values to integers on this path.)
        return _chi_sqr(n_rows, n_cols, R, a, I, detail, truncate=True, round_mass=False)

    # Now subtract the oxide contributions from SmO, GdO, and TbO.
    for i in range(n_rows):
        m = int(R[i].mass)
        if m == 170:
            R[i].C -= O.Gd * F * 0.0220 * C_Gd + O.Sm * F * 0.2280 * C_Sm
        elif m == 171:
            R[i].C -= O.Gd * F * 0.1490 * C_Gd
        elif m == 172:
            R[i].C -= O.Gd * F * 0.2060 * C_Gd
        elif m == 173:
            R[i].C -= O.Gd * F * 0.1570 * C_Gd
        elif m == 174:
            R[i].C -= O.Gd * F * 0.2470 * C_Gd
        elif m == 175:
            R[i].C -= O.Tb * F * 1.0000 * C_Tb
        elif m == 176:
            R[i].C -= O.Gd * F * 0.2170 * C_Gd

    # Compute the least squares solution.
    if not _fit(n_rows, R, a, I, row, col):
        message_box("3rd pass: ERROR, zero determinant of b[*]\n")
        return DCNV_ERROR

    return _chi_sqr(n_rows, n_cols, R, a, I, detail)


# ---------------------------------------------------------------------------
#   GETOXIDE.CPP
#
#	getoxides	reads standard oxide to element ratios from a file.
#
#	This function fills up a structure of type `oxide' with the
#	oxide/element ratios for a given type of mineral (i.e. oxide,
#	hibonite, etc ...).  It has a default setting in case the mineral
#	is unknown.
#
#   AUTHOR:	Albert J. Fahey		Oct. 1987
# ---------------------------------------------------------------------------
def getoxides(info):
    """Read the oxide/element ratios for info.type (lower-cases info.type)."""
    O = Oxide()
    info.type = info.type.lower()   # Convert to all lower case.
    mtype = info.type

    path = find_data_file(mtype) if mtype else None
    if path is None:
        # Warn the user of unknown minerals
        if not ask_yes_no('"%s" Unknown mineral type. Assign default oxide ratios?\n' % mtype):
            O.ErrorFlag = FILE_ERROR
        return O

    fp = CFile.open(path)
    if fp is None:
        message_box("getoxides: cannot open file %s\n" % path)
        O.ErrorFlag = FILE_ERROR
        return O

    line = 0
    while True:
        flag, v = fp.scanf("%s %lf")
        if flag == EOF:
            break
        line += 1
        if flag < 2:
            message_box("getoxides: data read error in %s line %d\n" % (path, line))
            O.ErrorFlag = FILE_ERROR
            return O
        name, ratio = v
        for el in ("La", "Ce", "Pr", "Nd", "Sm", "Eu", "Gd", "Tb"):
            if name[:2] == el:
                setattr(O, el, ratio)
                break
    return O


# ---------------------------------------------------------------------------
#   GETRAWD.CPP
#
#	GetRawData reads the data from an arbitrary REE data file that is in
#	the NEW (as of Sept. 1987) format.  It fills up two lists of `Data'
#	in R[] (REE masses) and T[] (trace masses).  It also decides what
#	matrix is needed to deconvolve the measured count rates into the
#	intensities of the respective elements.  In addition, it provides
#	some other information for the rest of the program by returning the
#	`Header' structure.
#
#   AUTHOR:	Albert J. Fahey		Sept. 1987
# ---------------------------------------------------------------------------
def GetRawData(fp, R, T, I):
    """Fill R, T and I[].name; return (info, a) where a is the design matrix."""
    info = Header()
    line = 0

    i = 0
    while i < N_COM_LINES:          # Comment lines.
        buf, _ = fp.getline()
        line += 1
        if buf.lower() == "out":
            i -= 1
        case = i + 1
        if case in (1, 2, 3, 4):
            limit = MAX_2 if case == 2 else MAX_1
            if len(buf) >= limit:
                data_err("getdata", line)
                info.ErrorFlag = FILE_ERROR
                return info, None
            if case == 1:
                info.date = buf
            elif case == 2:
                info.sample = buf
            elif case == 3:
                info.ref = buf
            else:
                info.type = buf
        elif case == 7:
            n, v = sscanf(buf, "%s %s %lf")
            if n < 3:
                data_err("getdata", line)
                info.ErrorFlag = FILE_ERROR
                return info, None
            info.ref_abund = v[2]
            if info.ref_abund > 100:
                data_err("getdata", line)
                message_box('getdata: The "%s" abundance is %.2g%%. It should be <= 100%%\n'
                            % (info.ref, info.ref_abund))
                info.ErrorFlag = FILE_ERROR
                return info, None
        i += 1

    line += 1
    n, v = fp.scanf("%s %s %lf")
    if n < 3:
        data_err("getdata", line)
        info.ErrorFlag = FILE_ERROR
        return info, None
    bg_CR = v[2]
    if bg_CR > 1.0:
        message_box("getdata: WARNING: High background at %.2g cts/sec" % bg_CR)
    elif bg_CR < 0.0:
        message_box("getdata: WARNING: Negative background at %.2g cts/sec, setting to 0" % bg_CR)
        bg_CR = 0.0

    while True:
        flag, v = fp.scanf("%lf %lf %lf %lf")
        if flag == EOF:
            break
        line += 1
        if flag < 4:
            data_err("getdata", line)
            info.ErrorFlag = FILE_ERROR
            return info, None
        mass, tm, counts, error = v
        if tm > 0.0 and counts > 0.0:
            d = Data()
            d.sigma = error / tm            # Errors
            if d.sigma <= 0.0:
                d.sigma = 1.0
            d.C = counts / tm - bg_CR       # Convert to Rates
            d.mass = mass
            if FIRST_REE_MASS <= mass <= LAST_REE_MASS:
                R.append(d)
            else:
                T.append(d)
    n_r_masses = len(R)

    path = find_data_file(MATRIX)
    mfp = CFile.open(path) if path else None
    if mfp is None:                 # Open the matrix file.
        message_box('\ngetdata: cannot open file "%s"\n' % MATRIX)
        info.ErrorFlag = FILE_ERROR
        return info, None

    a = [[0.0] * (N_COLS + 1) for _ in range(max(N_ROWS, n_r_masses))]

    col = 0
    selected = False
    line = 0
    while True:                     # Scan the matrix file for measured
        flag, v = mfp.scanf("%s %d")        # masses and species.
        if flag == EOF:
            break
        line += 1
        if flag < 2:                # Check for errors.
            data_err("getdata", line)
            message_box('getdata: file = "%s"\n' % path)
            info.ErrorFlag = FILE_ERROR
            return info, None
        symbol, n_isotopes = v
        for _ in range(n_isotopes):
            flag, v = mfp.scanf(" %d-%lf ")
            line += 1
            if flag < 2:            # Check for errors.
                data_err("getdata", line)
                message_box('getdata: file = "%s"\n' % path)
                info.ErrorFlag = FILE_ERROR
                return info, None
            m, abundance = v
            for k in range(n_r_masses):
                if m == int(R[k].mass):
                    a[k][col] = abundance / 100
                    selected = True
        if selected:
            test_abund = 0.0
            for k in range(n_r_masses):
                test_abund += a[k][col]
            if test_abund > ABUND_CUTOFF:
                I[col].name = symbol
                col += 1
            else:
                for k in range(n_r_masses):
                    a[k][col] = 0.0
        if col >= N_COLS:
            message_box("getdata: Too many columns in matrix!")
            info.ErrorFlag = FILE_ERROR
            return info, None
        selected = False

    I[col].name = "F"               # A place for the oxide factor
    info.columns = col
    return info, a


def data_err(func, line):
    """Function to report data read errors."""
    message_box("\n%s: raw data file read error! line: %d\n" % (func, line))


# ---------------------------------------------------------------------------
#   MATINV.CPP	- matrix inversion
#
#	Inverts an n x n matrix of doubles in place.  The return value is
#	the determinant of the original matrix.  The algorithm is from
#	Bevington.  A zero value of the determinant implies a singular
#	matrix and no inverse takes place.
#
#   AUTHOR:	M Jones		JUL 83		COSMIC RAY GROUP, WU
# ---------------------------------------------------------------------------
def matinv(n, ary):
    if n > N_COLS:
        message_box("matinv: matrix too large, n=%d > %d (MAX)\n" % (n, N_COLS))
        return 0.0
    ik = [0] * n
    jk = [0] * n
    det = 1.0
    for k in range(n):      # find the largest ary[i][j] in rest of matrix
        amax = 0.0
        for i in range(k, n):
            for j in range(k, n):
                if abs(ary[i][j]) >= abs(amax):
                    amax = ary[i][j]
                    ik[k] = i
                    jk[k] = j
        if amax == 0.0:
            for i in range(n):
                if sum(abs(ary[i][j]) for j in range(n)) == 0.0:
                    message_box("Aborting! Row %d is all zeros!" % i)
                    return 0.0
                if sum(abs(ary[j][i]) for j in range(n)) == 0.0:
                    message_box("Aborting! Column %d is all zeros!" % i)
                    return 0.0
            return 0.0
        # interchange rows and cols to put amax in ary[k][k]
        i = ik[k]
        if i > k:
            for j in range(n):
                tmp = ary[k][j]
                ary[k][j] = ary[i][j]
                ary[i][j] = -tmp
        j = jk[k]
        if j > k:
            for i in range(n):
                tmp = ary[i][k]
                ary[i][k] = ary[i][j]
                ary[i][j] = -tmp
        # accumulate elements of inverse matrix
        for i in range(n):
            if i != k:
                ary[i][k] /= -amax
        for i in range(n):
            for j in range(n):
                if i != k and j != k:
                    ary[i][j] += ary[i][k] * ary[k][j]
        for j in range(n):
            if j != k:
                ary[k][j] /= amax
        ary[k][k] = 1.0 / amax
        det *= amax

    for k in range(n - 1, -1, -1):      # restore order of matrix
        j = ik[k]
        if j > k:
            for i in range(n):
                tmp = ary[i][k]
                ary[i][k] = -ary[i][j]
                ary[i][j] = tmp
        i = jk[k]
        if i > k:
            for j in range(n):
                tmp = ary[k][j]
                ary[k][j] = -ary[i][j]
                ary[i][j] = tmp
    return det
