cmake_minimum_required (VERSION 3.10)

set_property (GLOBAL PROPERTY USE_FOLDERS ON)

set (CMAKE_SUPPRESS_REGENERATION 1)
set (CMAKE_CONFIGURATION_TYPES Debug;Release;RelWithDebInfo)
set (CMAKE_DEBUG_POSTFIX "Debug")

add_definitions (-DUNICODE -D_UNICODE)

project (CinderBlock)
file(GLOB
  CinderBlockRunnerSourceMain
  "src/main.cpp"
)

file(GLOB
  CinderBlockRunnerSourceFiles
  "src/*.h"
  "src/*.cpp"
  "src/**/*.h"
  "src/**/*.cpp"
)

set (
	CinderBlockRunnerFiles
  ${CinderBlockRunnerSourceMain}
	${CinderBlockRunnerSourceFiles}
)

add_executable (CinderBlockRunner ${CinderBlockRunnerFiles})

target_include_directories(
  CinderBlockRunner
  PUBLIC
  "src"
)

set(CMAKE_BUILD_TYPE Debug)