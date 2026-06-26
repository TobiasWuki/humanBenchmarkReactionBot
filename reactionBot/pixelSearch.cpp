#include <Windows.h>
#include <iostream>
#include "pixelSearch.h"

pixelSearch::pixelSearch() {

}

void pixelSearch::search(int& pixelX, int& pixelY) {


	SetProcessDPIAware();
	screenWidth = GetSystemMetrics(SM_CXSCREEN);
	screenHeight = GetSystemMetrics(SM_CYSCREEN);


	// 1. Verbindung zum Bildschirm herstellen
	hScreenDC = GetDC(NULL);
	hMemoryDC = CreateCompatibleDC(hScreenDC);

	// 2. Deine Variablen für den Kasten
	int kastenX = 0;
	int kastenY = 0;
	int breite = screenWidth;
	int hoehe = screenHeight;

	// 3. Die digitale Fotoplatte im RAM erstellen und einlegen
	hBitmap = CreateCompatibleBitmap(hScreenDC, breite, hoehe);
	SelectObject(hMemoryDC, hBitmap);

	// 4. Der eigentliche Kopierbefehl (Das "Blitzen")
	BitBlt(hMemoryDC, 0, 0, breite, hoehe, hScreenDC, kastenX, kastenY, SRCCOPY);

	// 1. Windows mitteilen, wie das Pixel-Format aussehen soll
	BITMAPINFOHEADER infoHeader = { 0 };
	infoHeader.biSize = sizeof(BITMAPINFOHEADER);
	infoHeader.biWidth = breite;
	infoHeader.biHeight = -hoehe; // Minuszeichen sorgt dafür, dass das Bild von oben nach unten gespeichert wird
	infoHeader.biPlanes = 1;
	infoHeader.biBitCount = 32;    // 32 Bit = 4 Bytes pro Pixel (Blau, Grün, Rot, Alpha)
	infoHeader.biCompression = BI_RGB;

	// 2. Das C++ Array (den Speicher) für die Pixel anlegen
	// Ein Pixel hat 4 Bytes, also ist die Gesamtgröße: Breite * Höhe * 4
	int gesamtBytes = breite * hoehe * 4;
	pixelData = new unsigned char[gesamtBytes];

	// 3. Die Fotoplatte in unser C++ Array auslesen
	GetDIBits(hMemoryDC, hBitmap, 0, hoehe, pixelData, (BITMAPINFO*)&infoHeader, DIB_RGB_COLORS);

	//rgba(104, 169, 222)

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



	//236 zu viel
	startY = indexStart / screenWidth;
	height = indexHeight / screenWidth;
	endY = startY + height;

	pixelX = screenWidth / 4;
	pixelY = startY + height / 2;


	// 1. Das C++ Array (RAM) komplett freigeben
	if (pixelData) {
		delete[] pixelData;
		pixelData = nullptr; // Verhindert Abstürze durch "Dangling Pointers"
	}

	// 2. Die Fotoplatte (Bitmap) aus dem Grafikspeicher löschen
	if (hBitmap) {
		DeleteObject(hBitmap);
	}

	// 3. Den virtuellen Speicher-Gerätekontext (Klon) löschen
	if (hMemoryDC) {
		DeleteDC(hMemoryDC);
	}

	// 4. Die Verbindung zum echten Bildschirm trennen
	if (hScreenDC) {
		ReleaseDC(NULL, hScreenDC);
	}

}


