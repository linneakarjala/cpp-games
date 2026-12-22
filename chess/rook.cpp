#include "rook.hh"

Rook::Rook(ChessColor col) : ChessPiece(col, ROOK, "rook"){}

set<Coord> Rook::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    auto [row, col] = get_position();

    check_column(board, row, col, moves);
    check_row(board, row, col, moves);

    return moves;
}

bool Rook::check_move(const ChessBoard &board, const Coord &dest,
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

void Rook::check_column(const ChessBoard &board, int row, int col,
                        set<Coord> &moves) const
{
    Coord dest;
    int i = 1;
    // Check squares above
    while (true)
    {
        dest = {row - i, col};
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
    // Check squares below
    while (true)
    {
        dest = {row + i, col};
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

void Rook::check_row(const ChessBoard &board, int row, int col,
                     set<Coord> &moves) const
{
    Coord dest;
    int i = 1;
    // Check squares to the left
    while (true)
    {
        dest = {row, col - i};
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
    // Check squares to the right
    while (true)
    {
        dest = {row, col + i};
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

