#include "lights.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

static vector<vector<bool>> field;//поле игры
static int moves = 0;// кол ходов
static int Size = 5;// размер поля

void creat(int size) {
    if (size < 2) size = 3;
    if (size > MAX_SIZE) size = MAX_SIZE;

    Size = size;
    field.clear();
    moves = 0;

    for (int i = 0; i < size; i++) {
        vector<bool> row(size, false);
        field.push_back(row);
    }
}

void compact() {
    // компактное отображение для больших значений
    if (Size > 15) {
        cout << "\n";
        for (int i = 0; i < Size; i++) {
            for (int j = 0; j < Size; j++) {
                cout << (field[i][j] ? '#' : '.');
            }
            cout << "\n";
        }
        cout << "\nХодов: " << moves << "\n";
        return;
    }

    // до 15
    cout << "\n  ";
    for (int j = 0; j < Size; j++) {
        printf("%2d ", j+1);
    }
    cout << "\n";

    cout << "  ";
    for (int j = 0; j < Size; j++) {
        cout << "---";
    }
    cout << "\n";

    for (int i = 0; i < Size; i++) {
        printf("%2d|", i+1);
        for (int j = 0; j < Size; j++) {
            cout << (field[i][j] ? " # " : " . ");
        }
        cout << "\n";
    }
    cout << "\nХодов: " << moves << "\n";
}

static void tog(int x, int y) {
    if (x >= 0 && x < Size && y >= 0 && y < Size) {
        field[x][y] = !field[x][y];
    }
}

void makeMove(int x, int y) {
    tog(x, y);      // Сама клетка
    tog(x-1, y);    // Верхняя
    tog(x+1, y);    // Нижняя
    tog(x, y-1);    // Левая
    tog(x, y+1);    // Правая
    moves++;
}

void newGame(int size) {
    creat(size);//новое поле
    srand(time(0));

    int randomMoves = size * 3;
    for (int i = 0; i < randomMoves; i++) {
        int x = rand() % size;
        int y = rand() % size;
        makeMove(x, y);
    }
    moves = 0;
}

bool checkwiner() {
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            if (field[i][j]) return false;
        }
    }
    return true;
}

void saveggame(const char* filename) {
    ofstream file(filename);//создает / открывает файл
    if (!file) {
        cout << "Ошибка при сохранении!\n";
        return;
    }

    file << Size << " " << moves << "\n";
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            file << field[i][j] << " ";
        }
        file << "\n";
    }
    file.close();
    cout << "Игра сохранена: " << filename << "\n";
}

bool loadggame(const char* filename) {
    ifstream file(filename);
    if (!file) {
        cout << "Файл не найден: " << filename << "\n";
        return false;
    }

    int size;
    file >> size >> moves;

    if (size < 2 || size > MAX_SIZE) {
        cout << "Неверный размер поля в файле: " << size << "\n";
        return false;
    }

    Size = size;// новый размер
    field.clear();//очищает старое поле

    for (int i = 0; i < size; i++) {
        vector<bool> row;
        for (int j = 0; j < size; j++) {
            int state;
            file >> state;
            row.push_back(state != 0);// добавление клетки в поле
        }
        field.push_back(row);//добавление строки в поле
    }

    file.close();
    cout << "Игра загружена: " << filename << "\n";
    return true;
}

int getssize() { return Size; }
int getmmoves() { return moves; }
