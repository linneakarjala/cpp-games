#include "king.hh"

King::King(ChessColor col) : ChessPiece(col, KING, "king"){}

set<Coord> King::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    Coord dest;

    auto [row, col] = get_position();

    // Check squares on row above, own row and row below
    for (int i = -1; i <= 1; i++)
    {
        // Check squares on left column, own column and right column
        for (int j = -1; j <= 1; j++)
        {
            dest = {row + i, col + j};
            // Add the move, if the square is in bounds, it's empty or there is
            // an enemy piece
            if (board.coord_in_bounds(dest))
            {
                shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
                if (piece == nullptr || piece->get_color() != get_color())
                {
                    moves.insert(dest);
                }
            }
        }
    }

    return moves;
}
