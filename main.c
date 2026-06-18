/**
 * Basic structure of a Win32 GUI program.
 */

#include <windows.h>
#include <stdio.h>
#include <string.h>

/**
 * Here let's talk about this.
 * This function is a callback function that will be used to receive calls from the OS.
 * The OS will call it when any event/message happens for this window.
 *
 * In this, we have parameters like:
 *      hwnd (Handle to Window): which window is getting handled by this callback
 *      msg (Unsigned int): what the message/event is
 *      wParam (Word Parameter): extra info of the message, depends on msg
 *      lParam (Long Parameter): another extra info of the message, depends on msg
 *
 * Let's come to the inside of this function.
 * Use switch or else-if to check which event happened.
 * All events/messages are UINT values, and we can check:
 *      in case of this event, do this...
 *      in case of that event, do that...
 *
 * Now come to the return part.
 * If you control/handle an event, make sure not to always use return 0.
 * Only return 0 when you fully handled that message yourself.
 *
 * Now come to DefWindowProc.
 * DefWindowProc handles all basic/default events that help the window behave normally.
 * If you do not call it for unhandled messages, the window may not behave correctly.
 *
 * Always return DefWindowProc(hwnd, msg, wParam, lParam);
 * because Windows is calling this function and may expect the return value from it.
 *
 * It requires the same parameters that are used in WindowProc.
 * Think of it as the big brother that helps handle other events/messages
 * that Windows uses to update and control the window.
 *
 * msg mostly contains WM_ messages.
 * WM_ means Window Message.
 * We usually handle WM_ messages inside WindowProc,
 * like WM_DESTROY, WM_MOUSEMOVE, WM_PAINT, WM_KEYDOWN.
 * But technically msg is just a UINT message value.
 * Most normal window messages start with WM_.
 */
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_MOUSEMOVE:
        printf("LOL\n");
        break;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

/**
 * Let's talk about WinMain.
 * It is like main() for a Windows GUI program.
 * So the program will start from WinMain().
 *
 * It has 4 parameters:
 * hInstance: handle/id of the current running program.
 * hPrevInstance: handle/id of the previous instance in old 16-bit Windows. In modern Windows, it is unused and normally NULL.
 * lpCmdLine: command-line arguments.
 * Example: if we run .\a.exe ram, then it will contain "ram".
 * nCmdShow: the way Windows wants to show the window at startup.
 * Example: normal, minimized, or maximized.
 */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // WNDCLASS is a struct that stores the information/template of a window class.
    // wc is our variable of WNDCLASS.
    // {0} means initialize all values inside wc with zero.
    WNDCLASS wc = {0};

    // This tells Windows that this window class will use our WindowProc callback.
    wc.lpfnWndProc = WindowProc;

    // This tells Windows that this window class belongs to the current running program.
    wc.hInstance = hInstance;

    // This gives a name/id to this window class.
    // Later, CreateWindowEx uses this name to create the real window.
    wc.lpszClassName = "SimpleWindowClass";

    // Register our window class/template with Windows.
    RegisterClass(&wc);

    // Create the real window and get its window handle/id in hwnd.
    HWND hwnd = CreateWindowEx(
        // Extra window style. 0 means no extra style.
        0,

        // Window class name. Must match the name we registered in wc.lpszClassName.
        "SimpleWindowClass",

        // Window title shown on the title bar.
        "Simple Win32 Window",

        // Window style. This makes a normal window with border, title bar, close button, etc.
        WS_OVERLAPPEDWINDOW,

        // X and Y position. CW_USEDEFAULT means let Windows choose the position.
        CW_USEDEFAULT, CW_USEDEFAULT,

        // Width and height of the window.
        800, 500,

        // Parent window. NULL means this is a main/top-level window.
        NULL,

        // Menu handle. NULL means no menu.
        NULL,

        // Current program instance that owns this window.
        hInstance,

        // Extra data passed to the window. NULL means no extra data.
        NULL);

    // If CreateWindowEx failed, hwnd will be NULL, so stop the program.
    if (hwnd == NULL)
    {
        return 0;
    }

    // Check command-line argument. strcmp returns 0 when both strings are same.
    if (strcmp(lpCmdLine, "ram") == 0)
    {
        // Print this text in console. Compile without -mwindows to see printf output.
        printf("ram\n");
    }

    // Show the window using the startup show style given by Windows.
    ShowWindow(hwnd, nCmdShow);

    // Create a MSG struct and initialize all its values to zero.
    MSG msg = {0};

    // Keep getting messages from Windows until GetMessage returns 0.
    while (GetMessage(&msg, NULL, 0, 0))
    {
        // Translate keyboard messages into character messages when needed.
        TranslateMessage(&msg);

        // Send the message to WindowProc.
        DispatchMessage(&msg);
    }

    // End the program successfully.
    return 0;
}

/**
 * Also command-line talk:
 *
 * ".\a.exe ram"
 * If you run this, "ram" will be stored in lpCmdLine inside WinMain.
 *
 * "gcc main.c -o a.exe"
 * Use this while learning/debugging, because printf will show in the console.
 *
 * "gcc main.c -o a.exe -mwindows"
 * Use this when you want only the GUI window and no console window.
 * Without it, you have both.
 */