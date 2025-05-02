#ifndef BISHOP_HH
#define BISHOP_HH

#include "chesspiece.hh"

/**
 * @brief The Bishop class
 * The bishop moves diagonally, through any number of unoccupied squares
 * until it meets an edge or another piece, which it can capture if it is an enemy piece.
 */
class Bishop : public ChessPiece
{
public:
    Bishop(ChessColor col);
    virtual ~Bishop() = default;

    virtual set<Coord> get_allowed_moves(ChessBoard const& board)
        const override;

private:
    // If possible, adds square to allowed moves set and returns true.
    // Else returns false.
    bool check_move(const ChessBoard &board, const Coord &dest,
                    set<Coord> &moves) const;

    // Adds all allowed squares above piece to moves set
    void check_diagonals_above(const ChessBoard &board, int row, int col,
                               set<Coord> &moves) const;

    // Adds all allowed squares below piece to moves set
    void check_diagonals_below(const ChessBoard &board, int row, int col,
                               set<Coord> &moves) const;
};

#endif // BISHOP_HH
