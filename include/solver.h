#ifndef SOLVER_H
#define SOLVER_H

#include <QVector>
#include <QPair>
#include <cell.h>

// ==========================================================
// СТРУКТУРЫ ДЛЯ SAT
// ==========================================================

// переменная - закрытая клетка у береговой линии
struct Variable {
    int row, col;           // координаты
    int id;                 // индекс в списке переменных
};

// уравнение - ограничение от открытой клетки
struct Equation {
    QVector<int> vars;      // индексы переменных
    int sum;                // сколько из них должно быть минами
};

// решение - одна расстановка мин
struct Solution {
    QVector<bool> values;   // true - мина, false - безопасна
};

// ==========================================================
// ФУНКЦИИ СОЛВЕРА
// ==========================================================

void applyFastLogic();                                                                                  // решение простейшей логики, которую можно решить без SAT
QVector<Variable> collectVariables();                                                                   // сбор координат переменных (закрытых клеток у береговой линии)
void calculateAverageForRemaining(const QVector<Variable> &vars);                                       // рассчет вероятностей для клеток вне береговой линии
QVector<Equation> collectEquations(const QVector<Variable> &vars);                                      // сбор системы уравнений (ограничений от открытых клеток)
QVector<Solution> solveSAT(const QVector<Variable> &vars, const QVector<Equation> &eqs);                // решение системы уравнений
void calculateProbabilitiesFromSAT(const QVector<Solution> &solutions, const QVector<Variable> &vars);  // рассчет вероятностей на основе решений системы уравнений

// ==========================================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================================

// Порядок выполнения функций солвера:
// 1. applyFastLogic
// 2. collectVariables
// 3. calculateAverageForRemaining
// 4. collectEquations
// 5. solveSAT
// 6. calculateProbabilitiesFromSAT
// 7. updateUI

void runSolver(); // объедияет все функции солвера


#endif // SOLVER_H
