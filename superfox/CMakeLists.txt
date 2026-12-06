# JTDX-ON: stand-alone SuperFox decoder, built from WSJT-X sources.
#
# The files under wsjtx/ are copied unchanged from WSJT-X (GPL v3,
# https://github.com/WSJTX/wsjtx, K1JT and the WSJT Development Group; SuperFox
# by K1JT, K9AN and IV3NWV). They are compiled into programs of their own
# - never into jtdx or its decoder - because WSJT-X and JTDX both have
# routines called sync8, ft8_downsample, unpack77... that differ.
#
#   sfrx     reads a 15 s .wav and prints the SuperFox messages it decodes
#   sfoxsim  makes a test .wav (used by the self-test only)
#
# Builds alone (cmake -S superfox) or from the main CMakeLists (add_subdirectory).
cmake_minimum_required (VERSION 3.7)
project (jtdxon_superfox C CXX Fortran)

find_library (SFOX_FFTW3F NAMES fftw3f libfftw3f-3 fftw3f-3)
find_path (SFOX_FFTW3_INC fftw3.f03)
find_path (SFOX_BOOST_INC boost/crc.hpp)
if (NOT SFOX_FFTW3F OR NOT SFOX_FFTW3_INC OR NOT SFOX_BOOST_INC)
  message (FATAL_ERROR "superfox: FFTW3 (single precision) and Boost headers are needed")
endif ()

set (W ${CMAKE_CURRENT_SOURCE_DIR}/wsjtx/lib)
file (GLOB SFOX_F90
  ${W}/*.f90 ${W}/77bit/*.f90 ${W}/ft2/*.f90 ${W}/ft4/*.f90 ${W}/ft8/*.f90
  ${W}/superfox/*.f90 ${W}/superfox/qpc/*.f90)
# include files and the two main programs are not library sources
set (SFOX_NOT_SOURCES
  ${W}/ft4/ft4_params.f90
  ${W}/ft8/ft8_params.f90
  ${W}/ft8/ldpc_174_91_c_generator.f90
  ${W}/ft8/ldpc_174_91_c_parity.f90
  ${W}/jt9sync.f90
  ${W}/pfx.f90
  ${W}/superfox/ft8_params.f90
  ${W}/superfox/gtag.f90
  ${W}/superfox/sfrx.f90 ${W}/superfox/sfoxsim.f90)
list (REMOVE_ITEM SFOX_F90 ${SFOX_NOT_SOURCES})
file (GLOB SFOX_C ${W}/superfox/qpc/*.c)
list (APPEND SFOX_C ${W}/gran.c ${W}/wsprd/nhash.c ${W}/crc14.cpp ${W}/crc13.cpp ${W}/crc10.cpp)

add_library (sfox_wsjtx STATIC ${SFOX_F90} ${SFOX_C})
set_target_properties (sfox_wsjtx PROPERTIES
  Fortran_MODULE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/sfox_mod)
target_include_directories (sfox_wsjtx PUBLIC
  ${CMAKE_CURRENT_BINARY_DIR}/sfox_mod
  ${W} ${W}/77bit ${W}/ft4 ${W}/ft8 ${W}/superfox ${W}/superfox/qpc ${W}/wsprd
  ${SFOX_FFTW3_INC} ${SFOX_BOOST_INC})
set (SFOX_FFLAGS -O2 -w -cpp -fno-second-underscore -std=legacy)
if (CMAKE_Fortran_COMPILER_ID STREQUAL "GNU" AND NOT CMAKE_Fortran_COMPILER_VERSION VERSION_LESS 10)
  list (APPEND SFOX_FFLAGS -fallow-argument-mismatch)
endif ()
foreach (t sfox_wsjtx)
  target_compile_options (${t} PRIVATE
    $<$<COMPILE_LANGUAGE:Fortran>:${SFOX_FFLAGS}>
    $<$<COMPILE_LANGUAGE:C>:-O2 -w>
    $<$<COMPILE_LANGUAGE:CXX>:-O2 -w>)
endforeach ()

foreach (prog sfrx sfoxsim)
  add_executable (${prog} ${W}/superfox/${prog}.f90)
  set_target_properties (${prog} PROPERTIES
    Fortran_MODULE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/${prog}_mod LINKER_LANGUAGE Fortran)
  target_compile_options (${prog} PRIVATE ${SFOX_FFLAGS})
  target_include_directories (${prog} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/sfox_mod ${W}/superfox)
  target_link_libraries (${prog} sfox_wsjtx ${SFOX_FFTW3F} stdc++ m)
endforeach ()

install (TARGETS sfrx RUNTIME DESTINATION bin)
