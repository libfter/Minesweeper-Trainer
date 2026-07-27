#include <solver.h>
#include <board.h>
#include <QDebug>
#include <QElapsedTimer>
#include <cstdlib>
#include <cstdint>


void applyFastLogic()
{
    bool changed = true;
    int iterations = 0;

    while (changed && iterations < 10) {
        changed = false;
        iterations++;

        for (int r = 0; r < FIELD_HEIGHT; r++) {
            for (int c = 0; c < FIELD_WIDTH; c++) {
                if (!cells[r][c].isOpened() || cells[r][c].value == 0) { continue; }

                int flags = 0;
                int closed = 0;
                QVector<QPair<int, int>> closedCells;

                QVector<QPair<int, int>> neighbors = getNeighbors(r, c);
                for (const auto &n : neighbors) {

                    int nr = n.first;
                    int nc = n.second;

                    if (cells[nr][nc].isFlagged() || cells[nr][nc].isLogicalMine) { flags++; }

                    if (cells[nr][nc].isClosed() && !cells[nr][nc].isLogicalMine && !cells[nr][nc].isLogicalSafe) {
                        closed++;
                        closedCells.append(qMakePair(nr, nc));
                    }
                }

                int remaining = cells[r][c].value - flags;

                // случай 1 - все оставшиеся клетки - мины
                if (remaining == closed && closed > 0) {
                    for (const auto &cell : closedCells) {
                        cells[cell.first][cell.second].isLogicalMine = true;
                        changed = true;
                    }
                }

                // случай 2 - все оставшиеся - безопасны
                if (remaining == 0 && closed > 0) {
                    for (const auto &cell : closedCells) {
                        cells[cell.first][cell.second].isLogicalSafe = true;
                        changed = true;
                    }
                }
            }
        }
    }
}

QVector<Variable> collectVariables()
{
    QVector<Variable> vars;
    int id = 0;

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (!cells[r][c].isClosed()) { continue; }
            if (cells[r][c].isLogicalMine || cells[r][c].isLogicalSafe) { continue; }

            bool touchesDigit = false;

            QVector<QPair<int, int>> neighbors = getNeighbors(r, c);
            for (const auto &n : neighbors) {

                int nr = n.first;
                int nc = n.second;

                if (cells[nr][nc].isOpened() && cells[nr][nc].value > 0) {
                    touchesDigit = true;
                    break;
                }
            }

            if (touchesDigit) {
                Variable var;

                var.row = r;
                var.col = c;
                var.id = id++;

                vars.append(var);
            }
        }
    }

    return vars;
}

void calculateAverageForRemaining(const QVector<Variable> &vars)
{
    QSet<QPair<int, int>> coastSet;
    for (const auto &v : vars) {
        coastSet.insert(qMakePair(v.row, v.col));
    }

    int totalClosed = 0;
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].isClosed()) { totalClosed++; }
        }
    }

    int remainingMines = MINES;
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].isFlagged() || cells[r][c].isLogicalMine) {
                remainingMines--;
            }
        }
    }

    int outsideCount = totalClosed - vars.size();

    if (outsideCount > 0 && remainingMines > 0) {
        double avgProb = (double)remainingMines / totalClosed;

        for (int r = 0; r < FIELD_HEIGHT; r++) {
            for (int c = 0; c < FIELD_WIDTH; c++) {
                if (!cells[r][c].isClosed()) { continue; }
                if (cells[r][c].isLogicalMine || cells[r][c].isLogicalSafe) { continue; }

                if (!coastSet.contains(qMakePair(r, c))) {
                    cells[r][c].probability = avgProb;
                }
            }
        }
    }
}

QVector<Equation> collectEquations(const QVector<Variable> &vars)
{
    QVector<Equation> equations;

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (!cells[r][c].isOpened() || cells[r][c].value == 0) {
                continue;
            }

            Equation eq;
            int flags = 0;

            QVector<QPair<int, int>> neighbors = getNeighbors(r, c);
            for (const auto &n : neighbors) {

                int nr = n.first;
                int nc = n.second;

                if (cells[nr][nc].isFlagged() || cells[nr][nc].isLogicalMine) {
                    flags++;
                }

                if (cells[nr][nc].isClosed() && !cells[nr][nc].isLogicalMine && !cells[nr][nc].isLogicalSafe) {
                    for (int i = 0; i < vars.size(); i++) {
                        if (vars[i].row == nr && vars[i].col == nc) {
                            eq.vars.append(i);
                            break;
                        }
                    }
                }
            }

            int remaining = cells[r][c].value - flags;
            if (remaining > 0 && !eq.vars.isEmpty()) {
                eq.sum = remaining;
                equations.append(eq);
            }
        }
    }

    return equations;
}

