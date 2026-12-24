// Compiler Design - Lab Task 1
// Author: Kazi Tahmidur Rahman

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <limits>
#include <unordered_set>

using namespace std;

// Task 1: Validate whether a string represents a numeric constant
bool checkNumericConstant(const string& text) {
    if (text.empty()) {
        return false;
    }

    size_t idx = 0;
    if (text[idx] == '+' || text[idx] == '-') {
        idx++;
    }

    bool seenDigit = false;
    bool seenDecimal = false;

    for (; idx < text.size(); idx++) {
        unsigned char ch = static_cast<unsigned char>(text[idx]);
        if (isdigit(ch)) {
            seenDigit = true;
        } else if (text[idx] == '.' && !seenDecimal) {
            seenDecimal = true;
        } else {
            return false;
        }
    }

    return seenDigit;
}

// Task 2: Extract arithmetic and assignment operators from an expression
void extractOperators(const string& expr) {
    const string validOps = "+-*/%=";
    int found = 0;

    for (char ch : expr) {
        if (validOps.find(ch) != string::npos) {
            found++;
            cout << "Operator " << found << ": " << ch << "\n";
        }
    }

    if (found == 0) {
        cout << "No arithmetic/assignment operators detected.\n";
    }
}

// Task 3: Classify whether a line is a single-line or multi-line comment
string detectCommentType(const string& line) {
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "Not a comment";
    }

    size_t end = line.find_last_not_of(" \t\r\n");
    string trimmed = line.substr(start, end - start + 1);

    if (trimmed.size() >= 2 && trimmed[0] == '/' && trimmed[1] == '/') {
        return "Single-line comment";
    }

    if (trimmed.size() >= 2 && trimmed[0] == '/' && trimmed[1] == '*') {
        if (trimmed.size() >= 4 && trimmed.substr(trimmed.size() - 2) == "*/") {
            return "Multi-line comment";
        }
        return "Multi-line comment (opening)";
    }

    return "Not a comment";
}

// Task 4: Validate a C++ identifier (excluding reserved keywords)
bool checkValidIdentifier(const string& word) {
    if (word.empty()) {
        return false;
    }

    static const unordered_set<string> reservedWords = {
        "auto", "bool", "break", "case", "char", "class", "const", "continue",
        "default", "do", "double", "else", "enum", "false", "float", "for",
        "if", "int", "long", "namespace", "new", "private", "protected",
        "public", "return", "short", "signed", "sizeof", "static", "struct",
        "switch", "this", "true", "unsigned", "using", "void", "while"
    };

    if (reservedWords.count(word)) {
        return false;
    }

    unsigned char first = static_cast<unsigned char>(word[0]);
    if (!isalpha(first) && word[0] != '_') {
        return false;
    }

    for (size_t i = 1; i < word.size(); i++) {
        unsigned char ch = static_cast<unsigned char>(word[i]);
        if (!isalnum(ch) && word[i] != '_') {
            return false;
        }
    }

    return true;
}

// Task 5: Compute the average of an integer array
double computeAverage(const vector<int>& nums) {
    long long total = 0;
    for (int value : nums) {
        total += value;
    }
    return static_cast<double>(total) / static_cast<double>(nums.size());
}

// Task 6: Find minimum and maximum values in an integer array
pair<int, int> computeMinMax(const vector<int>& nums) {
    int smallest = nums[0];
    int largest = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        if (nums[i] < smallest) smallest = nums[i];
        if (nums[i] > largest) largest = nums[i];
    }
    return {smallest, largest};
}

// Task 7: Concatenate first and last names
string joinFullName(const string& firstName, const string& lastName) {
    return firstName + " " + lastName;
}

void displayMenu() {
    cout << "\n========== COMPILER DESIGN: LAB TASK 1 ==========\n";
    cout << "1. Check Numeric Constant\n";
    cout << "2. Find Operators in Expression\n";
    cout << "3. Detect Comment Line\n";
    cout << "4. Validate Identifier\n";
    cout << "5. Average of Array Elements\n";
    cout << "6. Minimum & Maximum of Array\n";
    cout << "7. Concatenate First & Last Name\n";
    cout << "0. Exit\n";
    cout << "Select an option: ";
}

int main() {
    int option = -1;

    while (true) {
        displayMenu();
        if (!(cin >> option)) {
            break;
        }

        if (option == 0) {
            cout << "Exiting program.\n";
            break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (option) {
            case 1: {
                string token;
                cout << "Enter a value: ";
                cin >> token;
                cout << (checkNumericConstant(token) ? "Numeric Constant" : "Not a Numeric Constant") << "\n";
                break;
            }
            case 2: {
                string expression;
                cout << "Enter an expression: ";
                getline(cin, expression);
                extractOperators(expression);
                break;
            }
            case 3: {
                string line;
                cout << "Enter a line of code: ";
                getline(cin, line);
                cout << detectCommentType(line) << "\n";
                break;
            }
            case 4: {
                string word;
                cout << "Enter an identifier: ";
                cin >> word;
                cout << (checkValidIdentifier(word) ? "Valid Identifier" : "Invalid Identifier") << "\n";
                break;
            }
            case 5: {
                int count = 0;
                cout << "Enter number of elements: ";
                cin >> count;
                if (count <= 0) {
                    cout << "Array size must be positive.\n";
                    break;
                }
                vector<int> values(count);
                cout << "Enter " << count << " integers: ";
                for (int i = 0; i < count; i++) {
                    cin >> values[i];
                }
                cout << "Average = " << computeAverage(values) << "\n";
                break;
            }
            case 6: {
                int count = 0;
                cout << "Enter number of elements: ";
                cin >> count;
                if (count <= 0) {
                    cout << "Array size must be positive.\n";
                    break;
                }
                vector<int> values(count);
                cout << "Enter " << count << " integers: ";
                for (int i = 0; i < count; i++) {
                    cin >> values[i];
                }
                auto [minVal, maxVal] = computeMinMax(values);
                cout << "Minimum = " << minVal << "\n";
                cout << "Maximum = " << maxVal << "\n";
                break;
            }
            case 7: {
                string firstName, lastName;
                cout << "Enter first name: ";
                cin >> firstName;
                cout << "Enter last name: ";
                cin >> lastName;
                cout << "Full Name = " << joinFullName(firstName, lastName) << "\n";
                break;
            }
            default:
                cout << "Invalid selection. Please choose between 0 and 7.\n";
                break;
        }
    }

    return 0;
}
