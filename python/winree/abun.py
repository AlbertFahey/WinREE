"""
REE_ABUND	REE abundance computation.   (REE_ABUN.SRC)

Main program for the determination of REE concentrations.  This program
calls three functions:
	GetCntsData	-to read the data
	dcnv_trace	-figures out which masses to use for what species
			 (for the trace elements.)
	conc_ree	-converts the count rate of a species into ppm wt.
The prime directive of this program is to read and interpret the data in
a sensible way.  This is not always easy.

The program was designed to take input from "ree_anal" (deconv.py).

Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.

This notice must be embedded in or attached to all copies, including
partial copies, of the software or any revisions thereof.

AUTHOR: Albert J. Fahey		Oct. 1987
"""
import math

from .common import (EOF, CFile, cchar, f32, find_data_file, instring,
                     message_box, sq, sscanf)
from .deconv import N_REE, Data, Header, Results, matinv

# --- ABUNDEFS.H ------------------------------------------------------------
N_TRE = 50
N_SPECIES = 5
N_MASSES = 7

FILE_OK = 1
FILE_ERROR = -4

ABUN_OK = 1
ENOINV = -1             # Error, no inverse
ENOMASSES = -2          # Error, not enough masses
ABUN_ERROR = -3
ERR_MATSIZE = -5
ERR_MATSING = -6

TE_FILE = "STE_abun"    # was "C:\DATA\REE_pro\STE_abun"

CreateStandard = False


# ---------------------------------------------------------------------------
#   ABUNMAIN.CPP
# ---------------------------------------------------------------------------
def AbunMain(doc):
    fp = CFile.open(doc.m_CountsFile)
    if fp is None:                  # Check for errors
        message_box('Cannot open file "%s".\n' % doc.m_CountsFile)
        return ABUN_ERROR

    R = []
    T = []
    info = GetCntsData(fp, R, T)    # Read the data into T[] and R[].

    doc.m_Reference = info.ref_name
    doc.m_MineralType = info.type
    doc.m_ppmRefAbund = f32(info.ref_abund)

    # The rest of the work is done in these functions
    Tr = []
    ref_counts = dcnv_trace(T, Tr, info)
    n_elements = conc_ree(R, Tr, info, len(R), len(Tr), ref_counts, doc.m_ppmFile)

    if n_elements >= N_TRE + N_REE:
        message_box("WARNING: %.0f is too many elements!\n" % n_elements)
        return ABUN_ERROR
    return int(n_elements)


# ---------------------------------------------------------------------------
#   CONC_REE.CPP
#
#	conc_ree:	converts elemental count rates into (ppm wt)
#		abundances with the following formula:
#
#				   ELEMENT_ION
#		[ELEMENT] = Sf * --------------- * [REF_OXIDE]
#				  REFERENCE_ION
#
#		(for both REE and other elements).  The "Sf" are sensitivity
#		factors that are contained in a file.  The file's name is
#		derived from the mineral type and reference oxide name (e.g.
#		hibonite.CaO, or oxide.TiO2.)
#
#   AUTHOR:	Albert J. Fahey		Oct, 1987
# ---------------------------------------------------------------------------
def conc_ree(R, Tr, info, n_ree, n_te, ref_counts, OutFile):
    # Form the filename and see if it exists.
    if CreateStandard:
        name = "unity"
    else:
        name = "%s.%s" % (info.type, info.ref_name)
    InFile = find_data_file(name)
    if InFile is None:
        message_box('"%s.%s" is an unknown mineral type.\n' % (info.type, info.ref_name))
        return ABUN_ERROR

    ifp = CFile.open(InFile)
    if ifp is None:
        message_box('Cannot open file "%s".\n' % InFile)
        return ABUN_ERROR

    if ref_counts <= 0.0:
        message_box("ERROR: %s reference counts = %g\n" % (info.ref_name, ref_counts))
        return ABUN_ERROR

    try:
        ofp = open(OutFile, "w")
    except OSError:
        message_box('ERROR: cannot open file "%s" for output!' % OutFile)
        return ABUN_ERROR

    with ofp:
        ofp.write("%s\n" % info.date)
        ofp.write("%s\n" % info.sample)

        line = 0
        while True:
            flag, v = ifp.scanf("%s %lf\n")
            if flag == EOF:
                break
            if flag < 2:
                message_box('Data read error, file:"%s" lin: %d' % (InFile, line + 1))
                return ABUN_ERROR
            line += 1
            symbol, Sf = v
            for i in range(n_te):
                if Tr[i].name == symbol:
                    ofp.write("%s\t%10.3f\t%10.3f\n" % (
                        Tr[i].name,
                        Sf * Tr[i].counts * info.ref_abund / ref_counts,
                        Sf * Tr[i].error * info.ref_abund / ref_counts))
            for i in range(n_ree):
                if R[i].name == symbol:
                    ofp.write("%s\t%10.3f\t%10.3f\n" % (
                        R[i].name,
                        Sf * R[i].counts * info.ref_abund / ref_counts,
                        Sf * R[i].error * info.ref_abund / ref_counts))
    return n_te + n_ree


