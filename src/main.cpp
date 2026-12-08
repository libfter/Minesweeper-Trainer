//QT5
#include <QApplication> // главный класс приложения
#include <QWidget>      // базовый виджет
#include <QPushButton>  // кнопка
#include <QVBoxLayout>  // вертикальное расположение объектов
#include <QHBoxLayout>  // горизонтальное расположение объектов
#include <QGridLayout>  // расположение объектов сеткой
#include <QLabel>       // надписи
//
#include <cstdlib>
#include <ctime>
//
#include <cell.h>
#include <board.h>
#include <solver.h>


int main(int argc, char *argv[])
{
    srand(time(nullptr));

    QApplication app(argc, argv);

    generationField();

    // окно
    QWidget window;
    window.setWindowTitle("Minesweeper Trainer");
    window.setStyleSheet("background-color: #181A1B;");

    // вертикальное расположение
    QVBoxLayout *mainLayout = new QVBoxLayout(&window);

    // счетчик мин
    QLabel *mineCounterLabel = new QLabel("000", &window);
    mineCounterLabel->setStyleSheet(
        "color: #FF0000;"
        "font-size: 32px;"
        "font-weight: bold;"
        "font-family: 'Courier New', monospace;"
        "background-color: black;"
        "padding: 4px 8px;"
        "border: 2px solid #3A4047;"
        "border-radius: 4px;"
        "qproperty-alignment: AlignCenter;"
    );
    mineCounterLabel->setFixedSize(80, 60);
    ::mineCounterLabel = mineCounterLabel;

    minesLeft = MINES;
    mineCounterLabel->setText(QString("%1").arg(minesLeft, 3, 10, QChar('0')));

    // кнопка рестарта
    QPushButton *restartButton = new QPushButton("🙂", &window);
    restartButton->setFixedSize(60, 60);
    restartButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #4C545C;"
        "    color: white;"
        "    font-weight: bold;"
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

    // таймер
    QLabel *timerLabel = new QLabel("000", &window);
    timerLabel->setStyleSheet(
        "color: #FF0000;"
        "font-size: 32px;"
        "font-weight: bold;"
        "font-family: 'Courier New', monospace;"
        "background-color: black;"
        "padding: 4px 8px;"
        "border: 2px solid #3A4047;"
        "border-radius: 4px;"
        "qproperty-alignment: AlignCenter;"
    );
    timerLabel->setFixedSize(80, 60);
    timerLabel = timerLabel;

    QHBoxLayout *topPanel = new QHBoxLayout();

    topPanel->addWidget(mineCounterLabel);
    topPanel->addStretch();
    topPanel->addWidget(restartButton);
    topPanel->addStretch();
    topPanel->addWidget(timerLabel);

    mainLayout->addLayout(topPanel);

    QObject::connect(restartButton, &QPushButton::clicked, [restartButton]() {
        restartButton->setText("IDLE");
        resetGame();
    });

    // минное поле
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(0);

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
                placeFlag(row, col);
            });

            grid->addWidget(cell, row, col);
        }
    }

    mainLayout->addLayout(grid);

    // статистика
    QFrame *statsFrame = new QFrame(&window);
    statsFrame->setFixedHeight(75);
    statsFrame->setStyleSheet(
        "QFrame {"
        "    background-color: #4C545C;"
        "    border-radius: 4px;"
        "}"
    );

    QVBoxLayout *statsLayout = new QVBoxLayout(statsFrame);
    statsLayout->setSpacing(0);
    statsLayout->setContentsMargins(0, 0, 0, 0);

    QString labelStyle =
    "color: white;"
    "font-size: 16px;"
    "font-weight: bold;"
    "padding-left: 8px;";

    QLabel *bvLabel = new QLabel("3BV: 0", &window);
    bvLabel->setStyleSheet(labelStyle);
    ::bvLabel = bvLabel;

    QLabel *clicksCounterLabel = new QLabel("Clicks: 0", &window);
    clicksCounterLabel->setStyleSheet(labelStyle);
    ::clicksCounterLabel = clicksCounterLabel;

    QLabel *efficiencyLabel = new QLabel("Efficiency: 0%", &window);
    efficiencyLabel->setStyleSheet(labelStyle);
    ::efficiencyLabel = efficiencyLabel;

    statsLayout->addWidget(bvLabel);
    statsLayout->addWidget(clicksCounterLabel);
    statsLayout->addWidget(efficiencyLabel);

    mainLayout->addWidget(statsFrame);


    calculate3BV();


    window.show();

    return app.exec();
}
