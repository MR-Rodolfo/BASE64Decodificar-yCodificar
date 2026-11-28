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

- **Ventana gráfica nativa** de Windows: se abre con doble clic, no hace falta usar la terminal.
- Botón **Copiar resultado** y botón **Pegar en entrada**.
- **Codificar** y **Decodificar** texto con tildes, ñ y emojis (UTF-8).
- **Archivo → Base64** y **Base64 → Archivo**: imágenes, APK, zip, lo que sea.
- Botón **Intercambiar** para pasar el resultado a la entrada y seguir trabajando.
- Opciones **URL-safe** (`-` y `_`) y **Sin relleno** (quita los `=`).
- Avisa cuando el Base64 no es válido.
- **Ícono incluido** (`assets/logo.ico`): sale en la ventana, en la barra de tareas y en el `.exe`.
- Un solo archivo de código (`src/main.cpp`) y sin librerías externas.

## Cómo se usa

1. Escribe o pega tu texto en **Entrada**.
2. Pulsa **Codificar** (texto → Base64) o **Decodificar** (Base64 → texto).
3. Pulsa **Copiar resultado**.

Para archivos: **Archivo → Base64…** elige un archivo y muestra su Base64. **Base64 → Archivo…** toma el Base64 de la entrada y lo guarda como archivo.

## Compilar (Windows)

Necesitas [CMake](https://cmake.org) 3.15 o superior y un compilador con C++17 (Visual Studio o MinGW).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

El programa queda como `base64tool.exe` dentro de `build/` (o `build/Release/`).

El ícono se toma de `assets/logo.ico`. Si lo cambias por otro, el programa saldrá con tu nuevo ícono.

## Estructura

```
src/main.cpp           todo el programa: algoritmo Base64 + ventana
assets/logo.ico        ícono del programa
assets/app.manifest    estilo moderno de botones (MinGW)
CMakeLists.txt         compilación
```

## Licencia

Distribuido bajo la licencia [MIT](LICENSE). Puedes usarlo, modificarlo y compartirlo libremente.

## Créditos

- **MR-Rodolfo**: autor y dueño del proyecto.
- **Claude** (Anthropic): ayudante de desarrollo, colaboró en el código y la documentación.

## Contribuir

Las ideas y mejoras son bienvenidas: abre un *issue* o envía un *pull request*.
