// Base64 Codificador / Decodificador
// Ventana grafica nativa de Windows (Win32), sin librerias externas. Licencia MIT.
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>

#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "comdlg32.lib")
// Estilo moderno de los botones y cajas
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

// ====================== Algoritmo Base64 (RFC 4648) ======================
namespace b64 {

// url=true usa el alfabeto URL-safe (- y _). pad=false quita los '=' del final.
static std::string encode(const std::string& in, bool url = false, bool pad = true) {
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

// Acepta Base64 normal o URL-safe, con o sin '=', e ignora espacios y saltos de linea.
// Devuelve false si el texto no es Base64 valido.
static bool decode(const std::string& in, std::string& out) {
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

// ============================ Ventana ============================
enum { ID_IN = 101, ID_OUT, ID_ENC, ID_DEC, ID_SWAP, ID_CLEAR, ID_URL, ID_NOPAD, ID_COPY, ID_PASTE, ID_F2B, ID_B2F };

static HWND hIn, hOut, hUrl, hNoPad, hStatus;
static HFONT fUi, fMono;
static const wchar_t* FILTER_ALL = L"Todos los archivos (*.*)\0*.*\0";
static const wchar_t* FILTER_TXT = L"Texto (*.txt)\0*.txt\0";

// ---------- utilidades de texto ----------
static std::wstring getText(HWND h) {
    int n = GetWindowTextLengthW(h);
    std::wstring s(size_t(n) + 1, L'\0');
    GetWindowTextW(h, &s[0], n + 1);
    s.resize(size_t(n));
    return s;
}

static std::string toUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), &s[0], n, nullptr, nullptr);
    return s;
}

static bool fromUtf8(const std::string& s, std::wstring& w) {
    w.clear();
    if (s.empty()) return true;
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), nullptr, 0);
    if (!n) return false;
    w.resize(size_t(n));
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), &w[0], n);
    return true;
}

// Las cajas de texto de Windows usan \r\n; para Base64 usamos \n como el resto de programas.
static std::string lf(const std::string& s) {
    std::string o;
    o.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i)
        if (!(s[i] == '\r' && i + 1 < s.size() && s[i + 1] == '\n')) o += s[i];
    return o;
}

static std::wstring crlf(const std::wstring& w) {
    std::wstring o;
    o.reserve(w.size());
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == L'\n' && (i == 0 || w[i - 1] != L'\r')) o += L'\r';
        o += w[i];
    }
    return o;
}

static std::wstring ascii(const std::string& s) { return std::wstring(s.begin(), s.end()); }

static bool urlOn() { return SendMessageW(hUrl, BM_GETCHECK, 0, 0) == BST_CHECKED; }
static bool padOn() { return SendMessageW(hNoPad, BM_GETCHECK, 0, 0) != BST_CHECKED; }
static void status(const wchar_t* t) { SetWindowTextW(hStatus, t); }
static void warn(HWND w, const wchar_t* t) { MessageBoxW(w, t, L"Base64", MB_OK | MB_ICONWARNING); }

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

// ---------- archivos ----------
static bool pickFile(HWND owner, bool save, std::wstring& path, const wchar_t* filter) {
    wchar_t buf[1024] = {};
    lstrcpynW(buf, path.c_str(), 1024);
    OPENFILENAMEW f = {};
    f.lStructSize = sizeof(f);
    f.hwndOwner = owner;
    f.lpstrFile = buf;
    f.nMaxFile = 1024;
    f.lpstrFilter = filter;
    f.Flags = OFN_EXPLORER | OFN_HIDEREADONLY | (save ? OFN_OVERWRITEPROMPT : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST));
    if (!(save ? GetSaveFileNameW(&f) : GetOpenFileNameW(&f))) return false;
    path = buf;
    return true;
}

static bool readAll(const std::wstring& p, std::string& o) {
    HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz;
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart > (1LL << 30)) { CloseHandle(h); return false; }
    o.resize(size_t(sz.QuadPart));
    size_t done = 0;
    while (done < o.size()) {
        DWORD n = 0, want = DWORD(std::min<size_t>(o.size() - done, 1u << 24));
        if (!ReadFile(h, &o[done], want, &n, nullptr) || !n) break;
        done += n;
    }
    CloseHandle(h);
    return done == o.size();
}

