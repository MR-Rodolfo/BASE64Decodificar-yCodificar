// Base64 (RFC 4648): codificar y decodificar. Licencia MIT.
#pragma once
#include <cstdint>
#include <string>

namespace b64 {

// Codifica bytes a Base64. url=true usa el alfabeto URL-safe (- y _). pad=false quita los '='.
inline std::string encode(const std::string& in, bool url = false, bool pad = true) {
    const char* T = url
        ? "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_"
        : "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve((in.size() + 2) / 3 * 4);
    size_t i = 0;
    for (; i + 2 < in.size(); i += 3) {
        uint32_t n = (uint32_t(uint8_t(in[i])) << 16) | (uint32_t(uint8_t(in[i + 1])) << 8) | uint8_t(in[i + 2]);
        out += T[(n >> 18) & 63];
        out += T[(n >> 12) & 63];
        out += T[(n >> 6) & 63];
        out += T[n & 63];
    }
    size_t r = in.size() - i;
    if (r) {
        uint32_t n = uint32_t(uint8_t(in[i])) << 16;
        if (r == 2) n |= uint32_t(uint8_t(in[i + 1])) << 8;
        out += T[(n >> 18) & 63];
        out += T[(n >> 12) & 63];
        if (r == 2) out += T[(n >> 6) & 63];
        if (pad) out.append(r == 2 ? 1 : 2, '=');
    }
    return out;
}

// Decodifica Base64 (normal o URL-safe, con o sin '='; ignora espacios y saltos de linea).
// Devuelve false si el texto no es Base64 valido.
inline bool decode(const std::string& in, std::string& out) {
    out.clear();
    uint32_t acc = 0;
    int bits = 0, pads = 0;
    size_t count = 0;
    for (unsigned char c : in) {
        int v;
        if (c >= 'A' && c <= 'Z') v = c - 'A';
        else if (c >= 'a' && c <= 'z') v = c - 'a' + 26;
        else if (c >= '0' && c <= '9') v = c - '0' + 52;
        else if (c == '+' || c == '-') v = 62;
        else if (c == '/' || c == '_') v = 63;
        else if (c == '=') { if (++pads > 2) return false; continue; }
        else if (c == ' ' || c == '\n' || c == '\r' || c == '\t') continue;
        else return false;
        if (pads) return false;  // datos despues del relleno
        acc = (acc << 6) | uint32_t(v);
        bits += 6;
        ++count;
        if (bits >= 8) { bits -= 8; out += char((acc >> bits) & 0xFF); }
    }
    return count % 4 != 1;
}

}  // namespace b64
