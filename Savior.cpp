#include <windows.h>
#include <shellapi.h>

#define WM_SHELLICON (WM_USER + 1)
HINSTANCE hInst;
NOTIFYICONDATA nid;
HMENU hMenu;
HWND lastWindow = NULL;

// trimite Ctrl+S
void DoSave() {
    // Caută fereastra Notepad
    HWND hWnd = FindWindow(TEXT("Notepad"), NULL);
    if (!hWnd) {
        MessageBox(NULL, TEXT("Notepad nu e deschis!"), TEXT("Debug"), MB_OK);
        return;
    }

    // Aducem Notepad în față
    SetForegroundWindow(hWnd);
    Sleep(100); // mic delay

    // Textul pe care vrem să-l scriem
    const char* text = "Hello World from Savior!";

    // Construim un array de INPUT
    INPUT ip[128];
    ZeroMemory(ip, sizeof(ip));

    int n = 0;
    for (const char* p = text; *p; p++) {
        SHORT vk = VkKeyScan(*p);
        BYTE vkCode = LOBYTE(vk);

        ip[n].type = INPUT_KEYBOARD;
        ip[n].ki.wVk = vkCode;
        ip[n].ki.dwFlags = 0;
        n++;

        ip[n].type = INPUT_KEYBOARD;
        ip[n].ki.wVk = vkCode;
        ip[n].ki.dwFlags = KEYEVENTF_KEYUP;
        n++;
    }

    UINT sent = SendInput(n, ip, sizeof(INPUT));
    if (sent == 0) {
        MessageBox(NULL, TEXT("SendInput a eșuat!"), TEXT("Debug"), MB_OK);
    }
}

void DoSave2() {
    // caută fereastra Notepad
    HWND hWnd = FindWindow(TEXT("Notepad"), NULL);
    if (!hWnd) {
        MessageBox(NULL, TEXT("Notepad nu e deschis!"), TEXT("Debug"), MB_OK);
        return;
    }

    // adu Notepad în față
    SetForegroundWindow(hWnd);
    Sleep(50);

    // trimite Ctrl+S
    INPUT ip[4];
    ZeroMemory(ip, sizeof(ip));

    ip[0].type = INPUT_KEYBOARD; ip[0].ki.wVk = VK_CONTROL;
    ip[1].type = INPUT_KEYBOARD; ip[1].ki.wVk = 'S';
    ip[2].type = INPUT_KEYBOARD; ip[2].ki.wVk = 'S'; ip[2].ki.dwFlags = KEYEVENTF_KEYUP;
    ip[3].type = INPUT_KEYBOARD; ip[3].ki.wVk = VK_CONTROL; ip[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(4, ip, sizeof(INPUT));
}



LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        // adaugă icon în tray
        nid.cbSize = sizeof(NOTIFYICONDATA);
        nid.hWnd = hwnd;
        nid.uID = 1;
        nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        nid.uCallbackMessage = WM_SHELLICON;
        nid.hIcon = LoadIcon(NULL, IDI_APPLICATION);
        lstrcpy(nid.szTip, TEXT("Savior"));
        Shell_NotifyIcon(NIM_ADD, &nid);
        break;

    case WM_SHELLICON:
        if (lParam == WM_LBUTTONDOWN || lParam == WM_LBUTTONDBLCLK) {
            // ia fereastra activă
            lastWindow = GetForegroundWindow();

            if (lastWindow) {
                // adu-o iar în față
                SetForegroundWindow(lastWindow);

                // acum trimite Ctrl+S
                DoSave();
            }
        }
        else if (lParam == WM_RBUTTONUP) {
            POINT pt;
            GetCursorPos(&pt);
            SetForegroundWindow(hwnd);
            TrackPopupMenu(hMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
        }
        break;


    case WM_COMMAND:
        if (LOWORD(wParam) == 1) { // Exit
            Shell_NotifyIcon(NIM_DELETE, &nid);
            PostQuitMessage(0);
        }
        break;

    case WM_DESTROY:
        Shell_NotifyIcon(NIM_DELETE, &nid);
        PostQuitMessage(0);
        break;

    case WM_LBUTTONUP:
        DoSave();
        break;
    case WM_ACTIVATE:
        if (wParam != WA_INACTIVE) {
            // aici e când cineva a dat click pe taskbar și fereastra a fost activată
            HWND hTarget = FindWindow(TEXT("Notepad"), NULL);
            if (hTarget) {
                SetForegroundWindow(hTarget);
                Sleep(50);
                DoSave();
            }
        }
        break;

    }


    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrev, LPSTR lpCmdLine, int nCmdShow) {
    hInst = hInstance;
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = TEXT("SaviorClass");
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(0, wc.lpszClassName, TEXT("Savior"),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 300, 200,
        NULL, NULL, hInstance, NULL);

    // creăm meniul pentru click dreapta
    hMenu = CreatePopupMenu();
    AppendMenu(hMenu, MF_STRING, 1, TEXT("Exit"));

    ShowWindow(hwnd, SW_SHOW); // nu arătăm fereastra

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
