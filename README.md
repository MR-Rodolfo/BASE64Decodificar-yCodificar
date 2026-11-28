<p align="center">
  <img src="assets/icon.svg" width="110" alt="Icono Base64">
</p>

<h1 align="center">Base64 Codificador y Decodificador</h1>

<p align="center">
  Programa en C++17 con <b>ventana gráfica</b> para codificar y decodificar Base64. Sin terminal, sin instalar nada y sin librerías externas.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue" alt="C++17">
  <img src="https://img.shields.io/badge/licencia-MIT-green" alt="MIT">
  <img src="https://img.shields.io/badge/Windows-ventana%20nativa-0078D6" alt="Windows">
</p>

## Características

- **Ventana gráfica nativa** (Win32): se abre con doble clic, no hace falta saber usar la terminal.
- Botón **Copiar resultado** y botón **Pegar en entrada**.
- **Codificar** y **Decodificar** texto con tildes, ñ y emojis (UTF-8).
- **Archivo → Base64** y **Base64 → Archivo**: imágenes, APK, zip, lo que sea.
- Botón **Intercambiar** para pasar el resultado a la entrada y seguir trabajando.
- Opciones **URL-safe** (`-` y `_`) y **Sin relleno** (quita los `=`).
- Avisa cuando el Base64 no es válido.
- **Ícono incluido** en el `.exe`.
- También incluye una **versión de consola** (`base64tool-cli`) que funciona en Windows, Linux, macOS y Termux.

## Compilar

Necesitas un compilador con C++17 y [CMake](https://cmake.org) 3.15 o superior (Visual Studio o MinGW en Windows).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

En Windows quedan dos programas en `build/` (o `build/Release/`):

| Archivo | Qué es |
|---|---|
| `base64tool.exe` | La **ventana gráfica** (con ícono) |
| `base64tool-cli.exe` | La versión de consola |

El ícono se toma de `assets/icon.ico`. Si cambias ese archivo por otro, el `.exe` saldrá con tu nuevo ícono.

Sin CMake, solo la versión de consola (Linux, macOS o Termux):

```bash
g++ -O2 -std=c++17 src/main.cpp -o base64tool-cli
```

## Cómo se usa la ventana

1. Escribe o pega tu texto en **Entrada**.
2. Pulsa **Codificar** (texto → Base64) o **Decodificar** (Base64 → texto).
3. Pulsa **Copiar resultado**.

Para archivos: **Archivo → Base64…** elige un archivo y muestra su Base64. **Base64 → Archivo…** toma el Base64 de la entrada y lo guarda como archivo.

## Versión de consola

```
base64tool-cli encode [opciones] [texto]
base64tool-cli decode [opciones] [base64]
base64tool-cli                      (menú interactivo)
```

| Opción | Qué hace |
|---|---|
| `-i, --in <archivo>` | Lee la entrada desde un archivo |
| `-o, --out <archivo>` | Guarda el resultado en un archivo |
| `-u, --url` | Alfabeto URL-safe al codificar |
| `--no-pad` | Sin `=` al final al codificar |
| `-h, --help` / `-v, --version` | Ayuda / versión |

```bash
base64tool-cli encode "Hola mundo"        # SG9sYSBtdW5kbw==
base64tool-cli decode "SG9sYSBtdW5kbw=="  # Hola mundo
base64tool-cli encode -i foto.png -o foto.b64
base64tool-cli decode -i foto.b64 -o foto_copia.png
```

Códigos de salida: `0` correcto, `1` error de uso o de archivo, `2` Base64 no válido.

## Estructura

```
src/base64.hpp         algoritmo (encode / decode), reutilizable
src/gui.cpp            ventana gráfica (Win32)
src/main.cpp           versión de consola
src/resource.rc.in     recurso de Windows (ícono)
assets/icon.ico        ícono del programa
assets/icon.svg        ícono vectorial (README)
assets/app.manifest    estilo moderno de controles (MinGW)
CMakeLists.txt         compilación
```

## Licencia

Distribuido bajo la licencia [MIT](LICENSE). Puedes usarlo, modificarlo y compartirlo libremente.

## Créditos

- **MR-Rodolfo**: autor y dueño del proyecto.
- **Claude** (Anthropic): ayudante de desarrollo, colaboró en el código y la documentación.

## Contribuir

Las ideas y mejoras son bienvenidas: abre un *issue* o envía un *pull request*.
