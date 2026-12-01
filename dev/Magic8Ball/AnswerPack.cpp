#include "AnswerPack.h"

AnswerPack::AnswerPack()
    : answers{
        "It is certain.",
        "Signs point to yes.",
        "Ask again later.",
        "Cannot predict now.",
        "Don't count on it.",
        "My sources say no."
    }
{
}

std::size_t AnswerPack::Count() const
{
    return answers.size();
}

const std::string& AnswerPack::At(std::size_t index) const
{
    return answers.at(index);
}
