#!/usr/bin/env python3
"""
oree2new	(CITTOWU/OREE2NEW.C)

This program reads data files from the Old Caltech format (a la Allen
Kennedy) and converts them into a format that my programs from St. Louis
can understand.

Since Allen Kennedy's data files are only ratios to Ca I assume that Ca has
10^6 counts at mass 43 and the total counting time was 1 second per cycle.

AUTHOR: Albert J. Fahey			CIT Ion Probe Group
	April, 1993
"""
import math
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from winree.common import CFile, sscanf  # noqa: E402

N_DUMMY_LINES = 2

mass = (30, 133, 138, 139, 140, 141, 146, 147, 151, 157,
        159, 160, 161, 163, 165, 166, 167, 168, 169, 170,
        172, 174, 175, 178, 180, 19, 45, 47, 51, 54,
        69, 74, 88, 89, 93, 94, 248, 254)
TIME = (1.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0,
        10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0,
        10.0, 10.0, 10.0, 10.0, 10.0, 1.0, 10.0, 10.0, 10.0, 2.0,
        10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0)


def f32(x):
    """C `float` precision."""
    return struct.unpack("f", struct.pack("f", x))[0]


def usage(name):
    err = sys.stderr
    print("Usage: %s [-v][-s Samp][-r Ref][-m Min][-c Conc][-y Yr][-p I][-b C][-i CntRt][-e Error] filename"
          % name, file=err)
    print(" The options are as follows:", file=err)
    print("\t-v        verbose accounting of processing.", file=err)
    print('\t-s Samp   put in the sample name after the "-s"', file=err)
    print("\t-r Ref    Reference Concentration (e.g. CaO, SiO)", file=err)
    print("\t          (NOTE: SiO really means SiO2 ...)", file=err)
    print("\t-m Min    Mineral Type (e.g. silicate, oxide, hibonite)", file=err)
    print("\t-c Conc   Concentration in Wt. % of the reference oxide", file=err)
    print("\t-y Yr     The year the data was taken", file=err)
    print("\t-p I      The primary beam current", file=err)
    print("\t-b C      The Background Count Rate", file=err)
    print("\t-i CntRt  The mean intensity of the 42Ca signal (cnts/sec)", file=err)
    print("\t-e Error  Error on the 42Ca count rate", file=err)
    print("filename    The name of the Original Data File", file=err)


def main(argv):
    verbose = False
    RefConc = f32(10.0)
    PrimCurrent = f32(5.0)
    BkgdCountRate = f32(0.0)
    C_Ca = f32(1000000.0)
    E_Ca = f32(0.0)
    filename = "NO FILE SPECIFIED"
    sample = "Unknown Sample"
    reference = "CaO"
    mineral = "Oxide"
    V_Offset = -80
    Year = 93

    i = 1
    while i < len(argv):
        a = argv[i]
        if a.startswith("-"):
            o = a[1:2]
            if o == "v":
                verbose = True
            elif o and o in "srmcypbie" and i + 1 < len(argv):
                i += 1
                val = argv[i]
                if o == "s":
                    sample = val
                elif o == "r":
                    reference = val
                elif o == "m":
                    mineral = val
                elif o == "c":
                    RefConc = f32(float(val))
                elif o == "y":
                    Year = int(val)
                elif o == "p":
                    PrimCurrent = f32(float(val))
                elif o == "b":
                    BkgdCountRate = f32(float(val))
                elif o == "i":
                    C_Ca = f32(float(val))
                elif o == "e":
                    E_Ca = f32(float(val))
            else:
                usage(argv[0])
                return 0
        else:
            if os.access(a, os.R_OK):
                filename = a
            else:
                print('%s: cannot access file: "%s"' % (argv[0], a), file=sys.stderr)
                return 0
        i += 1

    fp = CFile.open(filename)
    if fp is None:
        print('%s: cannot open file: "%s"' % (argv[0], filename), file=sys.stderr)
        return 0

    # Read the Data
    n, v = fp.scanf("%s %d %d %d")
    if n < 4:
        print("%s: cannot read the header of \"%s\"" % (argv[0], filename), file=sys.stderr)
        return 1
    TimeStamp, _dummy, blocks, cycles = v
    n, md = sscanf(TimeStamp, "%d:%d:")     # Pull the day and month off
    Month = md[0] if n >= 1 else 0
    Day = md[1] if n >= 2 else 0
    # There are some dummy lines, usually two.
    for _ in range(N_DUMMY_LINES):
        fp.scanf("%d")
    # The next line is the number of masses less one
    n_masses = fp.scanf("%d")[1][0] + 1
    # One more dummy line.
    fp.scanf("%d")
    if n_masses > len(mass):
        print("%s: %d masses, but only %d are known" % (argv[0], n_masses, len(mass)), file=sys.stderr)
        return 1
    # Diagnostic printing
    if verbose:
        print("%d masses to be read." % n_masses)
        print("For %d blocks and %d cycles" % (blocks, cycles))
    # The Data: errors first, then the ratios.
    RatioError = [fp.scanf("%lf")[1][0] for _ in range(n_masses)]
    Ratio = [fp.scanf("%lf")[1][0] / 10000 for _ in range(n_masses)]
    if verbose:
        for r in Ratio:
            print(" R = %.3f" % r)

    # Now calculate the counts, etc ...
    T_Ca = f32(2 * blocks * cycles)         # Just defined for Ca
    C_Ca = f32(C_Ca * T_Ca)
    if E_Ca == 0.0:
        E_Ca = f32(math.sqrt(C_Ca))
    else:
        E_Ca = f32(E_Ca / (1000 / (C_Ca / T_Ca)))
    M_Ca = 42
    if verbose:
        print("C_Ca = %g T_Ca = %f  M_Ca = %d" % (C_Ca, T_Ca, M_Ca))
    Time = list(TIME)
    Count = [0.0] * n_masses
    Error = [0.0] * n_masses
    for i in range(n_masses):
        Time[i] *= blocks * cycles          # The total count time
        Count[i] = Ratio[i] * C_Ca * Time[i] / T_Ca
        Rate = f32(Count[i] / Time[i])
        RatioError[i] /= 1000.0 / Rate      # This is sigma on the ratio
        Error[i] = RatioError[i] * Time[i]
        if verbose:
            print("Mass[%d] = %d  Count[%d] = %g  Time[%d] = %g"
                  % (i, mass[i], i, Count[i], i, Time[i]))

    # Now Print out the answer
    print("%d-%d-%d" % (Year, Month, Day))
    print(sample)
    print(reference)
    print(mineral)
    print("Time for measurements (hours, minutes, seconds)")
    print("%d\t%d\t%d" % (0, 0, 0))
    print("Ref. Conc. \t%.3f" % RefConc)
    print("Volt. Offset %.1f" % V_Offset)
    print("Nr. of Cycles %d" % (blocks * cycles))
    print("Pr. Beam Current %.3f" % PrimCurrent)
    print("Pr. Beam Cr. Err %.3f" % 0.0)
    print("Bgrd Counts %.5f" % BkgdCountRate)
    # Now the data at each mass
    print("%-10d %-10.1f %-13.4f %-13.4f" % (M_Ca, T_Ca, C_Ca, E_Ca))
    for i in range(n_masses):
        print("%-10d %-10.1f %-13.4f %-13.4f" % (mass[i], Time[i], Count[i], Error[i]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
