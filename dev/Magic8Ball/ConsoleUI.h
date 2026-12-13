#pragma once

#include "Magic8Ball.h"

class ConsoleUI
{
public:
    void Run();

private:
    enum class SetupResult { Begin, Back, InputEnded };

    Magic8Ball ball;

    std::size_t ReadChoice(std::size_t optionCount) const;
    SetupResult SetUpQuestioning();
    bool AskQuestions();
    bool CreatePack();
    bool EditPacks();
    bool AddAnswer(std::size_t packIndex);
    bool ReplaceAnswer(std::size_t packIndex);
    bool AddToActivePack();
    void PrintPack(std::size_t packIndex, std::size_t menuNumber) const;
    void PrintAllPacks(); //this will be used in the refactoring of shared code between editPacks and setUpQuestioning
};
