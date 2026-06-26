#pragma once
#include <Windows.h>

class clicker {

private:

	unsigned char* pixelColor = 0;
	HDC hScreenDC;
	HDC hMemoryDC;
	HBITMAP hBitmap;

public:

	
	int pixelX = 0;
	int pixelY = 0;
	clicker();
	inline void sendeClick(int pixelX, int pixelY, int screenWidth, int screenHeight);
	void clickerBot(int pixelX, int pixelY, int screenWidth, int screenHeight);



};