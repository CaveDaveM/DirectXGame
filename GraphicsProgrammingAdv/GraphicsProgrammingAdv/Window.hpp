#pragma once
#include <Windows.h>
#include <string>
class Window
{
public:
	HWND hwnd;
	HINSTANCE hinstance;

	std::string name;
	int width;
	int height;

	bool keys[256] = {};        // FIX: zero-initialise (was random garbage)
	/*	int mousex;
		int mousey;*/
	bool mouseButtons[3] = {};  // FIX: zero-initialise

	void processMessages();
	void updateMouse(int x, int y);
	void CreateWindoww(int width, int height, const std::string window_name);
};
