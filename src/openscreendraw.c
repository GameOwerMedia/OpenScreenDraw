/* OpenScreenDraw - draw on any monitor, plus a laser pointer. Native Win32 C: no C runtime, no .NET,
   no Windows SDK headers (every declaration it needs is below). Built by build.cmd with MSVC (x64).

   Resource rules this file follows:
   - idle: one hidden window, no timers, no buffers, working set trimmed. 0 CPU.
   - drawing: input windows have no buffer of their own (layered, alpha 1). A monitor gets a pixel
     buffer only when you draw on it; the screen is updated only in the changed rectangle.
   - laser: mouse moves arrive as raw input events (no hook, no polling); a small window the size of
     the trail; the fade timer runs only while something is fading. */
#pragma warning(disable: 4100 4115 4127 4204 4244 4245 4305 4310 4389 4701 4702 4706 4996 4024 4047 4133 4057 4146)

typedef unsigned char BYTE; typedef unsigned short WORD; typedef unsigned int UINT, U32;
typedef unsigned long DWORD; typedef int BOOL; typedef long LONG;
typedef unsigned long long WPARAM, SIZE_T, UPTR; typedef long long LPARAM, LRESULT;
typedef unsigned short WCHAR; /* L"..." literals are 16-bit in MSVC */
typedef void *HANDLE, *HWND, *HDC, *HBITMAP, *HGDIOBJ, *HICON, *HCURSOR, *HBRUSH, *HMENU, *HINSTANCE, *HMONITOR, *HFONT, *HKEY;
#define IMP __declspec(dllimport)

typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef BOOL (*MONENUMPROC)(HMONITOR, HDC, void *, LPARAM);
typedef struct { LONG x, y; } POINT;
typedef struct { LONG cx, cy; } SIZE;
typedef struct { LONG left, top, right, bottom; } RECT;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD lPrivate; } MSG;
typedef struct { UINT cbSize, style; WNDPROC lpfnWndProc; int cbClsExtra, cbWndExtra; HINSTANCE hInstance; HICON hIcon;
                 HCURSOR hCursor; HBRUSH hbrBackground; const WCHAR *lpszMenuName, *lpszClassName; HICON hIconSm; } WNDCLASSEXW;
typedef struct { DWORD cbSize; RECT rcMonitor, rcWork; DWORD dwFlags; } MONITORINFO;
typedef struct { DWORD biSize; LONG biWidth, biHeight; WORD biPlanes, biBitCount; DWORD biCompression, biSizeImage;
                 LONG biXPelsPerMeter, biYPelsPerMeter; DWORD biClrUsed, biClrImportant; } BITMAPINFOHEADER;
typedef struct { BITMAPINFOHEADER h; DWORD colors[1]; } BITMAPINFO;
typedef struct { BYTE BlendOp, BlendFlags, SourceConstantAlpha, AlphaFormat; } BLENDFUNCTION;
typedef struct { DWORD cbSize; HDC hdcDst; const POINT *pptDst; const SIZE *psize; HDC hdcSrc; const POINT *pptSrc;
                 DWORD crKey; const BLENDFUNCTION *pblend; DWORD dwFlags; const RECT *prcDirty; } ULWINFO;
typedef struct { DWORD Data1; WORD Data2, Data3; BYTE Data4[8]; } GUID;
typedef struct { DWORD cbSize; HWND hWnd; UINT uID, uFlags, uCallbackMessage; HICON hIcon; WCHAR szTip[128];
                 DWORD dwState, dwStateMask; WCHAR szInfo[256]; UINT uVersion; WCHAR szInfoTitle[64];
                 DWORD dwInfoFlags; GUID guidItem; HICON hBalloonIcon; } NOTIFYICONDATAW;
typedef struct { BOOL fIcon; DWORD xHotspot, yHotspot; HBITMAP hbmMask, hbmColor; } ICONINFO;
typedef struct { WORD usUsagePage, usUsage; DWORD dwFlags; HWND hwndTarget; } RAWINPUTDEVICE;
typedef struct { DWORD cb, PageFaultCount; SIZE_T PeakWorkingSetSize, WorkingSetSize, QuotaPeakPagedPoolUsage,
                 QuotaPagedPoolUsage, QuotaPeakNonPagedPoolUsage, QuotaNonPagedPoolUsage, PagefileUsage, PeakPagefileUsage; } PMC;

