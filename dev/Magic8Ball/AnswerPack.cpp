#include "AnswerPack.h"

AnswerPack::AnswerPack()
    : name("Default"), answers{
        "It is certain.",
        "Signs point to yes.",
        "Ask again later.",
        "Cannot predict now.",
        "Don't count on it.",
        "My sources say no."
    }, active(true)
{
}

AnswerPack::AnswerPack(const std::string& packName)
    : name(packName)
{
}

const std::string& AnswerPack::Name() const
{
    return name;
}

std::size_t AnswerPack::Count() const
{
    return answers.size();
}

const std::string& AnswerPack::At(std::size_t index) const
{
    return answers.at(index);
}

void AnswerPack::AddAnswer(const std::string& answer)
{
    answers.push_back(answer);
}

void AnswerPack::ReplaceAnswer(std::size_t index, const std::string& answer)
{
    answers.at(index) = answer;
}

bool AnswerPack::IsActive() const
{
    return active;
}

void AnswerPack::ToggleActive()
{
    active = !active;
}
