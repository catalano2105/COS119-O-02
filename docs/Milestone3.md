# Milestone 3: Magic 8 Ball

## Week 3 Project Stand-Up

### Progress

For Milestone 3, I switched my menu input to `std::stoi` and checked that it read the whole entry, using the method from the lecture. I also added “Return to Main Menu” from the selected-pack screen while keeping “Back” as a way to return to the pack list. I moved the duplicate pack-list loop from Edit Packs and Ask Setup into `PrintAllPacks()` and left the active-only picker separate. In my fourth development commit, I added a heading that names the pack when replacing an answer, added “Choose Your Destiny” above the options after an answer, and used blank lines to make error messages easier to spot.

### Testing and blockers

Finishing last week’s work late made this week feel more disorganized from the start. I planned to start on answer removal this week, but I focused on improving menu navigation and finishing the refactor first. I didn’t get back to answer removal, so I’m carrying it into Week 4.

A problem I keep running into is that Windows occasionally blocks Magic 8 Ball from launching, even after a successful build. I haven’t found a pattern yet. So far, waiting a bit and trying again has let me continue testing, but I’d appreciate any suggestions for a more reliable fix.

Once it ran, I checked that invalid choices still prompted me to try again, that “Back” returned to the pack list, and that “Return to Main Menu” took me directly to the Main Menu. After the UI changes, I also checked that Replace Answer showed the correct pack name, that an empty pack still showed a warning, and that I could ask another question or return to Main Menu from “Choose Your Destiny.”

### What I learned

My original validation already rejected entries like `2abc`. My instructor’s feedback pointed me back to the lectures, and Milestone 3 asked us to check how many characters were processed. That’s why I switched to `std::stoi` and used `try`/`catch` to handle conversion errors. I learned that `std::stoi` can read the `2` in `2abc` without throwing an exception, so I still needed to check that it read the whole entry before accepting the choice.

Using the lecture’s method, I stored the number in `choice` and the character count in `used`. For `2abc`, `choice` was 2, but `used` was only 1 out of 4 characters, so the program rejected it even though 2 was in range. For `abc`, there was no number to convert, so `std::stoi` threw an exception and `catch` handled it.

I also learned that I could have broken my GitHub issues into smaller pieces. Issue #6 included both adding a direct return to Main Menu and making the menus easier to read. I finished the shortcut and some of the readability changes, but the issue stayed open because it covered more than that. Next time I’d track the navigation change and the visual cleanup separately so it’s easier to see what I finished and what still needs work.

### Next steps

My main goal for Week 4 is to add save and load so custom packs and their answers don’t disappear when the program closes. I’m also carrying over answer removal from this week. The first-answer prompt after creating a pack and the remaining menu cleanup are still follow-ups.

## Project development

- **Menu input validation (#4, closed):** Updated `ReadChoice` to use `std::stoi` and check that the whole entry was read before accepting a menu choice. I closed #4 after testing the update.
- **Navigation (#6, partial):** Added “Return to Main Menu” to the selected-pack screen as option 4. “Back” still returns one level to the pack list, so players can choose another pack to edit without going all the way back to Main Menu.
- **Menu readability (#6, partial):** Added the pack name above the list in Replace Answer, added “Choose Your Destiny” above the options shown after an answer, and put a blank line before invalid-choice messages and the empty-pack warning. These changes made it clearer where the player was and what they could do next without changing the available choices.
- **Still open:** Answer removal (#7), the first-answer prompt after creating a pack (#8), and the remaining title and navigation work under #6.

## Refactoring

I noticed that Edit Packs and Ask Setup each had the same loop for printing every pack. I moved it into `PrintAllPacks()` so both screens use the same code. The helper only prints the list; each menu still handles its own choices. I left the active-only picker alone because its displayed numbers map to a filtered list.

I chose a small change I could test because I had less time this week. A larger follow-up would be to split `EditPacks()` into choosing a pack and editing that pack. That would make the nested menus easier to read while keeping “Back” and “Return to Main Menu” behavior the same.

## Input validation

I updated `ReadChoice()` to use the Milestone 3 method from the lecture. The program trims the input, uses `std::stoi` to read an integer, and accepts the choice only if the entire trimmed entry was read and the number is within the menu’s range. If the input can’t be converted, or the number is too large to fit, `try`/`catch` lets the program show an error and ask again instead of ending.

I verified that `2` still worked and that `2abc`, decimal choices, blank entries, and out-of-range numbers were rejected.

## Tests

- [x] Confirmed that “Back” (option 3) on the selected-pack screen returns to the pack list, and “Return to Main Menu” (option 4) goes directly to Main Menu.
- [x] Checked that option `5` on the selected-pack screen showed `Invalid choice. Enter 1-4.` on a separate line and let me retry. Blank input, decimals, and `2abc` were rejected; a valid `2` still worked.
- [x] Confirmed that `+2` worked as option 2. The leading `+` is a sign, not an arithmetic operation; an expression like `1+3` is rejected because the parser doesn’t read the whole entry.
- [x] Created a custom pack, added an answer, returned to Main Menu, and reopened it in the same run. The answer was still there, the custom pack stayed off, and Default stayed on.
- [x] Compared Edit Packs and Ask Setup after the refactor. Both showed the same order, numbers, answer counts, and on/off labels. Toggling the custom pack in Ask Setup was reflected in Edit Packs.
- [x] Verified that Replace Answer showed the pack name, kept the replacement within the same run, and still supported “Back.” An empty pack showed a warning instead of an empty selection list.
- [x] Verified that “Choose Your Destiny” displayed above the options with a blank line before option 1. “Ask another question” and “Return to Main Menu” still worked.

## UX follow-ups

- Make titles and spacing consistent on the remaining screens (#6). Keep “Back” one level up and add “Return to Main Menu” only where it saves extra steps.
- In Replace Answer, separate “Back” visually from the numbered answers so it doesn’t look like another answer.
- Ask Setup already marks each pack as `[on]` or `[off]`, but the question screen doesn’t show that information. In his peer feedback, Ian Campbell suggested making it clearer which packs are active. One way I could apply that feedback is to list the active packs on the question screen so players don’t need to open Ask Setup to check.
- After creating a pack, offer to add its first answer right away (#8). A blank response could skip the prompt, and the game wouldn’t start questioning automatically.