/* kernel32 */
IMP HINSTANCE GetModuleHandleW(const WCHAR *); IMP void ExitProcess(UINT); IMP WCHAR *GetCommandLineW(void);
IMP HANDLE CreateMutexW(void *, BOOL, const WCHAR *); IMP DWORD GetLastError(void);
IMP HANDLE GetProcessHeap(void); IMP void *HeapAlloc(HANDLE, DWORD, SIZE_T); IMP void *HeapReAlloc(HANDLE, DWORD, void *, SIZE_T);
IMP BOOL HeapFree(HANDLE, DWORD, void *); IMP void *VirtualAlloc(void *, SIZE_T, DWORD, DWORD); IMP BOOL VirtualFree(void *, SIZE_T, DWORD);
IMP DWORD GetTickCount(void); IMP DWORD GetModuleFileNameW(HINSTANCE, WCHAR *, DWORD);
IMP DWORD GetPrivateProfileStringW(const WCHAR *, const WCHAR *, const WCHAR *, WCHAR *, DWORD, const WCHAR *);
IMP BOOL WritePrivateProfileStringW(const WCHAR *, const WCHAR *, const WCHAR *, const WCHAR *);
IMP HANDLE CreateFileW(const WCHAR *, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
IMP BOOL WriteFile(HANDLE, const void *, DWORD, DWORD *, void *); IMP BOOL CloseHandle(HANDLE); IMP void Sleep(DWORD);
IMP BOOL SetProcessWorkingSetSize(HANDLE, SIZE_T, SIZE_T); IMP HANDLE GetCurrentProcess(void);
IMP BOOL K32GetProcessMemoryInfo(HANDLE, PMC *, DWORD);
IMP int lstrlenW(const WCHAR *); IMP WCHAR *lstrcpyW(WCHAR *, const WCHAR *); IMP WCHAR *lstrcatW(WCHAR *, const WCHAR *);
IMP char *lstrcatA(char *, const char *); IMP int lstrlenA(const char *);
/* user32 */
IMP WORD RegisterClassExW(const WNDCLASSEXW *);
IMP HWND CreateWindowExW(DWORD, const WCHAR *, const WCHAR *, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, void *);
IMP BOOL DestroyWindow(HWND); IMP LRESULT DefWindowProcW(HWND, UINT, WPARAM, LPARAM);
IMP BOOL GetMessageW(MSG *, HWND, UINT, UINT); IMP BOOL TranslateMessage(const MSG *); IMP LRESULT DispatchMessageW(const MSG *);
IMP BOOL PostMessageW(HWND, UINT, WPARAM, LPARAM); IMP void PostQuitMessage(int);
IMP BOOL ShowWindow(HWND, int); IMP BOOL SetForegroundWindow(HWND); IMP HWND GetForegroundWindow(void);
IMP BOOL AllowSetForegroundWindow(DWORD); IMP BOOL IsWindow(HWND); IMP HWND SetCapture(HWND); IMP BOOL ReleaseCapture(void);
IMP short GetKeyState(int); IMP BOOL RegisterHotKey(HWND, int, UINT, UINT); IMP BOOL UnregisterHotKey(HWND, int);
IMP BOOL EnumDisplayMonitors(HDC, const RECT *, MONENUMPROC, LPARAM); IMP BOOL GetMonitorInfoW(HMONITOR, MONITORINFO *);
IMP HDC GetDC(HWND); IMP int ReleaseDC(HWND, HDC); IMP BOOL UpdateLayeredWindowIndirect(HWND, const ULWINFO *);
IMP BOOL SetLayeredWindowAttributes(HWND, DWORD, BYTE, DWORD); IMP HCURSOR LoadCursorW(HINSTANCE, const WCHAR *);
IMP HCURSOR SetCursor(HCURSOR); IMP UPTR SetTimer(HWND, UPTR, UINT, void *); IMP BOOL KillTimer(HWND, UPTR);
IMP HMENU CreatePopupMenu(void); IMP BOOL AppendMenuW(HMENU, UINT, UPTR, const WCHAR *);
IMP BOOL TrackPopupMenu(HMENU, UINT, int, int, int, HWND, const RECT *); IMP BOOL DestroyMenu(HMENU);
IMP BOOL GetCursorPos(POINT *); IMP int MessageBoxW(HWND, const WCHAR *, const WCHAR *, UINT);
IMP HWND FindWindowW(const WCHAR *, const WCHAR *); IMP UINT RegisterWindowMessageW(const WCHAR *);
IMP BOOL RegisterRawInputDevices(const RAWINPUTDEVICE *, UINT, UINT); IMP HICON CreateIconIndirect(ICONINFO *);
IMP BOOL SetProcessDpiAwarenessContext(void *); IMP BOOL SetProcessDPIAware(void);
IMP int wsprintfA(char *, const char *, ...); IMP int wsprintfW(WCHAR *, const WCHAR *, ...);
IMP int FillRect(HDC, const RECT *, HBRUSH); IMP LONG GetWindowLongW(HWND, int);
/* gdi32 */
IMP HDC CreateCompatibleDC(HDC); IMP BOOL DeleteDC(HDC); IMP HGDIOBJ SelectObject(HDC, HGDIOBJ); IMP BOOL DeleteObject(HGDIOBJ);
IMP HBITMAP CreateDIBSection(HDC, const BITMAPINFO *, UINT, void **, HANDLE, DWORD);
IMP HBITMAP CreateBitmap(int, int, UINT, UINT, const void *); IMP BOOL BitBlt(HDC, int, int, int, int, HDC, int, int, DWORD);
IMP HFONT CreateFontW(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, const WCHAR *);
IMP DWORD SetTextColor(HDC, DWORD); IMP int SetBkMode(HDC, int); IMP BOOL TextOutW(HDC, int, int, const WCHAR *, int);
IMP BOOL GetTextExtentPoint32W(HDC, const WCHAR *, int, SIZE *); IMP HBRUSH CreateSolidBrush(DWORD); IMP BOOL GdiFlush(void);
/* shell32, advapi32 */
IMP BOOL Shell_NotifyIconW(DWORD, NOTIFYICONDATAW *);
IMP HINSTANCE ShellExecuteW(HWND, const WCHAR *, const WCHAR *, const WCHAR *, const WCHAR *, int);
IMP LONG RegCreateKeyExW(HKEY, const WCHAR *, DWORD, WCHAR *, DWORD, DWORD, void *, HKEY *, DWORD *);
IMP LONG RegSetValueExW(HKEY, const WCHAR *, DWORD, DWORD, const BYTE *, DWORD); IMP LONG RegDeleteValueW(HKEY, const WCHAR *);
IMP LONG RegQueryValueExW(HKEY, const WCHAR *, DWORD *, DWORD *, BYTE *, DWORD *); IMP LONG RegCloseKey(HKEY);

/* no C runtime: the few things the compiler may need */
void __stosb(unsigned char *, unsigned char, unsigned long long);
void __movsb(unsigned char *, unsigned char const *, unsigned long long);
#pragma intrinsic(__stosb, __movsb)
#pragma function(memset, memcpy)
void *memset(void *d, int c, unsigned long long n) { __stosb((unsigned char *)d, (unsigned char)c, n); return d; }
void *memcpy(void *d, const void *s, unsigned long long n) { __movsb((unsigned char *)d, (const unsigned char *)s, n); return d; }
int _fltused = 0;

/* ------------------------------------------------------------------ constants and state */

#define WS_POPUP 0x80000000
#define EX_LAYER (0x80000 | 0x20 | 0x80 | 0x8 | 0x8000000) /* layered, transparent, toolwindow, topmost, noactivate */
#define EX_CATCH (0x80000 | 0x80 | 0x8)                    /* layered, toolwindow, topmost */
#define WM_TRAY (0x8000 + 10)
#define MAX_MON 16
enum { T_PEN, T_HL, T_LINE, T_ARROW, T_RECT, T_ELLIPSE };
enum { B_OVER, B_MAX, B_MASK };
static const WCHAR *TOOL_NAMES[] = { L"Pen", L"Highlighter", L"Line", L"Arrow", L"Rectangle", L"Ellipse" };
static const U32 PALETTE[6] = { 0xFFFF3B30, 0xFFFFD60A, 0xFF30D158, 0xFF0A84FF, 0xFFFFFFFF, 0xFF111111 };
static const WCHAR *COLOR_NAMES[6] = { L"red", L"yellow", L"green", L"blue", L"white", L"black" };
#define HL_ALPHA 105
#define LASER_MS 650
#define LASER_RGB 0xFFFF2D20

typedef struct { U32 *px; int w, h, stride; } Img;
typedef struct { HDC dc; HBITMAP bmp, old; U32 *px; int w, h; } Dib;
typedef struct { RECT rc; int w, h; HWND wnd; Dib d; int shown; } Mon;
typedef struct { int tool, size, mon, straight, n, cap; U32 color; POINT *p; } Shape;
typedef struct { int x, y; DWORD t; } LP;

static HINSTANCE g_inst; static HWND g_main; static HCURSOR g_cross; static HICON g_icon; static UINT g_taskbarMsg;
static Mon g_mon[MAX_MON]; static int g_nmon; static HWND g_catch[MAX_MON];
static Shape **g_hist, **g_redo; static int g_nh, g_caph, g_nr, g_capr;
static int g_tool = T_PEN, g_color = 0, g_size = 5, g_drawing, g_help, g_selftest;
static Shape *g_cur; static int g_curMon; static U32 *g_snap; static BYTE *g_mask; static RECT g_prev;
static HWND g_prevFg;
#define PATH_CAP 1040
static WCHAR g_exe[PATH_CAP], g_dir[PATH_CAP], g_ini[PATH_CAP], g_keyDraw[64], g_keyLaser[64], g_keyClear[64];
static Dib g_hd; static HWND g_hw;                                   /* hint / help window */
static LP g_lp[512]; static int g_lpn, g_laser, g_laserTimer, g_laserNoInput; static HWND g_lw; static Dib g_ld; static int g_lwShown;

static void hud_free(void); static void hud_status(void); static void hud_text(const WCHAR *); static void stop_drawing(void);

/* ------------------------------------------------------------------ small helpers */

static int iabs(int v) { return v < 0 ? -v : v; }
static void *halloc(SIZE_T n) { return HeapAlloc(GetProcessHeap(), 8, n); }
static void *hrealloc(void *p, SIZE_T n) { return p ? HeapReAlloc(GetProcessHeap(), 8, p, n) : halloc(n); }
static void hfree(void *p) { if (p) HeapFree(GetProcessHeap(), 0, p); }
static void *valloc(SIZE_T n) { return VirtualAlloc(0, n, 0x3000, 4); }
static void vfree(void *p) { if (p) VirtualFree(p, 0, 0x8000); }
static void trim(void) { SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1); }
static float fsqrt(float x)
{
    union { float f; U32 i; } u;
    if (x <= 0) return 0;
    u.f = x; u.i = 0x1fbd1df5 + (u.i >> 1);
    u.f = 0.5f * (u.f + x / u.f); u.f = 0.5f * (u.f + x / u.f);
    return u.f;
}
/* whole-word match of an option, after skipping the program path at the start of the command line */
static int has_arg(const WCHAR *s, const WCHAR *a)
{
    int i, n = lstrlenW(a);
    if (*s == '"') { s++; while (*s && *s != '"') s++; if (*s) s++; }
    else while (*s && *s != ' ') s++;
    for (; *s; s++) {
        if (s[-1] != ' ' && s[-1] != '"') continue;
        for (i = 0; i < n && s[i] == a[i]; i++);
        if (i == n && (s[n] == 0 || s[n] == ' ' || s[n] == '"')) return 1;
    }
    return 0;
}
/* bounded string copy and append: never write more than cap characters including the terminator */
static void wcopy(WCHAR *d, const WCHAR *s, int cap)
{
    int i = 0;
    if (cap <= 0) return;
    while (s[i] && i < cap - 1) { d[i] = s[i]; i++; }
    d[i] = 0;
}
static void wcat(WCHAR *d, const WCHAR *s, int cap) { int n = lstrlenW(d); if (n < cap) wcopy(d + n, s, cap - n); }

static void r_empty(RECT *r) { r->left = r->top = 0x7FFFFFFF; r->right = r->bottom = -0x7FFFFFFF; }
static int r_isempty(const RECT *r) { return r->left >= r->right || r->top >= r->bottom; }
static void r_union(RECT *a, const RECT *b)
{
    if (r_isempty(b)) return;
    if (b->left < a->left) a->left = b->left;
    if (b->top < a->top) a->top = b->top;
    if (b->right > a->right) a->right = b->right;
    if (b->bottom > a->bottom) a->bottom = b->bottom;
}

/* premultiplied BGRA pixel maths */
static U32 mul(U32 c, U32 k)
{
    U32 rb = (c & 0xFF00FF) * k + 0x800080, ag = ((c >> 8) & 0xFF00FF) * k + 0x800080;
    rb = ((rb + ((rb >> 8) & 0xFF00FF)) >> 8) & 0xFF00FF;
    ag = (ag + ((ag >> 8) & 0xFF00FF)) & 0xFF00FF00;
    return rb | ag;
}
static U32 over(U32 dst, U32 src)
{
    U32 sa = src >> 24;
    if (sa == 255) return src;
    if (!sa) return dst;
    return src + mul(dst, 255 - sa);
}

/* ------------------------------------------------------------------ rasteriser (anti-aliased) */

/* thick segment with round ends; mode: blend over, keep max alpha (laser), or write coverage to mask */
static void capsule(Img *im, BYTE *mask, float ax, float ay, float bx, float by, float r, U32 col, int mode, RECT *dirty)
{
    int x0, y0, x1, y1, x, y;
    float dx = bx - ax, dy = by - ay, ll = dx * dx + dy * dy, inv, ro = r + 0.5f, ri = r - 0.5f, ro2, ri2;
    x0 = (int)((ax < bx ? ax : bx) - ro) - 1; x1 = (int)((ax > bx ? ax : bx) + ro) + 2;
    y0 = (int)((ay < by ? ay : by) - ro) - 1; y1 = (int)((ay > by ? ay : by) + ro) + 2;
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > im->w) x1 = im->w; if (y1 > im->h) y1 = im->h;
    if (x0 >= x1 || y0 >= y1) return;
    inv = ll > 1e-6f ? 1.0f / ll : 0.0f; ro2 = ro * ro; ri2 = ri > 0 ? ri * ri : -1.0f;
    for (y = y0; y < y1; y++) {
        float py = (float)y + 0.5f - ay;
        U32 *row = im->px + (SIZE_T)y * im->stride;
        BYTE *mrow = mask ? mask + (SIZE_T)y * im->w : 0;
        for (x = x0; x < x1; x++) {
            float px = (float)x + 0.5f - ax, t = (px * dx + py * dy) * inv, qx, qy, d2;
            U32 cov;
            if (t < 0) t = 0; else if (t > 1) t = 1;
            qx = px - t * dx; qy = py - t * dy; d2 = qx * qx + qy * qy;
            if (d2 >= ro2) continue;
            if (d2 <= ri2) cov = 255;
            else { float c = ro - fsqrt(d2); if (c <= 0) continue; cov = c >= 1 ? 255 : (U32)(c * 255.0f); if (!cov) continue; }
            if (mode == B_OVER) row[x] = over(row[x], cov == 255 ? col : mul(col, cov));
            else if (mode == B_MAX) { U32 s = cov == 255 ? col : mul(col, cov); if ((s >> 24) > (row[x] >> 24)) row[x] = s; }
            else if (cov > mrow[x]) mrow[x] = (BYTE)cov;
        }
    }
    if (dirty) { RECT d; d.left = x0; d.top = y0; d.right = x1; d.bottom = y1; r_union(dirty, &d); }
}

