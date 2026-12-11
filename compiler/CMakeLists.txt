cmake_minimum_required(VERSION 3.16)
project(Teleidoscope)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

#ANTLR4 setup
include(FetchContent)

FetchContent_Declare(
        antlr4_runtime
        GIT_REPOSITORY "https://github.com/antlr/antlr4.git"
        GIT_TAG        "4.13.2"
        SOURCE_SUBDIR  "runtime/Cpp"
)
set(SKIP_TESTS ON CACHE INTERNAL "Skip ANTLR4 runtime tests")
FetchContent_MakeAvailable(antlr4_runtime)

#LLVM setup
set(LLVM_DIR "/usr/lib/llvm-18/lib/cmake/llvm")
find_package(LLVM REQUIRED CONFIG)


include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})


file(GLOB ALL_GENERATED_FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/generated/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/generated/*.h"
)

add_executable(Teleidoscope main.cpp ${ALL_GENERATED_FILES}
        irGenerator.cpp
        irGenerator.h
        semanticAnalyzer.cpp
        semanticAnalyzer.h
        preprocessor.cpp
        preprocessor.h
        utilities.h
        machineCodeGenerator.cpp
        machineCodeGenerator.h
        irOptimizer.cpp
        irOptimizer.h
        machineInfo.cpp
        machineInfo.h
        syntaxTreeGenerator.cpp
        syntaxTreeGenerator.h
)
#uncomment the next line with a target triple value for specific target architecture
#add_compile_definitions(MANUAL_TARGET_TRIPLE=\"dummy_architecture\")



target_include_directories(Teleidoscope PRIVATE
        generated
        _deps/antlr4_runtime-src/runtime/Cpp/runtime/src)
llvm_map_components_to_libnames(LLVM_LIBRARIES Passes ScalarOpts TransformUtils Core Support native AsmPrinter CodeGen Target  ${LLVM_TARGETS_TO_BUILD})

target_compile_definitions(Teleidoscope PRIVATE ANTLR4CPP_STATIC)

add_library(antlr4_local STATIC IMPORTED)
set_target_properties(antlr4_local PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/../lib/libantlr4-runtime.a"
)

target_link_libraries(Teleidoscope PRIVATE antlr4_local Threads::Threads ${LLVM_LIBRARIES})
