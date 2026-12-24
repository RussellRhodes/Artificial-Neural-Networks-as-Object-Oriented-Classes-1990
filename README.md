# Artificial Neural Networks as Object-Oriented Classes

MSc Computer Studies (part time) dissertation by Russell Rhodes, Sheffield City Polytechnic, Published November 1990.

This project originally created in 1990, was a very early attempt to define artificial neurons as object oriented classes in the then new language of C++, and build two demonstrations from them: a back propagation network that solves the XOR problem, and an Adaptive Resonance Theory (ART) network that classifies simple patterns. Refer to the Dissertation for further information.

[Read the dissertation (PDF)](docs/Artificial_Neural_Networks_as_Object_Oriented_Classes_-_Russell_Rhodes_1990.pdf) This is licensed separately under Creative Commons Attribution 4.0 International.


## Contents

| Folder | Contents |
| --- | --- |
| `docs/` | The dissertation |
| `src-original/` | The 1990 source files |
| `src/` | Modern version of the code for Windows |

## About this transcription

The dissertation was transcribed from photographs of the printed copy. Typing and spelling slips have been corrected and the diagrams redrawn. The 5.25" sample programs disk supplied with the printed thesis is not reproduced; the source code was recovered from the printed appendix listings. Poetically this was all achieved by the use by AI tools, the descendants of the very subject of the dissertation.

## Building

You need Windows, a MinGW-w64 GCC toolchain and CMake 3.15 or later. From the repository folder:

```
cmake -S src -B build -G "MinGW Makefiles"
cmake --build build
```

## Running

Run the programs from the `build` folder.

| Command | Program |
| --- | --- |
| `xor.exe` | XOR problem, back propagation (add a saved weights file name to load it) |
| `pr_art.exe NUMBERS` | Pattern recognition with the ART network |
| `pr_bp.exe NUMBERS` | Pattern recognition with a back propagation network (new in the modern version) |

`pr_bp` was not part of the 1990 project. It was written by Claude, an AI model made by Anthropic, as an addition to the modern version.

`NUMBERS.DEF` is copied to the build folder automatically. To use the sample weights, copy `src/NUMBERS.WGT` and `src/XOR.WGT` there too.

[Download Windows executables](https://github.com/RussellRhodes/Artificial-Neural-Networks-as-Object-Oriented-Classes-1990/releases/latest)

