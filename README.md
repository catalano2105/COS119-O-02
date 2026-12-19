# COS119-O-02

End of week reply from discord (not fully up to date and not covering my current progress in the milestone) : 


Here’s a quick update for the Project Stand-Up assignment: I’m a little behind where I wanted to be, but I’ve finished setting up the GitHub repo, the dev branch, and the project board. My next step is to get the Magic 8 Ball to take a question, pick a random answer from a preset list, and let the player quit. Once that works, I can start using file streams to save and load custom answer sets.

I appreciate the feedback I’ve gotten so far. Testing save and load with a small example before connecting it to the rest of the program sounds like a good way to catch issues early. I’m hoping to get the basic loop running this week so I can finally start testing instead of just planning.

## Week 2 Project Stand-Up

**Progress:** The Magic 8 Ball now supports temporary custom answer packs. Players can create a named pack, add or replace responses, and choose which packs are active. Packs and edits stay in memory and are not saved when the program closes.

**Testing and blockers:** Windows Application Control initially blocked the executable from launching through Visual Studio. Once the program opened, I confirmed that Default returned a response, an empty answer pool blocked Begin, and an invalid menu choice was rejected. Switching and mixing packs appeared to work during that run. I still want to test with one distinctive custom answer to verify exactly what changes when I switch back to Default.

**What I learned:** The feature was easier to use in theory than in practice. I reached pack selection after creating a pack, then realized I had not added an answer yet. That meant backing out through several screens. Clear menu titles and a direct way back to Main Menu would make that flow easier to follow.

**Next:** In Week 3, I plan to add answer removal, distinguish Back from Main Menu, and prompt for the first answer immediately after creating a pack. In Week 4, my priority is saving and loading packs across restarts. A session log export is optional.

See the [Milestone 2 planning worksheet](docs/CCatalano_Milestone2.md) for the remaining tests and issue plans.


## Week 3 Project Stand-Up

### Overview
This week I focused on menu input validation, improving navigation, and refactoring code that both pack menus used.

### Improvements
- Switched menu input to `std::stoi` and checked that it read the whole entry before accepting a choice.
- Added “Return to Main Menu” from the selected-pack screen while keeping “Back” as a way to return to the pack list.
- Moved the duplicate pack-list loop into `PrintAllPacks()` and kept the active-only picker separate.
- Added clearer headings to Replace Answer and the options shown after an answer, and added space before error messages.

### Challenges
Finishing last week’s work late made this week feel more disorganized. I focused on navigation and refactoring first, so I didn’t get back to answer removal. Windows also occasionally blocked the program from launching after a successful build, but waiting and trying again let me continue testing.

### Accomplishments
I verified that invalid inputs still let the player retry, that “Back” and “Return to Main Menu” went to different screens as intended, and that both pack lists still showed the same numbers, answer counts, and on/off labels after the refactor. I also checked that replacing an answer and using the menu after a question still worked after the UI changes.

### Next Steps
My main Week 4 goal is to add save and load so custom packs and answers survive a restart. I’m also carrying over answer removal. The first-answer prompt and remaining menu cleanup are follow-ups.

See the [Milestone 3 report](docs/Milestone3.md) for the full write-up and test checklist.

## Final Week 4 Stand-Up

**Progress:** The Magic 8 Ball now saves custom packs and restores their names, answers, and active settings when it starts again. I tested multiple packs, including one with no answers, and verified that an edited answer was still there after restarting. I also tested both Quit options.

**Reflection:** File streams clicked once I compared them to `cin` and `cout`. Next time, I want to start with a small save and restart test earlier in the week and commit each working step as I go.

**Next:** I plan to go back and add answer removal, prompt for the first answer when creating a pack, and test missing or invalid save files. I wanted to get those done this week, but I chose to focus on saving and loading because that was the main feature I'd been working toward. Longer term, I want to make it easier for players to see which answer packs are active at a glance.
