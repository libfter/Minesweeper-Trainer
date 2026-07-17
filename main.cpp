#include <QApplication> // главный класс приложения
#include <QWidget>      // базовый виджет
#include <QPushButton>  // кнопка
#include <QLabel>       // надпись
#include <QVBoxLayout>  // вертикальное расположение объектов
#include <QGridLayout>  // расположение объектов сеткой
#include <QMessageBox>  // всплывающее окно

const int CELL_SIZE = 40;
const int FIELD_WIDTH = 16;
const int FIELD_HEIGHT = 16;
const int MINES = 40;

const int WINDOW_WIDTH = FIELD_WIDTH * CELL_SIZE + CELL_SIZE;
const int WINDOW_HEIGHT = FIELD_HEIGHT * CELL_SIZE + CELL_SIZE * 2;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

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

            QObject::connect(cell, &QPushButton::clicked, [cell]() {
                int row = cell->property("row").toInt();
                int col = cell->property("col").toInt();

                cell->setStyleSheet(
                    "QPushButton {"
                    "    background-color: #D5D8DC;"
                    "    border: 1px solid #AAB7B8;"
                    "    border-radius: 2px;"
                    "}"
                );

                printf("нажата клетка (%d, %d)\n", row + 1, col + 1);
            });

            grid->addWidget(cell, row, col);
        }
    }

    mainLayout->addLayout(grid);

    window.show();

    return app.exec();
}
