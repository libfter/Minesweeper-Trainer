#ifndef CELL_H
#define CELL_H

#include <QPushButton>
#include <QString>

// ==========================================================
// СТРУКТУРА КЛЕТКИ
// ==========================================================

struct Cell {

    // ----- ДАННЫЕ КЛЕТКИ -----

    int value = 0;                  // числа 0-8, -1 это мина
    int state = 0;                  // 0 - закрыта, 1 - открыта, 2 - флаг

    bool isLogicalSafe = false;     // логически безопасна (0%)
    bool isLogicalMine = false;     // логически мина (100%)
    double probability = 0.0;

    QPushButton *button = nullptr;  // указатель на кнопку в UI

    // ----- ПРОВЕРКИ СОСТОЯНИЯ -----

    bool isMine() const;            // содержит мину
    bool isEmpty() const;           // пустая клетка (цифра 0)
    bool isClosed() const;          // клетка закрыта
    bool isOpened() const;          // клетка открыта
    bool isFlagged() const;         // на клетке стоит флаг

    // ----- ДЕЙСТВИЯ С КЛЕТКОЙ -----

    void close();                   // закрыть клетку
    void open();                    // открыть клетку
    void toggleFlag();              // поставить/убрать флаг

    // ----- ОТРИСОВКА -----

    void updateButton();            // обновить внешний вид кнопки
};


#endif // CELL_H
