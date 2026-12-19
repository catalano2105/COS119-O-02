#pragma once

#include "AnswerPack.h"

#include <random>

class Magic8Ball
{
public:
    Magic8Ball();
    std::size_t PackCount() const;
    const AnswerPack& PackAt(std::size_t index) const;
    bool CreatePack(const std::string& name);
    bool AddAnswer(std::size_t packIndex, const std::string& answer);
    bool ReplaceAnswer(std::size_t packIndex, std::size_t answerIndex, const std::string& answer);
    void TogglePack(std::size_t index);
    std::size_t ActiveAnswerCount() const;
    bool TryShake(std::string& answer);
    bool SavedPacks() const; //creates a function to check if a save occured correctlly

private:
    std::vector<AnswerPack> packs;
    std::mt19937 engine;
};
