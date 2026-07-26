#include <board.h>
#include <solver.h>
#include <cstdlib>
#include <ctime>
#include <QDebug>


Cell cells[FIELD_HEIGHT][FIELD_WIDTH];
bool gameOver = false;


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

    generationField();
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
    return true;
}

void openAllFlags()
{
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].isMine() && !cells[r][c].isFlagged()) {
                cells[r][c].toggleFlag();
                cells[r][c].updateButton();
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

        if (restartButton) { restartButton->setText("💀"); }

        openAllMines();
        highlightWrongMoves(row, col);

        recursionDepth--;
        return;
    }

    // проверка на победу
    if (checkWin()) {
        gameOver = true;

        if (restartButton) { restartButton->setText("😎"); }

        openAllFlags();

        recursionDepth--;
        return;
    }

    recursionDepth--;
    if (recursionDepth == 0) { runSolver(); }
}

void updateUI()
{
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            cells[r][c].updateButton();
        }
    }
}
