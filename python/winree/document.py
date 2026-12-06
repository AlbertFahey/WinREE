"""
WinreeDoc: the document class of the WINREE application (WINREDOC.CPP).

Holds the names of the files produced for one raw ".REE" data file and the
reduced results that the view draws.  AnalyzeData() runs the three programs
in sequence: deconvolution -> ppm abundances -> normalized abundances.
"""
import configparser
import os
import shutil
import tempfile
from pathlib import Path

from .abun import AbunMain
from .common import EOF, CFile, f32, message_box
from .deconv import DcnvMain
from .norm import NormMain

SCREEN_SIZE = (6000, 7764)      # Page size on screen, MM_HIENGLISH units.
PRINT_SIZE = (8500, 11000)      # Letter paper, MM_HIENGLISH units.

_CONFIG_FILE = Path(os.environ.get("XDG_CONFIG_HOME", Path.home() / ".config")) / "winree.ini"


def GetProfileInt(section, key, default):
    cp = configparser.ConfigParser()
    cp.read(_CONFIG_FILE)
    try:
        return cp.getint(section, key)
    except (configparser.Error, ValueError):
        return default


def GetProfileString(section, key, default):
    cp = configparser.ConfigParser(interpolation=None)
    cp.read(_CONFIG_FILE)
    return cp.get(section, key, fallback=default)


def WriteProfileInt(section, key, value):
    WriteProfileString(section, key, str(int(value)))


def WriteProfileString(section, key, value):
    cp = configparser.ConfigParser(interpolation=None)
    cp.read(_CONFIG_FILE)
    if not cp.has_section(section):
        cp.add_section(section)
    cp.set(section, key, value)
    try:
        _CONFIG_FILE.parent.mkdir(parents=True, exist_ok=True)
        with open(_CONFIG_FILE, "w") as fh:
            cp.write(fh)
    except OSError:
        pass


class WinreeDoc:
    def __init__(self):
        # Diagnostic Dialog Settings
        self.m_ShowDiagnostics = GetProfileInt("Diagnostics", "Show", 1)
        self.m_pDiag = None             # Callable taking a diagnostic string.

        self.m_sizeDoc = SCREEN_SIZE
        self.m_FileOpen = False
        self.m_RawFile = ""
        self.m_BaseName = ""
        self.m_CountsFile = ""
        self.m_ppmFile = ""
        self.m_NormFile = ""
        self.m_StdFile = "CI.ABU"       # The default normalization.

        self.m_ElementName = []         # Names in the ppm file.
        self.m_ppmAbund = []            # The data in ppm.
        self.m_ppmError = []
        self.m_NormName = []            # Names in the normalized file.
        self.m_NormAbund = []           # The normalized data.
        self.m_NormError = []

        self.m_OxideFactor = 0.0        # Statistics on the fit.
        self.m_Chi = 0.0

        self.m_Reference = ""           # Information on the conversion to ppm.
        self.m_MineralType = ""
        self.m_ppmRefAbund = 0.0

        self.m_SampleDesc = ""          # Information on the sample
        self.m_Date = ""

        self.m_theMass = []
        self.m_theIndChi = []
        self.m_theNChi = 0

        self.m_DoPass1 = True
        self.m_DoPass2 = True
        self.m_DoPass3 = True
        self.m_WriteCountsData = True
        self.m_WritePPMData = True
        self.m_WriteNormData = True
        self.m_StartupDataDir = GetProfileString("Settings", "StartupDataDir", "")

        self.m_RunMessage = "Starting New Document!"

    def close(self):
        WriteProfileInt("Diagnostics", "Show", self.m_ShowDiagnostics)

    # Equivalent of CWinreeDoc::Serialize() when loading.
    def open(self, path):
        """Set up the file names for raw data file `path`."""
        path = os.path.abspath(path)
        self.m_RawFile = path
        self.m_BaseName = os.path.basename(path)
        self.m_CountsFile = path + ".cnt"
        self.m_ppmFile = path + ".ppm"
        self.m_NormFile = path + ".nrm"
        self.m_FileOpen = True

    def ShowDiag(self, s):
        if self.m_ShowDiagnostics and self.m_pDiag is not None:
            self.m_pDiag(s)

    def AnalyzeData(self):
        """
        Run the full reduction.  Returns True on success.

        The .cnt, .ppm and .nrm files pass the results from one step to the
        next.  Any that Edit > Analysis Options says not to write go to a
        temporary directory instead, which is deleted afterwards; an existing
        file of that name is left untouched.
        """
        keep = {"m_CountsFile": self.m_WriteCountsData,
                "m_ppmFile": self.m_WritePPMData,
                "m_NormFile": self.m_WriteNormData}
        saved = {k: getattr(self, k) for k in keep}
        tmpdir = None
        if not all(keep.values()):
            tmpdir = tempfile.mkdtemp(prefix="winree-")
            for k, write in keep.items():
                if not write:
                    setattr(self, k, os.path.join(tmpdir, os.path.basename(saved[k])))
        try:
            return self._analyze()
        finally:
            for k, v in saved.items():
                setattr(self, k, v)
            if tmpdir is not None:
                shutil.rmtree(tmpdir, ignore_errors=True)

    def _analyze(self):
        # Deconvolve the raw counts.
        if DcnvMain(self) < 0:
            message_box("Deconvolution error for file: %s" % self.m_RawFile)
            return False

        # Obtain the elemental abundances in ppm wt.
        if AbunMain(self) < 0:
            message_box("Abundance Calculation error for file: %s" % self.m_CountsFile)
            return False

        # Now compute the normalized abundances.
        if NormMain(self) < 0:
            message_box("Normalization error for file: %s" % self.m_ppmFile)
            return False

        # Now read the reduced data from the files.
        # Read the PPM data for the table.
        res = self._read_results(self.m_ppmFile, "DOC: ")
        if res is None:
            return False
        self.m_Date, self.m_SampleDesc, self.m_ElementName, self.m_ppmAbund, self.m_ppmError = res

        # Read the normalized data for plotting.
        res = self._read_results(self.m_NormFile, "")
        if res is None:
            return False
        self.m_Date, self.m_SampleDesc, self.m_NormName, self.m_NormAbund, self.m_NormError = res

        self.m_FileOpen = True
        return True

    @staticmethod
    def _read_results(path, prefix):
        fp = CFile.open(path)
        if fp is None:
            message_box('%sCannot open file: "%s"' % (prefix, path))
            return None
        date, _ = fp.getline()
        sample, _ = fp.getline()
        names, values, errors = [], [], []
        while True:
            n, v = fp.scanf("%s %f %f")
            if n == EOF:
                break
            if n < 3:
                message_box('Error Reading file: "%s" at line: %d' % (path, len(names) + 1))
                return None
            names.append(v[0])
            values.append(f32(v[1]))
            errors.append(f32(v[2]))
        return date, sample, names, values, errors

    @property
    def m_N_Elements(self):
        return len(self.m_NormName)

    def chi_table(self):
        """Text placed on the clipboard by Edit > Copy Individual Chi^2."""
        return "".join("%5d %8.3f\n" % (self.m_theMass[i], self.m_theIndChi[i])
                       for i in range(self.m_theNChi))
