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
