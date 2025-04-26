#include "rook.hh"

Rook::Rook(ChessColor col) : ChessPiece(col, ROOK, "rook"){}

set<Coord> Rook::get_allowed_moves(const ChessBoard &board) const
{
    return {};
}