QVector<Solution> solveSAT(const QVector<Variable> &vars, const QVector<Equation> &eqs)
{
    QVector<Solution> solutions;
    int n = vars.size();

    if (n > 20) { //TODO: увеличить до 60, но считать SAT локально
        qDebug() << "SAT skipped: too many variables";
        return solutions;
    }

    int totalCombinations = 1ULL << n; // 1ULL - 1 Unsigned Long Long (64 bits)

    for (uint64_t mask = 0; mask < totalCombinations; mask++) {

        // отсечение 1 - по количеству мин в маске
        int minesInMask = __builtin_popcountll(mask);

        if (minesInMask > MINES) { continue; }

        // отсечение 2 - заведомо неправильные решения
        bool brakesLogic = false;

        for (int i = 0; i < n; i++) {
            int r = vars[i].row;
            int c = vars[i].col;

            if (cells[r][c].isLogicalSafe && (mask & (1ULL << i))) {
                brakesLogic = true;
                break;
            }

            if (cells[r][c].isLogicalMine && !(mask & (1ULL << i))) {
                brakesLogic = true;
                break;
            }
        }

        // проверка уравнений
        bool valid = true;

        for (const auto &eq : eqs) {
            int sum = 0;
            for (int idx : eq.vars) {
                if (mask & (1ULL << idx)) {
                    sum++;
                }
            }

            if (sum != eq.sum) {
                valid = false;
                break;
            }
        }

        if (valid) {
            Solution sol;

            sol.values.resize(n);
            for (int i = 0; i < n; i ++) {
                sol.values[i] = (mask & (1 << i));
            }

            solutions.append(sol);
        }
    }

    return solutions;
}

void calculateProbabilitiesFromSAT(const QVector<Solution> &solutions, const QVector<Variable> &vars)
{
    if (solutions.isEmpty()) { return; }

    int n = vars.size();
    int totalSolutions = solutions.size();

    QVector<int> mineHits(n, 0);

    for (const auto &sol : solutions) {
        for (int i = 0; i < n; i++) {
            if (sol.values[i]) {
                mineHits[i]++;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        int r = vars[i].row;
        int c = vars[i].col;

        double prob = (double)mineHits[i] / totalSolutions;
        cells[r][c].probability = prob;

        if (prob == 0.0) {
            cells[r][c].isLogicalSafe = true;
        } else if (prob == 1.0) {
            cells[r][c].isLogicalMine = true;
        }
    }
}

void runSolver()
{
    QElapsedTimer totalTimer;
    totalTimer.start();

    QElapsedTimer timer;

    timer.start();
    applyFastLogic();
    int t1 = timer.elapsed();

    timer.restart();
    QVector<Variable> vars = collectVariables();
    int t2 = timer.elapsed();

    if (vars.isEmpty()) {
        updateUI();
        qDebug() << "SAT skipped: Variables - 0";
        return;
    }

    timer.restart();
    calculateAverageForRemaining(vars);
    int t3 = timer.elapsed();

    timer.restart();
    QVector<Equation> eqs = collectEquations(vars);
    int t4 = timer.elapsed();

    if (eqs.isEmpty()) {
        updateUI();
        qDebug() << "SAT skipped: Equations - 0";
        return;
    }

    timer.restart();
    QVector<Solution> solutions = solveSAT(vars, eqs);
    int t5 = timer.elapsed();

    if (solutions.isEmpty()) {
        updateUI();
        qDebug() << "SAT skipped: Solutions - 0";
        return;
    }

    timer.restart();
    calculateProbabilitiesFromSAT(solutions, vars);
    int t6 = timer.elapsed();

    timer.restart();
    updateUI();
    int t7 = timer.elapsed();


    qDebug() << "\n========================================";
    qDebug() << "  QUANTITY OF...";
    qDebug() << "========================================";
    qDebug() << "  Variables -" << vars.size();
    qDebug() << "  Equations -" << eqs.size();
    qDebug() << "  Solutions -" << solutions.size();
    qDebug() << "========================================";
    qDebug() << "  FUNCTION                   TIME (ms)";
    qDebug() << "========================================";
    qDebug() << "  applyFastLogic                -" << t1;
    qDebug() << "  collectVariables              -" << t2;
    qDebug() << "  calculateAverageForRemaining  -" << t3;
    qDebug() << "  collectEquations              -" << t4;
    qDebug() << "  solveSAT                      -" << t5;
    qDebug() << "  calculateProbabilitiesFromSAT -" << t6;
    qDebug() << "  updateUI                      -" << t7;
    qDebug() << "----------------------------------------";
    qDebug() << "  TOTAL                          " << totalTimer.elapsed();
    qDebug() << "========================================";
}
