#include "gameboard.hh"

GameBoard::GameBoard()
{
    // Make rows with all spaces. These are not actually buttons, but the
    // program will treat all locations on board as buttons.
    std::shared_ptr<Button> new_button = std::make_shared<Button>
        (Button(NOT_USABLE));
    std::vector<std::shared_ptr<Button>> board_row;
    for (unsigned int column = 0; column < COLUMNS; column++)
    {
        std::shared_ptr<Button> to_add = new_button;
        board_row.push_back(to_add);
    }

    // Fill board with created space-rows
    for (unsigned int row = 0; row < ROWS; row++)
    {
        board_.push_back(board_row);
    }
}


GameBoard::~GameBoard()
{
}



void GameBoard::initialFill()
{
    // Add green buttons to top row
    std::shared_ptr<Button> green_button = std::make_shared<Button>
        (Button(GREEN));
    for (std::shared_ptr<Button>& top_row_button : board_.at(0))
    {
        top_row_button = green_button;
    }

    // Add red buttons to bottom row
    std::shared_ptr<Button> red_button = std::make_shared<Button>
        (Button(RED));
    for (std::shared_ptr<Button>& bottom_row_button : board_.at(ROWS - 1))
    {
        bottom_row_button = red_button;
    }

    // Add empty holes
    std::shared_ptr<Button> empty_hole = std::make_shared<Button>
        (Button(EMPTY_HOLE));
    for (int row = 1; row < 4; row++)
    {
        board_.at(row).at(1) = empty_hole;
    }
    board_.at(2).at(2) = empty_hole;
}

void GameBoard::print() const
{
    std::cout << "===============" << std::endl;
    std::cout << "|   | 1 2 3 4 |" << std::endl;
    std::cout << "---------------" << std::endl;

    for (unsigned int row = 0; row < ROWS; row++)
    {
        std::cout << "| " << row + 1 << " | ";

        for (unsigned int column = 0; column < COLUMNS; column++)
        {
            board_.at(row).at(column)->print();
        }

        std::cout << "|" << std::endl;
    }

    std::cout << "===============" << std::endl;
}

bool GameBoard::isGameOver() const
{
    // Check that top row is all red
    for (std::shared_ptr<Button> top_row_button : board_.at(0))
    {
        if (top_row_button->getSymbol() != RED)
        {
            return false;
        }
    }

    // Check that bottom row is all green
    for (std::shared_ptr<Button> bottom_row_button : board_.at(ROWS - 1))
    {
        if (bottom_row_button->getSymbol() != GREEN)
        {
            return false;
        }
    }

    return true;
}

bool GameBoard::isValidLocations(const Location &start,
                                 const Location &destination) const
{
    // Check that all locations are inside board
    if ((start.x < 0) || (start.x > 3) || (start.y < 0) || start.y > 4)
    {
        return false;
    }
    else if ((destination.x < 0) || (destination.x > 3) || (destination.y < 0)
             || destination.y > 4)
    {
        return false;
    }
    // Check that start location has a button
    else if ((board_.at(start.y).at(start.x)->getSymbol() != GREEN) &&
             board_.at(start.y).at(start.x)->getSymbol() != RED)
    {
        return false;
    }
    // Check that destination location is an empty hole
    else if (board_.at(destination.y).at(destination.x)->getSymbol()
             != EMPTY_HOLE)
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool GameBoard::move(const Location &start, const Location &destination)
{
    std::shared_ptr<Button> moving_button = board_.at(start.y).at(start.x);
    std::shared_ptr<Button> empty_hole =
        board_.at(destination.y).at(destination.x);

    // Copy locations to update during moving process
    Location new_start = start;
    Location next_dest;

    // If start and destination are on different rows
    if (new_start.y != destination.y)
    {
        // If start is not in vector's column 1 (where it can move vertically)
        if (new_start.x != 1)
        {
            next_dest = {1, new_start.y};
            // Move to column 1
            if (move_horizontal(new_start, next_dest))
            {
                new_start.x = 1;
            }
            else
            {
                return false;
            }
        }

        next_dest = {1, destination.y};
        // Move to destination row
        if (move_vertical(new_start, next_dest))
        {
            new_start.y = destination.y;
        }
        else
        {
            return false;
        }
    }
    // If not already in destination
    if (new_start.x != destination.x)
    {
        // Move to destination
        if (not move_horizontal(new_start, destination))
        {
            return false;
        }
    }
    // Update gameboard
    board_.at(destination.y).at(destination.x) = moving_button;
    board_.at(start.y).at(start.x) = empty_hole;
    return true;
}

bool GameBoard::move_vertical(const Location &start, const Location &destination)
{
    // If start is above destination
    if (start.y < destination.y)
    {
        for (int i = start.y + 1; i <= destination.y; i++)
        {
            if (board_.at(i).at(start.x)->getSymbol() != EMPTY_HOLE)
            {
                return false;
            }
        }
    }
    // If start is below destination
    else
    {
        for (int i = start.y - 1; i >= destination.y; i--)
        {
            if (board_.at(i).at(start.x)->getSymbol() != EMPTY_HOLE)
            {
                return false;
            }
        }
    }

    return true;
}

bool GameBoard::move_horizontal(const Location &start, const Location &destination)
{
    // If start is on left side of destination
    if (start.x < destination.x)
    {
        for (int i = start.x + 1; i <= destination.x; i++)
        {
            if (board_.at(start.y).at(i)->getSymbol() != EMPTY_HOLE)
            {
                return false;
            }
        }
    }
    // If start is on right side of destination
    else
    {
        for (int i = start.x - 1; i >= destination.x; i--)
        {
            if (board_.at(start.y).at(i)->getSymbol() != EMPTY_HOLE)
            {
                return false;
            }
        }
    }

    return true;
}

std::vector<std::vector<std::shared_ptr<Button> > > GameBoard::getBoard()
{
    return board_;
}
