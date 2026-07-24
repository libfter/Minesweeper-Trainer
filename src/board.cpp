#include <board.h>
#include <solver.h>
#include <cstdlib>
#include <ctime>
#include <QDebug>


Cell cells[FIELD_HEIGHT][FIELD_WIDTH];
bool gameOver = false;


void generationField()
{
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            cells[row][col].value = 0;
            cells[row][col].state = 0;
            cells[row][col].probability = 0.0;
            cells[row][col].isLogicalMine = false;
            cells[row][col].isLogicalSafe = false;
        }
    }

    int placed = 0;
    while (placed < MINES) {
        int row = rand() % FIELD_HEIGHT;
        int col = rand() % FIELD_WIDTH;

        if (!cells[row][col].isMine()) {
            cells[row][col].value = -1;
            placed++;


            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) { continue; }

                    int nr = row + dr;
                    int nc = col + dc;

                    if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                        if (!cells[nr][nc].isMine()) {
                            cells[nr][nc].value++;
                        }
                    }
                }
            }
        }
    }

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            cells[r][c].updateButton();
        }
    }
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

int recursionDepth = 0;
void openCell(int row, int col, QWidget &window)
{
    // qDebug() << "r -" << recursionDepth;

    recursionDepth++;

    QPushButton *restartButton = window.findChild<QPushButton*>();

    if (gameOver) {
        recursionDepth--;
        return;
    }

    Cell &cell = cells[row][col];

    // аккорд
    if (cell.isOpened() && cell.value >= 1 && cell.value <= 8) {
        int flags = 0;
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) { continue; }

                int nr = row + dr;
                int nc = col + dc;

                if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                    if (cells[nr][nc].isFlagged()) {
                        flags++;
                    }
                }
            }
        }

        if (flags == cell.value) {
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) { continue; }

                    int nr = row + dr;
                    int nc = col + dc;

                    if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                        if (cells[nr][nc].isClosed()) {
                            openCell(nr, nc, window);
                        }
                    }
                }
            }
        }

        recursionDepth--;

        if (recursionDepth == 0) {
            findLogicalSolutions();
        }

        return;
    }


    // обычное открытие
    if (cell.isOpened() || cell.isFlagged()) {
        recursionDepth--;
        return;
    }

    cell.open();
    cell.updateButton();

    // проигрыш
    if (cell.isMine()) { // TODO: вынести открытие всех мин в отдельную функцию
        gameOver = true;

        for (int r = 0; r < FIELD_HEIGHT; r++) {
            for (int c = 0; c < FIELD_WIDTH; c++) {
                if (cells[r][c].isMine() && !cells[r][c].isFlagged()) {
                    cells[r][c].open();
                    cells[r][c].updateButton();
                }

                if ((r == row && c == col) || (!cells[r][c].isMine() && cells[r][c].isFlagged())) {
                    cells[r][c].button->setStyleSheet(
                        "QPushButton {"
                        "    background-color: #EE6666;"
                        "    border: 1px solid #2D353D;"
                        "    border-radius: 2px;"
                        "    font-size: 20px;"
                        "}"
                    );
                } else {
                    cells[r][c].updateButton();
                }
            }
        }

        if (restartButton) {
            restartButton->setText("💀");
        }

        recursionDepth--;
        return;
    }

    // рекурсивное открытие (клетки 0)
    if (cell.isEmpty()) {
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {

                int nr = row + dr;
                int nc = col + dc;

                if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                    if (cells[nr][nc].isClosed()) {
                        openCell(nr, nc, window);
                    }
                }
            }
        }
    }

    // проверка на победу
    if (checkWin()) { // TODO: вынести открытие всех флагов в отдельную функцию
        gameOver = true;

        if (restartButton) {
            restartButton->setText("😎");
        }

        for (int r = 0; r < FIELD_HEIGHT; r++) {
            for (int c = 0; c < FIELD_WIDTH; c++) {
                if (cells[r][c].isMine() && !cells[r][c].isFlagged()) {
                    cells[r][c].toggleFlag();
                    cells[r][c].updateButton();
                }
            }
        }
    }

    recursionDepth--;

    if (recursionDepth == 0) {
        findLogicalSolutions();
    }
}
