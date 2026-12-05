cmake_minimum_required(VERSION 3.20)
project(WinterAtmosphere LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "WinterAtmosphere is a Windows ASI plugin.")
endif()

add_library(WinterAtmosphere SHARED
  src/dllmain.cpp
)

target_compile_features(WinterAtmosphere PRIVATE cxx_std_17)
target_compile_definitions(WinterAtmosphere PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
set_target_properties(WinterAtmosphere PROPERTIES
  OUTPUT_NAME "WinterAtmosphere"
  PREFIX ""
  SUFFIX ".asi"
)

if(MSVC)
  target_compile_options(WinterAtmosphere PRIVATE /W4 /permissive-)
endif()
