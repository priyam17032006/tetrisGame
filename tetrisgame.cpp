#include <iostream>
#include <thread>
#include <vector>
#include <ncurses.h>
#include <chrono>

using namespace std;

int nScreenWidth = 80;  
int nScreenHeight = 30; 
wstring tetromino[7];
int nFieldWidth = 12;
int nFieldHeight = 18;
unsigned char *pField = nullptr;

int Rotate(int px, int py, int r)
{
    int pi = 0;
    switch (r % 4)
    {
    case 0: pi = py * 4 + px; break;
    case 1: pi = 12 + py - (px * 4); break;
    case 2: pi = 15 - (py * 4) - px; break;
    case 3: pi = 3 - py + (px * 4); break;
    }
    return pi;
}

bool DoesPieceFit(int nTetromino, int nRotation, int nPosX, int nPosY)
{
    for (int px = 0; px < 4; px++)
        for (int py = 0; py < 4; py++)
        {
            int pi = Rotate(px, py, nRotation);
            int fi = (nPosY + py) * nFieldWidth + (nPosX + px);

            if (nPosX + px >= 0 && nPosX + px < nFieldWidth)
                if (nPosY + py >= 0 && nPosY + py < nFieldHeight)
                    if (tetromino[nTetromino][pi] != L'.' && pField[fi] != 0)
                        return false;
        }

    return true;
}

int main()
{
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(50);  // Input timeout, ensures smoother frame rate

    tetromino[0].append(L"..X...X...X...X.");
    tetromino[1].append(L"..X..XX...X.....");
    tetromino[2].append(L".....XX..XX.....");
    tetromino[3].append(L"..X..XX..X......");
    tetromino[4].append(L".X...XX...X.....");
    tetromino[5].append(L".X...X...XX.....");
    tetromino[6].append(L"..X...X..XX.....");

    pField = new unsigned char[nFieldWidth * nFieldHeight];
    for (int x = 0; x < nFieldWidth; x++)
        for (int y = 0; y < nFieldHeight; y++)
            pField[y * nFieldWidth + x] = (x == 0 || x == nFieldWidth - 1 || y == nFieldHeight - 1) ? 9 : 0;

    bool bKey[4];
    int nCurrentPiece = 0, nCurrentRotation = 0, nCurrentX = nFieldWidth / 2, nCurrentY = 0;
    int nSpeed = 20, nSpeedCount = 0, nPieceCount = 0, nScore = 0, nLevel = 1;
    bool bForceDown = false, bRotateHold = true, bGameOver = false;
    vector<int> vLines;

    while (!bGameOver)
    {
        nSpeedCount++;
        bForceDown = (nSpeedCount >= nSpeed);

        int ch = getch();
        bKey[0] = (ch == KEY_RIGHT);
        bKey[1] = (ch == KEY_LEFT);
        bKey[2] = (ch == KEY_DOWN);
        bKey[3] = (ch == 'z' || ch == 'Z');
        bool bQuickDrop = (ch == ' ');  

        if (ch == 27)  
            bGameOver = true;

        nCurrentX += (bKey[0] && DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX + 1, nCurrentY)) ? 1 : 0;
        nCurrentX -= (bKey[1] && DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX - 1, nCurrentY)) ? 1 : 0;
        nCurrentY += (bKey[2] && DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY + 1)) ? 1 : 0;

        if (bKey[3])
        {
            nCurrentRotation += (bRotateHold && DoesPieceFit(nCurrentPiece, nCurrentRotation + 1, nCurrentX, nCurrentY)) ? 1 : 0;
            bRotateHold = false;
        }
        else
            bRotateHold = true;

        if (bQuickDrop)
        {
            while (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY + 1))
                nCurrentY++;
            bForceDown = true;
        }

        if (bForceDown)
        {
            nSpeedCount = 0;
            nPieceCount++;
            if (nPieceCount % 10 == 0 && nSpeed >= 10) nSpeed--;

            if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY + 1))
                nCurrentY++;
            else
            {
                for (int px = 0; px < 4; px++)
                    for (int py = 0; py < 4; py++)
                        if (tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] != L'.')
                            pField[(nCurrentY + py) * nFieldWidth + (nCurrentX + px)] = nCurrentPiece + 1;

                nCurrentX = nFieldWidth / 2;
                nCurrentY = 0;
                nCurrentRotation = 0;
                nCurrentPiece = rand() % 7;
                
                bGameOver = !DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY);
            }
        }

        clear();
        for (int x = 0; x < nFieldWidth; x++)
            for (int y = 0; y < nFieldHeight; y++)
                mvprintw(y + 2, x + 2, "%c", " ABCDEFG=#"[pField[y * nFieldWidth + x]]);

        for (int px = 0; px < 4; px++)
            for (int py = 0; py < 4; py++)
                if (tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] != L'.')
                    mvprintw(nCurrentY + py + 2, nCurrentX + px + 2, "%c", nCurrentPiece + 65);

        mvprintw(1, nFieldWidth + 6, "SCORE: %d", nScore);
        mvprintw(2, nFieldWidth + 6, "LEVEL: %d", nLevel);
        refresh();
    }

    endwin();
    cout << "Game Over!! Score: " << nScore << endl;
    return 0;
}
