#include "queen.hh"

Queen::Queen(ChessColor col) : ChessPiece(col, QUEEN, "queen"){}

set<Coord> Queen::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;

    // Make a temporary rook, since queen has all rook's moves
    Rook temp_rook(get_color());
    temp_rook.set_position(get_position());
    moves.merge(temp_rook.get_allowed_moves(board));

    // Make a temporary bishop, since queen has all bishop's moves
    Bishop temp_bishop(get_color());
    temp_bishop.set_position(get_position());
    moves.merge(temp_bishop.get_allowed_moves(board));

    return moves;
}