static void tri(Img *im, float ax, float ay, float bx, float by, float cx, float cy, U32 col, RECT *dirty)
{
    float xs[3], ys[3], nx[3], ny[3], nc[3], gx = (ax + bx + cx) / 3, gy = (ay + by + cy) / 3, mnx, mxx, mny, mxy;
    int i, x, y, x0, x1, y0, y1;
    xs[0] = ax; xs[1] = bx; xs[2] = cx; ys[0] = ay; ys[1] = by; ys[2] = cy;
    for (i = 0; i < 3; i++) {
        int j = (i + 1) % 3;
        float ex = xs[j] - xs[i], ey = ys[j] - ys[i], l = fsqrt(ex * ex + ey * ey);
        if (l < 1e-3f) return;
        nx[i] = -ey / l; ny[i] = ex / l; nc[i] = -(nx[i] * xs[i] + ny[i] * ys[i]);
        if (nx[i] * gx + ny[i] * gy + nc[i] < 0) { nx[i] = -nx[i]; ny[i] = -ny[i]; nc[i] = -nc[i]; }
    }
    mnx = mxx = ax; mny = mxy = ay;
    for (i = 1; i < 3; i++) {
        if (xs[i] < mnx) mnx = xs[i]; if (xs[i] > mxx) mxx = xs[i];
        if (ys[i] < mny) mny = ys[i]; if (ys[i] > mxy) mxy = ys[i];
    }
    x0 = (int)mnx - 1; x1 = (int)mxx + 2; y0 = (int)mny - 1; y1 = (int)mxy + 2;
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > im->w) x1 = im->w; if (y1 > im->h) y1 = im->h;
    if (x0 >= x1 || y0 >= y1) return;
    for (y = y0; y < y1; y++) {
        U32 *row = im->px + (SIZE_T)y * im->stride;
        for (x = x0; x < x1; x++) {
            float px = x + 0.5f, py = y + 0.5f, d = 1e9f, e;
            U32 cov;
            for (i = 0; i < 3; i++) { e = nx[i] * px + ny[i] * py + nc[i]; if (e < d) d = e; }
            d += 0.5f;
            if (d <= 0) continue;
            cov = d >= 1 ? 255 : (U32)(d * 255);
            row[x] = over(row[x], cov == 255 ? col : mul(col, cov));
        }
    }
    if (dirty) { RECT d; d.left = x0; d.top = y0; d.right = x1; d.bottom = y1; r_union(dirty, &d); }
}

static double tcos(double x) { double x2 = x * x; return 1 - x2 / 2 + x2 * x2 / 24 - x2 * x2 * x2 / 720 + x2 * x2 * x2 * x2 / 40320; }
static double tsin(double x) { double x2 = x * x; return x * (1 - x2 / 6 + x2 * x2 / 120 - x2 * x2 * x2 / 5040 + x2 * x2 * x2 * x2 / 362880); }

static void seg(Img *im, BYTE *mask, POINT a, POINT b, float r, U32 col, int mode, RECT *d)
{
    capsule(im, mask, a.x + 0.5f, a.y + 0.5f, b.x + 0.5f, b.y + 0.5f, r, col, mode, d);
}

/* the outline of one shape (pen and highlighter: polyline; others: two points) */
static void geom(Img *im, BYTE *mask, Shape *s, U32 col, float r, int mode, RECT *d)
{
    POINT *p = s->p, a, b, c, e;
    int i, n = s->n;
    if (s->tool == T_PEN || s->tool == T_HL) {
        if (n == 1) seg(im, mask, p[0], p[0], r, col, mode, d);
        for (i = 1; i < n; i++) seg(im, mask, p[i - 1], p[i], r, col, mode, d);
        return;
    }
    if (n < 2) return;
    a = p[0]; b = p[1];
    if (s->tool == T_LINE) { seg(im, mask, a, b, r, col, mode, d); return; }
    if (s->tool == T_RECT) {
        c.x = b.x; c.y = a.y; e.x = a.x; e.y = b.y;
        seg(im, mask, a, c, r, col, mode, d); seg(im, mask, c, b, r, col, mode, d);
        seg(im, mask, b, e, r, col, mode, d); seg(im, mask, e, a, r, col, mode, d);
        return;
    }
    if (s->tool == T_ARROW) {
        float ax = a.x + 0.5f, ay = a.y + 0.5f, bx = b.x + 0.5f, by = b.y + 0.5f, dx = bx - ax, dy = by - ay;
        float len = fsqrt(dx * dx + dy * dy), ux, uy, head, half, nx, ny;
        if (len < 1) return;
        ux = dx / len; uy = dy / len;
        head = r * 8; if (head < 16) head = 16; if (head > len) head = len;
        half = head * 0.55f; nx = bx - ux * head; ny = by - uy * head;
        if (len > head) capsule(im, mask, ax, ay, bx - ux * head * 0.6f, by - uy * head * 0.6f, r, col, mode, d);
        tri(im, bx, by, nx - uy * half, ny + ux * half, nx + uy * half, ny - ux * half, col, d);
        return;
    }
    if (s->tool == T_ELLIPSE) {
        float x0 = (a.x < b.x ? a.x : b.x) + 0.5f, x1 = (a.x > b.x ? a.x : b.x) + 0.5f;
        float y0 = (a.y < b.y ? a.y : b.y) + 0.5f, y1 = (a.y > b.y ? a.y : b.y) + 0.5f;
        float cx = (x0 + x1) / 2, cy = (y0 + y1) / 2, rx = (x1 - x0) / 2, ry = (y1 - y0) / 2, px, py, qx, qy, per;
        double th, cs, sn, u = 1, v = 0, nu;
        int N;
        if (rx < 1 && ry < 1) return;
        per = 6.2832f * fsqrt((rx * rx + ry * ry) * 0.5f);
        N = (int)(per / 5); if (N < 16) N = 16; if (N > 720) N = 720;
        th = 6.283185307179586 / N; cs = tcos(th); sn = tsin(th);
        px = cx + rx; py = cy;
        for (i = 1; i <= N; i++) {
            nu = u * cs - v * sn; v = u * sn + v * cs; u = nu;
            qx = cx + rx * (float)u; qy = cy + ry * (float)v;
            capsule(im, mask, px, py, qx, qy, r, col, mode, d);
            px = qx; py = qy;
        }
    }
}

static void hl_comp(Img *im, const U32 *snap, const BYTE *mask, RECT r, U32 col)
{
    int x, y;
    if (r_isempty(&r)) return;
    for (y = r.top; y < r.bottom; y++) {
        SIZE_T o = (SIZE_T)y * im->stride;
        U32 *row = im->px + o;
        const U32 *srow = snap ? snap + o : row;
        const BYTE *mrow = mask + (SIZE_T)y * im->w;
        for (x = r.left; x < r.right; x++) { BYTE k = mrow[x]; U32 base = srow[x]; row[x] = k ? over(base, mul(col, k)) : base; }
    }
}

static float pen_r(Shape *s) { return s->size * 0.5f; }
static float hl_r(Shape *s) { float w = s->size * 4.0f; if (w < 12) w = 12; return w * 0.5f; }
static U32 hl_col(Shape *s) { return mul(s->color, HL_ALPHA); }

/* ------------------------------------------------------------------ layered windows */

static int dib_make(Dib *d, int w, int h)
{
    BITMAPINFO bi;
    memset(&bi, 0, sizeof bi);
    bi.h.biSize = 40; bi.h.biWidth = w; bi.h.biHeight = -h; bi.h.biPlanes = 1; bi.h.biBitCount = 32;
    d->dc = CreateCompatibleDC(0);
    if (!d->dc) return 0;
    d->bmp = CreateDIBSection(d->dc, &bi, 0, (void **)&d->px, 0, 0);
    if (!d->bmp) { DeleteDC(d->dc); d->dc = 0; return 0; }
    d->old = SelectObject(d->dc, d->bmp);
    d->w = w; d->h = h;
    return 1;
}
static void dib_free(Dib *d)
{
    if (d->dc) { SelectObject(d->dc, d->old); DeleteObject(d->bmp); DeleteDC(d->dc); }
    memset(d, 0, sizeof *d);
}
static void ulw(HWND wnd, Dib *d, int x, int y, int w, int h, const RECT *dirty)
{
    POINT pos, src; SIZE sz; BLENDFUNCTION bf; ULWINFO u;
    pos.x = x; pos.y = y; src.x = src.y = 0; sz.cx = w; sz.cy = h;
    bf.BlendOp = 0; bf.BlendFlags = 0; bf.SourceConstantAlpha = 255; bf.AlphaFormat = 1;
    memset(&u, 0, sizeof u);
    u.cbSize = sizeof u; u.pptDst = &pos; u.psize = &sz; u.hdcSrc = d->dc; u.pptSrc = &src; u.pblend = &bf; u.dwFlags = 2; u.prcDirty = dirty;
    UpdateLayeredWindowIndirect(wnd, &u);
}

static int ensure_surface(Mon *m)
{
    if (m->wnd) return 1;
    if (!dib_make(&m->d, m->w, m->h)) return 0;
    memset(m->d.px, 0, (SIZE_T)m->w * m->h * 4);
    m->wnd = CreateWindowExW(EX_LAYER, L"OSDLayer", L"OpenScreenDraw", WS_POPUP, m->rc.left, m->rc.top, m->w, m->h, 0, 0, g_inst, 0);
    if (!m->wnd) { dib_free(&m->d); return 0; }
    m->shown = 0;
    return 1;
}
static void free_surface(Mon *m)
{
    if (m->wnd) DestroyWindow(m->wnd);
    m->wnd = 0; m->shown = 0;
    dib_free(&m->d);
}
static void present(Mon *m, const RECT *dirty)
{
    RECT d;
    if (!m->wnd) return;
    if (!m->shown || !dirty) {
        ulw(m->wnd, &m->d, m->rc.left, m->rc.top, m->w, m->h, 0);
        if (!m->shown) { ShowWindow(m->wnd, 4); m->shown = 1; }
        return;
    }
    d = *dirty;
    if (d.left < 0) d.left = 0; if (d.top < 0) d.top = 0; if (d.right > m->w) d.right = m->w; if (d.bottom > m->h) d.bottom = m->h;
    if (r_isempty(&d)) return;
    ulw(m->wnd, &m->d, m->rc.left, m->rc.top, m->w, m->h, &d);
}

/* ------------------------------------------------------------------ monitors and shapes */

