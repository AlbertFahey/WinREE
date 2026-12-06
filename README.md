# WinREE: SIMS rare-earth-element analysis

Programs for reducing secondary ion mass spectrometry (SIMS) measurements of the rare earth elements and other trace elements, written between 1987 and 1996. They deconvolve the raw mass spectra by least squares to separate the elemental signals from oxide interferences, convert the count rates to abundances in ppm, and normalize the abundances to CI chondrites. WinREE is the Windows application that runs these steps and plots the normalized pattern. The original C/C++ sources are here together with a Python 3 translation. The method is described in:

Fahey, Albert J. "Details of the measurement of rare earth and other trace element abundances by secondary ion mass spectrometry." International Journal of Mass Spectrometry 176, no. 1-2 (1998): 63-76. 

- [Python translation](python/README.md): how to run the Python 3 version of these programs, and which Python file replaces which C/C++ file.
- [License](LICENSE): GNU General Public License v3.0 or later.
