// Compiler Design - Final Bonus (DFA String Acceptance Simulator)
// Author: Kazi Tahmidur Rahman

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct DFAState {
    string label;
    int nextOnA;
    int nextOnB;
    bool accepting;
};

class DFASimulator {
private:
    vector<DFAState> states;
    int startState;

public:
    DFASimulator() : startState(0) {
        // Subset-constructed 18-state DFA over alphabet {a, b}
        states = {
            {"{0,1}",                                           1,  2, false}, // State 0 (Start)
            {"phi",                                             1,  1, false}, // State 1 (Dead state)
            {"{2}",                                             3,  1, false}, // State 2
            {"{1,3,4,5,6,8}",                                   4,  5, false}, // State 3
            {"{5,6,8,9,10,11,12,14,23}",                        6,  7, true }, // State 4
            {"{2,6,7,8}",                                       8,  9, false}, // State 5
            {"{5,6,8,9,10,11,12,13,14,22,23}",                  6,  7, true }, // State 6
            {"{6,7,8,15}",                                     10,  9, false}, // State 7
            {"{1,3,4,5,6,8,9,10,11,12,14,23}",                  6, 11, true }, // State 8
            {"{6,7,8}",                                         4,  9, false}, // State 9
            {"{5,6,8,9,10,11,12,14,16,17,19,23}",              12, 13, true }, // State 10
            {"{2,6,7,8,15}",                                   14,  9, false}, // State 11
            {"{5,6,8,9,10,11,12,13,14,18,21,22,23}",            6,  7, true }, // State 12
            {"{6,7,8,11,12,14,15,20,21,22,23}",                15,  7, true }, // State 13
            {"{1,3,4,5,6,8,9,10,11,12,14,16,17,19,23}",        12, 16, true }, // State 14
            {"{5,6,8,9,10,11,12,13,14,16,17,19,22,23}",        12, 13, true }, // State 15
            {"{2,6,7,8,11,12,14,15,20,21,22,23}",              17,  7, true }, // State 16
            {"{1,3,4,5,6,8,9,10,11,12,13,14,16,17,19,22,23}",  12, 16, true }  // State 17
        };
    }

    bool evaluate(const string& input) const {
        int current = startState;

        cout << "\nInput String: \"" << input << "\"\n";
        cout << "Start State : " << states[current].label << "\n";
        cout << "Transitions :\n";

        for (size_t step = 0; step < input.size(); step++) {
            char symbol = input[step];
            int next = -1;

            if (symbol == 'a') {
                next = states[current].nextOnA;
            } else if (symbol == 'b') {
                next = states[current].nextOnB;
            } else {
                cout << "  [Error] Invalid symbol '" << symbol
                     << "' at position " << step << " (allowed: 'a', 'b').\n";
                cout << "Result      : REJECTED\n";
                return false;
            }

            cout << "  Step " << (step + 1) << " ('" << symbol << "'): "
                 << states[current].label << " -> " << states[next].label << "\n";
            current = next;
        }

        bool accepted = states[current].accepting;
        cout << "Final State : " << states[current].label << "\n";
        cout << "Result      : " << (accepted ? "ACCEPTED" : "REJECTED") << "\n";
        return accepted;
    }
};

int main() {
    DFASimulator dfa;
    const string defaultInput = "babaabbbaa";

    cout << "===== COMPILER DESIGN: FINAL BONUS (DFA SIMULATOR) =====\n";
    cout << "Alphabet: {a, b}\n";
    cout << "Enter a string to test (or press Enter for default \"" << defaultInput << "\"): ";

    string userInput;
    if (!getline(cin, userInput) || userInput.empty()) {
        userInput = defaultInput;
    }

    dfa.evaluate(userInput);
    return 0;
}
