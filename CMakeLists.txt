cmake_minimum_required(VERSION 3.15)
project(base64tool VERSION 3.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT WIN32)
  message(FATAL_ERROR "Este programa con ventana es solo para Windows.")
endif()
enable_language(RC)

# El icono (logo.ico) se incrusta en el .exe y es el que sale en la ventana
set(ICON_PATH ${CMAKE_CURRENT_SOURCE_DIR}/assets/logo.ico)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ICON_PATH})
if(EXISTS ${ICON_PATH})
  set(ICON_LINE "1 ICON \"${ICON_PATH}\"")
else()
  message(WARNING "Falta assets/logo.ico: el programa saldra sin icono")
  set(ICON_LINE "")
endif()

# MSVC pide el estilo moderno desde el codigo; MinGW lo toma de este manifiesto
if(MINGW)
  set(MANIFEST_LINE "1 24 \"${CMAKE_CURRENT_SOURCE_DIR}/assets/app.manifest\"")
else()
  set(MANIFEST_LINE "")
endif()

file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/resource.rc "// recursos de base64tool\n${ICON_LINE}\n${MANIFEST_LINE}\n")

add_executable(base64tool WIN32 src/main.cpp ${CMAKE_CURRENT_BINARY_DIR}/resource.rc)
target_link_libraries(base64tool PRIVATE user32 gdi32 comdlg32)
if(MSVC)
  target_compile_options(base64tool PRIVATE /W4 /utf-8)
endif()
