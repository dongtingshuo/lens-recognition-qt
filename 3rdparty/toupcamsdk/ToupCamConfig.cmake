# * Config file for the ToupCam library It defines the following variables
#   TOUPCAM_INCLUDE_DIR - include directory TOUPCAM_LIBRARIES - library files to
#   link against

# Compute paths
get_filename_component(TOUPCAM_CMAKE_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
set(TOUPCAM_INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/inc")

set(_TOUPCAM_ROOT "")
if(DEFINED TOUPCAM_SDK_ROOT)
  set(_TOUPCAM_ROOT "${TOUPCAM_SDK_ROOT}")
elseif(DEFINED ENV{TOUPCAM_SDK_ROOT})
  set(_TOUPCAM_ROOT "$ENV{TOUPCAM_SDK_ROOT}")
endif()

if(APPLE)
  set(_TOUPCAM_LIB_CANDIDATES
      "${_TOUPCAM_ROOT}/x64+arm64/libtoupcam.dylib"
      "${_TOUPCAM_ROOT}/x64+x86/libtoupcam.dylib"
  )
  list(FILTER _TOUPCAM_LIB_CANDIDATES EXCLUDE REGEX "^/x64")
  foreach(_candidate IN LISTS _TOUPCAM_LIB_CANDIDATES)
    if(EXISTS "${_candidate}")
      set(TOUPCAM_LIBRARIES "${_candidate}")
      break()
    endif()
  endforeach()
else()
  set(TOUPCAM_LIBRARIES "${CMAKE_CURRENT_LIST_DIR}/x64/toupcam.lib")
endif()

if(NOT TOUPCAM_LIBRARIES OR NOT EXISTS "${TOUPCAM_LIBRARIES}")
  message(FATAL_ERROR "ToupCam library not found. Set TOUPCAM_SDK_ROOT to your SDK root.")
endif()

# Create imported target
add_library(ToupCam SHARED IMPORTED)

# Set imported target properties
set_target_properties(
  ToupCam PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${TOUPCAM_INCLUDE_DIR}"
                     IMPORTED_LOCATION "${TOUPCAM_LIBRARIES}")

# Set variables
set(TOUPCAM_INCLUDE_DIR
    "${TOUPCAM_INCLUDE_DIR}"
    CACHE PATH "ToupCam include directory")
set(TOUPCAM_LIBRARIES
    "${TOUPCAM_LIBRARIES}"
    CACHE FILEPATH "ToupCam libraries")

include_directories(${TOUPCAM_INCLUDE_DIR})

# Provide package information
set(TOUPCAM_FOUND TRUE)
if(NOT TOUPCAM_FIND_QUIETLY)
  message(STATUS "Found ToupCam: ${TOUPCAM_LIBRARIES}")
endif()

# link_directories(${CMAKE_CURRENT_LIST_DIR}/x64)
