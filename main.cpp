//QT5
#include <QApplication> // главный класс приложения
#include <QWidget>      // базовый виджет
#include <QPushButton>  // кнопка
#include <QLabel>       // надпись
#include <QVBoxLayout>  // вертикальное расположение объектов
#include <QHBoxLayout>  // горизонтальное расположение объектов
#include <QGridLayout>  // расположение объектов сеткой
//
#include <cstdlib>
#include <ctime>


const int CELL_SIZE = 40;
const int FIELD_WIDTH = 9;
const int FIELD_HEIGHT = 9;
const int MINES = 10;


const int WINDOW_WIDTH = FIELD_WIDTH * CELL_SIZE + CELL_SIZE;
const int WINDOW_HEIGHT = FIELD_HEIGHT * CELL_SIZE + CELL_SIZE * 2;


bool gameOver = false;


struct Cell {
    int value = 0;  // числа 0-8, -1 это мина
    int state = 0;  // 0 - закрыта, 1 - открыта, 2 - флаг
    double probability = 0.0;
    QPushButton *button = nullptr;

    bool isMine() const { return value == -1; }
    bool isEmpty() const { return value == 0; }

    bool isClosed() const { return state == 0; }
    bool isOpened() const { return state == 1; }
    bool isFlagged() const { return state == 2; }

    void close() { state = 0; }
    void open() { state = 1; }
    void flag() { state = 2; }

    void toggleFlag() {
        if (state == 0) { state = 2; }
        else if (state == 2) { state = 0; }
    }

    void updateButton() {
        if (!button) return;

        if (state == 0) {  // закрыта
            if (probability > 0.01) {
                int percent = (int)(probability * 100);

                QString color;
                if (probability < 0.1) { color = "#00FF00"; }
                else if (probability < 0.3) { color = "#FFFF00"; }
                else if (probability < 0.6) { color = "#FFA500"; }
                else { color = "#FF0000"; }

                button->setText(QString::number(percent));
                button->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #2C3E50;"
                    "    border: 2px solid #5D6D7E;"
                    "    border-radius: 2px;"
                    "    font-size: 11px;"
                    "    font-weight: bold;"
                    "    color: " + color + ";"
                    "}"
                    "QPushButton:hover {"
                    "    background-color: #34495E;"
                    "}"
                );

            } else {
                button->setText("");
                button->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #7F8C8D;"
                    "    border: 1px solid #5D6D7E;"
                    "    border-radius: 2px;"
                    "}"
                    "QPushButton:hover {"
                    "    background-color: #95A5A6;"
                    "}"
                );
            }
        }
        else if (state == 1) {  // открыта
            if (value == -1) {  // мина
                button->setText("M");
                button->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #384048;"
                    "    border: 1px solid #2D353D;"
                    "    border-radius: 2px;"
                    "    font-size: 20px;"
                    "}"
                );
            }
            else if (value == 0) {  // пусто
                button->setText("");
                button->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #384048;"
                    "    border: 1px solid #2D353D;"
                    "    border-radius: 2px;"
                    "}"
                );
            }
            else {  // цифра 1-8
                QString color;
                switch(value) {
                    case 1: color = "#7CC7FF"; break;
                    case 2: color = "#66C266"; break;
                    case 3: color = "#FF7788"; break;
                    case 4: color = "#EE88FF"; break;
                    case 5: color = "#DDAA22"; break;
                    case 6: color = "#66CCCC"; break;
                    case 7: color = "#999999"; break;
                    case 8: color = "#D0D8E0"; break;
                }
                button->setText(QString::number(value));
                button->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #384048;"
                    "    border: 1px solid #2D353D;"
                    "    border-radius: 2px;"
                    "    font-family: 'Courier New', monospace;"
                    "    font-weight: bold;"
                    "    font-size: 18px;"
                    "    color: " + color + ";"
                    "}"
                );
            }
        }
        else if (state == 2) {  // флаг
            button->setText("F");
            button->setStyleSheet(
                "QPushButton {"
                "    background-color: #4C545C;"
                "    border: 1px solid #3A4047;"
                "    border-radius: 2px;"
                "    font-size: 20px;"
                "}"
            );
        }
    }
};

