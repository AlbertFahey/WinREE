# WinREE — Python translation

Python 3 translation of the C/C++ REE programs (DECONV, REE_ABUN, NORM, the
WINREE MFC application, and the stand-alone tools). It uses only the standard
library; the GUI uses Tkinter.

Copyright (c) 1987 Albert Joseph Fahey. All Rights Reserved.

## Running

```sh
cd python
python3 -m winree                          # GUI
python3 -m winree DATA.REE                 # GUI, analyse DATA.REE on start-up
python3 -m winree -p DATA.REE              # analyse, print the page with lpr, exit
python3 -m winree --batch DATA.REE ...     # analyse with no GUI
python3 -m winree --batch -o page.svg DATA.REE   # ... and save the page (.svg or .ps)

python3 tools/oree2new.py [options] file   # Caltech -> WU raw data format
python3 tools/make_sf.py -f std_file file  # make sensitivity factors
python3 tools/newref.py -f factor file     # scale a factor file
```

As in the Windows version, analysing `X.REE` writes `X.REE.cnt`, `X.REE.ppm`
and `X.REE.nrm` next to it.

## Data files

The C++ code read its calibration files from `C:\DATA\REE_pro`. Here they are
searched for in the directories listed in `$WINREE_DATA_DIR`
(separated with `:`), then in `DECONV.SRC/DATA`, `REE_ABUN.SRC/DATA` and
`NORM.SRC/DATA`. Names are matched case-insensitively, with or without a
`.txt` suffix (so `iso_REE` finds `ISO_REE.txt` and `pyroxene.SiO` finds
`PYROXENE.SIO`).

## Analysis Options

Edit > Analysis Options (a no-op in the C++ version) now controls the analysis
of the current document; changing it re-runs the analysis.

- **Iteration Control**: pass 1 (the full fit) always runs. Without pass 2 the
  oxide factor is 0, so pass 3 subtracts no SmO/GdO/TbO. Without pass 3,
  Yb/Lu/Hf/DyO keep their pass-1 values.
- **Output Files**: any unticked file is written to a temporary directory,
  used for the next step, and then deleted. An existing file is not touched.
- **Normalization**: the abundance file used by NORM (default `CI.ABU`), found
  by the data-file search, or a full path.
- **Startup Data Directory**: where File > Open starts. It is saved in
  `~/.config/winree.ini`.

The same settings are available on the command line, for `--batch`, `-p`, and
files opened in the GUI from the command line:

```sh
python3 -m winree --batch --no-pass3 --no-cnt --no-ppm --norm CI.ABU DATA.REE
```

| Flag | Effect |
|------|--------|
| `--no-pass2`, `--no-pass3` | skip deconvolution pass 2 / pass 3 |
| `--no-cnt`, `--no-ppm`, `--no-nrm` | do not keep that output file |
| `--norm FILE` | normalization file (a data-file name or a path) |

## Source map

| Python               | C/C++                                                        |
|----------------------|--------------------------------------------------------------|
| `winree/deconv.py`   | DECONV.SRC: DCNVMAIN, DCNV_1/2/3, GETRAWD, GETOXIDE, MATINV  |
| `winree/abun.py`     | REE_ABUN.SRC: ABUNMAIN, CONC_REE, DCNV_TRA, GETCNTSD, SELECT_D |
| `winree/norm.py`     | NORM.SRC: NORMMAIN, GETPPMD, GETCHOND                        |
| `winree/common.py`   | GETLINE, INSTRING, `fscanf` behaviour, `C:\DATA` lookup       |
| `winree/document.py` | WINREE/WINREDOC                                              |
| `winree/drawing.py`  | WINREE/DRAWREE, TABLEREE                                     |
| `winree/gui.py`      | WINREE/WINREE, MAINFRM, WINREVW, AnalysisDialog, DiagnosticDialog |
| `tools/*.py`         | NEWREF, MAKE_SF.SRC, CITTOWU/OREE2NEW                         |

`ADD_REE.SRC/ADD_REE.C` is an unfinished fragment (declarations only, no body),
so there was nothing to translate.

## License

Copyright (c) 1987-2026 Albert Joseph Fahey.

This program is free software: you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later
version. See [LICENSE](../LICENSE) for the full text.

This applies to the whole repository, including the original C/C++ sources. It
replaces the older "All Rights Reserved" notices in those files.
