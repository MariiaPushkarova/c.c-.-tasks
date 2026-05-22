#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

// Клас ходу
class Move {

public:

    int fromX, fromY;
    int toX, toY;

    Move(int fx, int fy,
        int tx, int ty) {

        fromX = fx;
        fromY = fy;

        toX = tx;
        toY = ty;
    }

    void print() {

        cout << "("
            << fromX << ", "
            << fromY << ") -> ("
            << toX << ", "
            << toY << ")"
            << endl;
    }
};

// Клас дошки
class Board {

private:

    int width;
    int height;

    string gameName;

public:

    Board(int w, int h,
        string name) {

        width = w;
        height = h;

        gameName = name;
    }

    void printInfo() {

        cout << "Гра: "
            << gameName << endl;

        cout << "Розмір дошки: "
            << width
            << " x "
            << height
            << endl;
    }

    int getWidth() {

        return width;
    }

    int getHeight() {

        return height;
    }

    string getGameName() {

        return gameName;
    }
};

// Клас фігури
class Piece {

private:

    string name;

    string game;

    vector<Move> moves;

public:

    Piece(string n,
        string g) {

        name = n;
        game = g;
    }

    void addMove(Move m) {

        moves.push_back(m);
    }

    void printInfo() {

        cout << "\nФігура: "
            << name << endl;

        cout << "Гра: "
            << game << endl;

        cout << "Можливі ходи:"
            << endl;

        for (int i = 0;
            i < moves.size();
            i++) {

            moves[i].print();
        }
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // Створення дошки
    Board board(
        8,
        8,
        "Шахи");

    board.printInfo();

    // Створення фігури
    Piece queen(
        "Ферзь",
        "Шахи");

    // Додавання ходів
    queen.addMove(
        Move(4, 4, 4, 7));

    queen.addMove(
        Move(4, 4, 7, 7));

    queen.addMove(
        Move(4, 4, 1, 4));

    // Виведення
    queen.printInfo();

    return 0;
}