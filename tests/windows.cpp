#include <cassert>
#include "../matrix.cpp"

// Exercise the actual settings functions with a temporary per-process HKCU root.
int main() {
    char path[100];
    sprintf(path, "Software\\MatrixSS-test-%lu", GetCurrentProcessId());
    HKEY temp;
    DWORD disposition;
    assert(!RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, NULL, REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &temp, &disposition));
    assert(disposition == REG_CREATED_NEW_KEY);
    assert(!RegOverridePredefKey(HKEY_CURRENT_USER, temp));
    load_parameters();
    assert(MaxStream == 1000);
    DWORD expected[] = {750, 50, 12, 20, 7, 13, 205, 98};
    for (int i = 0; i < 8; ++i) *settings[i].value = expected[i];
    assert(!save_parameters());
    for (int i = 0; i < 8; ++i) *settings[i].value = 0;
    load_parameters();
    for (int i = 0; i < 8; ++i) assert(*settings[i].value == expected[i]);
    assert(!RegOverridePredefKey(HKEY_CURRENT_USER, NULL));
    RegCloseKey(temp);
    assert(!RegDeleteTreeA(HKEY_CURRENT_USER, path));

    HWND wnd = CreateWindowA("STATIC", "", WS_POPUP, 0, 0, 32, 32, NULL, NULL, NULL, NULL);
    assert(wnd);
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP bitmap = CreateBitmap(32, 32, 1, 1, NULL);
    HGDIOBJ old = SelectObject(dc, bitmap);
    assert(PatBlt(dc, 0, 0, 32, 32, WHITENESS));
    assert(GetPixel(dc, 16, 16) == RGB(255,255,255));
    assert(ScreenSaverProc(wnd, WM_ERASEBKGND, (WPARAM)dc, 0));
    assert(GetPixel(dc, 16, 16) == RGB(0,0,0));
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    DestroyWindow(wnd);
    puts("Registry round trip and black background passed");
}
