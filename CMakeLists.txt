cmake_minimum_required(VERSION 3.16)
project(asxp_npr2 LANGUAGES CXX)

# Nach project():
if(MSVC)
  # Sicherheits- und Warn-Flags global
  #add_compile_options(/W4 /EHsc /Zc:__cplusplus /sdl /GS)
endif()


# Option am Anfang ergänzen
option(USE_CUDA "Nutze bestehende CUDA Implementierung" ON)

# Policies
if(POLICY CMP0144)
  cmake_policy(SET CMP0144 NEW)
endif()
if(POLICY CMP0167)
  cmake_policy(SET CMP0167 OLD)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt5 Pfad
set(QT5_ROOT "C:/Qt/install/5.15.2/msvc2022" CACHE PATH "Qt5 Installations-Root")
list(APPEND CMAKE_PREFIX_PATH "${QT5_ROOT}")
set(Qt5_DIR "${QT5_ROOT}/lib/cmake/Qt5" CACHE PATH "Qt5Config.cmake-Verzeichnis")

# Drittanbieter Root
set(THIRD_PARTY_ROOT "C:/Users/Boehm.J/Documents/software" CACHE PATH "Root-Verzeichnis für Drittbibliotheken")
#set(CGAL_ROOT  "${THIRD_PARTY_ROOT}/CGAL-6.0.1" CACHE PATH "CGAL Root")
set(CGAL_ROOT  "${THIRD_PARTY_ROOT}/CGAL-5.3.1" CACHE PATH "CGAL Root")
set(BOOST_ROOT "${THIRD_PARTY_ROOT}/boost_1_81_0" CACHE PATH "Boost Root")
list(APPEND CMAKE_PREFIX_PATH "${CGAL_ROOT}" "${BOOST_ROOT}")

find_package(Qt5 COMPONENTS Core Gui Widgets OpenGL Svg PrintSupport REQUIRED)
find_package(CGAL REQUIRED)
find_package(Boost REQUIRED)
find_package(OpenGL REQUIRED)

if(TARGET OpenGL::GLU)
  set(GLU_TARGET OpenGL::GLU)
else()
  set(GLU_TARGET glu32)
endif()

# Option für GTS
option(USE_GTS "Nutze GTS Bibliothek" OFF)

# Optionaler Schalter falls man später wieder manuell GMP/MPFR braucht
option(USE_MANUAL_GMP_MPFR "Manuell GMP/MPFR statt transitiv über CGAL" OFF)
if(USE_MANUAL_GMP_MPFR)
  message(WARNING "USE_MANUAL_GMP_MPFR=ON: Manuelle Einbindung reaktivieren (Code aktuell entfernt).")
endif()

set(ASXP_HEADERS
  asxp.h
  asxp_arrays.h
  clipper.hpp
  configfile.h
  eigen.h
  global_headers.h
  glwidget.h
  gtssurface.h
  mainwindow.h
  openscad.h
  parser.h
  pointlist.h
  pointraster.h
  poly.h
  roots.h
  screenwidget.h
  sliders.h
  streamline.h
  streamplot.h
  tests.h
  timing.h
  triangularize.h
  procpoly.h
  expr.h
  parserex.h
)

set(ASXP_SOURCES
  asxp.cpp
  clipper.cpp
  configfile.cpp
  eigen.cpp
  glwidget.cpp
  gtssurface.cpp
  mainwindow.cpp
  main.cpp
  openscad.cpp
  parser.cpp
  pointlist.cpp
  pointraster.cpp
  poly.cpp
  roots.cpp
  screenwidget.cpp
  sliders.cpp
  streamline.cpp
  streamplot.cpp
  tests.cpp
  timing.cpp
  triangularize.cpp
  procpoly.cpp
  expr.cpp
  parserex.cpp
)
set(ASXP_RESOURCES
  resources.qrc
)

add_executable(asxp ${ASXP_SOURCES} ${ASXP_HEADERS} ${ASXP_RESOURCES})

