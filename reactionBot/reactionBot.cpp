#include <iostream>
#include "pixelSearch.h"
#include "clicker.h"
#include "reactionBot.h"

int main()
{
	clicker meinClicker;
	pixelSearch meinPixelSearch;
    int initial = 0;

    std::cout << "rechts Shift = INITIALISIEREN, Enter = STARTEN, Esc = BEENDEN" << std::endl;

    bool starteSpiel = true;

    while (true) {

        if (GetAsyncKeyState(VK_RSHIFT) & 0x8000) {



            if (initial == 0) {
                // 1. Tasten-Entprellung
                while (GetAsyncKeyState(VK_RETURN) & 0x8000) { Sleep(5); }

                meinPixelSearch.search(meinClicker.pixelX, meinClicker.pixelY);
                Sleep(500);
            }
            else {
                std::cout << "bereits initialisiert" << std::endl;
                Sleep(500);
            }
            initial++;
        }

        if (GetAsyncKeyState(VK_RETURN) & 0x8000) {

            // 1. Tasten-Entprellung
            while (GetAsyncKeyState(VK_RETURN) & 0x8000) { Sleep(5); }


            meinClicker.clickerBot(meinClicker.pixelX, meinClicker.pixelY, meinPixelSearch.screenWidth, meinPixelSearch.screenHeight);


        }

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            while (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { Sleep(5); }
            break;
        }
        Sleep(10);
    }


  return 0;
}


