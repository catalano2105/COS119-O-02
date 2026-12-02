# Magic 8 Ball: Menu and input

Milestone 1. The Visual Studio C++ console app runs with one default answer pack. It handles invalid input, rejects blank questions, and exits normally when the input stream ends. Creating, editing, switching, saving, and loading packs are not implemented. The main menu displays honest messages for the two pack options so their intended place in the interface is clear without promising a working feature.

## Flowchart 1: Main menu

```mermaid
flowchart TD
    A[Show main menu] --> B{Read choice}
    B -->|1: Ask| C[Enter question flow]
    B -->|2: Create or edit| D[Custom packs are not available yet]
    B -->|3: Switch pack| E[Only the default pack is available]
    B -->|4: Quit or input ends| F[Print Goodbye and exit]
    B -->|Invalid| G[Explain valid range and retry choice]
    C -->|Return to main menu| A
    C -->|Quit or input ends| F
    D --> A
    E --> A
    G --> B
```

**Text equivalent:** The main menu offers 1 Ask, 2 Create or edit answer packs, 3 Switch answer pack, and 4 Quit. Ask opens the question flow. Both pack options show a message and return to the main menu. Invalid choices show the valid range and repeat the selection prompt. Quit and end of input stop the program.

## Flowchart 2: Question and follow-up

```mermaid
flowchart TD
    A[Ask for a question] --> B{Read question}
    B -->|Blank or whitespace| C[Ask user to type a question]
    C --> A
    B -->|Nonblank| D[Call Shake once and show answer]
    B -->|Input ends| E[Exit]
    D --> F{Read follow-up choice}
    F -->|1: Ask another| A
    F -->|2: Main menu| G[Return to main menu]
    F -->|3: Quit or input ends| E
    F -->|Invalid| H[Explain valid range and retry choice]
    H --> F
```

**Text equivalent:** The app asks for a question until the user types something other than whitespace or input ends. It shows one random preset answer and then offers Ask another question, Return to main menu, or Quit. Invalid follow-up input repeats only the choice prompt, not the random draw. Ask another returns directly to the question prompt. Answers can repeat naturally because every valid question makes a new random draw from the same pack.

**Why two menus?** The main menu shows what the app offers; the follow-up menu lets players ask another question without navigating back through pack options.

## Where to make changes

| I want to change… | Where to look |
| --- | --- |
| Main menu labels or which option leads where | [ConsoleUI.cpp](../dev/Magic8Ball/ConsoleUI.cpp), `ConsoleUI::Run()`; update both the printed list and the matching switch cases. |
| Question prompt or follow-up behavior | [ConsoleUI.cpp](../dev/Magic8Ball/ConsoleUI.cpp), `ConsoleUI::AskQuestions()`. This function returns true to go back to the main menu and false to exit. |
| How menu input is accepted | [ConsoleUI.cpp](../dev/Magic8Ball/ConsoleUI.cpp), `ConsoleUI::ReadChoice()`. It reads a whole line and accepts one valid digit with optional surrounding spaces. It returns 0 only when input ends. |
| Default responses | [AnswerPack.cpp](../dev/Magic8Ball/AnswerPack.cpp), the constructor's list. Keep at least one answer unless you add an empty-pack check before drawing. |
| How a response is picked | [Magic8BallLogic.cpp](../dev/Magic8Ball/Magic8BallLogic.cpp), `Magic8Ball::Shake()`, which picks an index from the current pack. |
| App startup | [Magic8Ball.cpp](../dev/Magic8Ball/Magic8Ball.cpp), where `main()` creates and runs the console interface. |

To add real packs later, replace the placeholder branches with pack-specific actions. Keep reading choices in the UI and random selection in `Magic8Ball`. Let players select a valid, nonempty pack before using it to answer. When save/load is added, validate the loaded file before replacing the active pack.

## Review after each change

1. **Build and run.** Open `dev/Magic8Ball/Magic8Ball.sln` in Visual Studio (Debug, x64).
2. **Try every route.** Try both placeholders; ask two questions using Ask another; return to main; try each Quit route in separate runs. Enter a blank question and invalid choices at both menus, including letters and a number followed by letters. Check that no extra answer prints on invalid follow-up input. When testing scripted input, check that end of input quits cleanly from any prompt.
3. **Compare the docs to the run.** Match every menu number, branch and file reference. Check that a reader can use the text without the charts and can identify what works, what is still a placeholder, and where to make the next edit.
4. **Explain the handoff.** In your own words, trace a valid question from `ConsoleUI` to `Magic8Ball` to `AnswerPack` and explain why an invalid follow-up cannot draw another answer.

**Verification on this build:** Debug x64 built with MSBuild. A scripted run checked the placeholders, invalid choices in both menus, blank questions, two valid questions and exactly two preset answers, return to main, quit from either menu, and end of input at all three prompts. This is a behavior check, not a statistical randomness test or a substitute for the student's own Visual Studio review.

**AI-use note:** AI helped implement and test the console menus and draft these flowcharts and maintenance notes. The menu calls the existing random-answer code without replacing it.
