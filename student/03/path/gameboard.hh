#ifndef GAMEBOARD_HH
#define GAMEBOARD_HH
#include "button.hh"
#include <memory>
#include <vector>

// Gameboard size
const unsigned int ROWS = 5;
const unsigned int COLUMNS = 4;

// Constant characters in board
const char GREEN = 'G';
const char RED = 'R';
const char EMPTY_HOLE = 'o';
const char NOT_USABLE = ' ';

// Location struct is mostly copied from the example in the assignment
struct Location
{
    int x;
    int y;
    bool operator==(const Location& rhs) const
    {
        return x == rhs.x and y == rhs.y;
    }
    bool operator<(const Location& rhs) const
    {
        return (x < rhs.x) or (x == rhs.x and y < rhs.y);
    }
};

class GameBoard
{
public:
    // Constructor. Creates a 4 * 5 sized board full of spaces.
    GameBoard();

    // Destructor
    virtual ~GameBoard();

    // Fill the gameboard initially: green buttons on top row, red buttons on
    // bottom row and empty holes in the middle.
    void initialFill();

    // Print the gameboard.
    void print() const;

    // Return true, if the game is over, i.e. if all red buttons are on the
    // top row and all green buttons are on the bottom row.
    bool isGameOver() const;

    // Check the validity of given locations. To be valid, a location must be
    // inside the gameboard, it must not be an unused location, and the start
    // must have a button, and the destination must not have a button.
    // (Implicitly also check that p1 and p2 are not the same points.)
    // Returns true, if both the given locations are valid.
    bool isValidLocations(const Location& start,
                          const Location& destination) const;

    // If possible, move a button from the start location to the destination
    // one. A move may consists of horizontal and vertical steps.
    // Return true, if move is possible, i.e. if there is a path between
    // the given locations.
    bool move(const Location& start, const Location& destination);

    // Return the board in vector form
    std::vector<std::vector<std::shared_ptr<Button>>> getBoard();

private:
    // The actual board
    std::vector<std::vector<std::shared_ptr<Button>>> board_;

    // Check that there are only empty holes on the vertical line from start
    // to destination location. Return false if there are other buttons.
    bool move_vertical(const Location& start, const Location& destination);

    // Check that there are only empty holes on the horizontal line from start
    // to destination location. Return false if there are other buttons.
    bool move_horizontal(const Location& start, const Location& destination);

};

#endif // GAMEBOARD_HH
