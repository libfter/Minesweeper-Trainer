#include <QApplication> // главный класс приложения
#include <QWidget>      // базовый виджет
#include <QPushButton>  // кнопка
#include <QLabel>       // надпись
#include <QVBoxLayout>  // вертикальное расположение объектов
#include <QMessageBox>  // всплывающее окно


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // создаем окно
    QWidget window;
    window.setWindowTitle("Minesweeper Trainer");
    window.resize(500, 400);

    // вертикальное расположение
    QVBoxLayout *layout = new QVBoxLayout(&window);

    // надпись
    QLabel *label = new QLabel("MSWPRT", &window);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet(
        "font-size: 24px;"
        "color: #4C545C;"
        "font-weight: bold;"
    );
    layout->addWidget(label);

    // кнопка
    QPushButton *button = new QPushButton("Click me!", &window);
    button->setStyleSheet(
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
    QObject::connect(button, &QPushButton::clicked, []() {
        QMessageBox::information(nullptr, " ", "you clicked me!");
    });
    layout->addWidget(button);

    // добавляем пустое место внизу, чтобы кнопка не растягивалась
    layout->addStretch();

    window.show();

    return app.exec();
}
