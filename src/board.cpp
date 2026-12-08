#include <board.h>
#include <solver.h>
#include <cstdlib>
#include <ctime>
#include <QtMath>
#include <QDebug>


QLabel *mineCounterLabel = nullptr;
QLabel *timerLabel = nullptr;
QLabel *bvLabel = nullptr;
QLabel *clicksCounterLabel = nullptr;
QLabel *efficiencyLabel = nullptr;


Cell cells[FIELD_HEIGHT][FIELD_WIDTH];
bool gameOver = false;
bool gameWon = false;
int minesLeft = MINES;
int totalClicks = 0;
int board3BV = 0;

QVector<QPair<int, int>> getNeighbors(int row, int col)
{
    QVector<QPair<int, int>> neighbors;

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) { continue; }

            int nr = row + dr;
            int nc = col + dc;

            if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                neighbors.append(qMakePair(nr, nc));
            }
        }
    }

    return neighbors;
}

void generationField()
{
    int placed = 0;
    while (placed < MINES) {
        int row = rand() % FIELD_HEIGHT;
        int col = rand() % FIELD_WIDTH;

        if (!cells[row][col].isMine()) {
            cells[row][col].value = -1;
            placed++;

            QVector<QPair<int, int>> neighbors = getNeighbors(row, col);
            for (const auto &n : neighbors) {

                int nr = n.first;
                int nc = n.second;

                if (!cells[nr][nc].isMine()) {
                    cells[nr][nc].value++;
                }
            }
        }
    }
}

void resetGame()
{
    gameOver = false;
    totalClicks = 0;

    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            cells[row][col].value = 0;
            cells[row][col].state = 0;
            cells[row][col].probability = 0.0;
            cells[row][col].isLogicalMine = false;
            cells[row][col].isLogicalSafe = false;

            cells[row][col].updateButton();
        }
    }

    // сброс счетчика мин
    minesLeft = MINES;
    if (mineCounterLabel) {
        mineCounterLabel->setText(QString("%1").arg(minesLeft, 3, 10, QChar('0')));
    }

    generationField();
    calculate3BV();

    updateStats();
}

bool checkWin()
{
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (!cells[r][c].isMine() && !cells[r][c].isOpened()) {
                return false;
            }
        }
    }

    gameWon = true;
    return true;
}

void openAllFlags()
{
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].isMine() && !cells[r][c].isFlagged()) {
                placeFlag(r, c);
            }
        }
    }
}

void openAllMines()
{
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].isMine() && !cells[r][c].isFlagged()) {
                cells[r][c].open();
                cells[r][c].updateButton();
            }
        }
    }
}

void highlightWrongMoves(int row, int col)
{
    cells[row][col].button->setStyleSheet(
        "QPushButton {"
        "    background-color: #EE6666;"
        "    border: 1px solid #2D353D;"
        "    border-radius: 2px;"
        "    font-size: 20px;"
        "}"
    );

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (!cells[r][c].isMine() && cells[r][c].isFlagged()) {
                cells[r][c].button->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #EE6666;"
                    "    border: 1px solid #2D353D;"
                    "    border-radius: 2px;"
                    "    font-size: 20px;"
                    "}"
                );
            }
        }
    }
}