static BOOL mon_proc(HMONITOR hm, HDC dc, void *r, LPARAM lp)
{
    MONITORINFO mi; Mon *m;
    if (g_nmon >= MAX_MON) return 0;
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(hm, &mi)) return 1;
    m = &g_mon[g_nmon++];
    memset(m, 0, sizeof *m);
    m->rc = mi.rcMonitor; m->w = mi.rcMonitor.right - mi.rcMonitor.left; m->h = mi.rcMonitor.bottom - mi.rcMonitor.top;
    return 1;
}
static void enum_monitors(void) { g_nmon = 0; EnumDisplayMonitors(0, 0, mon_proc, 0); }
static int mon_index_at(POINT p)
{
    int i;
    for (i = 0; i < g_nmon; i++)
        if (p.x >= g_mon[i].rc.left && p.x < g_mon[i].rc.right && p.y >= g_mon[i].rc.top && p.y < g_mon[i].rc.bottom) return i;
    return 0;
}
static int catcher_index(HWND h) { int i; for (i = 0; i < g_nmon; i++) if (g_catch[i] == h) return i; return -1; }

static Shape *shape_new(int tool, int mon)
{
    Shape *s = halloc(sizeof(Shape));
    s->tool = tool; s->mon = mon; s->cap = 64; s->p = halloc(64 * sizeof(POINT));
    return s;
}
static void shape_add(Shape *s, int x, int y)
{
    if (s->n == s->cap) { s->cap *= 2; s->p = hrealloc(s->p, s->cap * sizeof(POINT)); }
    s->p[s->n].x = x; s->p[s->n].y = y; s->n++;
}
static void shape_free(Shape *s) { if (s) { hfree(s->p); hfree(s); } }
static void push(Shape ***arr, int *n, int *cap, Shape *s)
{
    if (*n == *cap) { *cap = *cap ? *cap * 2 : 32; *arr = hrealloc(*arr, *cap * sizeof(Shape *)); }
    (*arr)[(*n)++] = s;
}
static void free_redo(void) { int i; for (i = 0; i < g_nr; i++) shape_free(g_redo[i]); g_nr = 0; hfree(g_redo); g_redo = 0; g_capr = 0; }
static int mon_has_shapes(int mi) { int i; for (i = 0; i < g_nh; i++) if (g_hist[i]->mon == mi) return 1; return 0; }
static int shape_visible(Shape *s)
{
    if (s->tool == T_PEN || s->tool == T_HL) return 1;
    return s->n >= 2 && iabs(s->p[0].x - s->p[1].x) + iabs(s->p[0].y - s->p[1].y) >= 3;
}

static void render_full(Mon *m, Shape *s)
{
    Img im; RECT d;
    im.px = m->d.px; im.w = m->w; im.h = m->h; im.stride = m->w;
    r_empty(&d);
    if (s->tool == T_HL) {
        BYTE *mask = valloc((SIZE_T)m->w * m->h);
        if (!mask) return;
        geom(&im, mask, s, 0, hl_r(s), B_MASK, &d);
        hl_comp(&im, 0, mask, d, hl_col(s));
        vfree(mask);
    } else geom(&im, 0, s, s->color, pen_r(s), B_OVER, &d);
}
static void rebuild_mon(int mi)
{
    Mon *m = &g_mon[mi];
    int i;
    if (!mon_has_shapes(mi)) { free_surface(m); return; }
    if (!ensure_surface(m)) return;
    memset(m->d.px, 0, (SIZE_T)m->w * m->h * 4);
    for (i = 0; i < g_nh; i++) if (g_hist[i]->mon == mi) render_full(m, g_hist[i]);
    present(m, 0);
}

/* ------------------------------------------------------------------ live stroke */

static void restore_region(Mon *m, RECT r)
{
    int y;
    if (r_isempty(&r) || !g_snap) return;
    for (y = r.top; y < r.bottom; y++) {
        SIZE_T o = (SIZE_T)y * m->w + r.left;
        memcpy(m->d.px + o, g_snap + o, (SIZE_T)(r.right - r.left) * 4);
        if (g_mask) memset(g_mask + o, 0, (SIZE_T)(r.right - r.left));
    }
}
static void live_segment(Mon *m, Shape *s, POINT a, POINT b)
{
    Img im; RECT d;
    im.px = m->d.px; im.w = m->w; im.h = m->h; im.stride = m->w;
    r_empty(&d);
    if (s->tool == T_PEN) seg(&im, 0, a, b, pen_r(s), s->color, B_OVER, &d);
    else { seg(&im, g_mask, a, b, hl_r(s), 0, B_MASK, &d); hl_comp(&im, g_snap, g_mask, d, hl_col(s)); }
    present(m, &d);
}
static void live_preview(Mon *m, Shape *s)
{
    Img im; RECT d, all;
    im.px = m->d.px; im.w = m->w; im.h = m->h; im.stride = m->w;
    restore_region(m, g_prev);
    r_empty(&d);
    if (s->tool == T_HL) { geom(&im, g_mask, s, 0, hl_r(s), B_MASK, &d); hl_comp(&im, g_snap, g_mask, d, hl_col(s)); }
    else geom(&im, 0, s, s->color, pen_r(s), B_OVER, &d);
    all = g_prev; r_union(&all, &d); g_prev = d;
    present(m, &all);
}
static POINT constrain(int tool, POINT a, POINT b)
{
    int dx = b.x - a.x, dy = b.y - a.y, adx = iabs(dx), ady = iabs(dy), m;
    if (tool == T_RECT || tool == T_ELLIPSE) {
        m = adx > ady ? adx : ady;
        b.x = a.x + (dx < 0 ? -m : m); b.y = a.y + (dy < 0 ? -m : m);
        return b;
    }
    if (ady * 1000 < adx * 414) b.y = a.y;
    else if (adx * 1000 < ady * 414) b.x = a.x;
    else { m = (adx + ady) / 2; b.x = a.x + (dx < 0 ? -m : m); b.y = a.y + (dy < 0 ? -m : m); }
    return b;
}

static void begin_stroke(HWND h, int mi, int x, int y)
{
    Mon *m; Shape *s; POINT p;
    if (g_cur || mi < 0) return;
    if (g_help) hud_free();
    m = &g_mon[mi];
    if (!ensure_surface(m)) return;
    s = shape_new(g_tool, mi);
    s->color = PALETTE[g_color]; s->size = g_size;
    s->straight = (g_tool == T_PEN || g_tool == T_HL) && GetKeyState(0x10) < 0;
    shape_add(s, x, y);
    g_cur = s; g_curMon = mi; r_empty(&g_prev);
    SetCapture(h);
    if (g_tool != T_PEN || s->straight) {
        SIZE_T n = (SIZE_T)m->w * m->h;
        g_snap = valloc(n * 4);
        if (g_snap) memcpy(g_snap, m->d.px, n * 4);
        if (g_tool == T_HL) g_mask = valloc(n);
        if (!g_snap || (g_tool == T_HL && !g_mask)) { vfree(g_snap); vfree(g_mask); g_snap = 0; g_mask = 0; shape_free(s); g_cur = 0; ReleaseCapture(); return; }
    }
    p.x = x; p.y = y;
    if ((s->tool == T_PEN || s->tool == T_HL) && !s->straight) live_segment(m, s, p, p);
    else live_preview(m, s);
}
static void move_stroke(int x, int y)
{
    Shape *s = g_cur; Mon *m = &g_mon[g_curMon]; POINT p, last;
    p.x = x; p.y = y;
    if ((s->tool == T_PEN || s->tool == T_HL) && !s->straight) {
        last = s->p[s->n - 1];
        if (iabs(p.x - last.x) + iabs(p.y - last.y) < 2) return;
        shape_add(s, x, y);
        live_segment(m, s, last, p);
    } else {
        if (GetKeyState(0x10) < 0) p = constrain(s->straight ? T_LINE : s->tool, s->p[0], p);
        if (s->n < 2) shape_add(s, p.x, p.y); else s->p[1] = p;
        live_preview(m, s);
    }
}
static void end_stroke(void)
{
    Shape *s = g_cur; Mon *m;
    if (!s) return;
    g_cur = 0;
    m = &g_mon[g_curMon];
    if (shape_visible(s)) { push(&g_hist, &g_nh, &g_caph, s); free_redo(); }
    else {
        RECT r = g_prev;
        restore_region(m, r);
        present(m, &r);
        shape_free(s);
        if (!mon_has_shapes(g_curMon)) free_surface(m);
    }
    vfree(g_snap); g_snap = 0; vfree(g_mask); g_mask = 0;
    ReleaseCapture();
}

static void undo(void)
{
    Shape *s;
    if (g_cur || !g_nh) return;
    s = g_hist[--g_nh];
    push(&g_redo, &g_nr, &g_capr, s);
    rebuild_mon(s->mon);
}
static void redo(void)
{
    Shape *s;
    if (g_cur || !g_nr) return;
    s = g_redo[--g_nr];
    push(&g_hist, &g_nh, &g_caph, s);
    rebuild_mon(s->mon);
}
static void clear_all(void)
{
    int i;
    if (g_cur) end_stroke();
    for (i = 0; i < g_nh; i++) shape_free(g_hist[i]);
    g_nh = 0; hfree(g_hist); g_hist = 0; g_caph = 0;
    free_redo();
    for (i = 0; i < g_nmon; i++) free_surface(&g_mon[i]);
}

/* ------------------------------------------------------------------ drawing mode */

