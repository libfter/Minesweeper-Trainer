#ifndef BOARD_H
#define BOARD_H

#include <QWidget>
#include <cell.h>


constexpr int CELL_SIZE = 40;
constexpr int FIELD_WIDTH = 16;
constexpr int FIELD_HEIGHT = 16;
constexpr int MINES = 40;

extern Cell cells[FIELD_HEIGHT][FIELD_WIDTH];
extern bool gameOver;
extern int recursionDepth;

void generationField();
void openCell(int row, int col, QWidget &window);
bool checkWin();


#endif // BOARD_H