int recursionDepth = 0;
void openCell(int row, int col, QWidget &window)
{
    if (gameOver) {
        return;
    }

    if (recursionDepth == 0) {
        totalClicks++;
        updateStats();
    }

    recursionDepth++;

    QPushButton *restartButton = window.findChild<QPushButton*>();

    Cell &cell = cells[row][col];
    QVector<QPair<int, int>> neighbors = getNeighbors(row, col);


    // аккорд
    if (cell.isOpened() && cell.value >= 1 && cell.value <= 8) {
        int flags = 0;

        for (const auto &n : neighbors) {
            if (cells[n.first][n.second].isFlagged()) {
                flags++;
            }
        }

        if (flags == cell.value) {
            for (const auto &n : neighbors) {
                int nr = n.first;
                int nc = n.second;

                if (cells[nr][nc].isClosed()) {
                    openCell(nr, nc, window);
                }
            }
        }

        recursionDepth--;
        if (recursionDepth == 0) { runSolver(); }
        return;
    }


    // обычное открытие
    if (cell.isOpened() || cell.isFlagged()) {
        recursionDepth--;
        return;
    }

    cell.open();
    cell.updateButton();

    // рекурсивное открытие (клетки 0)
    if (cell.isEmpty()) {
        for (const auto &n : neighbors) {
            int nr = n.first;
            int nc = n.second;

            if (cells[nr][nc].isClosed()) {
                openCell(nr, nc, window);
            }
        }
    }

    // проигрыш
    if (cell.isMine()) {
        gameOver = true;

        if (restartButton) { restartButton->setText("LOSE"); }

        openAllMines();
        highlightWrongMoves(row, col);

        recursionDepth--;
        return;
    }

    // проверка на победу
    if (checkWin()) {
        gameOver = true;

        if (restartButton) { restartButton->setText("WIN"); }

        openAllFlags();

        recursionDepth--;
        return;
    }

    recursionDepth--;
    if (recursionDepth == 0) { runSolver(); }
}

void placeFlag(int row, int col)
{
    if (gameOver && minesLeft == 0) { return; }
    if (cells[row][col].isOpened()) { return; }

    if (!gameWon) {
        totalClicks++;
        updateStats();
    }

    bool wasFlagged = cells[row][col].isFlagged();

    cells[row][col].toggleFlag();
    cells[row][col].updateButton();

    if (wasFlagged) {
        increaseMineCounter();
    } else {
        decreaseMineCounter();
    }
}

void calculate3BV()
{
    bool processed[FIELD_HEIGHT][FIELD_WIDTH];
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            processed[r][c] = false;
        }
    }

    int bv = 0;

    // flood fill (клетки 0)
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].value == 0 && !processed[r][c] && !cells[r][c].isMine()) {
                bv++;

                // BFS очередь
                QVector<QPair<int, int>> queue;
                queue.append(qMakePair(r, c));
                processed[r][c] = true;

                while (!queue.isEmpty()) {
                    QPair<int, int> current = queue.takeFirst();

                    int cr = current.first;
                    int cc = current.second;

                    QVector<QPair<int, int>> neighbors = getNeighbors(cr, cc);

                    for (const auto &n : neighbors) {
                        int nr = n.first;
                        int nc = n.second;

                        if (processed[nr][nc]) { continue; }
                        if (cells[nr][nc].isMine()) { continue; }

                        if (cells[nr][nc].value == 0) {
                            queue.append(qMakePair(nr, nc));
                        }

                        processed[nr][nc] = true;
                    }
                }
            }
        }
    }

    // считаем одиночные клетки
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (!cells[r][c].isMine() && cells[r][c].value > 0 && !processed[r][c]) {
                bv++;
            }
        }
    }

    board3BV = bv;

    if (bvLabel) {
        bvLabel->setText("3BV: " + QString::number(board3BV));
    }
}

void updateUI()
{
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            cells[r][c].updateButton();
        }
    }
}

void increaseMineCounter()
{
    minesLeft++;
    if (mineCounterLabel) {
        mineCounterLabel->setText(QString("%1").arg(minesLeft, 3, 10, QChar('0')));
    }
}

void decreaseMineCounter()
{
    minesLeft--;
    if (mineCounterLabel) {
        mineCounterLabel->setText(QString("%1").arg(minesLeft, 3, 10, QChar('0')));
    }
}

void updateStats()
{
    if (clicksCounterLabel) {
        clicksCounterLabel->setText("Clicks: " + QString::number(totalClicks));
    }

    if (efficiencyLabel) {
        if (totalClicks > 0 && board3BV > 0) {
            double efficiency = (double)board3BV / totalClicks * 100.0;
            int rounded = qRound(efficiency);

            efficiencyLabel->setText("Efficiency: " + QString::number(rounded) + "%");
        } else {
            efficiencyLabel->setText("Efficiency: 0%");
        }
    }
}
