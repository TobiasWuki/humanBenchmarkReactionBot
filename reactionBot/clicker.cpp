#include "clicker.h"
#include "pixelSearch.h"
#include <Windows.h>
#include <iostream>


clicker::clicker(){

	}
inline void clicker::sendeClick(int pixelX, int pixelY, int screenWidth, int screenHeight) {

	double windowsX = pixelX * (65535.0 / screenWidth);
	double windowsY = pixelY * (65535.0 / screenHeight);

	INPUT formular = { 0 };
	formular.type = INPUT_MOUSE;
	formular.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
	formular.mi.dx = (LONG)windowsX;
	formular.mi.dy = (LONG)windowsY;
	SendInput(1, &formular, sizeof(INPUT));

	INPUT down = { 0 };
	down.type = INPUT_MOUSE;
	down.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
	SendInput(1, &down, sizeof(INPUT));

	INPUT up = { 0 };
	up.type = INPUT_MOUSE;
	up.mi.dwFlags = MOUSEEVENTF_LEFTUP;
	SendInput(1, &up, sizeof(INPUT));

}

void clicker::clickerBot(int pixelX, int pixelY, int screenWidth, int screenHeight) {

	int localPixelX = pixelX;
	int localPixelY = pixelY;
	int zaehler = 0;
	int localScreenWidth = screenWidth;
	int localScreenHeight = screenHeight;



	hScreenDC = GetDC(NULL);
	
	sendeClick(pixelX, pixelY, screenWidth, screenHeight);




	HDC hScreenDC = GetDC(NULL);
	HDC hMemoryDC = CreateCompatibleDC(hScreenDC);
	HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, 1, 1); // Nur 1x1 Pixel groß!
	SelectObject(hMemoryDC, hBitmap);

	BITMAPINFOHEADER infoHeader = { 0 };
	infoHeader.biSize = sizeof(BITMAPINFOHEADER);
	infoHeader.biWidth = 1;
	infoHeader.biHeight = -1; // 1x1 Pixel von oben nach unten
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 32; // 4 Bytes (BGRA)
	infoHeader.biCompression = BI_RGB;

	// Ein winziges Array für genau 4 Bytes
	unsigned char rgbPixel[4] = { 0 };



	// 2. Die ultraschnelle Schleife
	while (zaehler < 5) {

		// Schieße das 1x1 Foto exakt an der gemessenen Mauskoordinate
		BitBlt(hMemoryDC, 0, 0, 1, 1, hScreenDC, pixelX, pixelY, SRCCOPY);

		// Pixel auslesen (Dauert bei 1 Pixel praktisch 0 Nanosekunden)
		GetDIBits(hMemoryDC, hBitmap, 0, 1, rgbPixel, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);

		// Win32 GDI speichert im Format BGRA (Blau, Gruen, Rot, Alpha):
		int blau = rgbPixel[0];
		int gruen = rgbPixel[1];
		int rot = rgbPixel[2];

		// 3. Human Benchmark GRÜN prüfen
		// Das Gruen von Human Benchmark ist sehr hell (G ca. 219, R ca. 75)
		if (gruen > 180 && rot < 120) [[likely]] {

			sendeClick(pixelX, pixelY, screenWidth, screenHeight);

			zaehler++;

			Sleep(2500);
			sendeClick(pixelX, pixelY, screenWidth, screenHeight);

		}


		Sleep(1);
	}

	// 4. Speicher sofort sauber freigeben
	DeleteObject(hBitmap);
	DeleteDC(hMemoryDC);
	ReleaseDC(NULL, hScreenDC);
	
}
