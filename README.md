<img src="assets/gg.png" alt="DiskSweep" width="160"/>

<h1 align="center">Base64 Codificador y Decodificador</h1>
<a href="https://github.com/MR-Rodolfo/BASE64Decodificar-yCodificar/releases/tag/base64codifi-descodifi">Releases</a>

<p align="center">
  Ventana de Windows hecha en C++ para codificar y decodificar Base64. Escribes el texto y el resultado aparece solo. Sin terminal y sin librerías externas.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue" alt="C++17">
  <img src="https://img.shields.io/badge/licencia-MIT-green" alt="MIT">
  <img src="https://img.shields.io/badge/Windows-ventana%20nativa-0078D6" alt="Windows">
</p>

## Cómo se usa

1. Elige **Codificar** o **Decodificar**.
2. Escribe o pega el texto arriba: el resultado aparece abajo **mientras escribes**.
3. Pulsa **Copiar** para llevarte el resultado.

También tiene los botones **Pegar** y **Limpiar**. Funciona con tildes, ñ y emojis. Si en modo Decodificar el texto no es Base64 válido, te avisa abajo.

## Compilar

Solo usa lo que Windows ya trae: **no hay que instalar ni enlazar ninguna librería**. Ejecuta el comando desde la carpeta del proyecto.

**MinGW (g++):**

```
g++ -std=c++17 -O2 -mwindows -static src/main.cpp -o Base64.exe
```

**Visual Studio** (abre "Developer Command Prompt"):

```
cl /EHsc /O2 /utf-8 src\main.cpp /Fe:Base64.exe
```

**Code::Blocks / Dev-C++:** crea un proyecto "GUI Application" (Win32), agrega `src/main.cpp` y compila.

## El ícono

El ícono es `assets/logo.ico`. El programa lo muestra en la ventana y en la barra de tareas si el archivo está en `assets/` (o junto al `.exe`).

Si quieres que el `.exe` también lo muestre en el Explorador, compílalo con el recurso `app.rc`:

```
windres app.rc -O coff -o app.o
g++ -std=c++17 -O2 -mwindows -static src/main.cpp app.o -o Base64.exe
```

Con Visual Studio:

```
rc app.rc
cl /EHsc /O2 /utf-8 src\main.cpp app.res /Fe:Base64.exe
```

## Estructura

```
src/main.cpp        todo el programa: algoritmo Base64 + ventana
assets/logo.ico     ícono
app.rc              (opcional) incrusta el ícono en el .exe
```

## Licencia

Distribuido bajo la licencia [MIT](LICENSE). Puedes usarlo, modificarlo y compartirlo libremente.

## Créditos

- **MR-Rodolfo**: autor y dueño del proyecto.

## Contribuir

Las ideas y mejoras son bienvenidas: abre un *issue* o envía un *pull request*.
