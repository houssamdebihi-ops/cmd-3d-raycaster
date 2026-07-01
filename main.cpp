#include<iostream>
#include<cmath>
using namespace std;
#include<chrono>

#include<windows.h>

//fps shooter game


int nscreenwidth = 120;
int nscreenheight = 40;

float fplayerx = 8.0f;
float fplayery = 8.0f;
float fplayera = 0.0f; //player angle

int mapheight = 16;
int mapwidth = 16;

float fFOV = 3.14159 / 4.0; //field of view
float fDepth = 16.0f; //max render distance

int main () {
    //create screen buffer
    wchar_t *screen = new wchar_t[nscreenwidth * nscreenheight];
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    SetConsoleActiveScreenBuffer(hConsole);
    DWORD dwBytesWritten = 0;
    
    wstring map;
    map += L"################";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"################";

    //we did library chrono to get the time in milliseconds
    auto tp1 = chrono::system_clock::now();
    auto tp2 = chrono::system_clock::now();

    
    //game loop
    while (1) {
        tp2 = chrono::system_clock::now();
        chrono::duration<float> elapsedTime = tp2 - tp1;
        tp1 = tp2;
        float fFrameTime = elapsedTime.count();


        for (int x = 0; x < nscreenwidth; x++) {
            
            float fRayAngle = (fplayera - fFOV / 2.0f) + ((float)x / (float)nscreenwidth) * fFOV;

            float fDistanceToWall = 0;
            bool bHitWall = false;

            float fEyeX = sinf(fRayAngle);
            float fEyeY = cosf(fRayAngle);

            //add control to move player
            if (GetAsyncKeyState('Z') & 0x8000) { //move forward
                fplayerx += fEyeX * 0.4f*fFrameTime;
                fplayery += fEyeY * 0.4f*fFrameTime;
            }
            if (GetAsyncKeyState('S') & 0x8000) { //move backward
                fplayerx -= fEyeX * 0.4f*fFrameTime;
                fplayery -= fEyeY * 0.4f*fFrameTime;
            }
            if (GetAsyncKeyState('Q') & 0x8000) { //rotate left
                fplayera -= 0.4f*fFrameTime;
            }
            if (GetAsyncKeyState('D') & 0x8000) { //rotate right
                fplayera += 0.4f*fFrameTime;
            }


            while (!bHitWall) { //while wall is not hit
                fDistanceToWall += 0.1f;


                int ftestX = (int)(fplayerx + fEyeX * fDistanceToWall);//test if ray is out of bounds
                int ftestY = (int)(fplayery + fEyeY * fDistanceToWall);//test if ray is out of bounds
                if (ftestX < 0 || ftestX >= mapwidth || ftestY < 0 || ftestY >= mapheight) {
                    bHitWall = true;
                    fDistanceToWall = fDepth;

                } else { if (map[ftestY * mapwidth + ftestX] == '#') {//if wall is hit
                    bHitWall = true;
                }
                //else continue to next iteration

                }
                





            }

        //calculate distance to ceiling and floor
        //add shade to wall based on distance
        short nshade = ' ';
        int nCeiling = (float)(nscreenheight / 2.0) - (float)nscreenheight / fDistanceToWall;
        int nFloor = nscreenheight - nCeiling;
            //add shade to wall based on distance
            if (fDistanceToWall <= fDepth / 4.0f) {
                nshade = 0x2588; //very close
            } else if (fDistanceToWall < fDepth / 3.0f) {
                nshade = 0x2593;
            } else if (fDistanceToWall < fDepth / 2.0f) {
                nshade = 0x2592;
            } else if (fDistanceToWall < fDepth) {
                nshade = 0x2591;
            } else {
                nshade = ' '; //too far away
            }
            //draw the wall
            for (int y = 0; y < nscreenheight; y++) {
                if (y <= nCeiling) {
                    screen[y * nscreenwidth + x] = ' ';
                } else if (y > nCeiling && y <= nFloor) {
                    screen[y * nscreenwidth + x] = nshade;
                } else {
                    //shade floor based on distance
                    float b = 1.0f - (((float)y - nscreenheight / 2.0f) / ((float)nscreenheight / 2.0f));
                    if (b < 0.25) {
                        screen[y * nscreenwidth + x] = '#';
                    } else if (b < 0.5) {
                        screen[y * nscreenwidth + x] = 'x';
                    } else if (b < 0.75) {
                        screen[y * nscreenwidth + x] = '.';
                    } else if (b < 0.9) {
                        screen[y * nscreenwidth + x] = '-';
                    } else {
                        screen[y * nscreenwidth + x] = ' ';
                    }
                }

        }
        
        }



    screen[nscreenwidth * nscreenheight - 1] = L'\0';
    WriteConsoleOutputCharacter(hConsole, screen, nscreenwidth * nscreenheight, { 0, 0 }, &dwBytesWritten);
    }
    delete[] screen;
    return 0;
}