static void start_drawing(void)
{
    POINT p; HWND fg; int i, k;
    if (g_drawing || !g_nmon) return;
    fg = GetForegroundWindow();
    if (catcher_index(fg) < 0) g_prevFg = fg;
    g_drawing = 1;
    for (i = 0; i < g_nmon; i++) {
        Mon *m = &g_mon[i];
        g_catch[i] = CreateWindowExW(EX_CATCH, L"OSDCatch", L"OpenScreenDraw", WS_POPUP, m->rc.left, m->rc.top, m->w, m->h, 0, 0, g_inst, 0);
        if (!g_catch[i]) continue;
        SetLayeredWindowAttributes(g_catch[i], 0, 1, 2); /* alpha 1: invisible, but it gets the clicks */
        ShowWindow(g_catch[i], 4);
    }
    GetCursorPos(&p);
    k = mon_index_at(p);
    if (g_catch[k]) SetForegroundWindow(g_catch[k]);
    hud_status();
}
static void stop_drawing(void)
{
    int i;
    if (!g_drawing) return;
    if (g_cur) end_stroke();
    g_drawing = 0;
    for (i = 0; i < g_nmon; i++) if (g_catch[i]) { DestroyWindow(g_catch[i]); g_catch[i] = 0; }
    hud_free();
    for (i = 0; i < g_nmon; i++) if (!mon_has_shapes(i)) free_surface(&g_mon[i]);
    if (g_prevFg && IsWindow(g_prevFg)) SetForegroundWindow(g_prevFg);
    g_prevFg = 0;
    trim();
}
static void clear_close(void) { clear_all(); stop_drawing(); hud_free(); trim(); }
static void toggle_draw(void) { if (g_drawing) stop_drawing(); else start_drawing(); }
static void set_tool(int t) { g_tool = t; hud_status(); }
static void set_color(int c) { g_color = c; hud_status(); }
static void change_size(int dir)
{
    int step = g_size < 10 ? 1 : (g_size < 24 ? 2 : 4);
    g_size += dir * step;
    if (g_size < 1) g_size = 1; if (g_size > 60) g_size = 60;
    hud_status();
}
static void handle_key(int vk)
{
    int ctrl = GetKeyState(0x11) < 0, shift = GetKeyState(0x10) < 0;
    switch (vk) {
    case 0x1B: clear_close(); return;                         /* Esc */
    case 'C': if (ctrl) clear_close(); return;
    case 'Z': if (ctrl) { if (shift) redo(); else undo(); } return;
    case 'Y': if (ctrl) redo(); return;
    case 0x2E: case 0x08: clear_all(); return;                /* Delete, Backspace */
    case 'P': set_tool(T_PEN); return;
    case 'H': set_tool(T_HL); return;
    case 'L': set_tool(T_LINE); return;
    case 'A': set_tool(T_ARROW); return;
    case 'R': set_tool(T_RECT); return;
    case 'O': case 'E': set_tool(T_ELLIPSE); return;
    case 0xBB: case 0x6B: case 0xDD: change_size(1); return;  /* + ] */
    case 0xBD: case 0x6D: case 0xDB: change_size(-1); return; /* - [ */
    case 0x70: case 0xBF:                                     /* F1 ? */
        if (g_help) hud_status(); else { extern void hud_help(void); hud_help(); }
        return;
    }
    if (vk >= '1' && vk <= '6') set_color(vk - '1');
    else if (vk >= 0x61 && vk <= 0x66) set_color(vk - 0x61);
}

/* ------------------------------------------------------------------ hint and help window */

static const WCHAR *HK[12], *HD[12];
static void init_help(void)
{
    HK[0] = g_keyDraw;          HD[0] = L"start / stop drawing (stopped: the drawing stays, clicks go through)";
    HK[1] = g_keyLaser;         HD[1] = L"laser pointer on / off (fading trail, clicks still work)";
    HK[2] = L"Esc  or  Ctrl+C"; HD[2] = L"clear everything and close";
    HK[3] = g_keyClear;         HD[3] = L"clear, close and laser off, from any app";
    HK[4] = L"Ctrl+Z / Ctrl+Y"; HD[4] = L"undo / redo";
    HK[5] = L"Delete";          HD[5] = L"clear all, keep drawing";
    HK[6] = L"P  H  L  A  R  O"; HD[6] = L"pen, highlighter, line, arrow, rectangle, ellipse";
    HK[7] = L"1  2  3  4  5  6"; HD[7] = L"red, yellow, green, blue, white, black";
    HK[8] = L"Wheel  or  + / -"; HD[8] = L"thicker / thinner";
    HK[9] = L"hold Shift";      HD[9] = L"straight line, 45 degree snap, square, circle";
    HK[10] = L"Right-click";    HD[10] = L"stop drawing, keep it on screen";
    HK[11] = L"F1";             HD[11] = L"show / hide this list";
}

static void hud_free(void)
{
    KillTimer(g_main, 2);
    if (g_hw) DestroyWindow(g_hw);
    g_hw = 0; g_help = 0;
    dib_free(&g_hd);
}
static void round_alpha(U32 *px, int w, int h, float rad)
{
    int x, y;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            float fx = x + 0.5f, fy = y + 0.5f, cx = fx, cy = fy, cov = 1;
            U32 c;
            if (fx < rad) cx = rad; else if (fx > w - rad) cx = w - rad;
            if (fy < rad) cy = rad; else if (fy > h - rad) cy = h - rad;
            if (cx != fx || cy != fy) {
                float dx = fx - cx, dy = fy - cy;
                cov = rad + 0.5f - fsqrt(dx * dx + dy * dy);
                if (cov > 1) cov = 1; if (cov < 0) cov = 0;
            }
            c = (px[y * w + x] & 0x00FFFFFF) | 0xFF000000;
            px[y * w + x] = cov >= 1 ? c : mul(c, (U32)(cov * 255));
        }
}
/* text: one line (swatch = show the current colour), or the full help list when text is 0 */
static void hud_show(const WCHAR *text, int swatch)
{
    HDC mdc; HFONT f, ft = 0; HGDIOBJ of; SIZE ts; RECT rc; HBRUSH br; POINT cp; Mon *m;
    int w, h, i, x, y, keyW = 0, actW = 0, rowH = 0, pad, gap = 28, titleH = 0, help = text == 0;
    static const WCHAR TITLE[] = L"OpenScreenDraw shortcuts";
    hud_free();
    f = CreateFontW(-15, 0, 0, 0, 400, 0, 0, 0, 1, 0, 0, 4, 0, L"Segoe UI");
    if (help) ft = CreateFontW(-19, 0, 0, 0, 600, 0, 0, 0, 1, 0, 0, 4, 0, L"Segoe UI");
    mdc = CreateCompatibleDC(0);
    of = SelectObject(mdc, f);
    if (help) {
        for (i = 0; i < 12; i++) {
            GetTextExtentPoint32W(mdc, HK[i], lstrlenW(HK[i]), &ts); if (ts.cx > keyW) keyW = ts.cx;
            GetTextExtentPoint32W(mdc, HD[i], lstrlenW(HD[i]), &ts); if (ts.cx > actW) actW = ts.cx;
            rowH = ts.cy + 9;
        }
        SelectObject(mdc, ft);
        GetTextExtentPoint32W(mdc, TITLE, lstrlenW(TITLE), &ts);
        titleH = ts.cy + 14;
        pad = 26; w = pad * 2 + keyW + gap + actW; h = pad * 2 + titleH + rowH * 12;
    } else {
        GetTextExtentPoint32W(mdc, text, lstrlenW(text), &ts);
        pad = 16; w = ts.cx + pad * 2 + (swatch ? 24 : 0); h = ts.cy + 18;
    }
    SelectObject(mdc, of); DeleteDC(mdc);
    if (!dib_make(&g_hd, w, h)) { DeleteObject(f); if (ft) DeleteObject(ft); return; }
    of = SelectObject(g_hd.dc, f);
    rc.left = 0; rc.top = 0; rc.right = w; rc.bottom = h;
    br = CreateSolidBrush(0x00181414); FillRect(g_hd.dc, &rc, br); DeleteObject(br);
    SetBkMode(g_hd.dc, 1);
    if (help) {
        SelectObject(g_hd.dc, ft); SetTextColor(g_hd.dc, 0x00FFFFFF);
        TextOutW(g_hd.dc, pad, pad, TITLE, lstrlenW(TITLE));
        SelectObject(g_hd.dc, f);
        y = pad + titleH;
        for (i = 0; i < 12; i++) {
            SetTextColor(g_hd.dc, 0x000AD6FF); TextOutW(g_hd.dc, pad, y, HK[i], lstrlenW(HK[i]));
            SetTextColor(g_hd.dc, 0x00ECE8E8); TextOutW(g_hd.dc, pad + keyW + gap, y, HD[i], lstrlenW(HD[i]));
            y += rowH;
        }
    } else {
        SetTextColor(g_hd.dc, 0x00FFFFFF);
        TextOutW(g_hd.dc, pad + (swatch ? 24 : 0), (h - ts.cy) / 2, text, lstrlenW(text));
    }
    GdiFlush();
    SelectObject(g_hd.dc, of); DeleteObject(f); if (ft) DeleteObject(ft);
    round_alpha(g_hd.px, w, h, help ? 14.0f : h * 0.5f);
    if (swatch) {
        Img im; float cx = pad + 8.0f, cy = h * 0.5f;
        im.px = g_hd.px; im.w = w; im.h = h; im.stride = w;
        capsule(&im, 0, cx, cy, cx, cy, 7.5f, mul(0xFFFFFFFF, 170), B_OVER, 0);
        capsule(&im, 0, cx, cy, cx, cy, 6.5f, PALETTE[g_color], B_OVER, 0);
    }
    GetCursorPos(&cp);
    m = &g_mon[mon_index_at(cp)];
    x = m->rc.left + (m->w - w) / 2;
    y = help ? m->rc.top + (m->h - h) / 2 : m->rc.top + 18;
    g_hw = CreateWindowExW(EX_LAYER, L"OSDLayer", L"", WS_POPUP, x, y, w, h, 0, 0, g_inst, 0);
    if (!g_hw) { dib_free(&g_hd); return; }
    ulw(g_hw, &g_hd, x, y, w, h, 0);
    ShowWindow(g_hw, 4);
    g_help = help;
    if (!help) SetTimer(g_main, 2, 2200, 0);
}
static void hud_status(void)
{
    WCHAR t[200];
    if (!g_drawing || g_selftest) return;
    wsprintfW(t, L"%s     %s     %d px          F1 shortcuts     Esc clear + close", TOOL_NAMES[g_tool], COLOR_NAMES[g_color], g_size);
    hud_show(t, 1);
}
void hud_help(void) { hud_show(0, 0); }
static void hud_text(const WCHAR *t) { if (!g_selftest) hud_show(t, 0); }

/* ------------------------------------------------------------------ laser pointer */

