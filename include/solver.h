#ifndef SOLVER_H
#define SOLVER_H

#include <QVector>
#include <QPair>
#include <cell.h>


struct Constraint {
    int row, col;
    int remainingMines;
    QVector<QPair<int, int>> neighbors;
};

void findLogicalSolutions();


#endif // SOLVER_H