static bool writeAll(const std::wstring& p, const std::string& d) {
    HANDLE h = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    size_t done = 0;
    while (done < d.size()) {
        DWORD n = 0, want = DWORD(std::min<size_t>(d.size() - done, 1u << 24));
        if (!WriteFile(h, d.data() + done, want, &n, nullptr) || !n) { CloseHandle(h); return false; }
        done += n;
    }
    CloseHandle(h);
    return true;
}

// ---------- acciones de los botones ----------
static void onEncode() {
    std::string in = lf(toUtf8(getText(hIn)));
    if (in.empty()) { status(L"Escribe o pega un texto arriba."); return; }
    SetWindowTextW(hOut, ascii(b64::encode(in, urlOn(), padOn())).c_str());
    status(L"Listo. Pulsa \u00abCopiar resultado\u00bb.");
}

static void onDecode(HWND w) {
    std::string out;
    if (!b64::decode(toUtf8(getText(hIn)), out)) { warn(w, L"Eso no es Base64 v\u00e1lido."); return; }
    std::wstring t;
    if (!fromUtf8(out, t)) { warn(w, L"El resultado no es texto (parece un archivo). Usa \u00abBase64 \u2192 Archivo\u00bb."); return; }
    SetWindowTextW(hOut, crlf(t).c_str());
    status(L"Listo. Pulsa \u00abCopiar resultado\u00bb.");
}

static void onFileToB64(HWND w) {
    std::wstring p;
    if (!pickFile(w, false, p, FILTER_ALL)) return;
    std::string d;
    if (!readAll(p, d)) { warn(w, L"No se pudo leer el archivo."); return; }
    std::string out = b64::encode(d, urlOn(), padOn());
    if (out.size() > 2000000) {
        if (MessageBoxW(w, L"El resultado es muy grande para mostrarlo en pantalla. \u00bfGuardarlo en un archivo de texto?", L"Base64", MB_YESNO | MB_ICONQUESTION) != IDYES) return;
        std::wstring s = p + L".b64.txt";
        if (pickFile(w, true, s, FILTER_TXT) && writeAll(s, out + "\n")) status(L"Guardado.");
        return;
    }
    SetWindowTextW(hOut, ascii(out).c_str());
    status(L"Archivo codificado. Pulsa \u00abCopiar resultado\u00bb.");
}

static void onB64ToFile(HWND w) {
    std::string out;
    if (!b64::decode(toUtf8(getText(hIn)), out)) { warn(w, L"El texto de arriba no es Base64 v\u00e1lido."); return; }
    std::wstring p;
    if (!pickFile(w, true, p, FILTER_ALL)) return;
    if (writeAll(p, out)) status(L"Archivo guardado.");
    else warn(w, L"No se pudo guardar el archivo.");
}

