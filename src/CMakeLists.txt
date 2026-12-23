cmake_minimum_required(VERSION 3.15)
project(thesis_neural_nets CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MINGW)
    add_link_options(-static)      # no MinGW DLLs needed to run
endif()

add_executable(xor XOR.CPP BP.CPP NEURON.CPP console.cpp)
add_executable(pr_art PR_ART.CPP ART_NET.CPP ART.CPP NEURON.CPP console.cpp)
add_executable(pr_bp PR_BP.CPP BP.CPP NEURON.CPP console.cpp)

# put the pattern file next to the executables
configure_file(NUMBERS.DEF ${CMAKE_BINARY_DIR}/NUMBERS.DEF COPYONLY)
