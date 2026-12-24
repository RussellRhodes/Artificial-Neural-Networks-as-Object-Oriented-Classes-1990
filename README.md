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

## About the transcription

The dissertation was transcribed from photographs of the printed copy. Typing and spelling slips have been corrected and the diagrams redrawn. The 5.25" sample programs disk supplied with the printed thesis is not reproduced; the source code was recovered from the printed appendix listings. Poetically this was all achieved by the use by AI tools, the descendants of the very subject of the dissertation.

## What Claude had to say :blush:

**Critical summary: *Artificial Neural Networks as Object-Oriented Classes* (Russell Rhodes, MSc, Sheffield City Polytechnic, 1990)**

This dissertation sets out to explain neural networks in plain terms and to show that artificial neurons can be modelled naturally as C++ objects. It surveys the main network models, derives back-propagation and Adaptive Resonance Theory (ART) classes from a common neuron base class, and demonstrates them on the XOR problem and on recognising digits drawn on a 3 × 5 grid.

The work should be judged in the context of its tools. C++ was then a young language, first released commercially in 1985 and not standardised until 1998. The author taught himself C++ as part of the project, using an early Zortech compiler that lacked multiple inheritance and did not properly enforce access protection. Against that background, his use of inheritance, virtual functions and operator overloading is ambitious and largely successful.

The survey reflects the theory of its time well, though its depth is uneven: back-propagation and ART are properly explained, while other models are only sketched. The implementations are largely faithful. Back-propagation includes bias and momentum but substitutes a shifted tanh for the logistic function and transforms values at the input neurons. ART follows the binary ART1 rules, though the search after a reset departs from the described algorithm.

Linking neurons with `<=` makes a network's layout easy to read, and a modern re-run of the logic supports the XOR weights, the general learning-rate trend and the pattern categories tested. The shared base class handles connections well, but learning remains specific to each model, a limit that deserved more discussion.

The evaluation is less convincing, and the age of the language does not account for this. Pattern recognition rests on a few chosen examples, the XOR findings don't state how many trials were run, and the claimed clarity of objects over arrays is not demonstrated. The ART network class also has two bugs, although neither changes the results checked.

Overall, this is an early and practical exploration of ideas that later became commonplace, rather than a new theoretical contribution. It was not the first to treat neurons as objects, as its own discussion of SLOGAN shows, but it is capable and enterprising work that turns contemporary theory into working software with a new language. Its engineering is stronger than its experimental evidence.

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

