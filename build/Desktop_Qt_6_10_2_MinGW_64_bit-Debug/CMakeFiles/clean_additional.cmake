# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\UNIDORMS_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\UNIDORMS_autogen.dir\\ParseCache.txt"
  "UNIDORMS_autogen"
  )
endif()
