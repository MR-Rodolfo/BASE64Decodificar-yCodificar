// Base64 Codificador / Decodificador
// Ventana de Windows SIN librerias externas: solo usa lo que Windows ya trae.
// Escribes el texto y el resultado aparece solo. Licencia MIT.
//
// Compilar con MinGW:   g++ -std=c++17 -O2 -mwindows -static src/main.cpp -o Base64.exe
// Compilar con Visual Studio (Developer Command Prompt):
//                       cl /EHsc /O2 /utf-8 src\main.cpp /Fe:Base64.exe

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>

#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#endif

#ifndef MB_ERR_INVALID_CHARS
#define MB_ERR_INVALID_CHARS 0x00000008
#endif

// ====================== Algoritmo Base64 (RFC 4648) ======================
namespace b64 {

static std::string encode(const std::string& in) {
    const char* T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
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
        out.append(r == 2 ? 1 : 2, '=');
    }
    return out;
}

// Acepta Base64 normal o URL-safe, con o sin '=', e ignora espacios y saltos de linea.
static bool decode(const std::string& in, std::string& out) {
    out.clear();
    uint32_t acc = 0;
    int bits = 0, pads = 0;
    size_t count = 0;
    for (size_t k = 0; k < in.size(); ++k) {
        unsigned char c = (unsigned char)in[k];
        int v;
        if (c >= 'A' && c <= 'Z') v = c - 'A';
        else if (c >= 'a' && c <= 'z') v = c - 'a' + 26;
        else if (c >= '0' && c <= '9') v = c - '0' + 52;
        else if (c == '+' || c == '-') v = 62;
        else if (c == '/' || c == '_') v = 63;
        else if (c == '=') { if (++pads > 2) return false; continue; }
        else if (c == ' ' || c == '\n' || c == '\r' || c == '\t') continue;
        else return false;
        if (pads) return false;
        acc = (acc << 6) | uint32_t(v);
        bits += 6;
        ++count;
        if (bits >= 8) { bits -= 8; out += char((acc >> bits) & 0xFF); }
    }
    return count % 4 != 1;
}

}  // namespace b64

// ============================ Ventana ============================
enum { ID_IN = 101, ID_OUT, ID_ENC, ID_DEC, ID_PASTE, ID_CLEAR, ID_COPY };

static HWND hIn = nullptr, hOut = nullptr, hEnc = nullptr, hStatus = nullptr;
static HFONT fUi = nullptr, fMono = nullptr;

static std::wstring getText(HWND h) {
    int n = GetWindowTextLengthW(h);
    std::wstring s(size_t(n) + 1, L'\0');
    GetWindowTextW(h, &s[0], n + 1);
    s.resize(size_t(n));
    return s;
}

static std::string toUtf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), &s[0], n, nullptr, nullptr);
    return s;
}

static bool fromUtf8(const std::string& s, std::wstring& w) {
    w.clear();
    if (s.empty()) return true;
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), nullptr, 0);
    if (n <= 0) return false;
    w.resize(size_t(n));
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), &w[0], n);
    return true;
}

// Las cajas de texto de Windows usan \r\n; para Base64 usamos \n como el resto de programas.
static std::string lf(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i)
        if (!(s[i] == '\r' && i + 1 < s.size() && s[i + 1] == '\n')) o += s[i];
    return o;
}

static std::wstring crlf(const std::wstring& w) {
    std::wstring o;
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == L'\n' && (i == 0 || w[i - 1] != L'\r')) o += L'\r';
        o += w[i];
    }
    return o;
}

static void status(const wchar_t* t) { SetWindowTextW(hStatus, t); }
static bool encodeMode() { return SendMessageW(hEnc, BM_GETCHECK, 0, 0) == BST_CHECKED; }

