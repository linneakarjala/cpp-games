#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QDebug>
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QPixmap>
#include <vector>
#include "chess.hh"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handle_square_clicks();
    void restart_game();

private:    
    const int SQUARE_AMOUNT = 8;
    const int MARGIN = 40;
    const int SQUARE_SIZE = 80;
    const int BOARD_SIZE = SQUARE_AMOUNT * SQUARE_SIZE;
    const int BUTTON_WIDTH = BOARD_SIZE / 2;
    const int BUTTON_HEIGHT = 40;

    Chess* game_;
    ChessBoard gameboard_;
    vector<vector<QPushButton*>> gui_board_;
    QLabel* info_;

    vector<Coord> colored_squares_;
    shared_ptr<ChessPiece> active_piece_;
    Coord active_square_;

    // Adds 8 * 8 square buttons to GUI
    void make_board();

    // Adds info label below board
    void set_info_text();

    void set_restart_button();
    void set_quit_button();

    // Sets image to square on given coordinate. The correct piece is retrieved
    // from the chessboard, and background color is calculated from coordinate.
    void set_image(int row, int col);

    // Returns the correct image based on background color and piece
    QPixmap get_pixmap(std::string bg, shared_ptr<ChessPiece> piece);

    // Sets correct images to all squares on board
    void set_board();

    // Returns coordinate of clicked square on gui board
    Coord find_sender_coord(QObject* square);

    // Handles game logic when no piece is active
    void handle_no_active_piece(shared_ptr<ChessPiece> piece, Coord square);

    // Handles game logic when a piece is active
    void handle_active_piece(shared_ptr<ChessPiece> piece, Coord square);

    // Adds green outlines to squares where clicked piece can be moved.
    void show_allowed_moves(shared_ptr<ChessPiece> piece);

    // Moves active piece to given destination if possible
    void try_move(Coord dest);

    void inactivate_piece();

    void update_info_text();
};
#endif // MAINWINDOW_HH
