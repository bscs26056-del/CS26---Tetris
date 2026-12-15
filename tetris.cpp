// Roll number: bscs26056
// Gemshift: a small falling-block game.
#include "picture.h"
#include "helper.h"
#include <cstdlib>
using namespace std;

Picture img;
const int ROWS = 18;
const int COLS = 12;
int board[ROWS][COLS];     // 0 means empty, 1 means occupied
int piece[3][3];           // only this part moves
int sizeOfPiece;
int leftCol, topRow;
double lastFall;
bool gameOver;

void newPiece() {
    int r = 0;
    while (r < 3) {
        int c = 0;
        while (c < 3) {
            piece[r][c] = 0;
            c++;
        }
        r++;
    }

    // Each of the five shapes starts with a pair of cells.
    int kind = rand() % 5;
    sizeOfPiece = 2;
    piece[0][0] = 1;
    piece[0][1] = 1;
    if (kind == 1) piece[1][0] = 1;  // hook
    if (kind == 2) {                // square
        piece[1][0] = 1;
        piece[1][1] = 1;
    }
    if (kind == 3) {                // bar
        sizeOfPiece = 3;
        piece[0][2] = 1;
    }
    if (kind == 4) {                // cup
        sizeOfPiece = 3;
        piece[0][1] = 0;
        piece[0][2] = 1;
        piece[1][0] = 1;
        piece[1][1] = 1;
        piece[1][2] = 1;
    }
    topRow = 0;
    leftCol = (COLS - sizeOfPiece) / 2;
}

// Try a position without changing the board.
bool fits(int block[3][3], int row, int col) {
    int r = 0;
    while (r < sizeOfPiece) {
        int c = 0;
        while (c < sizeOfPiece) {
            if (block[r][c] == 1) {
                int y = row + r;
                int x = col + c;
                if (x < 0 || x >= COLS || y < 0 || y >= ROWS) return false;
                if (board[y][x] == 1) return false;
            }
            c++;
        }
        r++;
    }
    return true;
}

void fall() {
    if (fits(piece, topRow + 1, leftCol)) {
        topRow++;
        return;
    }
    // The shape cannot move down. Store its occupied cells.
    int r = 0;
    while (r < sizeOfPiece) {
        int c = 0;
        while (c < sizeOfPiece) {
            if (piece[r][c] == 1) board[topRow + r][leftCol + c] = 1;
            c++;
        }
        r++;
    }
    newPiece();
    if (!fits(piece, topRow, leftCol)) gameOver = true;
}

void restart(double now) {
    int r = 0;
    while (r < ROWS) {
        int c = 0;
        while (c < COLS) {
            board[r][c] = 0;
            c++;
        }
        r++;
    }
    gameOver = false;
    lastFall = now;
    newPiece();
}

void input() {
    if (is_key_pressed('Q')) {
        close_display();
        return;
    }
    double now = get_time();
    if (is_key_pressed('R')) restart(now);
    if (gameOver) return;
    // Left = 263, Right = 262, Down = 264, Up = 265.
    if (is_key_pressed(263) && fits(piece, topRow, leftCol - 1)) leftCol--;
    if (is_key_pressed(262) && fits(piece, topRow, leftCol + 1)) leftCol++;

    double delay = 0.6;
    if (is_key_down(264)) delay = 0.08;
    if (now - lastFall >= delay) {
        fall();
        lastFall = now;
    }
}

// All visible objects are rectangles of pixels in img.
void box(int x, int y, int width, int height, int red, int green, int blue) {
    int row = y;
    while (row < y + height) {
        int col = x;
        while (col < x + width) {
            img.pic[row][col][0] = red;
            img.pic[row][col][1] = green;
            img.pic[row][col][2] = blue;
            col++;
        }
        row++;
    }
}

void draw() {
    box(0, 0, img.W, img.H, 19, 30, 49);
    box(0, 0, img.W, 40, 14, 97, 100);
    if (gameOver) box(0, 0, img.W, 40, 185, 49, 58);
    int r = 0;
    while (r < ROWS) {
        int c = 0;
        while (c < COLS) {
            int x = c * 26 + 1;
            int y = r * 26 + 41;
            if (board[r][c] == 1) box(x, y, 24, 24, 54, 204, 173);
            else box(x, y, 24, 24, 34, 51, 75);
            c++;
        }
        r++;
    }
    if (gameOver) return;
    r = 0;
    while (r < sizeOfPiece) {
        int c = 0;
        while (c < sizeOfPiece) {
            if (piece[r][c] == 1) {
                int x = (leftCol + c) * 26 + 1;
                int y = (topRow + r) * 26 + 41;
                box(x, y, 24, 24, 255, 179, 67);
            }
            c++;
        }
        r++;
    }
}

int main() {
    img.W = COLS * 26;
    img.H = ROWS * 26 + 40;
    newPiece();
    draw();
    bool firstFrame = true;
    while (display(img, 60)) {
        if (firstFrame) {
            srand((unsigned int)(get_time() * 1000));
            lastFall = get_time();
            firstFrame = false;
        }
        input();
        draw();
    }
    return 0;
}
