#pragma once

#include "AnswerPack.h"

#include <random>
#include <string>

class Magic8Ball
{
public:
    Magic8Ball();
    std::string Shake();

private:
    AnswerPack answerPack;
    std::mt19937 engine;
};
