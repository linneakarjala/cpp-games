#include "bishop.hh"

Bishop::Bishop(ChessColor col) : ChessPiece(col, BISHOP, "bishop"){}

set<Coord> Bishop::get_allowed_moves(const ChessBoard &board) const
{
    return {};
}
