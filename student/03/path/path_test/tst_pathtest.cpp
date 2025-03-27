#include <QtTest>
#include "../gameboard.hh"
#include "../button.hh"

class tst_pathtest : public QObject
{
    Q_OBJECT

public:
    tst_pathtest();
    ~tst_pathtest();

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void valid_move();
    void invalid_move();

private:
    // Board to try tests on
    GameBoard testBoard_;
    // Board to compare to
    GameBoard correctBoard_;
};

tst_pathtest::tst_pathtest() {}

tst_pathtest::~tst_pathtest() {}

void tst_pathtest::initTestCase() {}

void tst_pathtest::cleanupTestCase() {}

void tst_pathtest::init()
{
    testBoard_ = GameBoard();

    correctBoard_ = GameBoard();

    testBoard_.initialFill();
    correctBoard_.initialFill();
}

void tst_pathtest::valid_move()
{
    // Start and destination for move
    Location start = {1, 0};
    Location destination = {2, 2};

    bool move_succeeded = testBoard_.move(start, destination);

    // Access the boards in vector form
    std::vector<std::vector<std::shared_ptr<Button>>> test_board =
        testBoard_.getBoard();
    std::vector<std::vector<std::shared_ptr<Button>>> correct_board =
        correctBoard_.getBoard();

    // Save pointers to green and empty buttons
    std::shared_ptr<Button> green_button = correct_board.at(0).at(0);
    std::shared_ptr<Button> empty_hole = correct_board.at(1).at(1);

    // Update correct board to how it should look after move
    correct_board.at(0).at(1) = empty_hole;
    correct_board.at(2).at(2) = green_button;

    std::cout << "Test board after move:" << std::endl;
    testBoard_.print();

    // Compare all spots on test board to correct board
    for (unsigned int row = 0; row < ROWS - 1; row++)
    {
        for (unsigned int column = 0; column < COLUMNS; column++)
        {
            QVERIFY2(test_board.at(row).at(column)->getSymbol() ==
                     correct_board.at(row).at(column)->getSymbol(),
                     "Test board is incorrect");
        }
    }

    QVERIFY2(move_succeeded == true,
             "Method move returns false when it should return true");
}

void tst_pathtest::invalid_move()
{
    // Start and destination for move
    Location start = {0, 0};
    Location destination = {2, 2};

    bool move_succeeded = testBoard_.move(start, destination);

    // Access the boards in vector form
    std::vector<std::vector<std::shared_ptr<Button>>> test_board =
        testBoard_.getBoard();
    std::vector<std::vector<std::shared_ptr<Button>>> correct_board =
        correctBoard_.getBoard();

    std::cout << "Test board after move:" << std::endl;
    testBoard_.print();

    // Compare all spots on test board to correct board
    for (unsigned int row = 0; row < ROWS - 1; row++)
    {
        for (unsigned int column = 0; column < COLUMNS; column++)
        {
            QVERIFY2(test_board.at(row).at(column)->getSymbol() ==
                         correct_board.at(row).at(column)->getSymbol(),
                     "Test board is incorrect");
        }
    }

    QVERIFY2(move_succeeded == false,
             "Method move returns true when it should return false");
}

QTEST_APPLESS_MAIN(tst_pathtest)

#include "tst_pathtest.moc"