static void laser_hide(void)
{
    KillTimer(g_main, 1); g_laserTimer = 0;
    if (g_lw) DestroyWindow(g_lw);
    g_lw = 0; g_lwShown = 0; g_lpn = 0;
    dib_free(&g_ld);
}
static void laser_kick(void) { if (!g_laserTimer) { SetTimer(g_main, 1, 15, 0); g_laserTimer = 1; } }
static void laser_point(int x, int y, DWORD t)
{
    if (g_lpn) {
        LP *l = &g_lp[g_lpn - 1];
        if (l->x == x && l->y == y) return;
        if (iabs(l->x - x) + iabs(l->y - y) < 3 && g_lpn > 1) { l->x = x; l->y = y; l->t = t; laser_kick(); return; }
    }
    if (g_lpn == 512) { int i; for (i = 1; i < 512; i++) g_lp[i - 1] = g_lp[i]; g_lpn--; }
    g_lp[g_lpn].x = x; g_lp[g_lpn].y = y; g_lp[g_lpn].t = t; g_lpn++;
    laser_kick();
}
static void laser_cursor(void) { POINT p; GetCursorPos(&p); laser_point(p.x, p.y, GetTickCount()); }
static void laser_render(void)
{
    DWORD now = GetTickCount();
    int i, k = 0, minx, miny, maxx, maxy, w, h, y;
    float hx, hy;
    Img im;
    while (k < g_lpn - 1 && now - g_lp[k].t > LASER_MS) k++;
    if (k) { for (i = k; i < g_lpn; i++) g_lp[i - k] = g_lp[i]; g_lpn -= k; }
    if (!g_lpn) { laser_hide(); return; }
    minx = maxx = g_lp[0].x; miny = maxy = g_lp[0].y;
    for (i = 1; i < g_lpn; i++) {
        if (g_lp[i].x < minx) minx = g_lp[i].x; if (g_lp[i].x > maxx) maxx = g_lp[i].x;
        if (g_lp[i].y < miny) miny = g_lp[i].y; if (g_lp[i].y > maxy) maxy = g_lp[i].y;
    }
    minx -= 14; miny -= 14; maxx += 15; maxy += 15;
    w = maxx - minx; h = maxy - miny;
    if (w > g_ld.w || h > g_ld.h) {
        int nw = w > g_ld.w ? (w + 63) & ~63 : g_ld.w, nh = h > g_ld.h ? (h + 63) & ~63 : g_ld.h;
        dib_free(&g_ld);
        if (!dib_make(&g_ld, nw, nh)) return;
    }
    for (y = 0; y < h; y++) memset(g_ld.px + (SIZE_T)y * g_ld.w, 0, (SIZE_T)w * 4);
    im.px = g_ld.px; im.w = w; im.h = h; im.stride = g_ld.w;
    for (i = 1; i < g_lpn; i++) {
        float age = (float)(now - g_lp[i].t) / LASER_MS, a;
        if (age > 1) age = 1;
        a = 1 - age;
        if (a <= 0.02f) continue;
        capsule(&im, 0, g_lp[i - 1].x - minx + 0.5f, g_lp[i - 1].y - miny + 0.5f, g_lp[i].x - minx + 0.5f, g_lp[i].y - miny + 0.5f,
                1.5f + 3.5f * a, mul(LASER_RGB, (U32)(a * 255)), B_MAX, 0);
    }
    hx = g_lp[g_lpn - 1].x - minx + 0.5f; hy = g_lp[g_lpn - 1].y - miny + 0.5f;
    capsule(&im, 0, hx, hy, hx, hy, 11.0f, mul(LASER_RGB, 60), B_MAX, 0);
    capsule(&im, 0, hx, hy, hx, hy, 5.5f, LASER_RGB, B_MAX, 0);
    capsule(&im, 0, hx, hy, hx, hy, 2.0f, mul(0xFFFFFFFF, 230), B_OVER, 0);
    if (!g_lw) g_lw = CreateWindowExW(EX_LAYER, L"OSDLayer", L"", WS_POPUP, minx, miny, w, h, 0, 0, g_inst, 0);
    if (!g_lw) return;
    ulw(g_lw, &g_ld, minx, miny, w, h, 0);
    if (!g_lwShown) { ShowWindow(g_lw, 4); g_lwShown = 1; }
    if (g_lpn == 1) { KillTimer(g_main, 1); g_laserTimer = 0; } /* only the dot is left: nothing to animate */
}
static void raw_mouse(int on)
{
    RAWINPUTDEVICE r;
    r.usUsagePage = 1; r.usUsage = 2; r.dwFlags = on ? 0x100 : 0x1; r.hwndTarget = on ? g_main : 0; /* INPUTSINK / REMOVE */
    RegisterRawInputDevices(&r, 1, sizeof r);
}
static void laser_on(void)
{
    WCHAR t[160];
    if (g_laser) return;
    g_laser = 1;
    if (!g_laserNoInput) raw_mouse(1);
    laser_cursor();
    wsprintfW(t, L"Laser pointer on      %s to turn it off", g_keyLaser);
    hud_text(t);
}
static void laser_off(void)
{
    if (!g_laser) return;
    g_laser = 0;
    if (!g_laserNoInput) raw_mouse(0);
    laser_hide();
    if (!g_drawing) hud_text(L"Laser pointer off");
    trim();
}
static void toggle_laser(void) { if (g_laser) laser_off(); else laser_on(); }

/* ------------------------------------------------------------------ tray, settings, autostart */

static void icon_pixels(U32 *px)
{
    Img im; POINT z[4];
    int i;
    im.px = px; im.w = 32; im.h = 32; im.stride = 32;
    memset(px, 0, 32 * 32 * 4);
    capsule(&im, 0, 16, 16, 16, 16, 15.0f, PALETTE[0], B_OVER, 0);
    z[0].x = 8; z[0].y = 20; z[1].x = 13; z[1].y = 13; z[2].x = 18; z[2].y = 19; z[3].x = 23; z[3].y = 11;
    for (i = 1; i < 4; i++) seg(&im, 0, z[i - 1], z[i], 1.9f, 0xFFFFFFFF, B_OVER, 0);
    for (i = 0; i < 1024; i++) { /* icons use straight alpha */
        U32 c = px[i], a = c >> 24;
        if (a && a < 255) {
            U32 r = ((c >> 16) & 255) * 255 / a, g = ((c >> 8) & 255) * 255 / a, b = (c & 255) * 255 / a;
            px[i] = (a << 24) | ((r > 255 ? 255 : r) << 16) | ((g > 255 ? 255 : g) << 8) | (b > 255 ? 255 : b);
        }
    }
}
static HICON make_icon(void)
{
    static const BYTE zeros[128] = { 0 };
    BITMAPINFO bi; void *bits; HBITMAP col, mask; ICONINFO ii; HICON ic;
    memset(&bi, 0, sizeof bi);
    bi.h.biSize = 40; bi.h.biWidth = 32; bi.h.biHeight = -32; bi.h.biPlanes = 1; bi.h.biBitCount = 32;
    col = CreateDIBSection(0, &bi, 0, &bits, 0, 0);
    if (!col) return 0;
    icon_pixels((U32 *)bits);
    mask = CreateBitmap(32, 32, 1, 1, zeros);
    ii.fIcon = 1; ii.xHotspot = ii.yHotspot = 0; ii.hbmMask = mask; ii.hbmColor = col;
    ic = CreateIconIndirect(&ii);
    DeleteObject(mask); DeleteObject(col);
    return ic;
}
static void write_ico(void) /* OpenScreenDraw.ico next to the exe, for desktop shortcuts */
{
    static BYTE f[22 + 40 + 4096 + 128];
    static U32 px[1024];
    WCHAR path[PATH_CAP]; HANDLE h; DWORD wr; BYTE *p = f; int y;
    wcopy(path, g_dir, PATH_CAP); wcat(path, L"OpenScreenDraw.ico", PATH_CAP);
    h = CreateFileW(path, 0x40000000, 0, 0, 1 /*CREATE_NEW*/, 0x80, 0);
    if (h == (HANDLE)(LPARAM)-1) return;
    icon_pixels(px);
    memset(f, 0, sizeof f);
    p[2] = 1; p[4] = 1;                                   /* ICONDIR: type 1, count 1 */
    p[6] = 32; p[7] = 32; p[10] = 1; p[12] = 32;          /* entry: 32x32, planes 1, 32 bpp */
    *(DWORD *)(p + 14) = 40 + 4096 + 128; *(DWORD *)(p + 18) = 22;
    p += 22;
    *(DWORD *)p = 40; *(LONG *)(p + 4) = 32; *(LONG *)(p + 8) = 64; p[12] = 1; p[14] = 32;
    *(DWORD *)(p + 20) = 4096 + 128;
    p += 40;
    for (y = 0; y < 32; y++) memcpy(p + y * 128, px + (31 - y) * 32, 128); /* bottom-up */
    WriteFile(h, f, sizeof f, &wr, 0);
    CloseHandle(h);
}

static void tray(DWORD msg)
{
    NOTIFYICONDATAW n; WCHAR t[300];
    memset(&n, 0, sizeof n);
    n.cbSize = sizeof n; n.hWnd = g_main; n.uID = 1; n.uFlags = 1 | 2 | 4; n.uCallbackMessage = WM_TRAY; n.hIcon = g_icon;
    wsprintfW(t, L"OpenScreenDraw   %s draw   %s laser", g_keyDraw, g_keyLaser);
    wcopy(n.szTip, t, 128);
    Shell_NotifyIconW(msg, &n);
}
static void balloon(const WCHAR *title, const WCHAR *text, DWORD icon)
{
    NOTIFYICONDATAW n;
    memset(&n, 0, sizeof n);
    n.cbSize = sizeof n; n.hWnd = g_main; n.uID = 1; n.uFlags = 0x10; n.dwInfoFlags = icon;
    wcopy(n.szInfo, text, 256); wcopy(n.szInfoTitle, title, 64);
    Shell_NotifyIconW(1, &n);
}

