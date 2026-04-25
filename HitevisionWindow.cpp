#include <windows.h>
#include <string>


// Global variables
HBITMAP g_hBackground = NULL;
SIZE    g_bmpSize = {0};
const wchar_t* g_bmpPath = L"i.bmp";        // Change path as needed
const wchar_t* g_text = L"senren * windows Ciallo~";           // Display text

// Function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
bool LoadBackgroundBitmap();
void PaintWindow(HWND hwnd);

// WinMain entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"BmpBackgroundWindowClass";
    WNDCLASS wc = {};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = "BmpBackgroundWindowClass";
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClass(&wc))
        return 1;

	system("title Win * Dows");
	HWND self = FindWindowA(NULL,"Win * Dows");
	while(self == NULL){
		self = FindWindowA(NULL,"Win * Dows");
	}
	LONG_PTR style = GetWindowLongPtr(self, GWL_EXSTYLE);
	SetWindowLongPtr(self, GWL_EXSTYLE, style | WS_EX_LAYERED);
	SetLayeredWindowAttributes(self, 0, 0, LWA_ALPHA);
	SetWindowPos(self,HWND_BOTTOM,0,0,0,0,SWP_SHOWWINDOW);
    HWND hwnd = CreateWindowEx(
        0,
        "BmpBackgroundWindowClass",
        "Win * dows",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 280 * 3, 180 * 3,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (!hwnd)
        return 2;

    if (!LoadBackgroundBitmap())
    {
        return 3;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (g_hBackground)
        DeleteObject(g_hBackground);

    return (int)msg.wParam;
}

bool LoadBackgroundBitmap()
{
    g_hBackground = (HBITMAP)LoadImageW(
        NULL,
        g_bmpPath,
        IMAGE_BITMAP,
        0, 0,
        LR_LOADFROMFILE | LR_CREATEDIBSECTION
    );

    if (!g_hBackground)
        return false;

    BITMAP bmp = {};
    GetObject(g_hBackground, sizeof(BITMAP), &bmp);
    g_bmpSize.cx = bmp.bmWidth;
    g_bmpSize.cy = bmp.bmHeight;
    return true;
}

void PaintWindow(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT clientRect;
    GetClientRect(hwnd, &clientRect);
    int clientWidth  = clientRect.right - clientRect.left;
    int clientHeight = clientRect.bottom - clientRect.top;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, clientWidth, clientHeight);
    HBITMAP oldMemBmp = (HBITMAP)SelectObject(memDC, memBmp);

    if (g_hBackground)
    {
        HDC bmpDC = CreateCompatibleDC(memDC);
        HBITMAP oldBmp = (HBITMAP)SelectObject(bmpDC, g_hBackground);
        SetStretchBltMode(memDC, HALFTONE);
        StretchBlt(
            memDC,
            0, 0, clientWidth, clientHeight,
            bmpDC,
            0, 0, g_bmpSize.cx, g_bmpSize.cy,
            SRCCOPY
        );
        SelectObject(bmpDC, oldBmp);
        DeleteDC(bmpDC);
    }
    else
    {
        HBRUSH whiteBrush = (HBRUSH)GetStockObject(WHITE_BRUSH);
        FillRect(memDC, &clientRect, whiteBrush);
    }

    SetBkMode(memDC, TRANSPARENT);
    SetTextColor(memDC, RGB(255, 255, 255));
    HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HFONT oldFont = (HFONT)SelectObject(memDC, hFont);

    RECT textRect = clientRect;
    DrawTextW(memDC, g_text, -1, &textRect,
              DT_BOTTOM | DT_RIGHT | DT_SINGLELINE | DT_NOCLIP);

    SelectObject(memDC, oldFont);

    BitBlt(hdc, 0, 0, clientWidth, clientHeight, memDC, 0, 0, SRCCOPY);

    SelectObject(memDC, oldMemBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);

    EndPaint(hwnd, &ps);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_PAINT:
        PaintWindow(hwnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}
