//QT5
#include <QApplication> // главный класс приложения
#include <QWidget>      // базовый виджет
#include <QPushButton>  // кнопка
#include <QVBoxLayout>  // вертикальное расположение объектов
#include <QHBoxLayout>  // горизонтальное расположение объектов
#include <QGridLayout>  // расположение объектов сеткой
//
#include <cstdlib>
#include <ctime>
#include <cmath>
//
#include <cell.h>
#include <board.h>
#include <solver.h>


const int WINDOW_WIDTH = FIELD_WIDTH * CELL_SIZE + CELL_SIZE;
const int WINDOW_HEIGHT = FIELD_HEIGHT * CELL_SIZE + CELL_SIZE * 2;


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
