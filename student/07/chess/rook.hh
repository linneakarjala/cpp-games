#ifndef ROOK_HH
#define ROOK_HH

#include "chesspiece.hh"

/**
 * @brief The Rook class
 * The rook moves horizontally or vertically, through any number of unoccupied squares
 * until it meets an edge or another piece, which it can capture if it is an enemy piece.
 */
class Rook : public ChessPiece
{
public:
    Rook(ChessColor col);
    virtual ~Rook() = default;

    virtual set<Coord> get_allowed_moves(ChessBoard const& board)
        const override;

private:
    // If possible, adds square to allowed moves set and returns true.
    // Else returns false.
    bool check_move(const ChessBoard &board, const Coord &dest,
                    set<Coord> &moves) const;

    // Adds all allowed squares from same column to moves set
    void check_column(const ChessBoard &board, int row, int col,
                      set<Coord> &moves) const;

    // Adds all allowed squares from same row to set
    void check_row(const ChessBoard &board, int row, int col,
                   set<Coord> &moves) const;
};

#endif // ROOK_HH
