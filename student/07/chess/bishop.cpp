#include "bishop.hh"

Bishop::Bishop(ChessColor col) : ChessPiece(col, BISHOP, "bishop"){}

set<Coord> Bishop::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    auto [row, col] = get_position();

    check_diagonals_above(board, row, col, moves);
    check_diagonals_below(board, row, col, moves);

    return moves;
}

bool Bishop::check_move(const ChessBoard &board, const Coord &dest,
                        set<Coord> &moves) const
{
    // Add the move, if the square is in bounds, it's empty or there is an
    // enemy piece
    if (board.coord_in_bounds(dest))
    {
        shared_ptr<ChessPiece> piece = board.get_piece_at(dest);
        if (piece == nullptr || piece->get_color() != get_color())
        {
            moves.insert(dest);
            return true;
        }
    }
    return false;
}

void Bishop::check_diagonals_above(const ChessBoard &board, int row, int col,
                                   set<Coord> &moves) const
{
    Coord dest;
    int i = 1;
    // Check diagonal to the left
    while (true)
    {
        dest = {row - i, col - i};
        if (check_move(board, dest, moves) &&
            board.get_piece_at(dest) == nullptr)
        {
            i++;
        }
        else
        {
            break;
        }
    }

    i = 1;
    // Check diagonal to the right
    while (true)
    {
        dest = {row - i, col + i};
        if (check_move(board, dest, moves) &&
            board.get_piece_at(dest) == nullptr)
        {
            i++;
        }
        else
        {
            break;
        }
    }
}

void Bishop::check_diagonals_below(const ChessBoard &board, int row, int col,
                                   set<Coord> &moves) const
{
    Coord dest;
    int i = 1;
    // Check diagonal to the left
    while (true)
    {
        dest = {row + i, col - i};
        if (check_move(board, dest, moves) &&
            board.get_piece_at(dest) == nullptr)
        {
            i++;
        }
        else
        {
            break;
        }
    }

    i = 1;
    // Check diagonal to the right
    while (true)
    {
        dest = {row + i, col + i};
        if (check_move(board, dest, moves) &&
            board.get_piece_at(dest) == nullptr)
        {
            i++;
        }
        else
        {
            break;
        }
    }
}