// Se llama cada vez que escribes algo o cambias entre Codificar / Decodificar.
static void convert() {
    if (!hIn || !hOut) return;
    std::wstring t = getText(hIn);
    if (t.empty()) { SetWindowTextW(hOut, L""); status(L""); return; }

    if (encodeMode()) {
        std::string out = b64::encode(lf(toUtf8(t)));
        SetWindowTextW(hOut, std::wstring(out.begin(), out.end()).c_str());
        status(L"");
        return;
    }

    std::string raw;
    if (!b64::decode(toUtf8(t), raw)) {
        SetWindowTextW(hOut, L"");
        status(L"Eso no es Base64 v\u00e1lido (todav\u00eda).");
        return;
    }
    std::wstring w;
    if (!fromUtf8(raw, w)) {
        SetWindowTextW(hOut, L"");
        status(L"El resultado no es texto.");
        return;
    }
    SetWindowTextW(hOut, crlf(w).c_str());
    status(L"");
}

// ---------- portapapeles ----------
static bool copyText(HWND owner, const std::wstring& t) {
    if (!OpenClipboard(owner)) return false;
    EmptyClipboard();
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (t.size() + 1) * sizeof(wchar_t));
    if (!g) { CloseClipboard(); return false; }
    std::memcpy(GlobalLock(g), t.c_str(), (t.size() + 1) * sizeof(wchar_t));
    GlobalUnlock(g);
    SetClipboardData(CF_UNICODETEXT, g);
    CloseClipboard();
    return true;
}

static std::wstring pasteText(HWND owner) {
    std::wstring r;
    if (!OpenClipboard(owner)) return r;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h) {
        const wchar_t* p = static_cast<const wchar_t*>(GlobalLock(h));
        if (p) { r = p; GlobalUnlock(h); }
    }
    CloseClipboard();
    return r;
}

// ---------- fuentes (se piden en tiempo de ejecucion para no enlazar nada extra) ----------
typedef HFONT(WINAPI* CreateFontW_t)(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCWSTR);

static HFONT makeFont(int height, const wchar_t* face, DWORD pitch) {
    HMODULE g = LoadLibraryW(L"gdi32.dll");
    if (!g) return nullptr;
    CreateFontW_t f = reinterpret_cast<CreateFontW_t>(GetProcAddress(g, "CreateFontW"));
    return f ? f(height, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 5, pitch, face) : nullptr;
}

// ---------- icono: logo.ico (incrustado en el .exe, o el archivo junto al programa) ----------
static HICON getIcon(HINSTANCE hi, int cx, int cy) {
    DWORD def = cx ? 0 : LR_DEFAULTSIZE;
    HANDLE ic = LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, cx, cy, def);
    if (ic) return static_cast<HICON>(ic);

    wchar_t exe[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    wchar_t* slash = std::wcsrchr(exe, L'\\');
    if (slash) *(slash + 1) = L'\0';  // carpeta del programa
    const wchar_t* rel[] = {L"logo.ico", L"assets\\logo.ico", L"..\\assets\\logo.ico", L"..\\..\\assets\\logo.ico", L"..\\..\\..\\assets\\logo.ico"};
    for (int i = 0; i < 5; ++i) {
        std::wstring p = std::wstring(exe) + rel[i];
        ic = LoadImageW(nullptr, p.c_str(), IMAGE_ICON, cx, cy, LR_LOADFROMFILE | def);
        if (ic) return static_cast<HICON>(ic);
    }
    return nullptr;
}

