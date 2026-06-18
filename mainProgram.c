/**
 * This program create a basic window and draws two rectangles on it.
 */

#include <windows.h>
#include <stdio.h>

LRESULT CALLBACK WindowProc(
    HWND handelWindow,
    UINT msg,
    WPARAM wordParameter,
    LPARAM longParameter)
{
     const RECT mailButton = {100, 100, 200, 200};
     const RECT button2 = {100, 300, 200, 400};
    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_PAINT:
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(handelWindow, &ps);
        HBRUSH redBrush = CreateSolidBrush(RGB(255, 0, 0)); // Create a new red brush
        HBRUSH oldBrush = SelectObject(hdc, redBrush); // Give the new brush to hdc and returns the old brush that was already inside hdc
        Rectangle(hdc, mailButton.left, mailButton.top, mailButton.right, mailButton.bottom);
        Rectangle(hdc, button2.left, button2.top, button2.right, button2.bottom);
        SelectObject(hdc, oldBrush); // Put the old brush back into hdc
        DeleteObject(redBrush); // Delete our new brush because we created it with CreateSolidBrush
        EndPaint(handelWindow, &ps);
        return 0;
    }

    return DefWindowProc(handelWindow, msg, wordParameter, longParameter);
}

int WINAPI WinMain(
    HINSTANCE current,
    HINSTANCE previous,
    LPSTR argCommand,
    int winStyle)
{
    SetProcessDPIAware();

    const char myTempName[] = "LAL";

    WNDCLASS windTemp = {0};
    windTemp.lpfnWndProc = WindowProc;
    windTemp.hInstance = current;
    windTemp.lpszClassName = myTempName;
    windTemp.hbrBackground = CreateSolidBrush(RGB(0,0,0));
    windTemp.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClass(&windTemp);

    HWND mainWin = CreateWindowEx(
        WS_EX_ACCEPTFILES,    // extra style, 0 means no extra style
        myTempName,           // window class name
        "Main Window",        // window title
        WS_POPUP | WS_BORDER, // normal window style
        CW_USEDEFAULT,        // x position
        CW_USEDEFAULT,        // y position
        0,                    // width
        0,                    // height
        NULL,                 // parent window
        NULL,                 // menu
        current,              // current app instance
        NULL                  // extra data
    );

    if (mainWin == NULL)
    {
        return 0;
    }

    ShowWindow(mainWin, SW_SHOWMAXIMIZED);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}