# ---------------------------------------------------------------------------
#   DCNV_TRA.CPP
#
#	dcnv_trace:	reads data from the file TE_FILE and compares it to a
#		list of masses and count rates (with errors) to determine
#		the species count rate from the given mass(es) in the above
#		mentioned data file.  The data file often has more than one
#		mass for a given species listed.  The mass chosen for the
#		determination of the species count rate is selected from the
#		list of masses in order of increasing preference from left
#		to right.
#
#		FOR EXAMPLE:
#		Say that the data file TE_FILE has the entry:
#			Ti	2
#			49-5.50 47-7.30
#		If masses 47 and 49 are present in the T[] list, mass 47
#		will be used for the computation of the Ti concentration.
#		If only mass 49 is present, it will be used, or if only
#		mass 47 is present, then it will be used.
#
#		An attempt is made to deconvolve masses 40, 42, 44, 45, 46,
#		47, and 48 into MgO, Ca, SiO, Ti, and Sc if all of these
#		masses are present.
#
#   AUTHOR: Albert J. Fahey		Oct. 1987
# ---------------------------------------------------------------------------
def dcnv_trace(T, Tr, info):
    """Fill Tr[] with trace-element count rates; return the reference counts."""
    n_t_masses = len(T)
    path = find_data_file(TE_FILE)
    fp = CFile.open(path) if path else None
    if fp is None:
        message_box("Cannot open file %s\n" % TE_FILE)
        return float(FILE_ERROR)

    line = 0
    while True:
        flag, v = fp.scanf("%s %d")
        if flag == EOF:
            break
        if flag < 2:
            message_box("Data read error, file: %s line: %d" % (path, line + 1))
            return float(FILE_ERROR)
        line += 2
        symbol, n_isotopes = v

        current = None
        for _ in range(n_isotopes):
            flag, v = fp.scanf("%d-%lf")
            if flag == 0 or flag == 1:
                message_box("Data read error, file: %s line: %d" % (path, line + 1))
                return float(FILE_ERROR)
            if flag == EOF:
                break
            ms, abund = v
            for k in range(n_t_masses):
                if ms == int(T[k].mass):
                    current = Results(name=symbol,
                                      counts=T[k].C / (abund / 100),
                                      error=T[k].sigma / (abund / 100))
        if current is not None:
            Tr.append(current)

    # Try to deconvolve the selected mass region from 40 -> 48 into
    # MgO, Ca, etc.
    select_dcnv(T, Tr, n_t_masses, len(Tr))

    ref_counts = 0.0
    for t in Tr:
        if instring(t.name, info.ref_name) > 0:
            ref_counts = t.counts
    return ref_counts


# ---------------------------------------------------------------------------
#   GETCNTSD.CPP
#
#	GetCntsData	read the input data into two lists.  One, R[], holds
#		the REE data, the other, T[], holds the "trace" element data.
#		A Header is returned; it contains information needed by
#		other parts of the program.
#
#   AUTHOR: Albert J. Fahey		Oct, 1987
# ---------------------------------------------------------------------------
def GetCntsData(fp, R, T):
    info = Header()
    n, v = fp.scanf("%s %s")
    if n >= 2:
        info.file_name = v[1]
    n, v = fp.scanf("%s %s")
    if n >= 2:
        info.type = v[1]
    n, v = fp.scanf("%lf %s %s")
    if n >= 1:
        info.ref_abund = v[0]
    if n >= 3:
        info.ref_name = v[2]
    fp.getc()                       # The rest of the 3rd line.
    info.date, _ = fp.getline()     # The 4th line is the date.
    info.sample, _ = fp.getline()   # The 5th line is the sample name.

    while True:
        buf, at_eof = fp.getline()
        if at_eof:
            break
        c0, c1, c2 = cchar(buf, 0), cchar(buf, 1), cchar(buf, 2)
        if c0.isascii() and c0.isdigit():           # These are the "trace" elements.
            n, v = sscanf(buf, "%lf %lf %lf")
            d = Data()
            if n >= 1:
                d.mass = v[0]
            if n >= 2:
                d.C = v[1]
            if n >= 3:
                d.sigma = v[2]
            T.append(d)
        elif ("A" <= c0 <= "Z" and "a" <= c1 <= "z"     # REE and REE oxides
              and (c2 in " \t\n\v\f\r" or c2 == "O")):
            n, v = sscanf(buf, "%s %lf %lf")
            r = Results()
            if n >= 1:
                r.name = v[0]
            if n >= 2:
                r.counts = v[1]
            if n >= 3:
                r.error = v[2]
            R.append(r)
        else:                                       # This is trailing junk.
            if instring("Reduced", buf) > 0:
                n, v = sscanf(buf, "%s %s %s %s %lf")
                if n == 5:
                    info.chi_sqr = v[4]
            if instring("Oxide", buf) > 0:
                n, v = sscanf(buf, "%s %s %s %lf")
                if n == 4:
                    info.F = v[3]
    return info


