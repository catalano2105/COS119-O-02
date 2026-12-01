#include "Magic8Ball.h"

#include <iostream>

int main()
{
    Magic8Ball ball;
    // Temporary check: print one answer before the player menu is added.
    std::cout << ball.Shake() << '\n';
    return 0;
}
