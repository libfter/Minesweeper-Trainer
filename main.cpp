//QT5
#include <QApplication> // главный класс приложения
#include <QWidget>      // базовый виджет
#include <QPushButton>  // кнопка
#include <QLabel>       // надпись
#include <QVBoxLayout>  // вертикальное расположение объектов
#include <QGridLayout>  // расположение объектов сеткой
#include <QMessageBox>  // всплывающее окно
//
#include <cstdlib>
#include <ctime>


const int CELL_SIZE = 40;
const int FIELD_WIDTH = 9;
const int FIELD_HEIGHT = 9;
const int MINES = 10;


const int WINDOW_WIDTH = FIELD_WIDTH * CELL_SIZE + CELL_SIZE;
const int WINDOW_HEIGHT = FIELD_HEIGHT * CELL_SIZE + CELL_SIZE * 2;


struct Cell {
    int value = 0;  // числа 0-8, -1 это мина
    int state = 0;  // 0 - закрыта, 1 - открыта, 2 - флаг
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
        if (!button) { return; }

        if (state == 0) {
            button->setText("");
        }
        else if (state == 1) {
            if (value == -1) {
                button->setText("B");
            }
            else if (value == 0) {
                button->setText("");
            }
            else {
                button->setText(QString::number(value));
            }
        }
        else if (state == 2) {
            button->setText("F");
        }
    }
};


Cell cells[FIELD_HEIGHT][FIELD_WIDTH];


void generationField()
{
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            cells[row][col].value = 0;
            cells[row][col].state = 0;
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
}


void openCell(int row, int col, QWidget &window)
{
    if (row < 0 || row >= FIELD_HEIGHT || col < 0 || col >= FIELD_WIDTH) { return; }

    Cell &cell = cells[row][col];

    if (cell.isOpened() || cell.isFlagged()) { return; }

    cell.open();
    cell.updateButton();

    if (cell.isMine()) {
        // TODO добавить обработку проигрыша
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
}


int main(int argc, char *argv[])
{
    srand(time(nullptr));

    QApplication app(argc, argv);

    generationField();

    // создаем окно
    QWidget window;
    window.setWindowTitle("Minesweeper Trainer");
    window.resize(WINDOW_WIDTH, WINDOW_HEIGHT);
    window.setStyleSheet("background-color: #2C3E50;");

    // вертикальное расположение
    QVBoxLayout *mainLayout = new QVBoxLayout(&window);

    // надпись
    QLabel *label = new QLabel("Minesweeper Trainer", &window);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet(
        "font-size: 24px;"
        "color: #4C545C;"
        "font-weight: bold;"
    );
    mainLayout->addWidget(label);


    // минное поле
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(2);

    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            QPushButton *cell = new QPushButton("", &window);
            cell->setFixedSize(CELL_SIZE, CELL_SIZE);
            cell->setStyleSheet(
                "QPushButton {"
                "    background-color: #4CAF50;"
                "    color: white;"
                "    font-size: 16px;"
                "    padding: 10px;"
                "    border-radius: 5px;"
                "}"
                "QPushButton:hover {"
                "    background-color: #45a049;"
                "}"
            );

            cell->setProperty("row", row);
            cell->setProperty("col", col);
            cells[row][col].button = cell;

            QObject::connect(cell, &QPushButton::clicked, [row, col, &window]() {
                if (cells[row][col].isClosed()) {
                    openCell(row, col, window);
                }
            });

            grid->addWidget(cell, row, col);
        }
    }

    mainLayout->addLayout(grid);

    window.show();

    return app.exec();
}
