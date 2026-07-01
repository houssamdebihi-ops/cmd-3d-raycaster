#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <cwchar>
#include <windows.h>

using namespace std;

// Screen Configuration
const int nScreenWidth = 120;
const int nScreenHeight = 40;

// Player Variables
float fPlayerX = 8.0f;
float fPlayerY = 8.0f;
float fPlayerA = 0.0f; // Player view angle

// Map Dimensions
const int nMapHeight = 16;
const int nMapWidth = 16;

// Raycasting Properties
const float fFOV = 3.14159f / 4.0f; // Field of View
const float fDepth = 16.0f;          // Max render distance
const float fSpeed = 5.0f;          // Movement speed multiplier

int main() {
    // 1. Create & Initialize Screen Buffer using CHAR_INFO
    CHAR_INFO* screen = new CHAR_INFO[nScreenWidth * nScreenHeight];
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    SetConsoleActiveScreenBuffer(hConsole);
    
    // Set up window and buffer size to avoid glitchy scrolling
    SMALL_RECT rectWindow = { 0, 0, (SHORT)(nScreenWidth - 1), (SHORT)(nScreenHeight - 1) };
    SetConsoleWindowInfo(hConsole, TRUE, &rectWindow);
    COORD coordBufSize = { (SHORT)nScreenWidth, (SHORT)nScreenHeight };
    SetConsoleScreenBufferSize(hConsole, coordBufSize);

    // Define the Level Map
    wstring map;
    map += L"################";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#...#######....#";
    map += L"#...#.....#....#";
    map += L"#...#.....#....#";
    map += L"#.......###....#";
    map += L"#..............#";
    map += L"#..............#";
    map += L"#....####......#";
    map += L"#.......#      #";
    map += L"#.......#......#";
    map += L"#.......#......#";
    map += L"#....####......#";
    map += L"#..............#";
    map += L"################";

    // Timing variables for smooth delta time
    auto tp1 = chrono::system_clock::now();
    auto tp2 = chrono::system_clock::now();

    // Main Game Loop
    while (true) {
        // Calculate Frame Delta Time
        tp2 = chrono::system_clock::now();
        chrono::duration<float> elapsedTime = tp2 - tp1;
        tp1 = tp2;
        float fElapsedTime = elapsedTime.count();

        // 2. Handle Input & Collision Detection
        // Rotation (Q / D)
        if (GetAsyncKeyState((unsigned short)'Q') & 0x8000) fPlayerA -= (2.0f) * fElapsedTime;
        if (GetAsyncKeyState((unsigned short)'D') & 0x8000) fPlayerA += (2.0f) * fElapsedTime;

        // Forward / Backward (Z / S or W / S depending on your layout)
        if (GetAsyncKeyState((unsigned short)'Z') & 0x8000) {
            fPlayerX += sinf(fPlayerA) * fSpeed * fElapsedTime;
            fPlayerY += cosf(fPlayerA) * fSpeed * fElapsedTime;
            if (map[(int)fPlayerY * nMapWidth + (int)fPlayerX] == '#') {
                fPlayerX -= sinf(fPlayerA) * fSpeed * fElapsedTime;
                fPlayerY -= cosf(fPlayerA) * fSpeed * fElapsedTime;
            }
        }
        if (GetAsyncKeyState((unsigned short)'S') & 0x8000) {
            fPlayerX -= sinf(fPlayerA) * fSpeed * fElapsedTime;
            fPlayerY -= cosf(fPlayerA) * fSpeed * fElapsedTime;
            if (map[(int)fPlayerY * nMapWidth + (int)fPlayerX] == '#') {
                fPlayerX += sinf(fPlayerA) * fSpeed * fElapsedTime;
                fPlayerY += cosf(fPlayerA) * fSpeed * fElapsedTime;
            }
        }

        // 3. Render Loop (Column by Column)
        for (int x = 0; x < nScreenWidth; x++) {
            // Calculate absolute ray angle for this column
            float fRayAngle = (fPlayerA - fFOV / 2.0f) + ((float)x / (float)nScreenWidth) * fFOV;

            float fDistanceToWall = 0.0f;
            bool bHitWall = false;
            bool bBoundary = false; // Set to true if hitting a block edge

            float fEyeX = sinf(fRayAngle);
            float fEyeY = cosf(fRayAngle);

            // Ray Marching
            while (!bHitWall && fDistanceToWall < fDepth) {
                fDistanceToWall += 0.05f; // Smaller step size for better accuracy

                int nTestX = (int)(fPlayerX + fEyeX * fDistanceToWall);
                int nTestY = (int)(fPlayerY + fEyeY * fDistanceToWall);

                // Test if ray is out of bounds
                if (nTestX < 0 || nTestX >= nMapWidth || nTestY < 0 || nTestY >= nMapHeight) {
                    bHitWall = true;
                    fDistanceToWall = fDepth; // Max depth out of bounds
                }
                else if (map[nTestY * nMapWidth + nTestX] == '#') {
                    bHitWall = true;

                    // --- Edge / Boundary Detection Logic ---
                    vector<pair<float, float>> p;
                    for (int tx = 0; tx < 2; tx++) {
                        for (int ty = 0; ty < 2; ty++) {
                            float vy = (float)nTestY + ty - fPlayerY;
                            float vx = (float)nTestX + tx - fPlayerX;
                            float d = sqrt(vx * vx + vy * vy);
                            float dot = (fEyeX * vx / d) + (fEyeY * vy / d);
                            p.push_back(make_pair(d, dot));
                        }
                    }
                    // Sort closest corners first
                    sort(p.begin(), p.end(), [](const pair<float, float>& left, const pair<float, float>& right) {
                        return left.first < right.first;
                    });

                    // If the ray angle is extremely close to the corner angle, it's an edge
                    float fBound = 0.01f; // Adjust threshold for thicker/thinner edges
                    if (acos(p[0].second) < fBound) bBoundary = true;
                    if (acos(p[1].second) < fBound) bBoundary = true;
                }
            }

            // --- Fish-Eye Correction ---
            float fCorrectedDistance = fDistanceToWall * cosf(fRayAngle - fPlayerA);

            // Calculate Screen positions for Ceiling and Floor bounds
            int nCeiling = (float)(nScreenHeight / 2.0f) - (float)nScreenHeight / fCorrectedDistance;
            int nFloor = nScreenHeight - nCeiling;

            // --- Wall Texturing, Shading, and Color ---
            wchar_t nShade = L' ';
            WORD wColor = 0;

            if (bBoundary) {
                nShade = L'|'; 
                wColor = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE; // White edge
            }
            else if (fDistanceToWall <= fDepth / 4.0f) {
                nShade = 0x2588; // Full block
                wColor = FOREGROUND_INTENSITY | FOREGROUND_GREEN; // Bright Green
            }
            else if (fDistanceToWall < fDepth / 3.0f) {
                nShade = 0x2593; // Dark block
                wColor = FOREGROUND_GREEN; // Medium Green
            }
            else if (fDistanceToWall < fDepth / 2.0f) {
                nShade = 0x2592; // Medium block
                wColor = FOREGROUND_GREEN; // Shaded Medium Green
            }
            else if (fDistanceToWall < fDepth) {
                nShade = 0x2591; // Light block
                wColor = FOREGROUND_BLUE; // Dark Blue/Grey in distance
            }
            else {
                nShade = L' ';
                wColor = 0;
            }

            // Write to column buffer
            for (int y = 0; y < nScreenHeight; y++) {
                int nIndex = y * nScreenWidth + x;

                if (y <= nCeiling) {
                    // Sky / Ceiling (Black)
                    screen[nIndex].Char.UnicodeChar = L' ';
                    screen[nIndex].Attributes = 0;
                }
                else if (y > nCeiling && y <= nFloor) {
                    // Walls
                    screen[nIndex].Char.UnicodeChar = nShade;
                    screen[nIndex].Attributes = wColor;
                }
                else {
                    // Floor (Shaded by depth gradient)
                    float b = 1.0f - (((float)y - nScreenHeight / 2.0f) / ((float)nScreenHeight / 2.0f));
                    wchar_t nFloorShade = L' ';
                    WORD wFloorColor = FOREGROUND_RED; // Base floor color

                    if (b < 0.25) { nFloorShade = L'#'; wFloorColor |= FOREGROUND_INTENSITY; }
                    else if (b < 0.5)  nFloorShade = L'x';
                    else if (b < 0.75) nFloorShade = L'.';
                    else if (b < 0.9)  nFloorShade = L'-';
                    else               nFloorShade = L' ';

                    screen[nIndex].Char.UnicodeChar = nFloorShade;
                    screen[nIndex].Attributes = wFloorColor;
                }
            }
        }
        // 4. Display Stats Overlay
wchar_t stats[64];
snwprintf(stats, 64, L"X:%3.2f Y:%3.2f A:%3.2f FPS:%3.0f", fPlayerX, fPlayerY, fPlayerA, 1.0f / fElapsedTime);
for (int i = 0; stats[i] != L'\0' && i < nScreenWidth; i++) {
    screen[i].Char.UnicodeChar = stats[i];
    screen[i].Attributes = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE; // Bright White Text
}

        // 5. Blit Buffer to Screen using WriteConsoleOutputW
        SMALL_RECT writeRegion = { 0, 0, (SHORT)(nScreenWidth - 1), (SHORT)(nScreenHeight - 1) };
        WriteConsoleOutputW(hConsole, screen, { (SHORT)nScreenWidth, (SHORT)nScreenHeight }, { 0,0 }, &writeRegion);
    }

    delete[] screen;
    return 0;
}
