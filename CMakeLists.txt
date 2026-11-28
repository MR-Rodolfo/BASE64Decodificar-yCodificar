cmake_minimum_required(VERSION 3.15)
project(base64tool VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(base64tool src/main.cpp)
if(MSVC)
  target_compile_options(base64tool PRIVATE /W4 /utf-8)
else()
  target_compile_options(base64tool PRIVATE -Wall -Wextra)
endif()

# En Windows el icono se genera solo y se incrusta en el .exe
if(WIN32)
  enable_language(RC)
  add_executable(make_icon tools/make_icon.cpp)
  set(ICON_PATH ${CMAKE_BINARY_DIR}/icon.ico)
  add_custom_command(OUTPUT ${ICON_PATH} COMMAND make_icon ${ICON_PATH} DEPENDS make_icon)
  configure_file(src/resource.rc.in ${CMAKE_BINARY_DIR}/resource.rc @ONLY)
  set_source_files_properties(${CMAKE_BINARY_DIR}/resource.rc PROPERTIES OBJECT_DEPENDS ${ICON_PATH})
  target_sources(base64tool PRIVATE ${CMAKE_BINARY_DIR}/resource.rc ${ICON_PATH})
endif()
