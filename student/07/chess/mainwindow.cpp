#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    set_board();
    set_info_text();
    set_restart_button();
    set_quit_button();

}

MainWindow::~MainWindow() {}

void MainWindow::set_board()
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
}

void MainWindow::set_info_text()
{
    QLabel* info = new QLabel(this);
    info->setGeometry(MARGIN, MARGIN + BOARD_SIZE + MARGIN, BOARD_SIZE,
                      BUTTON_HEIGHT);
    info->setText("Info");
}

void MainWindow::set_restart_button()
{
    QPushButton* restart = new QPushButton(this);
    restart->setGeometry(MARGIN, MARGIN + BOARD_SIZE + MARGIN + BUTTON_HEIGHT,
                         BUTTON_WIDTH, BUTTON_HEIGHT);
    restart->setText("Restart");
}

void MainWindow::set_quit_button()
{
    QPushButton* quit = new QPushButton(this);
    quit->setGeometry(MARGIN + BUTTON_WIDTH,
                      MARGIN + BOARD_SIZE + MARGIN + BUTTON_HEIGHT,
                      BUTTON_WIDTH, BUTTON_HEIGHT);
    quit->setText("Quit");

    connect(quit, &QPushButton::clicked, this, &QMainWindow::close);
}