struct Constraint {
    int row, col;
    int remainingMines;
    QVector<QPair<int, int>> neighbors;
};


Cell cells[FIELD_HEIGHT][FIELD_WIDTH];

// РАССЧЕТ ВЕРОЯТНОСТЕЙ МИН ПО МЕТОДУ МОНТЕ-КАРЛО
// сбор ограничений
QVector<Constraint> collectConstraints()
{
    QVector<Constraint> constraints;

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (!cells[r][c].isOpened() || cells[r][c].value == 0) { continue; }

            int flags = 0;
            QVector<QPair<int, int>> neighbors;

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < FIELD_HEIGHT && nc >= 0 && nc < FIELD_WIDTH) {
                        if (cells[nr][nc].isFlagged()) { flags++; }
                        if (cells[nr][nc].isClosed()) { neighbors.append(qMakePair(nr, nc)); }
                    }
                }
            }

            int remaining = cells[r][c].value - flags;

            if (remaining > 0 && !neighbors.isEmpty()) {
                Constraint constraint;

                constraint.row = r;
                constraint.col = c;
                constraint.remainingMines = remaining;
                constraint.neighbors = neighbors;

                constraints.append(constraint);
            }
        }
    }

    return constraints;
}

// одна симуляция
bool runOneSimulation(QVector<QPair<int, int>> &closedCells, int remainingMines, QVector<Constraint> &constraints, QVector<bool> &isMine)
{
    int n = closedCells.size();
    isMine = QVector<bool>(n, false);

    // применяем ограничения
    for (const auto &constraint : constraints) {
        int minesInNeighbors = 0;
        QVector<int> neighborIndices;

        for (const auto &neighbor : constraint.neighbors) {
            for (int i = 0; i < n; i++) {
                if (closedCells[i].first == neighbor.first && closedCells[i].second == neighbor.second) {
                    neighborIndices.append(i);
                    if (isMine[i]) { minesInNeighbors++; }
                    break;
                }
            }
        }

        if (minesInNeighbors > constraint.remainingMines) {
            return false;
        }

        if (minesInNeighbors == constraint.remainingMines) {
            for (int idx : neighborIndices) {
                isMine[idx] = false;
            }
        }
    }

    // расставляем мины случайно
    QVector<int> freeIndices;
    int minesPlaced = 0;

    for (int i = 0; i < n; i++) {
        if (isMine[i]) { minesPlaced++; }
        else { freeIndices.append(i); }
    }

    int remainingToPlace = remainingMines - minesPlaced;

    if (remainingToPlace < 0 || remainingToPlace > freeIndices.size()) {
        return false;
    }

    for (int i = 0; i < freeIndices.size(); i++) {
        int j = rand() % freeIndices.size();
        int temp = freeIndices[i];
        freeIndices[i] = freeIndices[j];
        freeIndices[j] = temp;
    }

    for (int i = 0; i < remainingToPlace; i++) {
        isMine[freeIndices[i]] = true;
    }

    // проверяем все ограничения
    for (const auto &constraint : constraints) {
        int minesInNeighbors = 0;

        for (const auto &neighbor : constraint.neighbors) {
            for (int i = 0; i < n; i++) {
                if (closedCells[i].first == neighbor.first && closedCells[i].second == neighbor.second) {
                    if (isMine[i]) minesInNeighbors++;
                    break;
                }
            }
        }

        if (minesInNeighbors != constraint.remainingMines) {
            return false;
        }
    }

    return true;
}