// ---------- ventana ----------
static LRESULT CALLBACK WndProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_CREATE: {
        HINSTANCE hi = reinterpret_cast<CREATESTRUCTW*>(lp)->hInstance;
        fUi = CreateFontW(-17, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        fMono = CreateFontW(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
        auto mk = [&](DWORD ex, const wchar_t* cls, const wchar_t* txt, DWORD st, int x, int y, int ww, int hh, int id, HFONT f) {
            HWND c = CreateWindowExW(ex, cls, txt, WS_CHILD | WS_VISIBLE | st, x, y, ww, hh, w, reinterpret_cast<HMENU>(INT_PTR(id)), hi, nullptr);
            SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
            return c;
        };
        const DWORD ED = ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL | WS_TABSTOP;
        const DWORD BT = BS_PUSHBUTTON | WS_TABSTOP;

        mk(0, L"STATIC", L"Entrada (texto o Base64)", SS_LEFT, 16, 14, 300, 22, 0, fUi);
        hUrl = mk(0, L"BUTTON", L"URL-safe", BS_AUTOCHECKBOX | WS_TABSTOP, 450, 12, 100, 24, ID_URL, fUi);
        hNoPad = mk(0, L"BUTTON", L"Sin relleno (=)", BS_AUTOCHECKBOX | WS_TABSTOP, 560, 12, 130, 24, ID_NOPAD, fUi);
        hIn = mk(WS_EX_CLIENTEDGE, L"EDIT", L"", ED, 16, 40, 668, 150, ID_IN, fMono);

        mk(0, L"BUTTON", L"Codificar", BS_DEFPUSHBUTTON | WS_TABSTOP, 16, 202, 150, 38, ID_ENC, fUi);
        mk(0, L"BUTTON", L"Decodificar", BT, 174, 202, 150, 38, ID_DEC, fUi);
        mk(0, L"BUTTON", L"Intercambiar", BT, 332, 202, 130, 38, ID_SWAP, fUi);
        mk(0, L"BUTTON", L"Limpiar", BT, 470, 202, 100, 38, ID_CLEAR, fUi);

        mk(0, L"STATIC", L"Resultado", SS_LEFT, 16, 254, 300, 22, 0, fUi);
        hOut = mk(WS_EX_CLIENTEDGE, L"EDIT", L"", ED | ES_READONLY, 16, 280, 668, 150, ID_OUT, fMono);

        mk(0, L"BUTTON", L"Copiar resultado", BT, 16, 442, 170, 40, ID_COPY, fUi);
        mk(0, L"BUTTON", L"Pegar en entrada", BT, 194, 442, 140, 40, ID_PASTE, fUi);
        mk(0, L"BUTTON", L"Archivo \u2192 Base64\u2026", BT, 342, 442, 170, 40, ID_F2B, fUi);
        mk(0, L"BUTTON", L"Base64 \u2192 Archivo\u2026", BT, 520, 442, 164, 40, ID_B2F, fUi);

        hStatus = mk(0, L"STATIC", L"Escribe un texto y elige Codificar o Decodificar.", SS_LEFT, 16, 494, 668, 22, 0, fUi);
        SendMessageW(hIn, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
        SendMessageW(hOut, EM_SETLIMITTEXT, 0x7FFFFFFE, 0);
        SetFocus(hIn);
        return 0;
    }
    case WM_SETFOCUS:
        SetFocus(hIn);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_ENC: onEncode(); break;
        case ID_DEC: onDecode(w); break;
        case ID_SWAP: SetWindowTextW(hIn, getText(hOut).c_str()); SetWindowTextW(hOut, L""); status(L"Resultado movido a la entrada."); break;
        case ID_CLEAR: SetWindowTextW(hIn, L""); SetWindowTextW(hOut, L""); status(L"Limpio."); SetFocus(hIn); break;
        case ID_COPY: {
            std::wstring t = getText(hOut);
            if (t.empty()) status(L"No hay nada para copiar.");
            else status(copyText(w, t) ? L"Copiado al portapapeles." : L"No se pudo copiar.");
            break;
        }
        case ID_PASTE: {
            std::wstring t = pasteText(w);
            if (t.empty()) status(L"El portapapeles no tiene texto.");
            else { SetWindowTextW(hIn, t.c_str()); status(L"Pegado."); }
            break;
        }
        case ID_F2B: onFileToB64(w); break;
        case ID_B2F: onB64ToFile(w); break;
        }
        return 0;
    case WM_DESTROY:
        DeleteObject(fUi);
        DeleteObject(fMono);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE, LPSTR, int show) {
    WNDCLASSEXW c = {};
    c.cbSize = sizeof(c);
    c.lpfnWndProc = WndProc;
    c.hInstance = hi;
    c.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    c.hbrBackground = reinterpret_cast<HBRUSH>(INT_PTR(COLOR_BTNFACE + 1));
    c.lpszClassName = L"Base64Ventana";
    // Icono de la ventana: recurso 1, viene de assets/logo.ico
    c.hIcon = static_cast<HICON>(LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE));
    c.hIconSm = static_cast<HICON>(LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0));
    RegisterClassExW(&c);

    RECT r = {0, 0, 700, 530};
    const DWORD st = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, st, FALSE);
    HWND w = CreateWindowExW(0, c.lpszClassName, L"Base64 Codificador y Decodificador", st, CW_USEDEFAULT, CW_USEDEFAULT,
                             r.right - r.left, r.bottom - r.top, nullptr, nullptr, hi, nullptr);
    ShowWindow(w, show);
    UpdateWindow(w);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(w, &msg)) {  // permite navegar con Tab
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return int(msg.wParam);
}
