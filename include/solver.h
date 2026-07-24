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

// переменная - закрытая клетка
struct Variable {
    int row, col;
    int id;                 // индекс в списке переменных
};

// уравнение - ограничение от открытой клетки
struct Equation {
    QVector<int> vars;      // индексы переменных
    int sum;                // сколько должно быть мин
};

// результат решения
struct Solution {
    QVector<bool> values;   // true - мина, false - безопасна
};


void applyFastLogic();      // простейшая логика, которую можно решить без SAT

QVector<Variable> collectVariables();

void calculateAverageForRemaining(const QVector<Variable> &vars);

QVector<Equation> collectEquations(const QVector<Variable> &vars);

QVector<Solution> solveSAT(const QVector<Variable> &vars, const QVector<Equation> &eqs);

void processSATResults(const QVector<Solution> &solutions, const QVector<Variable> &vars);

void calculateProbabilitiesFromSAT(const QVector<Solution> &Solutions, const QVector<Variable> &vars);

void findLogicalSolutions();


#endif // SOLVER_H
