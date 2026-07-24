#include <solver.h>
#include <board.h>
#include <QDebug>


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

                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        int nr = r + dr;
                        int nc = c + dc;

                        if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                            if (cells[nr][nc].isFlagged() || cells[nr][nc].isLogicalMine) { flags++; }

                            if (cells[nr][nc].isClosed() && !cells[nr][nc].isLogicalMine && !cells[nr][nc].isLogicalSafe) {
                                closed++;
                                closedCells.append(qMakePair(nr, nc));
                            }
                        }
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

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) { continue; }

                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                        if (cells[nr][nc].isOpened() && cells[nr][nc].value > 0) {
                            touchesDigit = true;
                            break;
                        }
                    }
                }
                if (touchesDigit) break;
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

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr < 0 || nr >= FIELD_HEIGHT || nc < 0 || nc >= FIELD_WIDTH) {
                        continue;
                    }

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

    if (n > 31) {
        return solutions;
    }

    int totalCombinations = 1 << n;

    for (int mask = 0; mask < totalCombinations; mask++) {
        bool valid = true;

        for (const auto &eq : eqs) {
            int sum = 0;
            for (int idx : eq.vars) {
                if (mask & (1 << idx)) { // является ли idx-й бит в маске миной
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

void processSATResults(const QVector<Solution> &solutions,
                       const QVector<Variable> &vars)
{
    if (solutions.isEmpty()) { return; }

    int n = vars.size();

    QVector<int> trueCount(n, 0);

    for (const auto &sol : solutions) {
        for (int i = 0; i < n; i++) {
            if (sol.values[i]) {
                trueCount[i]++;
            }
        }
    }

    calculateProbabilitiesFromSAT(solutions, vars);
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

void findLogicalSolutions()
{
    applyFastLogic();

    QVector<Variable> vars = collectVariables();
    if (vars.isEmpty()) {
        for (int r = 0; r < FIELD_HEIGHT; r++) {
            for (int c = 0; c < FIELD_WIDTH; c++) {
                cells[r][c].updateButton();
            }
        }

        return;
    }
    // qDebug() << "Variables:" << vars.size();

    calculateAverageForRemaining(vars);

    QVector<Equation> eqs = collectEquations(vars);
    if (eqs.isEmpty()) { return; }
    // qDebug() << "Equations:" << eqs.size();

    QVector<Solution> solutions = solveSAT(vars, eqs);
    if (solutions.isEmpty()) { return; }
    qDebug() << "Solutions:" << solutions.size();

    processSATResults(solutions, vars);

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            cells[r][c].updateButton();
        }
    }
}
