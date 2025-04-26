#include "queen.hh"

Queen::Queen(ChessColor col) : ChessPiece(col, QUEEN, "queen"){}

set<Coord> Queen::get_allowed_moves(const ChessBoard &board) const
{
    return {};
}