# ---------------------------------------------------------------------------
#   SELECT_D.CPP
#
#	select_dcnv:	does a deconvolution of the masses enumerated in the
#		Mass[] array into the components that are given in compnt[].
#		The deconvolution is only done if there are N_SPECIES
#		components and N_MASSES masses in the data file from that
#		mass region.
#
#   AUTHOR: Albert J. Fahey		October, 1987
# ---------------------------------------------------------------------------
Mass = (40, 42, 44, 45, 46, 47, 48)

#          species, isotopes,                 abundances in %
compnt = (("MgO", (40, 42),                 (78.990, 11.010)),
          ("Ca",  (40, 42, 44, 46, 48),     (96.941, 0.647, 2.086, 0.004, 0.187)),
          ("SiO", (44, 45, 46),             (92.230, 4.670, 3.100)),
          ("Ti",  (46, 47, 48),             (8.000, 7.300, 73.800)),
          ("Sc",  (45,),                    (100.0,)))


def select_dcnv(T, Tr, n_t_masses, n_te):
    # How many rows can we get from the data, and where are they?
    row = []
    for i in range(n_t_masses):
        for m in Mass:
            if m == int(T[i].mass):
                row.append(i)
    n_rows = len(row)

    a = [[0.0] * N_SPECIES for _ in range(max(N_MASSES, n_rows))]

    Name = []
    n_cols = 0
    for species, isotopes, abundances in compnt:    # Fill in the matrix
        selected = False                            # with the abundances.
        for iso, ab in zip(isotopes, abundances):
            for k in range(n_rows):
                if iso == int(T[row[k]].mass):
                    a[k][n_cols] = ab / 100
                    selected = True
        if selected:                                # Fill in species names.
            Name.append(species)
            n_cols += 1

    # Only if the full complement of data is present do we do the
    # deconvolution, otherwise spurious results will be forthcoming.
    #						A.J.F., 1987
    if not (n_rows == N_MASSES and n_cols == N_SPECIES):
        return float(ENOMASSES)                     # Don't do anything.

    b = [[0.0] * n_cols for _ in range(n_cols)]
    for i in range(n_cols):                         # Form the b[][] matrix
        for j in range(n_cols):
            s = 0.0
            for k in range(n_rows):
                s += a[k][i] * a[k][j] / sq(T[row[k]].sigma)
            b[i][j] = s

    if matinv(n_cols, b) == 0.0:                    # Invert it.
        return float(ENOINV)

    B = [0.0] * n_cols
    for j in range(n_cols):                         # Form B[] vector
        s = 0.0
        for k in range(n_rows):
            s += T[row[k]].C * a[k][j] / sq(T[row[k]].sigma)
        B[j] = s

    I = [0.0] * n_cols
    I_err = [0.0] * n_cols
    for j in range(n_cols):                 # Compute the intensities
        s = 0.0                             # and their errors.
        for k in range(n_cols):
            s += b[k][j] * B[k]
        I[j] = s
        dummy = 0.0
        for i in range(n_rows):
            sum_ab = 0.0
            for k in range(n_cols):
                sum_ab += b[k][j] * a[i][k]
            dummy += sq(sum_ab) / sq(T[row[i]].sigma)
        I_err[j] = math.sqrt(dummy)

    chi_sqr = 0.0
    for i in range(n_rows):                 # Compute the Chi squared
        sum_aI = 0.0                        # just for posterity.
        for j in range(n_cols):
            sum_aI += a[i][j] * I[j]
        chi_sqr += sq((T[row[i]].C - sum_aI) / T[row[i]].sigma)
    chi_sqr /= (n_rows - n_cols)            # Reduced Chi squared.

    for i in range(n_te):                   # Now replace the values in
        for j in range(n_cols):             # Tr[] with the newly
            if Tr[i].name == Name[j]:       # computed values.
                Tr[i].counts = I[j]
                Tr[i].error = I_err[j]
    return chi_sqr