// расчет вероятностей
void calculateProbabilities(int simulations = 100000)
{
    // собираем данные
    QVector<QPair<int, int>> closedCells;
    int remainingMines = MINES;

    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            if (cells[r][c].isClosed()) {
                closedCells.append(qMakePair(r, c));
            }
            if (cells[r][c].isFlagged()) {
                remainingMines--;
            }
        }
    }

    int n = closedCells.size();
    if (n == 0) { return; }

    QVector<Constraint> constraints = collectConstraints();

    if (constraints.isEmpty()) {
        double prob = (double)remainingMines / n;

        for (int i = 0; i < n; i++) {
            int r = closedCells[i].first;
            int c = closedCells[i].second;

            cells[r][c].probability = prob;
        }

        return;
    }

    // запускаем симуляции
    QVector<int> mineHits(n, 0); // сколько раз каждая клетка была миной
    int validSimulations = 0;

    for (int sim = 0; sim < simulations; sim++) {
        QVector<bool> isMine;

        if (runOneSimulation(closedCells, remainingMines, constraints, isMine)) {
            validSimulations++;

            for (int i = 0; i < n; i++) {
                if (isMine[i]) {
                    mineHits[i]++;
                }
            }
        }
    }

    // считаем вероятности
    if (validSimulations > 0) {
        for (int i = 0; i < n; i++) {
            int r = closedCells[i].first;
            int c = closedCells[i].second;

            cells[r][c].probability = (double)mineHits[i] / validSimulations;
        }
    } else {
        double prob = (double)remainingMines / n;

        for (int i = 0; i < n; i++) {
            int r = closedCells[i].first;
            int c = closedCells[i].second;

            cells[r][c].probability = prob;
        }
    }
}

void generationField()
{
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            cells[row][col].value = 0;
            cells[row][col].state = 0;
            cells[row][col].probability = 0.0;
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

    calculateProbabilities();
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

void openCell(int row, int col, QWidget &window)
{
    QPushButton *restartButton = window.findChild<QPushButton*>();

    if (gameOver) { return; }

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
        return;
    }


    // обычное открытие
    if (cell.isOpened() || cell.isFlagged()) { return; }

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

    calculateProbabilities();
    for (int r = 0; r < FIELD_HEIGHT; r++) {
        for (int c = 0; c < FIELD_WIDTH; c++) {
            cells[r][c].updateButton();
        }
    }
}


int main(int argc, char *argv[])
{
    srand(time(nullptr));

    QApplication app(argc, argv);

    generationField();


    // окно
    QWidget window;
    window.setWindowTitle("Minesweeper Trainer");
    window.resize(WINDOW_WIDTH, WINDOW_HEIGHT);
    window.setStyleSheet("background-color: #2C3E50;");


    // вертикальное расположение
    QVBoxLayout *mainLayout = new QVBoxLayout(&window);


    // кнопка рестарта
    QPushButton *restartButton = new QPushButton("🙂", &window);
    restartButton->setFixedSize(60, 60);
    restartButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #4C545C;"
        "    color: white;"
        "    font-size: 32px;"
        "    border: 2px solid #3A4047;"
        "    border-radius: 10px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5A646E;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #3A4047;"
        "}"
    );

    QHBoxLayout *centerLayout = new QHBoxLayout();
    centerLayout->addStretch();
    centerLayout->addWidget(restartButton);
    centerLayout->addStretch();

    mainLayout->addLayout(centerLayout);

    QObject::connect(restartButton, &QPushButton::clicked, [restartButton, &window]() {
        gameOver = false;
        restartButton->setText("🙂");
        generationField();

        for (int row = 0; row < FIELD_HEIGHT; row++) {
            for (int col = 0; col < FIELD_WIDTH; col++) {
                cells[row][col].updateButton();
            }
        }
    });


    // минное поле
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(2);

    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            QPushButton *cell = new QPushButton("", &window);
            cell->setFixedSize(CELL_SIZE, CELL_SIZE);

            cells[row][col].button = cell;

            cells[row][col].updateButton();

            QObject::connect(cell, &QPushButton::clicked, [row, col, &window]() {
                    openCell(row, col, window);
            });

            cell->setContextMenuPolicy(Qt::CustomContextMenu);
            QObject::connect(cell, &QPushButton::customContextMenuRequested, [row, col]() {
                if (cells[row][col].isClosed() || cells[row][col].isFlagged()) {
                    cells[row][col].toggleFlag();
                    cells[row][col].updateButton();
                }
            });

            grid->addWidget(cell, row, col);
        }
    }

    mainLayout->addLayout(grid);


    window.show();

    return app.exec();
}
