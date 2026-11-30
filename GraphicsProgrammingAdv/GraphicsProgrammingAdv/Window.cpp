#include "Window.hpp"
#define WINDOW_GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define WINDOW_GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))

Window* window;

LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
		switch (uMsg)
		{

			case WM_KEYDOWN: {
				window->keys[(unsigned int)wParam] = true;
				return 0;
			}
			case WM_KEYUP: {
				window->keys[(unsigned int)wParam] = false;
				return 0;
			}
			case WM_LBUTTONDOWN: {
				window->updateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
				window->mouseButtons[0] = true;
				return 0;
			}
			case WM_LBUTTONUP: {
				window->updateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
				window->mouseButtons[0] = false;
				return 0;
			}
			case WM_MOUSEMOVE: {
				window->updateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
				return 0;
			}
			case WM_DESTROY: {

				PostQuitMessage(0);
				exit(0);
				return 0;
			}
			case WM_CLOSE: {

				PostQuitMessage(0);
				exit(0);
				return 0;
			}
			default: {

				return DefWindowProc(hwnd, uMsg, wParam, lParam);
			}
		}
	return LRESULT();
}

void Window::processMessages()
{
	MSG msg;
	ZeroMemory(&msg, sizeof(MSG));
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

void Window::updateMouse(int x, int y)
{
/*	mousex = x;
	mousey = y;*/
}

void Window::CreateWindoww(int width, int height, const std::string window_name)
{	
	window = this;
	WNDCLASSEX wc;
	hinstance = GetModuleHandle(nullptr);
	name = window_name;
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc = WndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hinstance;
	wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	wc.hIconSm = wc.hIcon;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = nullptr;
	std::wstring wname = std::wstring(name.begin(), name.end());
	wc.lpszClassName = wname.c_str();
	wc.cbSize = sizeof(WNDCLASSEX);
	RegisterClassEx(&wc);

	this->width = width;   // FIX: was 'width = width', which assigned the parameter to itself
	this->height = height;
	DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;
	
	hwnd = CreateWindowEx(WS_EX_APPWINDOW, wname.c_str(), wname.c_str(), style, CW_USEDEFAULT, CW_USEDEFAULT, width, height, nullptr, nullptr, hinstance, this);


}
