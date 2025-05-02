#include "mainwindow.hh"
#include <QApplication>

/* Chess
 *
 * Desc:
 *  This program generates a simplified Chess game, that is played through a
 * GUI. The game is handled by the Chess class, which creates a ChessBoard
 * holding pointers to ChessPieces. The ChessPieces have a virtual function for
 * retrieving their allowed moves.
 *  The MainWindow class generates the game and the graphic implementation, and
 * accesses the Chess methods based on clicks by the user. The graphic game
 * board is implemented as a SQUARE_AMOUNT x SQUARE_AMOUNT (8 x 8) grid of
 * square buttons, with button icons representing the chess piece and the
 * square color.
 *  In addition to the game board, the GUI shows an info label telling whose
 * turn it is/who won, a button for restarting the game and a button for
 * quitting the game. A detailed description of how to play the game can be
 * found in the file "instructions.txt".
 *
 * Notes about the program and it's implementation:
 *  I have used ChatGPT to help with explaining parts of the base code as well
 * as understanding and solving errors. However, I have produced all of my code
 * myself.
 */

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
