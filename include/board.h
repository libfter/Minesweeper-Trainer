#ifndef BOARD_H
#define BOARD_H

#include <QWidget>
#include <cell.h>


constexpr int CELL_SIZE = 40;
constexpr int FIELD_WIDTH = 9;
constexpr int FIELD_HEIGHT = 9;
constexpr int MINES = 10;

extern Cell cells[FIELD_HEIGHT][FIELD_WIDTH];
extern bool gameOver;

void generationField();
void openCell(int row, int col, QWidget &window);
bool checkWin();


#endif // BOARD_H
