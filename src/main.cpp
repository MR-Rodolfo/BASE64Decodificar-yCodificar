// Base64 Codificador / Decodificador - MIT
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "base64.hpp"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#include <cstdio>
#endif

static const char* VERSION = "1.0.0";

static bool readFile(const std::string& p, std::string& o) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    std::ostringstream s;
    s << f.rdbuf();
    o = s.str();
    return true;
}

static bool writeFile(const std::string& p, const std::string& d) {
    std::ofstream f(p, std::ios::binary);
    if (!f) return false;
    f.write(d.data(), std::streamsize(d.size()));
    return bool(f);
}

static void usage(std::ostream& o) {
    o << "Base64 Codificador / Decodificador " << VERSION << "\n\n"
         "Uso:\n"
         "  base64tool encode [opciones] [texto]\n"
         "  base64tool decode [opciones] [base64]\n"
         "  base64tool                 (menu interactivo)\n\n"
         "Opciones:\n"
         "  -i, --in <archivo>    leer desde un archivo\n"
         "  -o, --out <archivo>   guardar el resultado en un archivo\n"
         "  -u, --url             alfabeto URL-safe al codificar (- y _)\n"
         "      --no-pad          sin '=' al final al codificar\n"
         "  -h, --help            esta ayuda\n"
         "  -v, --version         version\n\n"
         "Sin texto ni archivo, lee de la entrada estandar (pipes).\n";
}

static std::string ask(const char* q, bool path) {
    std::cout << q;
    std::string s;
    std::getline(std::cin, s);
    while (!s.empty() && (s.back() == '\r' || (path && s.back() == ' '))) s.pop_back();
    if (path && s.size() > 1 && s.front() == '"' && s.back() == '"') s = s.substr(1, s.size() - 2);  // arrastrar archivo
    return s;
}

static void menu() {
    for (;;) {
        std::cout << "\n=== Base64 Codificador / Decodificador " << VERSION << " ===\n"
                     "1) Codificar texto\n2) Decodificar texto\n3) Codificar archivo\n4) Decodificar archivo\n0) Salir\n";
        std::string op = ask("> ", true);
        if (!std::cin || op == "0") return;
        std::string in, out;
        if (op == "1" || op == "2") {
            in = ask("Texto: ", false);
            if (op == "1") std::cout << "\nResultado:\n" << b64::encode(in) << "\n";
            else if (b64::decode(in, out)) std::cout << "\nResultado:\n" << out << "\n";
            else std::cout << "\nEso no es Base64 valido.\n";
        } else if (op == "3" || op == "4") {
            std::string p = ask("Archivo de entrada: ", true), o = ask("Archivo de salida: ", true);
            if (!readFile(p, in)) { std::cout << "No se pudo leer el archivo.\n"; continue; }
            bool ok = op == "3" ? (out = b64::encode(in), true) : b64::decode(in, out);
            if (!ok) std::cout << "El archivo no es Base64 valido.\n";
            else if (!writeFile(o, out)) std::cout << "No se pudo escribir el archivo.\n";
            else std::cout << "Listo: " << o << "\n";
        } else {
            std::cout << "Opcion no valida.\n";
        }
    }
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    if (argc < 2) { menu(); return 0; }
    std::string cmd = argv[1];
    if (cmd == "-h" || cmd == "--help" || cmd == "help") { usage(std::cout); return 0; }
    if (cmd == "-v" || cmd == "--version") { std::cout << "base64tool " << VERSION << "\n"; return 0; }
    if (cmd != "encode" && cmd != "decode") {
        std::cerr << "Comando desconocido: " << cmd << "\n\n";
        usage(std::cerr);
        return 1;
    }

    bool url = false, pad = true, hasText = false;
    std::string inFile, outFile, text;
    for (int i = 2; i < argc; ++i) {
        std::string a = argv[i];
        if ((a == "-i" || a == "--in") && i + 1 < argc) inFile = argv[++i];
        else if ((a == "-o" || a == "--out") && i + 1 < argc) outFile = argv[++i];
        else if (a == "-u" || a == "--url") url = true;
        else if (a == "--no-pad") pad = false;
        else if (!hasText) { text = a; hasText = true; }
        else { std::cerr << "Argumento inesperado: " << a << "\n"; return 1; }
    }

    std::string in, out;
    if (!inFile.empty()) {
        if (!readFile(inFile, in)) { std::cerr << "No se pudo leer: " << inFile << "\n"; return 1; }
    } else if (hasText) {
        in = text;
    } else {
        std::ostringstream s;
        s << std::cin.rdbuf();
        in = s.str();
    }

    if (cmd == "encode") {
        out = b64::encode(in, url, pad);
        if (outFile.empty()) out += "\n";
    } else if (!b64::decode(in, out)) {
        std::cerr << "Error: la entrada no es Base64 valido.\n";
        return 2;
    }

    if (outFile.empty()) {
        std::cout.write(out.data(), std::streamsize(out.size()));
        std::cout.flush();
    } else if (!writeFile(outFile, out)) {
        std::cerr << "No se pudo escribir: " << outFile << "\n";
        return 1;
    }
    return 0;
}
