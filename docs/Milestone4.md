# Milestone 4: Magic 8 Ball

## What changed

In previous versions, you could create and edit custom answer packs, but those changes were lost when you closed the program. This version writes custom packs to a text file and loads them when you reopen the game, so you can pick up where you left off. The Default pack is created separately.

## How it works

The game calls the save function when you choose Quit from either the main menu or Choose Your Destiny. The save loop goes through each custom pack and writes its name, whether it’s on or off, and how many answers it has. Then it writes each answer on its own line. On startup, the loader uses that count to know how many answer lines to read before it gets to the next pack. It adds a pack to the game only after reading all its answers.

## What I tested

I quit and reopened the game and checked that multiple custom packs kept their names, answers, and active settings. I used packs with different numbers of answers, including one empty pack. I also replaced an answer and verified that the change was still there after restarting. I tested saving from both Quit options.

## What I learned and what I’d do next

I got a better understanding of how file streams work by comparing them to `cin` and `cout`. The syntax felt more familiar once I realized that I was still reading from one stream and writing to another. The difference was that I was using a file instead of the keyboard or console, but the format was still very similar in practice.

Time management is still something I want and need to work on. I didn’t get to everything I planned this week, so I focused on saving and loading packs because that felt like the most important change. Next, I’d finish the option to remove answers so players can clean up their packs. I’d also use green for Active and red for Inactive, while keeping the labels so the status is easy to read either way. I plan to revisit this project and refine it for my portfolio. Right now, I think the idea stands out more than the execution, but I learned what I set out to learn about saving data and working with file streams.

## Showcase

[Watch the Magic 8 Ball demo](https://youtu.be/GwR3MXN4iz8)