#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    make_board();
    set_info_text();
    set_restart_button();
    set_quit_button();

    game_ = new Chess();
    game_->start_game();
    gameboard_ = game_->get_board();

    set_board();
}

MainWindow::~MainWindow()
{
    delete game_;
}

void MainWindow::make_board()
{
    // Setting the squares as buttons
    for (int i = 0; i < SQUARE_AMOUNT; i++)
    {
        std::vector<QPushButton*> row;
        for (int j = 0; j < SQUARE_AMOUNT; j++)
        {
            QPushButton* square = new QPushButton(this);
            square->setGeometry(MARGIN + j * SQUARE_SIZE,
                                MARGIN + i * SQUARE_SIZE, SQUARE_SIZE,
                                SQUARE_SIZE);

            row.push_back(square);
        }
        gui_board_.push_back(row);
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

void MainWindow::set_image(int row, int col)
{
    // Calculate background color from coordinate
    // bl = black, wt = white
    std::string bg;
    if ((row + col) % 2 == 0)
    {
        bg = "bl";
    }
    else
    {
        bg = "wt";
    }

    // Retrieve correct piece from chessboard
    shared_ptr<ChessPiece> piece = gameboard_.get_piece_at(row, col);

    // Get correct image
    QPixmap image = get_pixmap(bg, piece);

    // Set image to correct square
    QPushButton* square = gui_board_.at(row).at(col);
    square->setIcon(image);
    square->setIconSize(square->size());
}

QPixmap MainWindow::get_pixmap(string bg, shared_ptr<ChessPiece> piece)
{
    std::string PREFIX = ":/pieces/";
    std::string SUFFIX = ".png";
    std::string filename;

    if (piece == nullptr)
    {
        filename = PREFIX + "empty-" + bg + SUFFIX;
    }
    else
    {
        std::string name = piece->get_name();
        std::string color = piece->get_color() == WHITE ? "wt" : "bl";

        filename = PREFIX + color + "-" + name + "-on-" + bg;
    }
    // Converting image (png) to a pixmap
    QPixmap image(QString::fromStdString(filename));

    return image;
}

void MainWindow::set_board()
{
    for (int i = 0; i < SQUARE_AMOUNT; i++)
    {
        for (int j = 0; j < SQUARE_AMOUNT; j++)
        {
            set_image(i, j);
        }
    }
}
