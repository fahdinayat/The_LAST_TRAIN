THE LAST TRAIN - input test files
=================================
Run any test from the project root (so ./data and ./out paths resolve):

    g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
    ./last_train < data/test_win_full.txt

Each file is the list of keystrokes the player would type:
the first line is the start floor and room, then one command per line.

test_win_full.txt        Full winning run from F4-R2: rescues the Passenger and Cat, finds
                         clues 4/2/7, installs the Fuse, unlocks the cabinet (427) and prepares
                         the train. Expected: VICTORY, score 520, energy 8, time 1.
                         (Also writes out/savegame.txt and out/game_summary.txt.)
test_fail_time.txt       Window moves back and forth until time reaches 0.
                         Expected: "Out of Energy or Time", Mission Failed ticked, energy 25.
test_invalid_input.txt   Bad start room, unknown command, bad move input, wall/locked-door and
                         missing-item attempts. Expected: nothing is charged for rejected actions.
test_emergency_lift.txt  Emergency Access Card gives 3 trips on Lift 2 before the Fuse is installed.
test_clues_cabinet.txt   Cabinet cannot be unlocked or collected without all three clues.
test_save_load.txt       save, move away, load: position and inventory are restored.

Note: every run overwrites out/savegame.txt and out/game_summary.txt. Run
test_win_full.txt last so the committed sample run in out/ is the completed one.
