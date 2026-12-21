#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <cmath>
#include <algorithm>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void draw(const vector<vector<char>>& grid) {
    for (int y = 0; y < (int)grid.size(); y++) {
        for (int x = 0; x < (int)grid[y].size(); x++) {
            cout << grid[y][x] << ' ';
        }
        cout << '\n';
    }
}

int manhattan(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void printCloser(int x, int y, int gx, int gy, int g2x, int g2y) {
    int d1 = manhattan(x, y, gx, gy);
    int d2 = manhattan(x, y, g2x, g2y);

    if (d1 < d2) {
        cout << "Closer goal: Goal 1 (" << gx << ", " << gy << ") - " << d1 << (d1 == 1 ? " step\n" : " steps\n");
    } else if (d2 < d1) {
        cout << "Closer goal: Goal 2 (" << g2x << ", " << g2y << ") - " << d2 << (d2 == 1 ? " step\n" : " steps\n");
    } else {
        cout << "Closer goal: Both equally close - " << d1 << (d1 == 1 ? " step\n" : " steps\n");
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    const int ROWS = 10;
    const int COLS = 10;

    vector<vector<char>> grid(ROWS, vector<char>(COLS, '.'));

    int gx = 8, gy = 8;

    int x, y;
    do {
        x = rand() % COLS;
        y = rand() % ROWS;
    } while (manhattan(x, y, gx, gy) < 3);

    int g2x, g2y;
    do {
        g2x = rand() % COLS;
        g2y = rand() % ROWS;
    } while (manhattan(g2x, g2y, x, y) < 3 || (g2x == gx && g2y == gy));

    int minMoves = min(manhattan(x, y, gx, gy), manhattan(x, y, g2x, g2y));
    int moves = 0;

    grid[gy][gx] = 'G';
    grid[g2y][g2x] = 'G';
    grid[y][x] = '@';

    clearScreen();
    draw(grid);
    cout << "Moves: " << moves << '\n';
    printCloser(x, y, gx, gy, g2x, g2y);

    string input;
    while (true) {
        cout << "Move (w/a/s/d, q to quit): ";
        if (!getline(cin, input)) {
            break;
        }

        if (input.size() != 1) {
            cout << "Enter a single key!\n";
            continue;
        }

        char move = tolower(static_cast<unsigned char>(input[0]));
        if (move == 'q') {
            break;
        }

        int nx = x, ny = y;
        if (move == 'w') ny--;
        else if (move == 's') ny++;
        else if (move == 'a') nx--;
        else if (move == 'd') nx++;
        else {
            cout << "Invalid key. Use w, a, s, or d.\n";
            continue;
        }

        if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) {
            cout << "Blocked! You cannot move off the grid.\n";
            continue;
        }

        grid[y][x] = '.';
        x = nx;
        y = ny;
        moves++;
        grid[y][x] = '@';

        clearScreen();
        draw(grid);
        cout << "Moves: " << moves << '\n';

        if ((x == gx && y == gy) || (x == g2x && y == g2y)) {
            cout << "Congrats! You reached the goal in " << moves << " moves!\n";
            cout << "Minimum possible moves: " << minMoves << '\n';
            if (moves == minMoves) {
                cout << "Perfect path!\n";
            }
            break;
        }

        printCloser(x, y, gx, gy, g2x, g2y);
    }

    return 0;
}