#pragma once
#include <Windows.h>
#include "clicker.h"

class pixelSearch {

private:

	int indexPixel = 0;
	int indexStart = 0;
	int indexHeight = 0;
	int startY = 0;
	int height = 0;
	int endY = 0;
	unsigned char* pixelData = 0; //array mit allen bildschirmPixeln
	HDC hScreenDC;
	HDC hMemoryDC;
	HBITMAP hBitmap;

public:

	int screenWidth = 0;
	int screenHeight = 0;
	pixelSearch();
	void search(int& pixelX, int& pixelY);

};