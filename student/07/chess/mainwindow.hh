#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

private:
    const int MARGIN = 40;
    const int SQUARE_SIZE = 80;
    const int BOARD_SIZE = 8 * SQUARE_SIZE;
    const int BUTTON_WIDTH = BOARD_SIZE / 2;
    const int BUTTON_HEIGHT = 40;

    void set_board();
    void set_info_text();
    void set_restart_button();
    void set_quit_button();
};
#endif // MAINWINDOW_HH