static LRESULT CALLBACK WndProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_CREATE: {
        HINSTANCE hi = reinterpret_cast<CREATESTRUCTW*>(lp)->hInstance;
        fUi = makeFont(-17, L"Segoe UI", 0);
        fMono = makeFont(-16, L"Consolas", FIXED_PITCH);

        auto mk = [&](DWORD ex, const wchar_t* cls, const wchar_t* txt, DWORD st, int x, int y, int ww, int hh, int id, HFONT f) -> HWND {
            HWND c = CreateWindowExW(ex, cls, txt, WS_CHILD | WS_VISIBLE | st, x, y, ww, hh, w, (HMENU)(UINT_PTR)id, hi, nullptr);
            SendMessageW(c, WM_SETFONT, (WPARAM)f, TRUE);
            return c;
        };
        const DWORD ED = ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL | WS_TABSTOP;

        hEnc = mk(0, L"BUTTON", L"Codificar", BS_AUTORADIOBUTTON | WS_GROUP | WS_TABSTOP, 16, 10, 150, 26, ID_ENC, fUi);
        mk(0, L"BUTTON", L"Decodificar", BS_AUTORADIOBUTTON, 176, 10, 160, 26, ID_DEC, fUi);
        SendMessageW(hEnc, BM_SETCHECK, BST_CHECKED, 0);

        mk(0, L"STATIC", L"Escribe o pega aqu\u00ed:", SS_LEFT, 16, 46, 400, 22, 0, fUi);
        hIn = mk(WS_EX_CLIENTEDGE, L"EDIT", L"", ED, 16, 70, 568, 130, ID_IN, fMono);
        mk(0, L"BUTTON", L"Pegar", BS_PUSHBUTTON | WS_TABSTOP, 16, 208, 100, 32, ID_PASTE, fUi);
        mk(0, L"BUTTON", L"Limpiar", BS_PUSHBUTTON | WS_TABSTOP, 124, 208, 100, 32, ID_CLEAR, fUi);

        mk(0, L"STATIC", L"Resultado:", SS_LEFT, 16, 254, 300, 22, 0, fUi);
        hOut = mk(WS_EX_CLIENTEDGE, L"EDIT", L"", ED | ES_READONLY, 16, 278, 430, 130, ID_OUT, fMono);
        mk(0, L"BUTTON", L"Copiar", BS_DEFPUSHBUTTON | WS_TABSTOP, 458, 278, 126, 44, ID_COPY, fUi);

        hStatus = mk(0, L"STATIC", L"", SS_LEFT, 16, 418, 568, 22, 0, fUi);
        SendMessageW(hIn, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
        SendMessageW(hOut, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
        SetFocus(hIn);
        return 0;
    }
    case WM_SETFOCUS:
        if (hIn) SetFocus(hIn);
        return 0;
    case WM_COMMAND: {
        int id = LOWORD(wp), ev = HIWORD(wp);
        if (id == ID_IN && ev == EN_CHANGE) {
            convert();  // mientras escribes
        } else if ((id == ID_ENC || id == ID_DEC) && ev == BN_CLICKED) {
            convert();
        } else if (id == ID_COPY) {
            std::wstring t = getText(hOut);
            if (t.empty()) status(L"No hay nada para copiar.");
            else status(copyText(w, t) ? L"Copiado al portapapeles." : L"No se pudo copiar.");
        } else if (id == ID_PASTE) {
            std::wstring t = pasteText(w);
            if (t.empty()) status(L"El portapapeles no tiene texto.");
            else SetWindowTextW(hIn, t.c_str());
        } else if (id == ID_CLEAR) {
            SetWindowTextW(hIn, L"");
            SetFocus(hIn);
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE, LPSTR, int show) {
    WNDCLASSEXW c;
    std::memset(&c, 0, sizeof(c));
    c.cbSize = sizeof(c);
    c.lpfnWndProc = WndProc;
    c.hInstance = hi;
    c.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    c.hbrBackground = (HBRUSH)(UINT_PTR)(COLOR_BTNFACE + 1);
    c.lpszClassName = L"Base64Ventana";
    c.hIcon = getIcon(hi, 0, 0);
    c.hIconSm = getIcon(hi, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON));
    RegisterClassExW(&c);

    RECT r = {0, 0, 600, 450};
    const DWORD st = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, st, FALSE);
    HWND w = CreateWindowExW(0, c.lpszClassName, L"Base64 - Codificar y Decodificar", st, CW_USEDEFAULT, CW_USEDEFAULT,
                             r.right - r.left, r.bottom - r.top, nullptr, nullptr, hi, nullptr);
    if (!w) return 1;
    ShowWindow(w, show);
    UpdateWindow(w);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(w, &msg)) {  // permite moverse con Tab
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return int(msg.wParam);
}

// Por si el compilador pide main(): oculta la consola y abre la ventana.
int main() {
    FreeConsole();
    return WinMain(GetModuleHandleW(nullptr), nullptr, nullptr, SW_SHOWNORMAL);
}