if(MSVC)
  set(QT_NATVIS "${CMAKE_CURRENT_SOURCE_DIR}/qt5.natvis")
  if(EXISTS "${QT_NATVIS}")
    target_sources(asxp PRIVATE "${QT_NATVIS}")
    set_source_files_properties("${QT_NATVIS}" PROPERTIES VS_TOOL_OVERRIDE "Natvis")
  else()
    message(WARNING "qt5.natvis fehlt.")
  endif()
endif()

# Nach add_executable(asxp ...)
if(USE_CUDA)
  enable_language(CUDA)
  add_subdirectory(cuda)
  target_link_libraries(asxp PRIVATE asxp_cuda)

  target_compile_definitions(asxp PRIVATE USE_CUDA=1)
  set_target_properties(asxp PROPERTIES CUDA_SEPARABLE_COMPILATION ON)
  target_link_options(asxp PRIVATE $<$<COMPILE_LANGUAGE:CUDA>:--relocatable-device-code=true>)

else()
  # Stub nur wenn kein CUDA
  target_sources(asxp PRIVATE gpu_stub.cpp)
  target_compile_definitions(asxp PRIVATE USE_CUDA=0)
endif()

target_include_directories(asxp PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${OpenGL_INCLUDE_DIRS}
  ${CGAL_INCLUDE_DIRS}
  ${Boost_INCLUDE_DIRS}
)

if(MSVC)
  target_compile_definitions(asxp PRIVATE
    _CRT_SECURE_NO_WARNINGS
    _SCL_SECURE_NO_WARNINGS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    _HAS_STD_BYTE=0
  )
endif()

if(USE_GTS)
  target_compile_definitions(asxp PRIVATE USE_GTS=1)
endif()

target_link_libraries(asxp PRIVATE
  Qt5::Core
  Qt5::Gui
  Qt5::Widgets
  Qt5::OpenGL
  Qt5::Svg
  Qt5::PrintSupport
  ${GLU_TARGET}
  CGAL::CGAL
  Boost::boost
)

# Qt Deployment (robust)
# --- Qt Runtime Deployment automatisch aus Target-Properties ---
set(_QT_MODS Core Gui Widgets OpenGL PrintSupport Svg)
foreach(mod IN LISTS _QT_MODS)
  set(_t "Qt5::${mod}")
  # Release + Debug Pfade aus Imported Target holen
  get_target_property(_loc_rel "${_t}" IMPORTED_LOCATION_RELEASE)
  get_target_property(_loc_dbg "${_t}" IMPORTED_LOCATION_DEBUG)
  if(NOT _loc_rel AND NOT _loc_dbg)
    message(WARNING "Keine Runtime-Pfade für Modul ${mod} gefunden.")
    continue()
  endif()

  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    if(_loc_dbg)
      add_custom_command(TARGET asxp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_loc_dbg}" "$<TARGET_FILE_DIR:asxp>/"
        COMMENT "Qt Debug DLL kopiert: ${mod}")
    else()
      message(WARNING "Debug-Build gewählt aber nur Release-Pfad für ${mod} vorhanden – kopiere Release.")
      add_custom_command(TARGET asxp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_loc_rel}" "$<TARGET_FILE_DIR:asxp>/"
        COMMENT "Qt Release DLL (Fallback) kopiert: ${mod}")
    endif()
  else()
    if(_loc_rel)
      add_custom_command(TARGET asxp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_loc_rel}" "$<TARGET_FILE_DIR:asxp>/"
        COMMENT "Qt Release DLL kopiert: ${mod}")
    else()
      message(WARNING "Release-Build aber nur Debug-Pfad für ${mod} gefunden – kopiere Debug.")
      add_custom_command(TARGET asxp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_loc_dbg}" "$<TARGET_FILE_DIR:asxp>/"
        COMMENT "Qt Debug DLL (Fallback) kopiert: ${mod}")
    endif()
  endif()
endforeach()

