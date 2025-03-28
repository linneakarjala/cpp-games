#ifndef BUTTON_H
#define BUTTON_H
#include <iostream>

class Button
{
public:
    // Constructor. Gives the button the symbol given as a parameter.
    Button(const char& symbol);

    // Destructor
    virtual ~Button();

    // Prints the symbol of the button (and a space after).
    void print();

    // Return button's symbol
    char getSymbol();

private:
    // Symbol to be printed on the board
    char symbol_;
};

#endif // BUTTON_H
