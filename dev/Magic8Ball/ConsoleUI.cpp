#include "ConsoleUI.h"

#include <iostream>
#include <sstream>
#include <string>
#include <fstream>

namespace
{
    const char* whitespace = " \t\r\n\f\v";

    std::string Trim(const std::string& input)
    {
        const auto first = input.find_first_not_of(whitespace);
        if (first == std::string::npos)
            return {};

        return input.substr(first, input.find_last_not_of(whitespace) - first + 1);
    }

    bool ReadRequiredLine(const char* prompt, std::string& value)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, value))
            return false;

        value = Trim(value);
        return true;
    }
}

std::size_t ConsoleUI::ReadChoice(std::size_t optionCount) const
{
    std::string line;
    while (true)
    {
        std::cout << "Choose an option: ";
        if (!std::getline(std::cin, line))
            return 0;

        // Read the entire trimmed line. This supports pack choices above 9
        // without accepting inputs such as 2x or 1 2.
        const std::string choiceText = Trim(line);

        //the following block replaces my previous way of checking user validation and taking input to better match the needs of milestone 3.

        std::size_t used = 0; // Starts the character count at zero.
        
        try //tries taking the input in choice text and updating the vallue of choice
        {
            int choice = std::stoi(choiceText, &used);// Converts the number and records where it stopped.

            if (used == choiceText.size() && choice > 0 && choice <= optionCount) //if the number is equle to the choice entered, and in range, return the number to use it
            {
                return choice;
            }
        } 

        catch (...) //catches invalid inputs and informs the user that they need options 1-4
        { 
           //use the error choice below

        } 
        std::cout << "\nInvalid choice. Enter 1-" << optionCount << ".\n";
       
    }
}

void ConsoleUI::PrintPack(std::size_t packIndex, std::size_t menuNumber) const
{
    const AnswerPack& pack = ball.PackAt(packIndex);
    std::cout << menuNumber << ". " << pack.Name()
              << (pack.IsActive() ? " [on]" : " [off]")
              << " (" << pack.Count() << (pack.Count() == 1 ? " answer)\n" : " answers)\n");
}

void ConsoleUI::PrintAllPacks()// Replaces the duplicate list loops in Edit Packs and Ask Setup. Prints every pack in order.
{
    for (std::size_t index = 0; index < ball.PackCount(); ++index)
        PrintPack(index, index + 1);
}

// Pack numbers toggle on/off immediately; Back does not undo those changes.
// Begin returns to the caller only when at least one active pack has an answer.
ConsoleUI::SetupResult ConsoleUI::SetUpQuestioning()
{
    while (true)
    {
        std::cout << "\nAsk setup - choose active packs\n"
                  << "Select a pack number to toggle it. Changes apply immediately.\n";

        PrintAllPacks(); // Shares Edit Packs' list; Ask Setup still handles toggling.

        const auto begin = ball.PackCount() + 1;
        const auto back = begin + 1;
        std::cout << begin << ". Begin questioning\n" << back << ". Back\n";

        const auto choice = ReadChoice(back);
        if (choice == 0)
            return SetupResult::InputEnded;
        if (choice == back)
            return SetupResult::Back;
        if (choice == begin)
        {
            if (ball.ActiveAnswerCount() != 0)
                return SetupResult::Begin;

            std::cout << "No answers available. Turn on a pack with answers, or go back "
                      << "and use Edit packs to add one.\n";
        }
        else
            ball.TogglePack(choice - 1);
    }
}

// The outer loop reads questions; the inner loop handles what happens after an answer.
// True returns control to the main menu. False ends the program.
bool ConsoleUI::AskQuestions()
{
    while (true)
    {
        if (ball.ActiveAnswerCount() == 0)
        {
            const auto setup = SetUpQuestioning();
            if (setup != SetupResult::Begin)
                return setup != SetupResult::InputEnded;
        }

        std::string question;
        if (!ReadRequiredLine("\nAsk a question: ", question))
            return false;
        if (question.empty())
        {
            std::cout << "Please type a question.\n";
            continue;
        }

        std::string answer;
        if (!ball.TryShake(answer))
            continue;

        std::cout << "Magic 8 Ball: " << answer << '\n';
        bool askAgain = false;
        while (!askAgain)
        {
            std::cout
                << "\nChoose Your Destiny:\n"

                << "\n1. Ask another question\n"
                   
                << "2. Switch active packs\n"
                   
                << "3. Add an answer\n"
                    
                << "4. Return to main menu\n"
                    
                << "5. Quit\n";

            switch (ReadChoice(5))
            {
            case 1:
                askAgain = true;
                break;
            case 2:
            {
                const auto setup = SetUpQuestioning();
                if (setup == SetupResult::InputEnded)
                    return false;
                askAgain = setup == SetupResult::Begin;
                break;
            }
            case 3:
                if (!AddToActivePack())
                    return false;
                break;
            case 4:
                return true;
            case 0:
            case 5:
                ball.SavedPacks(); //adding this here so it saves upon quiting in all cases found so far
                return false;
            }
        }
    }
}

