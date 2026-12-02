#pragma once

#include "Magic8Ball.h"

class ConsoleUI
{
public:
    void Run();

private:
    Magic8Ball ball;

    // 0 means input ended; otherwise the number is a valid option.
    int ReadChoice(int optionCount) const;
    // True returns to the main menu; false exits the application.
    bool AskQuestions();
};
