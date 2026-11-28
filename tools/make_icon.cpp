// Genera icon.ico (32x32, 32 bits) sin dependencias.
// CMake lo ejecuta solo al compilar en Windows para incrustar el icono en el .exe.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <vector>

static void w16(std::vector<uint8_t>& b, uint16_t v) { b.push_back(v & 255); b.push_back(v >> 8); }
static void w32(std::vector<uint8_t>& b, uint32_t v) { for (int i = 0; i < 4; ++i) b.push_back((v >> (8 * i)) & 255); }

int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "uso: make_icon salida.ico\n"); return 1; }
    const int N = 32;
    uint8_t px[N][N][4] = {};  // B, G, R, A
    const char* digit[2] = {"111100111101111", "101101111001001"};  // "6" y "4" en rejilla 3x5
    const float r = 7.f, lo = 1.f, hi = N - 1.f;

    // Cuadrado redondeado con degradado morado -> cyan
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < N; ++x) {
            float cx = x + .5f, cy = y + .5f;
            float dx = std::max({lo + r - cx, 0.f, cx - (hi - r)});
            float dy = std::max({lo + r - cy, 0.f, cy - (hi - r)});
            if (dx * dx + dy * dy > r * r) continue;
            float t = (x + y) / float(2 * (N - 1));
            px[y][x][0] = uint8_t(255 + (238 - 255) * t);
            px[y][x][1] = uint8_t(92 + (211 - 92) * t);
            px[y][x][2] = uint8_t(124 + (34 - 124) * t);
            px[y][x][3] = 255;
        }

    // Texto "64" en blanco (cada pixel de la rejilla = 3x3)
    for (int d = 0; d < 2; ++d)
        for (int gy = 0; gy < 5; ++gy)
            for (int gx = 0; gx < 3; ++gx)
                if (digit[d][gy * 3 + gx] == '1')
                    for (int sy = 0; sy < 3; ++sy)
                        for (int sx = 0; sx < 3; ++sx) {
                            uint8_t* p = px[8 + gy * 3 + sy][5 + d * 12 + gx * 3 + sx];
                            p[0] = p[1] = p[2] = p[3] = 255;
                        }

    // Formato ICO: cabecera + entrada + BITMAPINFOHEADER + pixeles (de abajo hacia arriba) + mascara AND
    std::vector<uint8_t> b;
    const uint32_t img = 40 + N * N * 4 + N * 4;
    w16(b, 0); w16(b, 1); w16(b, 1);
    b.push_back(N); b.push_back(N); b.push_back(0); b.push_back(0);
    w16(b, 1); w16(b, 32); w32(b, img); w32(b, 22);
    w32(b, 40); w32(b, N); w32(b, N * 2); w16(b, 1); w16(b, 32);
    for (int i = 0; i < 6; ++i) w32(b, 0);
    for (int y = N - 1; y >= 0; --y)
        for (int x = 0; x < N; ++x)
            for (int c = 0; c < 4; ++c) b.push_back(px[y][x][c]);
    b.insert(b.end(), N * 4, 0);

    std::FILE* f = std::fopen(argv[1], "wb");
    if (!f) { std::fprintf(stderr, "no se pudo crear %s\n", argv[1]); return 1; }
    std::fwrite(b.data(), 1, b.size(), f);
    std::fclose(f);
    return 0;
}
