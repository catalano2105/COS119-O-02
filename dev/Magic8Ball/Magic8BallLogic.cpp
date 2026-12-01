#include "Magic8Ball.h"

Magic8Ball::Magic8Ball()
    : engine(std::random_device{}())
{
}

std::string Magic8Ball::Shake()
{
    // The last valid index is one less than the number of answers.
    std::uniform_int_distribution<std::size_t> pick(0, answerPack.Count() - 1);
    return answerPack.At(pick(engine));
}
