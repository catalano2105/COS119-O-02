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
