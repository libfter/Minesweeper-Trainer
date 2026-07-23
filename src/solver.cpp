#include <solver.h>
#include <board.h>


void findLogicalSolutions()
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

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            cells[r][c].updateButton();
        }
    }
}
