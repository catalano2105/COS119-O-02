#include "Magic8Ball.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

namespace
{
    std::string NameKey(std::string name)
    {
        std::transform(name.begin(), name.end(), name.begin(),
            [](unsigned char letter) { return static_cast<char>(std::tolower(letter)); });
        return name;
    }
}

Magic8Ball::Magic8Ball()
    : packs{ AnswerPack{} }, engine(std::random_device{}())
{
    std::ifstream readSavedPack("savedPacks.txt"); //opens file for reading
    std::string loadedName; //creates string called loadName

    while (std::getline(readSavedPack, loadedName)) //checks that loaded name is not empty
    { 
        std::string activeText, countText;
        if (!std::getline(readSavedPack, activeText) || !std::getline(readSavedPack, countText))
        {
            return;
        }

        
        std::istringstream countStream(countText);

        int answerCount = 0;
        char extra;
        if (!(countStream >> answerCount) || answerCount < 0 || (countStream >> extra))
        {
            return;
        }

        if (loadedName.empty() || (activeText != "0" && activeText != "1"))
            return;

        AnswerPack loadedPack(loadedName);
        if (activeText == "1")
            loadedPack.ToggleActive();

        for (int j = 0; j < answerCount; ++j)
        {
            std::string answer;
            if (!std::getline(readSavedPack, answer))
                return;
            loadedPack.AddAnswer(answer);
        }
        packs.push_back(loadedPack);
        

    }
   
}

std::size_t Magic8Ball::PackCount() const
{
    return packs.size();
}

const AnswerPack& Magic8Ball::PackAt(std::size_t index) const
{
    return packs.at(index);
}

bool Magic8Ball::CreatePack(const std::string& name)
{
    const auto requestedName = NameKey(name);
    for (const AnswerPack& pack : packs)
    {
        if (NameKey(pack.Name()) == requestedName)
            return false;
    }
     
    packs.emplace_back(name);
    return true;
}

bool Magic8Ball::SavedPacks() const
{ 
    if (packs.size() > 1) //checks if there are packs to save
    {
        std::ofstream savedPackFile("savedPacks.txt"); //opens the file called savedPacks to save packs to
        if (!savedPackFile) //checks if there it failed to open for writing, if so return bool as false and do not save packs
            return false; 
        for (std::size_t i = 1; i < packs.size(); ++i) //for the size of packs, save each pack name and start a new line
        {
            savedPackFile << packs[i].Name() << '\n';
            savedPackFile << packs[i].IsActive() << '\n'; //runs the function to check and disply if the pack is active
            savedPackFile << packs[i].Count() << '\n'; //runs the function on packs index to find out how many answers it has to be written
            for (std::size_t j = 0; j < packs[i].Count(); ++j) //starting at index zero, this loop iterates using j, and goes through each answer based on the pack indexes count
            {
                savedPackFile << packs[i].At(j) << '\n'; //itterates through each answer of a given pack writing its answer at the place j is indicating to the save file
            }
        }
        savedPackFile.close(); //closes save file
        return savedPackFile.good();
    }
    return true;
}

bool Magic8Ball::AddAnswer(std::size_t packIndex, const std::string& answer)
{
    if (packIndex >= packs.size() || answer.empty())
        return false;
    packs[packIndex].AddAnswer(answer);
    return true;
}

bool Magic8Ball::ReplaceAnswer(std::size_t packIndex, std::size_t answerIndex, const std::string& answer)
{
    if (packIndex >= packs.size() || answerIndex >= packs[packIndex].Count() || answer.empty())
        return false;
    packs[packIndex].ReplaceAnswer(answerIndex, answer);
    return true;
}

void Magic8Ball::TogglePack(std::size_t index)
{
    if (index < packs.size())
        packs[index].ToggleActive();
}

// Count answers, not packs. An enabled pack with no answers contributes zero.
std::size_t Magic8Ball::ActiveAnswerCount() const
{
    std::size_t count = 0;
    for (const AnswerPack& pack : packs)
    {
        if (pack.IsActive())
            count += pack.Count();
    }
    return count;
}

// Pick an answer as though the enabled packs formed one long list.
// Each answer has an equal chance, even when pack sizes differ.
// On success, write to the caller's answer string and return true.
bool Magic8Ball::TryShake(std::string& answer)
{
    const auto count = ActiveAnswerCount();
    if (count == 0)
        return false;

    // Draw one index over all enabled answers, not one index per pack.
    std::uniform_int_distribution<std::size_t> pick(0, count - 1);
    auto index = pick(engine);
    for (const AnswerPack& pack : packs)
    {
        if (!pack.IsActive())
            continue;
        if (index < pack.Count())
        {
            answer = pack.At(index);
            return true;
        }
        // Skip this pack and make the index relative to the remaining packs.
        index -= pack.Count();
    }
    return false;
}
