#include <Windows.h>
#include <iostream>
#include "pixelSearch.h"

pixelSearch::pixelSearch() {

}

void pixelSearch::search(int& pixelX, int& pixelY) {


	SetProcessDPIAware();
	screenWidth = GetSystemMetrics(SM_CXSCREEN);
	screenHeight = GetSystemMetrics(SM_CYSCREEN);



	hScreenDC = GetDC(NULL);
	hMemoryDC = CreateCompatibleDC(hScreenDC);

	int kastenX = 0;
	int kastenY = 0;
	int breite = screenWidth;
	int hoehe = screenHeight;

	hBitmap = CreateCompatibleBitmap(hScreenDC, breite, hoehe);
	SelectObject(hMemoryDC, hBitmap);


	BitBlt(hMemoryDC, 0, 0, breite, hoehe, hScreenDC, kastenX, kastenY, SRCCOPY);


	BITMAPINFOHEADER infoHeader = { 0 };
	infoHeader.biSize = sizeof(BITMAPINFOHEADER);
	infoHeader.biWidth = breite;
	infoHeader.biHeight = -hoehe; // Minuszeichen sorgt dafür, dass das Bild von oben nach unten gespeichert wird
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 32;    // 32 Bit = 4 Bytes pro Pixel (Blau, Grün, Rot, Alpha)
	infoHeader.biCompression = BI_RGB;

	int gesamtBytes = breite * hoehe * 4;
	pixelData = new unsigned char[gesamtBytes];

	GetDIBits(hMemoryDC, hBitmap, 0, hoehe, pixelData, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);


	for (int i = 0; i < gesamtBytes - 4; i += 4) {


		if ((pixelData[i] == 209) && (pixelData[i + 1] == 135) && (pixelData[i + 2] == 43)) {

			for (int j = i; j < gesamtBytes - 4; j += 4) {

				if ((pixelData[j] == 244) && (pixelData[j + 1] == 232) && (pixelData[j + 2] == 230)) { break; }
				
				indexHeight++;

			}
			break;
		}

		indexStart++;

	}




	startY = indexStart / screenWidth;
	height = indexHeight / screenWidth;
	endY = startY + height;

	pixelX = screenWidth / 4;
	pixelY = startY + height / 2;


	if (pixelData) {
		delete[] pixelData;
		pixelData = nullptr; 
	}

	if (hBitmap) {
		DeleteObject(hBitmap);
	}

	if (hMemoryDC) {
		DeleteDC(hMemoryDC);
	}

	if (hScreenDC) {
		ReleaseDC(NULL, hScreenDC);
	}

}