#define HKCU ((HKEY)(LPARAM)(int)0x80000001)
static const WCHAR RUNKEY[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static int autostart_on(void)
{
    HKEY k; LONG r;
    if (RegCreateKeyExW(HKCU, RUNKEY, 0, 0, 0, 0x20019, 0, &k, 0)) return 0;
    r = RegQueryValueExW(k, L"OpenScreenDraw", 0, 0, 0, 0);
    RegCloseKey(k);
    return r == 0;
}
static void autostart_set(int on)
{
    HKEY k; WCHAR v[PATH_CAP + 4];
    if (RegCreateKeyExW(HKCU, RUNKEY, 0, 0, 0, 0x20006, 0, &k, 0)) return;
    if (on) {
        wcopy(v, L"\"", PATH_CAP + 4); wcat(v, g_exe, PATH_CAP + 4); wcat(v, L"\"", PATH_CAP + 4);
        RegSetValueExW(k, L"OpenScreenDraw", 0, 1, (const BYTE *)v, (DWORD)((lstrlenW(v) + 1) * 2));
    } else RegDeleteValueW(k, L"OpenScreenDraw");
    RegCloseKey(k);
}

static void read_key(const WCHAR *k, const WCHAR *def, WCHAR *out)
{
    GetPrivateProfileStringW(L"OpenScreenDraw", k, L"", out, 64, g_ini);
    if (!out[0]) { lstrcpyW(out, def); WritePrivateProfileStringW(L"OpenScreenDraw", k, def, g_ini); }
}
static int up(int c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }
static int tok_eq(const WCHAR *s, int n, const char *lit)
{
    int i;
    for (i = 0; i < n; i++) if (!lit[i] || up(s[i]) != lit[i]) return 0;
    return lit[n] == 0;
}
static int parse_hotkey(const WCHAR *s, UINT *mods, UINT *vk)
{
    *mods = 0; *vk = 0;
    while (*s) {
        const WCHAR *t; int n;
        while (*s == ' ' || *s == '+') s++;
        t = s;
        while (*s && *s != '+') s++;
        n = (int)(s - t);
        while (n > 0 && t[n - 1] == ' ') n--;
        if (!n) continue;
        if (tok_eq(t, n, "CTRL") || tok_eq(t, n, "CONTROL")) *mods |= 2;
        else if (tok_eq(t, n, "SHIFT")) *mods |= 4;
        else if (tok_eq(t, n, "ALT")) *mods |= 1;
        else if (tok_eq(t, n, "WIN")) *mods |= 8;
        else if (n == 1 && ((up(t[0]) >= 'A' && up(t[0]) <= 'Z') || (t[0] >= '0' && t[0] <= '9'))) *vk = up(t[0]);
        else if (up(t[0]) == 'F' && n >= 2 && n <= 3) {
            int v = 0, i;
            for (i = 1; i < n; i++) { if (t[i] < '0' || t[i] > '9') return 0; v = v * 10 + (t[i] - '0'); }
            if (v < 1 || v > 24) return 0;
            *vk = 0x6F + v;
        } else return 0;
    }
    return *vk != 0;
}
static void register_hotkeys(void)
{
    const WCHAR *keys[3]; WCHAR bad[220]; UINT mods, vk; int i, nbad = 0;
    keys[0] = g_keyDraw; keys[1] = g_keyLaser; keys[2] = g_keyClear;
    bad[0] = 0;
    for (i = 0; i < 3; i++)
        if (!parse_hotkey(keys[i], &mods, &vk) || !RegisterHotKey(g_main, i + 1, mods | 0x4000, vk)) {
            if (nbad++) wcat(bad, L", ", 220);
            wcat(bad, keys[i], 220);
        }
    if (nbad) {
        WCHAR t[512]; /* fixed text (~110) + bad (< 220): always fits; balloon() trims to 255 */
        wsprintfW(t, L"Hotkey taken by another app or not valid: %s. Change it in OpenScreenDraw.ini (tray menu > Settings file).", bad);
        balloon(L"OpenScreenDraw", t, 2);
    }
}
static void show_shortcuts(void)
{
    static WCHAR b[3000];
    int i;
    b[0] = 0;
    for (i = 0; i < 12; i++) { lstrcatW(b, HK[i]); lstrcatW(b, L"\t"); lstrcatW(b, HD[i]); lstrcatW(b, L"\r\n"); }
    lstrcatW(b, L"\r\nClick the tray icon, or open the desktop shortcut, to toggle drawing.");
    MessageBoxW(0, b, L"OpenScreenDraw shortcuts", 0x40);
}
static void tray_menu(void)
{
    HMENU mn = CreatePopupMenu(); POINT p; int cmd; WCHAR t[128];
    wsprintfW(t, L"Draw on screen\t%s", g_keyDraw); AppendMenuW(mn, 0, 1, t);
    wsprintfW(t, L"Laser pointer\t%s", g_keyLaser); AppendMenuW(mn, g_laser ? 8 : 0, 2, t);
    wsprintfW(t, L"Clear and close\t%s", g_keyClear); AppendMenuW(mn, 0, 3, t);
    AppendMenuW(mn, 0, 4, L"Shortcuts");
    AppendMenuW(mn, 0x800, 0, 0);
    AppendMenuW(mn, autostart_on() ? 8 : 0, 5, L"Start with Windows");
    AppendMenuW(mn, 0, 6, L"Settings file (hotkeys)");
    AppendMenuW(mn, 0x800, 0, 0);
    AppendMenuW(mn, 0, 7, L"Exit");
    GetCursorPos(&p);
    SetForegroundWindow(g_main);
    cmd = TrackPopupMenu(mn, 0x100 | 0x2, p.x, p.y, 0, g_main, 0);
    PostMessageW(g_main, 0, 0, 0);
    DestroyMenu(mn);
    switch (cmd) {
    case 1: toggle_draw(); break;
    case 2: toggle_laser(); break;
    case 3: clear_close(); laser_off(); break;
    case 4: show_shortcuts(); break;
    case 5: autostart_set(!autostart_on()); break;
    case 6: {
        static WCHAR q[PATH_CAP + 4];
        wcopy(q, L"\"", PATH_CAP + 4); wcat(q, g_ini, PATH_CAP + 4); wcat(q, L"\"", PATH_CAP + 4);
        ShellExecuteW(0, L"open", L"notepad.exe", q, 0, 1);
        break;
    }
    case 7: PostQuitMessage(0); break;
    }
}

/* ------------------------------------------------------------------ self-test (OpenScreenDraw.exe --selftest) */
/* Draws with posted mouse messages (the real mouse is never moved), reads pixels back from the screen
   with CAPTUREBLT (what a screen share captures), and writes selftest.log next to the exe. */

static int g_step, g_ok = 1, g_A, g_B; static U32 g_bg0, g_bgH1, g_bgH2, g_bgL; static char g_log[8000];
static U32 screen_px(int x, int y)
{
    static Dib d; HDC s;
    if (!d.dc && !dib_make(&d, 1, 1)) return 0;
    s = GetDC(0);
    BitBlt(d.dc, 0, 0, 1, 1, s, x, y, 0x00CC0020 | 0x40000000);
    ReleaseDC(0, s);
    GdiFlush();
    return d.px[0] & 0xFFFFFF;
}
static U32 spx(int mi, int x, int y) { return screen_px(g_mon[mi].rc.left + x, g_mon[mi].rc.top + y); }
#define CR(p) (((p) >> 16) & 255)
#define CG(p) (((p) >> 8) & 255)
#define CB(p) ((p) & 255)
static int is_red(U32 p) { return CR(p) > 200 && CG(p) < 110 && CB(p) < 110; }
static int is_blue(U32 p) { return CB(p) > 200 && CR(p) < 90 && CG(p) > 90 && CG(p) < 180; }
static int near_px(U32 a, U32 b, int tol)
{
    return iabs((int)CR(a) - (int)CR(b)) <= tol && iabs((int)CG(a) - (int)CG(b)) <= tol && iabs((int)CB(a) - (int)CB(b)) <= tol;
}
static void check(const char *name, int pass, U32 p)
{
    char t[300];
    wsprintfA(t, "%s  %s  (pixel %06X)\r\n", pass ? "PASS" : "FAIL", name, p & 0xFFFFFF);
    lstrcatA(g_log, t);
    if (!pass) g_ok = 0;
}
#define MKLP(x, y) ((LPARAM)((((y) & 0xFFFF) << 16) | ((x) & 0xFFFF)))
static void post_stroke(int mi, int x0, int y0, int x1, int y1, int back)
{
    HWND h = g_catch[mi]; int i;
    PostMessageW(h, 0x201, 1, MKLP(x0, y0));
    for (i = 1; i <= 20; i++) PostMessageW(h, 0x200, 1, MKLP(x0 + (x1 - x0) * i / 20, y0 + (y1 - y0) * i / 20));
    if (back) for (i = 1; i <= 20; i++) PostMessageW(h, 0x200, 1, MKLP(x1 + (x0 - x1) * i / 20, y1 + (y0 - y1) * i / 20));
    PostMessageW(h, 0x202, 0, MKLP(back ? x0 : x1, back ? y0 : y1));
}
static void laser_test_points(void)
{
    DWORD now = GetTickCount(); int i;
    g_lpn = 0;
    for (i = 0; i <= 40; i++) laser_point(g_mon[g_A].rc.left + 300 + i * 10, g_mon[g_A].rc.top + 620, now - (DWORD)(400 - i * 10));
}
static void selftest_step(void)
{
    U32 p; char t[300]; int i, all;
    switch (g_step++) {
    case 0:
        g_A = 0; g_B = 0;
        for (i = 0; i < g_nmon; i++) if (g_mon[i].rc.left == 0 && g_mon[i].rc.top == 0) g_A = i;
        for (i = 0; i < g_nmon; i++) if (i != g_A) { g_B = i; break; }
        wsprintfA(t, "monitors: %d, A at %d,%d, B at %d,%d\r\n", g_nmon, g_mon[g_A].rc.left, g_mon[g_A].rc.top, g_mon[g_B].rc.left, g_mon[g_B].rc.top);
        lstrcatA(g_log, t);
        if (g_B == g_A) lstrcatA(g_log, "note: one monitor, so the second-monitor checks run on the same monitor\r\n");
        g_bg0 = spx(g_A, 100, 700); g_bgH1 = spx(g_A, 400, 400); g_bgH2 = spx(g_A, 400, 460); g_bgL = spx(g_A, 500, 620);
        start_drawing();
        for (all = 1, i = 0; i < g_nmon; i++) if (!g_catch[i]) all = 0;
        check("drawing mode: an input window on every monitor", g_drawing && all, 0);
        g_tool = T_PEN; g_color = 0; g_size = 10;
        post_stroke(g_A, 200, 300, 600, 300, 0);
        break;
    case 1:
        p = spx(g_A, 400, 300); check("pen stroke visible on screen (red)", is_red(p), p);
        p = spx(g_A, 100, 700); check("input window is invisible (screen unchanged)", near_px(p, g_bg0, 3), p);
        g_tool = T_ARROW; g_color = 3; g_size = 8;
        post_stroke(g_B, 150, 500, 700, 500, 0);
        break;
    case 2:
        p = spx(g_B, 350, 500); check("arrow on the second monitor (blue)", is_blue(p), p);
        check("history has 2 shapes", g_nh == 2, (U32)g_nh);
        undo();
        break;
    case 3:
        p = spx(g_B, 350, 500); check("undo removed the arrow", !is_blue(p), p);
        check("buffer of the now empty monitor freed", g_B == g_A || !g_mon[g_B].wnd, 0);
        p = spx(g_A, 400, 300); check("pen stroke kept after undo", is_red(p), p);
        stop_drawing();
        break;
    case 4:
        p = spx(g_A, 400, 300); check("after stop: the drawing stays on screen", is_red(p), p);
        check("after stop: input windows are gone", !g_catch[g_A], 0);
        check("drawing window lets clicks through", g_mon[g_A].wnd && (GetWindowLongW(g_mon[g_A].wnd, -20) & 0x20), 0);
        start_drawing();
        handle_key(0x1B);
        break;
    case 5:
        p = spx(g_A, 400, 300); check("Esc cleared everything and closed", !is_red(p) && !g_drawing && !g_nh && !g_mon[g_A].wnd, p);
        start_drawing();
        g_tool = T_HL; g_color = 1; g_size = 5;
        post_stroke(g_A, 200, 400, 600, 400, 0);
        post_stroke(g_A, 200, 460, 600, 460, 1);
        break;
    case 6:
        p = spx(g_A, 400, 400); check("highlighter is see-through yellow", near_px(p, over(g_bgH1 | 0xFF000000, mul(PALETTE[1], HL_ALPHA)), 4), p);
        p = spx(g_A, 400, 460); check("highlighter back and forth: no double layer", near_px(p, over(g_bgH2 | 0xFF000000, mul(PALETTE[1], HL_ALPHA)), 4), p);
        clear_close();
        g_laserNoInput = 1;
        laser_on();
        break;
    case 7:
        laser_test_points();
        laser_render();
        for (i = 0; i < 40; i++) { p = spx(g_A, 690, 620); if (is_red(p)) break; Sleep(25); } /* poll, up to 1 s */
        check("laser trail visible (red)", is_red(p), p);
        break;
    case 8: break;
    case 9:
        p = spx(g_A, 500, 620); check("laser trail faded away", near_px(p, g_bgL, 6), p);
        p = spx(g_A, 704, 620); check("laser dot stays at the pointer", is_red(p), p);
        check("laser: fade timer stopped once only the dot is left", !g_laserTimer, 0);
        laser_off();
        break;
    case 10: {
        PMC m; HANDLE h; DWORD wr; WCHAR path[PATH_CAP];
        check("laser off frees its window and buffer", !g_lw && !g_ld.px, 0);
        trim();
        memset(&m, 0, sizeof m); m.cb = sizeof m;
        K32GetProcessMemoryInfo(GetCurrentProcess(), &m, sizeof m);
        wsprintfA(t, "memory after the test: working set %u KB, private %u KB, peak working set %u KB\r\n",
                  (UINT)(m.WorkingSetSize / 1024), (UINT)(m.PagefileUsage / 1024), (UINT)(m.PeakWorkingSetSize / 1024));
        lstrcatA(g_log, t);
        lstrcatA(g_log, g_ok ? "RESULT: PASS\r\n" : "RESULT: FAIL\r\n");
        wcopy(path, g_dir, PATH_CAP); wcat(path, L"selftest.log", PATH_CAP);
        h = CreateFileW(path, 0x40000000, 0, 0, 2, 0x80, 0);
        if (h != (HANDLE)(LPARAM)-1) { WriteFile(h, g_log, (DWORD)lstrlenA(g_log), &wr, 0); CloseHandle(h); }
        KillTimer(g_main, 99);
        PostQuitMessage(g_ok ? 0 : 1);
        break;
    }
    }
}

/* ------------------------------------------------------------------ window procedures and entry */

static LRESULT main_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case 0x0312: /* WM_HOTKEY */
        if (wp == 1) toggle_draw(); else if (wp == 2) toggle_laser(); else if (wp == 3) { clear_close(); laser_off(); }
        return 0;
    case 0x8001: toggle_draw(); return 0;  /* from a second start (shortcut) */
    case 0x8002: toggle_laser(); return 0;
    case 0x8003: PostQuitMessage(0); return 0; /* --quit */
    case WM_TRAY:
        if ((lp & 0xFFFF) == 0x202) toggle_draw();
        else if ((lp & 0xFFFF) == 0x205) tray_menu();
        return 0;
    case 0x0113: /* WM_TIMER */
        if (wp == 1) laser_render();
        else if (wp == 2) { KillTimer(h, 2); if (!g_help) hud_free(); }
        else if (wp == 99) selftest_step();
        return 0;
    case 0x00FF: /* WM_INPUT: mouse moved somewhere */
        if (g_laser) laser_cursor();
        break;
    case 0x007E: /* WM_DISPLAYCHANGE */
        clear_close(); laser_hide(); enum_monitors();
        if (g_laser) laser_cursor();
        return 0;
    }
    if (msg == g_taskbarMsg && g_taskbarMsg) { tray(0); return 0; }
    return DefWindowProcW(h, msg, wp, lp);
}
static LRESULT catch_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    int x = (short)(lp & 0xFFFF), y = (short)((lp >> 16) & 0xFFFF);
    switch (msg) {
    case 0x0201: begin_stroke(h, catcher_index(h), x, y); return 0;           /* left down */
    case 0x0200: if (g_cur) move_stroke(x, y); return 0;                      /* move */
    case 0x0202: end_stroke(); return 0;                                      /* left up */
    case 0x0205: stop_drawing(); return 0;                                    /* right up */
    case 0x020A: change_size((short)((wp >> 16) & 0xFFFF) > 0 ? 1 : -1); return 0; /* wheel */
    case 0x0100: handle_key((int)wp); return 0;                               /* key */
    case 0x0215: if (g_cur && (HWND)lp != h) end_stroke(); return 0;          /* capture lost */
    case 0x0010: stop_drawing(); return 0;                                    /* Alt+F4 */
    case 0x02E0: return 0;                                                    /* DPI change: keep size */
    case 0x0020: SetCursor(g_cross); return 1;
    }
    return DefWindowProcW(h, msg, wp, lp);
}
static LRESULT layer_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) { return DefWindowProcW(h, msg, wp, lp); }

