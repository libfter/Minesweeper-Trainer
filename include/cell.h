#ifndef CELL_H
#define CELL_H

#include <QPushButton>
#include <QString>


struct Cell {
    int value = 0;  // числа 0-8, -1 это мина
    int state = 0;  // 0 - закрыта, 1 - открыта, 2 - флаг

    bool isLogicalSafe = false;
    bool isLogicalMine = false;
    double probability = 0.0;

    QPushButton *button = nullptr;

    bool isMine() const;
    bool isEmpty() const;
    bool isClosed() const;
    bool isOpened() const;
    bool isFlagged() const;

    void close();
    void open();
    void toggleFlag();

    void updateButton();
};


#endif // CELL_H
