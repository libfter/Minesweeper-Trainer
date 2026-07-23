#include <cell.h>

bool Cell::isMine() const { return value == -1; }
bool Cell::isEmpty() const { return value == 0; }

bool Cell::isClosed() const { return state == 0; }
bool Cell::isOpened() const { return state == 1; }
bool Cell::isFlagged() const { return state == 2; }

void Cell::close() { state = 0; }
void Cell::open() { state = 1; }
void Cell::toggleFlag() {
    if (state == 0) { state = 2; }
    else if (state == 2) { state = 0; }
}

void Cell::updateButton() {
    if (!button) return;

    if (state == 0) {  // закрыта
        if (isLogicalMine) {
            button->setText("100");
            button->setStyleSheet(
                "QPushButton {"
                "    background-color: #FF4444;"
                "    border: 3px solid #FF0000;"
                "    border-radius: 2px;"
                "    font-size: 16px;"
                "    color: white;"
                "}"
            );
            return;
        }

        if (isLogicalSafe) {
            button->setText("0");
            button->setStyleSheet(
                "QPushButton {"
                "    background-color: #44FF44;"
                "    border: 3px solid #00CC00;"
                "    border-radius: 2px;"
                "    font-size: 16px;"
                "    color: #006600;"
                "}"
            );
            return;
        }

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