# Plattform-Plugin deployment
add_custom_command(TARGET asxp POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:asxp>/platforms")

# qwindows Plugin über Properties (ähnliche Logik)
set(_plug_rel "${QT5_ROOT}/plugins/platforms/qwindows.dll")
set(_plug_dbg "${QT5_ROOT}/plugins/platforms/qwindowsd.dll")
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND EXISTS "${_plug_dbg}")
  add_custom_command(TARGET asxp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_plug_dbg}" "$<TARGET_FILE_DIR:asxp>/platforms/"
    COMMENT "Qt Plattform Plugin (Debug) kopiert")
else()
  add_custom_command(TARGET asxp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_plug_rel}" "$<TARGET_FILE_DIR:asxp>/platforms/"
    COMMENT "Qt Plattform Plugin (Release) kopiert")
endif()
# --- Ende Qt Deployment ---


# --- GMP/MPFR Runtime Deployment (kurz & robust) ---
set(_GMP_MPFR_DIRS
  "${CGAL_ROOT}/auxiliary/gmp/bin"
  "${CGAL_ROOT}/auxiliary/gmp/lib"
)

# Explizit bevorzugte Dateinamen
foreach(_d IN LISTS _GMP_MPFR_DIRS)
  if(EXISTS "${_d}/libgmp-10.dll")
    add_custom_command(TARGET asxp POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              "${_d}/libgmp-10.dll"
              "$<TARGET_FILE_DIR:asxp>/libgmp-10.dll")
    break()
  endif()
endforeach()

foreach(_d IN LISTS _GMP_MPFR_DIRS)
  if(EXISTS "${_d}/libmpfr-4.dll")
    add_custom_command(TARGET asxp POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              "${_d}/libmpfr-4.dll"
              "$<TARGET_FILE_DIR:asxp>/libmpfr-4.dll")
    break()
  endif()
endforeach()

# Fallback: kopiere alle gmp*/mpfr* DLLs aus erstem existierenden Verzeichnis
foreach(_d IN LISTS _GMP_MPFR_DIRS)
  if(EXISTS "${_d}")
    file(GLOB _GMP_DLLS  "${_d}/gmp*.dll")
    file(GLOB _MPFR_DLLS "${_d}/mpfr*.dll")
    foreach(dll IN LISTS _GMP_DLLS _MPFR_DLLS)
      get_filename_component(_name "${dll}" NAME)
      add_custom_command(TARGET asxp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${dll}"
                "$<TARGET_FILE_DIR:asxp>/${_name}")
    endforeach()
    break()
  endif()
endforeach()
# --- Ende ---

message(STATUS "CMAKE_CXX_FLAGS_DEBUG='${CMAKE_CXX_FLAGS_DEBUG}'")

set_property(TARGET asxp PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:asxp>")
set_property(TARGET asxp PROPERTY VS_DEBUGGER_ENVIRONMENT "PATH=$<TARGET_FILE_DIR:asxp>;%PATH%")

if(MSVC)
  target_compile_options(asxp PRIVATE
    $<$<CONFIG:Debug>:/Od /Zi /D_ITERATOR_DEBUG_LEVEL=0>
    $<$<CONFIG:Release>:/O2>
    $<$<CONFIG:RelWithDebInfo>:/O2 /Zi>
    $<$<CONFIG:MinSizeRel>:/O1>
    /Zc:__cplusplus
  )
else()
  target_compile_options(asxp PRIVATE
    $<$<CONFIG:Debug>:-O0 -g>
    $<$<CONFIG:Release>:-O3 -frounding-math>
    $<$<CONFIG:RelWithDebInfo>:-O3 -g -frounding-math>
    $<$<CONFIG:MinSizeRel>:-Os>
  )
endif()

set_target_properties(asxp PROPERTIES
  AUTOMOC ON
  AUTOUIC ON
  AUTORCC ON
)

# CUDA später
# find_package(CUDAToolkit REQUIRED)
# add_library(cuda_code STATIC my_cuda_file.cu)
# target_link_libraries(asxp PRIVATE cuda_code