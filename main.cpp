#include "lights.h"
#include <iostream>
#include <cstdlib>
#include <limits> 
#include <string> 
using namespace std;

// Очистка экрана
void clin() {
    #ifdef _WIN32
        system("cls");
    #else// не для W
        system("clear");
    #endif
}

// Очистка
void clB() {
    cin.clear(); // убирает все ошибки, когда вводят чтото не то
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Пауза для чтения
void paus() {
    cout << "Для продолжения нажмите Enter";
    clB();
    cout << endl;
}

void menu() {
    cout << "         ИГРА ГАСИМ СВЕТ       \n";
    cout << " 1. Новая игра\n";
    cout << " 2. Продолжить текущую игру\n";
    cout << " 3. Сохранить игру\n";
    cout << " 4. Загрузить игру\n";
    cout << " 5. Выйти\n";
    cout << " $$$$$$$$$VIBE$$$$$$$$$\n";
    cout << " Выберите (1-5): \n ";
    cout << "\n";
}

// процесс
void play() {
    bool playing = true;

    while (playing) {
        clin();

        cout << "            ГАСИМ СВЕТ         \n";
        cout << "Размер поля: " << getssize() << "x" << getssize() << "\n";
        cout << "Цель: погасить все лампочки (#)\n";
        cout << "Нажатие меняет клетку и соседей\n";
        cout << "$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n\n";

        compact();

        if (checkwiner()) {
            cout << "\n   победа!   \n";
            cout << "Ходов сделано: " << getmmoves() << "\n\n";
            paus();
            return;
        }

        cout << "\nВведите координаты (строка, столбец)\n";
        cout << "0 0 для выхода в меню: ";

        int row, col;
        cin >> row >> col;
        clB(); // Очищстка после ввода

        if (row == 0 && col == 0) {
            playing = false;
            continue;
        }

        int size = getssize();
        if (row < 1 || row > size || col < 1 || col > size) {
            cout << "Неверные координаты! (1-" << size << ")\n";
            paus();
            continue;
        }

        makeMove(row - 1, col - 1);
    }
}

// Новая игра, настройка поля
void ngame() {
    clin();

    int size;
    cout << "          Новая игра \n";
    cout << "Введите размер поля (min 3): ";

    while (!(cin >> size)) {
        cout << "Неверный ввод! Введите число: ";
        clB();
    }
    clB();

    if (size < 3) {
        cout << "Слишком маленькое поле. Установлено 3x3\n";
        size = 3;
    }
    if (size > MAX_SIZE) {
        cout << "Слишком большое поле. Установлено " << MAX_SIZE << "x" << MAX_SIZE << "\n";
        size = MAX_SIZE;
    }

    newGame(size);
    cout << "Создано поле " << size << "x" << size << "\n";
    paus();
}

// Сохранение игры
void save() {
    clin();
    char filename[100];
    cout << "Введите имя файла для сохранения: ";
    cin >> filename;
    clB();
    saveggame(filename);
    paus();
}

// Загрузка игры
bool load() {
    clin();
    char filename[100];
    cout << "Введите имя файла: ";
    cin >> filename;
    clB();
    return loadggame(filename);//открыть файл и загрузить данные
}

int main() {
    system("chcp 65001");

    bool running = true;
    bool hasGame = false;

    while (running) {
        clin();
        menu();

        int choice;

        // корректность ввода
        while (!(cin >> choice) || choice < 1 || choice > 5) {
            cout << "Неверный выбор! Введите число от 1 до 5: ";
            clB();
        }
        clB();

        switch (choice) {
            case 1: // Новая игра
                ngame();
                hasGame = true;
                break;

            case 2: // Продолжить
                if (hasGame) {
                    play();
                } else {
                    cout << "Сначала создайте новую игру!\n";
                    paus();
                }
                break;

            case 3: // Сохранить
                if (hasGame) {
                    save();
                } else {
                    cout << "Нет игры для сохранения!\n";
                    paus();
                }
                break;

            case 4: // Загрузить
                if (load()) {
                    hasGame = true;
                    paus();
                } else {
                    paus();
                }
                break;

            case 5: // Выйти
                running = false;
                break;
        }
    }

    cout << "\n конец!\n";
    return 0;
}
