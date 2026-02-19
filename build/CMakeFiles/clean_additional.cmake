# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\discipline_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\discipline_autogen.dir\\ParseCache.txt"
  "CMakeFiles\\discipline_gui_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\discipline_gui_autogen.dir\\ParseCache.txt"
  "discipline_autogen"
  "discipline_gui_autogen"
  )
endif()
