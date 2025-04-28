#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // Setting the squares as buttons
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            QPushButton* square = new QPushButton(this);
            square->setGeometry(MARGIN + j * SQUARE_SIZE,
                                MARGIN + i * SQUARE_SIZE, SQUARE_SIZE,
                                SQUARE_SIZE);
        }
    }

    // Setting the info text
    QLabel* info = new QLabel(this);
    info->setGeometry(MARGIN, MARGIN + BOARD_SIZE + MARGIN, BOARD_SIZE,
                        BUTTON_HEIGHT);
    info->setText("Info");

    // Setting restart button
    QPushButton* restart = new QPushButton(this);
    restart->setGeometry(MARGIN, MARGIN + BOARD_SIZE + MARGIN + BUTTON_HEIGHT,
                            BUTTON_WIDTH, BUTTON_HEIGHT);
    restart->setText("Restart");

    // Setting quit button
    QPushButton* quit = new QPushButton(this);
    quit->setGeometry(MARGIN + BUTTON_WIDTH,
                      MARGIN + BOARD_SIZE + MARGIN + BUTTON_HEIGHT,
                      BUTTON_WIDTH, BUTTON_HEIGHT);
    quit->setText("Quit");
}

MainWindow::~MainWindow() {}
