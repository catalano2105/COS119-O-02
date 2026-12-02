#include "ConsoleUI.h"

#include <iostream>
#include <string>

namespace
{
    const char* whitespace = " \t\r\n\f\v";
}

int ConsoleUI::ReadChoice(int optionCount) const
{
    std::string line;
    while (true)
    {
        std::cout << "Choose an option: ";
        if (!std::getline(std::cin, line))
            return 0;

        const auto first = line.find_first_not_of(whitespace);
        const auto last = line.find_last_not_of(whitespace);
        if (first != std::string::npos && first == last &&
            line[first] >= '1' && line[first] <= '0' + optionCount)
        {
            return line[first] - '0';
        }

        std::cout << "Invalid choice. Enter 1-" << optionCount << ".\n";
    }
}

bool ConsoleUI::AskQuestions()
{
    while (true)
    {
        std::string question;
        std::cout << "\nAsk a question: ";
        if (!std::getline(std::cin, question))
            return false;

        if (question.find_first_not_of(whitespace) == std::string::npos)
        {
            std::cout << "Please type a question.\n";
            continue;
        }

        std::cout << "Magic 8 Ball: " << ball.Shake() << "\n\n"
                  << "1. Ask another question\n"
                  << "2. Return to main menu\n"
                  << "3. Quit\n";

        const int choice = ReadChoice(3);
        if (choice == 2)
            return true;

        if (choice == 0 || choice == 3)
            return false;
    }
}

void ConsoleUI::Run()
{
    bool running = true;
    while (running)
    {
        std::cout << "\nMagic 8 Ball - Main menu\n"
                  << "1. Ask a question\n"
                  << "2. Create or edit answer packs (coming later)\n"
                  << "3. Switch answer pack (coming later)\n"
                  << "4. Quit\n";

        switch (ReadChoice(4))
        {
        case 1:
            running = AskQuestions();
            break;
        case 2:
            std::cout << "Custom answer packs aren't available yet.\n";
            break;
        case 3:
            std::cout << "The default pack is the only one available.\n";
            break;
        case 0:
        case 4:
            running = false;
            break;
        }
    }

    std::cout << "Goodbye!\n";
}
