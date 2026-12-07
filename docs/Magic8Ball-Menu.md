# Magic 8 Ball: Week 2 menu walkthrough

This C++ console prototype starts with Default active. Custom packs can be created, edited, and selected for this session. Closing the program clears custom packs and edits; file save/load and answer removal are not in this build.

## From startup to a custom answer

1. At **Main menu**, choose **2. Create pack** and name it `Demo`. It starts empty and off. Creating a pack returns you to the main menu.
2. Choose **3. Edit packs**, select `Demo`, then choose **1. Add an answer**. Enter an unmistakable answer, such as `Perry says yes.` Use **Back** from the editor, then **Back** from the pack list.
3. Choose **1. Ask a question**. In **Ask setup**, use the displayed pack numbers to turn Default off and Demo on. Toggles apply immediately. Choose the displayed **Begin questioning** option and enter a question. With Demo as the only active pack and with one answer, that answer should be returned.
4. After the response, choose **2. Switch active packs** to turn Default back on and Demo off. Choose **Begin questioning** again and ask a new question. Only Default answers are eligible now.
5. To test the empty pool, switch both packs off and try **Begin questioning**. The menu should show **No answers available** and stay in setup. Turn a nonempty pack back on or choose **Back**.

The post-answer menu also offers **Ask another question**, **Add an answer** to an active pack, **Return to main menu**, and **Quit**. The edit menu lets you replace an existing answer. Invalid numbered choices are retried, and a blank question does not draw an answer.

## Where the behavior lives

| Question | Start here |
| --- | --- |
| What happens when the player chooses a main menu option? | [ConsoleUI.cpp](../dev/Magic8Ball/ConsoleUI.cpp): `Run()` |
| Where does the player toggle packs, and what stops Begin? | [ConsoleUI.cpp](../dev/Magic8Ball/ConsoleUI.cpp): `SetUpQuestioning()` |
| How does one question reach the answer logic? | [ConsoleUI.cpp](../dev/Magic8Ball/ConsoleUI.cpp): `AskQuestions()` calls `TryShake()` |
| Which answers can be drawn? | [Magic8BallLogic.cpp](../dev/Magic8Ball/Magic8BallLogic.cpp): `ActiveAnswerCount()`, then `TryShake()`. Each eligible answer has the same chance, not each pack. |
| What does one pack store? | [AnswerPack.h](../dev/Magic8Ball/AnswerPack.h): its name, answers, and active state. |

## Runtime checks

- **Passed in the Week 2 run:** Default answered a question, disabling the only usable pack blocked Begin, and an invalid menu selection was rejected.
- **Observed but not isolated:** Switching and mixing packs appeared to work. Steps 3 and 4 above are the repeatable custom-only and switch-back check.
- **Useful after later changes:** Recheck blank questions, answer replacement, and a safe return from each submenu. Test save/load separately in Week 4 by restarting and checking that a saved pack and its edited answers are restored.

Windows Application Control blocked an earlier launch from Visual Studio; a later launch allowed the checks above. AI helped prototype and document Week 2; the runtime observations above are from the student's run.
