#include <iostream>
#include <windows.h>
using namespace std;

void drawAt(int x, int y, const string& s) {
    COORD c = {(short)x, (short)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
    cout << s;
}

void dessinerFleurs() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    int cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    // Daisy rows (3 lines high, 7 chars wide)
    string l1 = "\033[97m  _(_)_ \033[0m";
    string l2 = "\033[97m (_)\033[93m@\033[97m(_)\033[0m";
    string l3 = "\033[97m   (_)\033[0m";

    // Top-left
    drawAt(2, 1, l1); drawAt(2, 2, l2); drawAt(2, 3, l3);
    // Top-right
    drawAt(cols - 10, 1, l1); drawAt(cols - 10, 2, l2); drawAt(cols - 10, 3, l3);
    // Bottom-left
    drawAt(2, rows - 4, l1); drawAt(2, rows - 3, l2); drawAt(2, rows - 2, l3);
    // Bottom-right
    drawAt(cols - 10, rows - 4, l1); drawAt(cols - 10, rows - 3, l2); drawAt(cols - 10, rows - 2, l3);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    system("cls");
    dessinerFleurs();
    
    // Test if regular output breaks it
    COORD c = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
    cout << "Test over text\n";
    system("pause");
    return 0;
}
