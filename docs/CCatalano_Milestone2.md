> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
Cymon Catalano | Magic 8 Ball | Week 2
  
**What does your program currently do? (1–3 sentences)**   
My C++ console app lets a player ask a question and get a random answer. It starts with a Default pack, and players can create temporary custom packs and choose which packs the app draws from.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
Windows Application Control initially blocked the executable when I tried to relaunch it from Visual Studio. After my first worksheet revision, I was able to launch the program and test it. With Default active, the program answered my question. When I turned Default off with no other usable answers, the program showed the no-answers message and blocked Begin. It also rejected an invalid menu choice. Switching between packs and using multiple packs together appeared to work in my run, but I have not recorded a controlled custom-only check yet. The current source supports creating named packs, adding or replacing answers, and selecting one or more active packs. I used AI to prototype and document the Week 2 code, and I ran these tests myself.
  
**What is NOT working or incomplete?**   
Answer removal is not implemented. Packs and edits are kept in memory only, so they are lost at exit. Based on my instructor's feedback, my priority is to get in-memory editing and pack selection working first. In Week 3, I plan to add answer removal and improve the menu flow based on this test. Saving and loading packs from a file is deferred to Week 4.
  
**What feels confusing or messy in your code?**   
In testing, I created a pack, reached pack selection, and realized I still had to go back to add an answer. Without clear screen titles or a direct return to Main Menu, the extra steps made it easy to lose my place. In the code, I want to trace how toggling a pack changes the answers available to the program before changing that flow.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
Create and edit temporary answer packs.
  
**What does this feature do?**   
Create a named pack and add or replace answers while the program is running. Removing answers was part of the plan but is not implemented yet.
  
**Why is this feature important?**   
Players can write their own responses instead of being limited to the presets. It also gives me an editing flow to test before adding file storage.
  
---
### Feature 2  
**Name:**   
Choose which answer packs the program uses.
  
**What does this feature do?**   
Turn packs on or off before asking a question. The program selects a random answer from the active packs, whether that means Default, one custom pack, or several packs together. If there are no usable answers, the menu blocks Begin.
  
**Why is this feature important?**   
Players can mix or switch answer sets without rewriting them, and they get a clear prompt instead of the program attempting to draw an answer from an empty list.
  
---
  
### Feature 3 (optional)  
**Name:**   
None planned. ASCII art is outside the scope of this project.
  
**What does this feature do?**   
Not applicable. The response is displayed as text.
  
**Why is this feature important?**   
I am prioritizing pack editing, selection, and testing over visual polish.
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
No. I reused the existing AnswerPack, Magic8Ball, and ConsoleUI classes for the Week 2 prototype.
  
**Will you modify any existing classes? How?**   
Yes. In Week 2, AnswerPack was expanded from a preset list to support named packs, an active flag, and adding or replacing answers. Magic8Ball was changed from drawing from one default pack to managing multiple packs and drawing from active packs only. ConsoleUI replaced the pack-menu placeholders with options to create and edit packs and choose which ones are active. It also prevents the player from starting a question when no answers are available. Removing answers is a separate follow-up, not part of this build.
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
Magic8Ball now stores its packs in a vector of AnswerPack objects rather than holding one pack. Each AnswerPack stores its responses in a vector of strings, along with its name and a Boolean active flag.
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts and displays the main menu with Default available.
2. User chooses to create or edit a pack, or chooses Ask a Question and toggles the packs they want to use.
3. Program responds to a nonblank question with a random answer from the active packs. It prevents Begin if there are no available answers.
4. Loop/next step: Ask again, switch packs, add an answer, return to the main menu, or quit.
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
  Show the active state of each pack and explain that toggles apply immediately.
  
- Better error handling:   
  Reject invalid menu choices and blank questions. Explain what to do if there are no available answers.
  
- Improved menu/navigation:   
  Replace the old pack placeholders with real create and edit options. Let players switch packs while asking questions without restarting.
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
The launch block initially delayed runtime testing. Once I could run the program, the harder part was keeping track of where I was in the menus while creating a pack, adding an answer, and selecting it for questioning.
  
**What is your plan if you get stuck?**   
If the launch error returns, I will record the exact message and ask for help if it persists. For the remaining focused check, I will enable a custom pack with one recognizable answer, ask a question, and then switch to Default only to verify the custom answer is excluded. I will use the results to guide Week 3 and write any code changes myself.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
Tracing program state through functions so I can make and test my own changes.
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
Trace a pack toggle from ConsoleUI into Magic8Ball and AnswerPack. Predict what happens when every pack is off, point to the check that stops Begin, and confirm it once I can run the app.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
**Week 2 checks to track on existing issues:**

- [x] Ask a question with Default active and receive a preset answer (#2).
- [ ] Verify a distinctive custom-only answer and then confirm that switching back to Default excludes it (#2). Switching and mixing packs appeared to work during the initial run.
- [x] Confirm that turning off Default with no other usable answers blocks Begin and shows the no-answers message (#2).
- [x] Confirm that an invalid menu choice is rejected (#4).
**Planned Week 3 issue candidates:**

- [ ] Add answer removal. Test a valid removal, an invalid selection, and removal of the last usable answer. Link this work to #2.
- [ ] Add clear menu titles and distinguish Back (one screen) from Main Menu (a direct return). Link this work to #4.
- [ ] After creating a pack, prompt for its first answer instead of sending the player through another menu. Then offer a direct return to Main Menu. Starting questioning with the new pack is optional.

**Optional backlog:** Select All and Deselect All, toggle multiple packs with one entry, and Reshake to draw another answer to the same question.

**Week 4:** Prioritize saving and loading answer packs under #3. Verify that a custom pack and its edited answers survive a restart. If that works and time permits, keep a temporary question-and-answer history for the current session and add an explicit Export Log option. Asking a question should not automatically write it to a file.

Existing issues: [#2 Create and Edit Answer Packs](https://github.com/catalano2105/COS119-O-02/issues/2) is partly implemented; [#4 Console Menu and Input Validation](https://github.com/catalano2105/COS119-O-02/issues/4) has a passing invalid-choice check and remaining navigation work; [#3 Save and Load Answer Packs](https://github.com/catalano2105/COS119-O-02/issues/3) is deferred to Week 4. The Week 2 verification tasks are checks on existing issues, not new Week 2 tickets.
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [ ] Do I know what I’m building this week?   
- [ ] Do I know where to start?   
- [ ] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.
