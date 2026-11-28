cmake_minimum_required(VERSION 3.15)
project(base64tool VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Version de consola (todas las plataformas)
add_executable(base64tool-cli src/main.cpp)
if(MSVC)
  target_compile_options(base64tool-cli PRIVATE /W4 /utf-8)
else()
  target_compile_options(base64tool-cli PRIVATE -Wall -Wextra)
endif()

# Version con ventana grafica (Windows), con icono incrustado
if(WIN32)
  enable_language(RC)

  set(ICON_PATH ${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.ico)
  if(EXISTS ${ICON_PATH})
    set(ICON_LINE "1 ICON \"${ICON_PATH}\"")
  else()
    message(WARNING "Falta assets/icon.ico: el .exe saldra sin icono")
    set(ICON_LINE "")
  endif()

  # MSVC pide el estilo moderno desde el codigo; MinGW lo toma de este manifiesto
  if(MINGW)
    set(MANIFEST_LINE "1 24 \"${CMAKE_CURRENT_SOURCE_DIR}/assets/app.manifest\"")
  else()
    set(MANIFEST_LINE "")
  endif()

  configure_file(src/resource.rc.in ${CMAKE_CURRENT_BINARY_DIR}/resource.rc @ONLY)
  add_executable(base64tool WIN32 src/gui.cpp ${CMAKE_CURRENT_BINARY_DIR}/resource.rc)
  target_link_libraries(base64tool PRIVATE user32 gdi32 comdlg32)
  if(MSVC)
    target_compile_options(base64tool PRIVATE /W4 /utf-8)
  endif()
endif()
