#include <Windows.h>
#include <d2d1.h>
#include "D2DProjectMain.hpp"

#pragma comment(lib, "d2d1.lib")

int Sw, Sh;

LRESULT WINAPI WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	MouseStatusUpdata(uMsg, lParam);
	switch (uMsg)
	{
	case WM_SIZE:
		D2D_UpdatepHwndRenderTarget(hWnd);
		GetClientSize(hWnd, Sw, Sh);
		D2D_MoveCtrl(0x00FFF1, 0, Sh - 30, 30, 30);
		break;
	case WM_CREATE:

		D2D_FirstRun(hWnd);
		D2D_CreateButtonEx(0, Sh - 30, Sw, 30, L"", L"", 20, hWnd, 0x00FFF1, PNG_MENU1, PNG_MENU2, PNG_MENU2, 0);


		break;
	case WM_PAINT:


		D2D_BeginPaint();

		D2D_RoundRect(0, 0, 50, 50, 10, { 0,0,0,0.5f }, 1.0f);
		D2D_Line(0, 0, 50, 50, { 0,0,0,0.5f }, 1.0f);
		D2D_LoadImage(PNG_MENU2, 0, 0, 300, 300, 20);

		D2D_DrawText(50, 0, 200, 50, L"Î¢ÈíÑÅºÚ");

		D2D_EndPaint();

		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int main()
{
	HINSTANCE hIns = GetModuleHandleW(NULL);
	WNDCLASSEXW wc = { 0 };
	wc.cbSize = sizeof(WNDCLASSEXW);
	wc.hInstance = hIns;
	wc.lpszClassName = L"Main";
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.lpfnWndProc = WndProc;
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_CLASSDC;

	RegisterClassExW(&wc);
	
	HWND hWnd = CreateWindowExW(0, L"Main", L"D2D", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE, 400, 400, 500, 500, 0, 0, hIns, 0);

	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);

	MSG msg = { 0 };
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
		else
		{
			Sleep(1);
		}
	}

	D2D_Release();

	return 0;
}



