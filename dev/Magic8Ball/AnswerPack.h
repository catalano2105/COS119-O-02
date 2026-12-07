#pragma once

#include <cstddef>
#include <string>
#include <vector>

class AnswerPack
{
public:
    AnswerPack(); // Builds the built-in Default pack.
    explicit AnswerPack(const std::string& packName); // Starts a custom pack empty.
    const std::string& Name() const;
    std::size_t Count() const;
    const std::string& At(std::size_t index) const;
    void AddAnswer(const std::string& answer);
    void ReplaceAnswer(std::size_t index, const std::string& answer);
    bool IsActive() const;
    void ToggleActive();

private:
    std::string name;
    std::vector<std::string> answers;
    bool active = false;
};
