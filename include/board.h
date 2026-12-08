#ifndef BOARD_H
#define BOARD_H

#include <QWidget>
#include <QLabel>
#include <cell.h>

// ==========================================================
// КОНСТАНТЫ ИГРЫ
// ==========================================================

constexpr int CELL_SIZE = 40;
constexpr int FIELD_WIDTH = 16;
constexpr int FIELD_HEIGHT = 16;
constexpr int MINES = 40;

// ==========================================================
// УКАЗАТЕЛИ НА UI
// ==========================================================

extern QLabel *mineCounterLabel;
extern QLabel *timerLabel;
extern QLabel *bvLabel;
extern QLabel *clicksCounterLabel;
extern QLabel *efficiencyLabel;

// ==========================================================
// ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ==========================================================

extern bool gameOver;
extern bool gameWon;
extern Cell cells[FIELD_HEIGHT][FIELD_WIDTH];
extern int recursionDepth;
extern int minesLeft;
extern int totalClicks;
extern int board3BV;

// =========================================================
// ФУНКЦИИ РАБОТЫ С ПОЛЕМ
// =========================================================

QVector<QPair<int, int>> getNeighbors(int row, int col);    // возвращает координаты всех соседних клеток для клетки (row, col)
void generationField();                                     // генерирует новое минное поле
void resetGame();                                           // сбрасывает игру в начальное состояние
bool checkWin();                                            // проверяет, открыты ли все клетки без мин
void openAllFlags();                                        // открывает все флаги
void openAllMines();                                        // открывает все мины
void highlightWrongMoves(int row, int col);                 // подсвечивает нажатую мину и неправильные флаги

// =========================================================
// ОСНОВНАЯ ИГРОВАЯ ЛОГИКА
// =========================================================

void openCell(int row, int col, QWidget &window);           // открывает клетку (одиночно, рекурсивно, аккорд) и проверяет на проигрыш/победу
void placeFlag(int row, int col);                           // ставит флаг

// =========================================================
// РАССЧЕТ СТАТИСТИКИ
// =========================================================

void calculate3BV();                                        // рассчет 3BV поля

// =========================================================
// РАБОТА С UI
// =========================================================

void updateUI();                                            // обновляет все кнопки на поле (цвет, текст)
void increaseMineCounter();                                 // увеличивает счетчик мин на 1
void decreaseMineCounter();                                 // уменьшает счетчик мин на 1
void updateStats();                                         // обновляет всю статистику

#endif // BOARD_H
