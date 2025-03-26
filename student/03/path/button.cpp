#include "button.hh"

Button::Button(const char &symbol) : symbol_(symbol)
{
}

Button::~Button()
{
}

void Button::print()
{
    std::cout << symbol_ << " ";
}
