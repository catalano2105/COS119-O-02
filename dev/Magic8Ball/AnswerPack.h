#pragma once

#include <cstddef>
#include <string>
#include <vector>

class AnswerPack
{
public:
    AnswerPack();
    std::size_t Count() const;
    const std::string& At(std::size_t index) const;

private:
    std::vector<std::string> answers;
};
