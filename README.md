<p align="center">
  <img src="assets/icon.svg" width="110" alt="Icono Base64">
</p>

<h1 align="center">Base64 Codificador y Decodificador</h1>

<p align="center">
  Herramienta rápida y sin dependencias, escrita en C++17, para codificar y decodificar Base64 desde la terminal o con un menú interactivo.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue" alt="C++17">
  <img src="https://img.shields.io/badge/licencia-MIT-green" alt="MIT">
  <img src="https://img.shields.io/badge/plataforma-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey" alt="Plataformas">
</p>

## Características

- Codifica y decodifica **texto y archivos** (binarios incluidos: imágenes, APK, zip...).
- **Menú interactivo** al abrir el programa sin argumentos (ideal para doble clic en Windows; también puedes arrastrar archivos).
- Modo **línea de comandos** con soporte de `pipes`.
- Alfabeto **URL-safe** (`-` y `_`) y opción para quitar el relleno `=`.
- El decodificador acepta Base64 normal o URL-safe, con o sin `=`, e ignora espacios y saltos de línea.
- Detecta y avisa cuando el Base64 no es válido.
- **Ícono incluido** en el `.exe` de Windows (se genera solo al compilar).
- Sin librerías externas: un solo ejecutable.

## Compilar

Necesitas un compilador con C++17 y [CMake](https://cmake.org) 3.15 o superior.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

El ejecutable queda en `build/` (en Windows con Visual Studio, en `build/Release/`).

Sin CMake (Linux, macOS o Termux):

```bash
g++ -O2 -std=c++17 src/main.cpp -o base64tool
```

> En Windows, CMake genera `icon.ico` con `tools/make_icon.cpp` y lo incrusta en `base64tool.exe` mediante `src/resource.rc.in`. Funciona con Visual Studio y con MinGW.

## Uso

```
base64tool encode [opciones] [texto]
base64tool decode [opciones] [base64]
base64tool                      (menú interactivo)
```

| Opción | Qué hace |
|---|---|
| `-i, --in <archivo>` | Lee la entrada desde un archivo |
| `-o, --out <archivo>` | Guarda el resultado en un archivo |
| `-u, --url` | Alfabeto URL-safe al codificar |
| `--no-pad` | Sin `=` al final al codificar |
| `-h, --help` | Ayuda |
| `-v, --version` | Versión |

Si no das texto ni archivo, lee de la entrada estándar.

### Ejemplos

```bash
# Codificar texto
base64tool encode "Hola mundo"
# SG9sYSBtdW5kbw==

# Decodificar texto
base64tool decode "SG9sYSBtdW5kbw=="
# Hola mundo

# Archivo a Base64 y de vuelta
base64tool encode -i foto.png -o foto.b64
base64tool decode -i foto.b64 -o foto_copia.png

# Con pipes
echo "secreto" | base64tool encode

# URL-safe sin relleno (útil para tokens y URLs)
base64tool encode -u --no-pad "hola??"
```

Códigos de salida: `0` correcto, `1` error de uso o de archivo, `2` Base64 no válido.

## Estructura

```
src/base64.hpp         algoritmo (encode / decode)
src/main.cpp           línea de comandos y menú
src/resource.rc.in     recurso de Windows con el ícono
tools/make_icon.cpp    genera icon.ico al compilar
assets/icon.svg        ícono vectorial (para el README, accesos directos, etc.)
CMakeLists.txt         compilación
```

La función `b64::encode` / `b64::decode` vive en un solo `.hpp`, así que puedes copiarla a otro proyecto.

## Licencia

Distribuido bajo la licencia [MIT](LICENSE). Puedes usarlo, modificarlo y compartirlo libremente.

## Créditos

- **MR-Rodolfo**: autor y dueño del proyecto.
- **Claude** (Anthropic): ayudante de desarrollo, colaboró en el código y la documentación.

## Contribuir

Las ideas y mejoras son bienvenidas: abre un *issue* o envía un *pull request*.
