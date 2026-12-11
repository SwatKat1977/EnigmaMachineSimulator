cmake_minimum_required(VERSION 3.16)
project(EnigmaMachineSimulator VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CORE_DIR src/EnigmaSim.Core)
set(TEST_DIR src/EnigmaSim.Core.Tests)

# The machine logic.
add_library(enigmasim_core STATIC
    ${CORE_DIR}/Alphabet.cpp
    ${CORE_DIR}/EnigmaMachine.cpp
    ${CORE_DIR}/MachineBuilder.cpp
    ${CORE_DIR}/Plugboard.cpp
    ${CORE_DIR}/Reflector.cpp
    ${CORE_DIR}/Rotor.cpp
    ${CORE_DIR}/Utf8.cpp
)
target_include_directories(enigmasim_core PUBLIC ${CORE_DIR})

# The demo program.
add_executable(enigmasim_demo src/EnigmaSim.Demo/Main.cpp)
target_link_libraries(enigmasim_demo PRIVATE enigmasim_core)

# The unit tests.
enable_testing()
add_executable(enigmasim_tests
    ${TEST_DIR}/AlphabetTests.cpp
    ${TEST_DIR}/EnigmaMachineTests.cpp
    ${TEST_DIR}/MachineBuilderTests.cpp
    ${TEST_DIR}/PlugboardTests.cpp
    ${TEST_DIR}/ReflectorTests.cpp
    ${TEST_DIR}/RotorTests.cpp
    ${TEST_DIR}/Utf8Tests.cpp
    ${TEST_DIR}/main.cpp
)
target_include_directories(enigmasim_tests PRIVATE src/third_party/doctest)
target_link_libraries(enigmasim_tests PRIVATE enigmasim_core)
add_test(NAME enigmasim_tests COMMAND enigmasim_tests)
