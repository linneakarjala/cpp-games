#include "mainwindow.hh"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
    colored_squares_({}), active_piece_(nullptr), active_square_(NULL_COORD)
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

void MainWindow::handle_square_clicks()
{
    if (game_->get_game_state() == IN_PROGRESS)
    {
        // Find coordinate of clicked square
        Coord square = find_sender_coord(sender());

        // Retrieve piece from given coordinate
        shared_ptr<ChessPiece> piece = gameboard_.get_piece_at(square);

        // If no piece is active
        if (active_piece_ == nullptr)
        {
            handle_no_active_piece(piece, square);
        }

        // If there is an active piece
        else
        {
            handle_active_piece(piece, square);
        }
    }
}

void MainWindow::restart_game()
{
    game_->start_game();
    gameboard_ = game_->get_board();
    set_board();
    update_info_text();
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
            // this connection is here only now for testing purposes
            connect(square, &QPushButton::clicked, this,
                    &MainWindow::handle_square_clicks);
        }
        gui_board_.push_back(row);
    }
}

void MainWindow::set_info_text()
{
    info_ = new QLabel(this);
    info_->setGeometry(MARGIN, MARGIN + BOARD_SIZE + MARGIN, BOARD_SIZE,
                      BUTTON_HEIGHT);
    info_->setText("White's turn");
}

void MainWindow::set_restart_button()
{
    QPushButton* restart = new QPushButton(this);
    restart->setGeometry(MARGIN, MARGIN + BOARD_SIZE + MARGIN + BUTTON_HEIGHT,
                         BUTTON_WIDTH, BUTTON_HEIGHT);
    restart->setText("Restart");
    connect(restart, &QPushButton::clicked, this, &MainWindow::restart_game);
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

Coord MainWindow::find_sender_coord(QObject *square)
{
    // Loop through board until correct button object is found
    for (int i = 0; i < SQUARE_AMOUNT; i++)
    {
        for (int j = 0; j < SQUARE_AMOUNT; j++)
        {
            if (gui_board_.at(i).at(j) == square)
            {
                return {i, j};
            }
        }
    }
    // Method will never actually reach this point, sender will be found inside
    // board
    return NULL_COORD;
}

void MainWindow::handle_no_active_piece(shared_ptr<ChessPiece> piece, Coord square)
{
    // Check that a piece of correct color was clicked
    if (piece != nullptr)
    {
        ChessColor color = piece->get_color();

        if (color == game_->get_current_turn())
        {
            show_allowed_moves(piece);
            // Set given square and piece as active
            active_piece_ = piece;
            active_square_ = square;
        }
    }
}

void MainWindow::handle_active_piece(shared_ptr<ChessPiece> piece, Coord square)
{
    // If clicked empty square or opponent's piece
    if (piece == nullptr || piece->get_color() !=
                                game_->get_current_turn())
    {
        try_move(square);
        inactivate_piece();
    }
    // If clicked another one of own pieces
    else
    {
        inactivate_piece();
        show_allowed_moves(piece);
        // Set given square and piece as active
        active_piece_ = piece;
        active_square_ = square;
    }
}

void MainWindow::show_allowed_moves(shared_ptr<ChessPiece> piece)
{
    // Retrieve allowed squares for piece to move
    set<Coord> allowed_moves = piece->get_allowed_moves(gameboard_);

    // Add green outline to all those squares
    for (Coord coord : allowed_moves)
    {
        int r = coord.row;
        int c = coord.col;

        QPushButton* &allowed_square = gui_board_.at(r).at(c);
        allowed_square->setIconSize(QSize(SQUARE_SIZE - 8, SQUARE_SIZE - 8));
        allowed_square->setStyleSheet("border: 4px solid green");
        colored_squares_.push_back(coord);
    }
}

void MainWindow::try_move(Coord dest)
{
    if (game_->make_move(active_piece_, dest))
    {
        // Update gameboard
        gameboard_ = game_->get_board();

        // Update images of start and destination square
        set_image(active_square_.row, active_square_.col);
        set_image(dest.row, dest.col);

        update_info_text();
    }
}

void MainWindow::update_info_text()
{
    GameState state = game_->get_game_state();
    QString info;

    if (state == IN_PROGRESS)
    {
        info = game_->get_current_turn() == WHITE ? "White's turn" :
                           "Black's turn";
    }
    else
    {
        info = state == WHITE_WIN ? "White won!" : "Black won!";
    }

    info_->setText(info);
}

void MainWindow::inactivate_piece()
{
    // Remove green outlines of colored squares
    for (Coord colored : colored_squares_)
    {
        set_image(colored.row, colored.col);
    }

    // Empty colored squares -vector
    colored_squares_.clear();

    // Inactivate active piece and square
    active_piece_ = nullptr;
    active_square_ = NULL_COORD;
}
