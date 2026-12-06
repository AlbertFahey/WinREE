"""
norm	(NORM.SRC)
	NORM normalizes a file of element abundances to a standard set of
	abundances (by default CI chondrite abundances, "CI.ABU").

Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.

This notice must be embedded in or attached to all copies, including
partial copies, of the software or any revisions thereof.

By Albert J. Fahey		Oct. 1986
	WASHINGTON UNIVERSITY ION PROBE GROUP
"""
from dataclasses import dataclass

from .common import EOF, CFile, f32, find_data_file, message_box

# --- NORMDEFS.H ------------------------------------------------------------
MAX = 100
NORM_OK = 1
NORM_ERROR = -1
FILE_ERROR = -4


@dataclass
class Standard:         # CI abundances (C `float`).
    name: str = ""
    ppm: float = 0.0


@dataclass
class PpmData:          # Data that is read in (C `float`).
    species: str = ""
    abund: float = 0.0
    error: float = 0.0


# ---------------------------------------------------------------------------
#   NORMMAIN.CPP
# ---------------------------------------------------------------------------
def NormMain(doc):
    ifp = CFile.open(doc.m_ppmFile)
    if ifp is None:
        message_box('Cannot open file "%s"\n' % doc.m_ppmFile)
        return FILE_ERROR

    rawData = []
    n_elements, date, sample = GetppmData(ifp, rawData)

    theFile = find_data_file(doc.m_StdFile)
    ifp = CFile.open(theFile) if theFile else None
    if ifp is None:
        message_box('Cannot access standards file "%s"\n' % doc.m_StdFile)
        return FILE_ERROR

    CI = []
    n_standards = getchond(ifp, CI)

    try:
        ofp = open(doc.m_NormFile, "w")
    except OSError:
        message_box('Cannot open file "%s"\n' % doc.m_NormFile)
        return FILE_ERROR

    # Now write the data into a file.
    with ofp:
        ofp.write("%s\n" % date)
        ofp.write("%s\n" % sample)
        for i in range(max(n_elements, 0)):
            for j in range(max(n_standards, 0)):
                if CI[j].name == rawData[i].species:
                    ofp.write("%-3s\t%11.4f\t%11.4f\n" % (
                        rawData[i].species,
                        rawData[i].abund / CI[j].ppm,
                        rawData[i].error / CI[j].ppm))
    return NORM_OK


# ---------------------------------------------------------------------------
#   GETPPMD.CPP
#	GetppmData(fp,Data)  read in the "unknown" data file.  It is a simple
#	function and needs no explanation.
#
#   AUTHOR:	Albert J. Fahey		Sept. 1987
# ---------------------------------------------------------------------------
def GetppmData(fp, Data):
    """Returns (number of entries or -1, date, sample)."""
    line = 1
    date, _ = fp.getline()
    sample, _ = fp.getline()
    while True:
        flag, v = fp.scanf("%s %lf %lf")
        if flag == EOF:
            break
        if flag < 3:
            message_box("GetppmData: data read error, line %d\n" % line)
            return -1, date, sample
        line += 1
        Data.append(PpmData(v[0], f32(v[1]), f32(v[2])))
    return len(Data), date, sample


# ---------------------------------------------------------------------------
#   GETCHOND.CPP
#	getchond(fp,CI)	read in the standard abundances from `fp'.  Its name
#	and the list `CI' are as they are for purely historical reasons.
#	(i.e. CI abundances = Chondritic abundances)
#
#   AUTHOR:	Albert J. Fahey		Sept. 1987
# ---------------------------------------------------------------------------
def getchond(fp, CI):
    line = 1
    while True:
        flag, v = fp.scanf("%s %f")
        if flag == EOF:
            break
        if flag < 2:
            message_box("getchond: data read error, line %d\n" % line)
            return FILE_ERROR
        line += 1
        CI.append(Standard(v[0], f32(v[1])))
    return len(CI)