bool ConsoleUI::CreatePack()
{
    std::string name;
    if (!ReadRequiredLine("Pack name (blank to cancel): ", name))
        return false;

    if (name.empty())
        std::cout << "No pack created.\n";
    else if (!ball.CreatePack(name))
        std::cout << "That pack name already exists. Choose a different name.\n";
    else
        std::cout << "Created pack: " << name << " [off]. Use Edit packs to add answers.\n";

    return true;
}

bool ConsoleUI::AddAnswer(std::size_t packIndex)
{
    std::string answer;
    if (!ReadRequiredLine("New answer (blank to cancel): ", answer))
        return false;

    if (answer.empty())
        std::cout << "No answer added.\n";
    else if (ball.AddAnswer(packIndex, answer))
        std::cout << "Added answer to " << ball.PackAt(packIndex).Name() << ".\n";

    return true;
}

bool ConsoleUI::ReplaceAnswer(std::size_t packIndex)
{
    const AnswerPack& pack = ball.PackAt(packIndex);
    if (pack.Count() == 0)
    {
        std::cout << "\nNo answers to replace. Add an answer first.\n";
        return true;
    }

    std::cout << "\nSelect an Answer to replace in " << pack.Name()<<"\n"; //displays a prompt to the user instructing them on what to do, whcih should make things clearer
    for (std::size_t index = 0; index < pack.Count(); ++index)
        std::cout << index + 1 << ". " << pack.At(index) << '\n';
    const auto back = pack.Count() + 1;
    std::cout << back << ". Back\n";

    const auto choice = ReadChoice(back);
    if (choice == 0 || choice == back)
        return choice != 0;

    std::string answer;
    if (!ReadRequiredLine("Replacement answer (blank to cancel): ", answer))
        return false;
    if (answer.empty())
        std::cout << "Answer unchanged.\n";
    else if (ball.ReplaceAnswer(packIndex, choice - 1, answer))
        std::cout << "Replaced answer in " << pack.Name() << ".\n";
    return true;
}

// The outer menu chooses a pack. The inner menu edits that pack until Back.
// Packs and their edits exist only for this run.
bool ConsoleUI::EditPacks()
{
    while (true)
    {
        std::cout << "\nEdit packs (this session only) - choose a pack\n";

        PrintAllPacks(); // Shares Ask Setup's list; Edit Packs still handles the choice.

        const auto back = ball.PackCount() + 1;
        std::cout << back << ". Back\n";

        const auto choice = ReadChoice(back);
        if (choice == 0 || choice == back)
            return choice != 0; // Back keeps Run going; closed input stops it.

        const auto packIndex = choice - 1;
        while (true)
        {
            std::cout << "\nEditing " << ball.PackAt(packIndex).Name() << '\n'
                      << "1. Add an answer\n2. Replace an answer\n3. Back\n4. Return to Main Menu\n";
            const auto action = ReadChoice(4);
            if (action == 0)
                return false;
            if (action == 3)
                break; // Back: leave the inner loop and show the pack list.
            if (action == 4) //if 4 is selected, return to menu
                return true; 
            if (!(action == 1 ? AddAnswer(packIndex) : ReplaceAnswer(packIndex)))
                return false;
        }
    }
}

// Store actual pack positions so the filtered menu can map back to the full list.
// The displayed number is not necessarily the pack position plus one.
bool ConsoleUI::AddToActivePack() 
{
    std::vector<std::size_t> activeIndices;
    for (std::size_t index = 0; index < ball.PackCount(); ++index)
    {
        if (ball.PackAt(index).IsActive())
            activeIndices.push_back(index);
    }

    if (activeIndices.empty())
    {
        std::cout << "No active packs. Switch active packs or use Edit packs.\n";
        return true;
    }
    if (activeIndices.size() == 1)
    {
        std::cout << "Add an answer to " << ball.PackAt(activeIndices.front()).Name() << ".\n";
        return AddAnswer(activeIndices.front());
    }

    std::cout << "\nChoose an active pack to receive the answer\n";
    for (std::size_t index = 0; index < activeIndices.size(); ++index)
        PrintPack(activeIndices[index], index + 1);
    const auto back = activeIndices.size() + 1;
    std::cout << back << ". Back\n";
    const auto choice = ReadChoice(back);
    if (choice == 0 || choice == back)
        return choice != 0;
    return AddAnswer(activeIndices[choice - 1]);
}

// Main menu dispatcher. Asking starts at pack setup, then enters the question loop.
// Create and Edit return here unless the input stream closes.
void ConsoleUI::Run()
{
    bool running = true;
    while (running)
    {
        std::cout << "\nMagic 8 Ball - Main menu\n"
                  << "1. Ask a question\n"
                  << "2. Create pack\n"
                  << "3. Edit packs\n"
                  << "4. Quit\n";

        switch (ReadChoice(4))
        {
        case 1:
        {
            const auto setup = SetUpQuestioning();
            if (setup == SetupResult::InputEnded)
                running = false;
            else if (setup == SetupResult::Begin)
                running = AskQuestions();
            break;
        }
        case 2:
            running = CreatePack();
            break;
        case 3:
            running = EditPacks();
            break;
        case 0:
        case 4:
            ball.SavedPacks();
            running = false;
            break;
        }
    }

    std::cout << "Goodbye!\n";
}
