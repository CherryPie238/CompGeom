# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "Viewer2d\\CMakeFiles\\PolyIntersectionArbitraryViewer_autogen.dir\\AutogenUsed.txt"
  "Viewer2d\\CMakeFiles\\PolyIntersectionArbitraryViewer_autogen.dir\\ParseCache.txt"
  "Viewer2d\\PolyIntersectionArbitraryViewer_autogen"
  )
endif()