static void reg_class(const WCHAR *name, WNDPROC proc, HBRUSH bg)
{
    WNDCLASSEXW wc;
    memset(&wc, 0, sizeof wc);
    wc.cbSize = sizeof wc; wc.lpfnWndProc = proc; wc.hInstance = g_inst; wc.lpszClassName = name; wc.hbrBackground = bg;
    RegisterClassExW(&wc);
}

void start(void)
{
    WCHAR *cmd = GetCommandLineW(), *slash = 0, *s, w[8];
    MSG m; int i, wantDraw, wantLaser, wantQuit;
    g_inst = GetModuleHandleW(0);
    g_selftest = has_arg(cmd, L"--selftest");
    wantDraw = has_arg(cmd, L"--draw");
    wantLaser = has_arg(cmd, L"--laser");
    wantQuit = has_arg(cmd, L"--quit");
    if (!SetProcessDpiAwarenessContext((void *)(LPARAM)-4)) SetProcessDPIAware();

    if (!g_selftest) {
        CreateMutexW(0, 0, L"Local\\OpenScreenDraw.Single.v1");
        if (GetLastError() == 183) { /* already running: toggle (or quit) in that copy */
            HWND o = FindWindowW(L"OSDMsg", 0);
            if (o) { AllowSetForegroundWindow((DWORD)-1); PostMessageW(o, wantQuit ? 0x8003 : wantLaser ? 0x8002 : 0x8001, 0, 0); }
            ExitProcess(0);
        }
        if (wantQuit) ExitProcess(0); /* nothing running, nothing to quit */
    }
    i = (int)GetModuleFileNameW(0, g_exe, PATH_CAP - 40);
    if (i <= 0 || i >= PATH_CAP - 41) ExitProcess(2); /* path too long for the ini name: refuse rather than truncate */
    lstrcpyW(g_dir, g_exe);
    for (s = g_dir; *s; s++) if (*s == '\\') slash = s;
    if (slash) slash[1] = 0;
    lstrcpyW(g_ini, g_dir); lstrcatW(g_ini, L"OpenScreenDraw.ini");
    read_key(L"DrawHotkey", L"Ctrl+Shift+D", g_keyDraw);
    read_key(L"LaserHotkey", L"Ctrl+Shift+L", g_keyLaser);
    read_key(L"ClearHotkey", L"Ctrl+Shift+X", g_keyClear);
    init_help();

    reg_class(L"OSDMsg", main_proc, 0);
    reg_class(L"OSDCatch", catch_proc, CreateSolidBrush(0));
    reg_class(L"OSDLayer", layer_proc, 0);
    g_main = CreateWindowExW(0, L"OSDMsg", L"OpenScreenDraw", WS_POPUP, 0, 0, 0, 0, 0, 0, g_inst, 0);
    g_cross = LoadCursorW(0, (const WCHAR *)(UPTR)32515);
    enum_monitors();

    if (g_selftest) SetTimer(g_main, 99, 350, 0);
    else {
        g_taskbarMsg = RegisterWindowMessageW(L"TaskbarCreated");
        g_icon = make_icon();
        tray(0);
        register_hotkeys();
        write_ico();
        GetPrivateProfileStringW(L"OpenScreenDraw", L"Welcomed", L"", w, 8, g_ini);
        if (!w[0]) {
            WCHAR t[256];
            wsprintfW(t, L"%s draw on any screen, Esc clears. %s laser pointer. F1 while drawing shows all keys.", g_keyDraw, g_keyLaser);
            balloon(L"OpenScreenDraw is running", t, 1);
            WritePrivateProfileStringW(L"OpenScreenDraw", L"Welcomed", L"1", g_ini);
        }
        if (wantDraw) start_drawing();
        if (wantLaser) laser_on();
        trim();
    }
    while ((i = GetMessageW(&m, 0, 0, 0)) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
    if (!g_selftest) tray(2);
    ExitProcess((UINT)m.wParam);
}
