# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "AIchat_autogen"
  "CMakeFiles\\AIchat_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\AIchat_autogen.dir\\ParseCache.txt"
  )
endif()
