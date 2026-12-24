// Compiler Design - Lab Task 2 (Lexical Analyzer / Tokenizer)
// Author: Kazi Tahmidur Rahman

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <map>
#include <iomanip>
#include <cctype>

using namespace std;

struct Token {
    string lexeme;
    string category;
};

const unordered_set<string> KEYWORDS = {
    "int", "float", "double", "char", "void", "bool",
    "if", "else", "while", "for", "do", "return",
    "break", "continue", "switch", "case", "const", "struct", "class"
};

const unordered_set<string> MULTI_CHAR_OPS = {
    "==", "!=", "<=", ">=", "<<", ">>", "&&", "||", "++", "--", "+=", "-="
};

const string SINGLE_CHAR_OPS = "=+-*/%<>!";
const string PUNCTUATORS = ";,(){}[]";

bool isNumericLiteral(const string& lexeme) {
    if (lexeme.empty()) return false;
    bool dotSeen = false;
    bool digitSeen = false;

    for (char ch : lexeme) {
        if (isdigit(static_cast<unsigned char>(ch))) {
            digitSeen = true;
        } else if (ch == '.' && !dotSeen) {
            dotSeen = true;
        } else {
            return false;
        }
    }
    return digitSeen;
}

bool isValidIdentifier(const string& lexeme) {
    if (lexeme.empty()) return false;
    unsigned char first = static_cast<unsigned char>(lexeme[0]);
    if (!isalpha(first) && lexeme[0] != '_') return false;

    for (size_t i = 1; i < lexeme.size(); i++) {
        unsigned char ch = static_cast<unsigned char>(lexeme[i]);
        if (!isalnum(ch) && lexeme[i] != '_') return false;
    }
    return true;
}

vector<Token> scanLine(const string& line) {
    vector<Token> tokens;
    size_t i = 0;
    const size_t n = line.size();

    while (i < n) {
        if (isspace(static_cast<unsigned char>(line[i]))) {
            i++;
            continue;
        }

        // Skip single-line comments
        if (i + 1 < n && line[i] == '/' && line[i + 1] == '/') {
            break;
        }

        // String literal
        if (line[i] == '"') {
            size_t start = i++;
            while (i < n && line[i] != '"') {
                if (line[i] == '\\' && i + 1 < n) {
                    i += 2;
                } else {
                    i++;
                }
            }
            if (i < n && line[i] == '"') {
                i++;
                tokens.push_back({line.substr(start, i - start), "Constant (String Literal)"});
            } else {
                tokens.push_back({line.substr(start), "Unknown Token (Unterminated String)"});
            }
            continue;
        }

        // Multi-character operators
        if (i + 1 < n) {
            string twoChar = line.substr(i, 2);
            if (MULTI_CHAR_OPS.count(twoChar)) {
                tokens.push_back({twoChar, "Operator"});
                i += 2;
                continue;
            }
        }

        // Single-character operators
        if (SINGLE_CHAR_OPS.find(line[i]) != string::npos) {
            tokens.push_back({string(1, line[i]), "Operator"});
            i++;
            continue;
        }

        // Punctuation symbols
        if (PUNCTUATORS.find(line[i]) != string::npos) {
            tokens.push_back({string(1, line[i]), "Punctuation"});
            i++;
            continue;
        }

        // Numbers (integer or floating-point)
        if (isdigit(static_cast<unsigned char>(line[i]))) {
            size_t start = i;
            while (i < n && (isalnum(static_cast<unsigned char>(line[i])) || line[i] == '.' || line[i] == '_')) {
                i++;
            }
            string word = line.substr(start, i - start);
            if (isNumericLiteral(word)) {
                tokens.push_back({word, "Constant (Numeric)"});
            } else {
                tokens.push_back({word, "Unknown Token"});
            }
            continue;
        }

        // Identifiers or Keywords
        if (isalpha(static_cast<unsigned char>(line[i])) || line[i] == '_') {
            size_t start = i;
            while (i < n && (isalnum(static_cast<unsigned char>(line[i])) || line[i] == '_')) {
                i++;
            }
            string word = line.substr(start, i - start);
            if (KEYWORDS.count(word)) {
                tokens.push_back({word, "Keyword"});
            } else if (isValidIdentifier(word)) {
                tokens.push_back({word, "Identifier"});
            } else {
                tokens.push_back({word, "Unknown Token"});
            }
            continue;
        }

        // Anything else is an unknown token
        tokens.push_back({string(1, line[i]), "Unknown Token"});
        i++;
    }

    return tokens;
}

void writeSampleSourceFile(const string& filepath) {
    ofstream out(filepath);
    out << "int main() {\n";
    out << "    int count = 15;\n";
    out << "    float average = 4.75;\n";
    out << "    if (count >= 10) {\n";
    out << "        cout << \"Compiler Design Lab\" << average;\n";
    out << "    }\n";
    out << "    return 0;\n";
    out << "}\n";
    out.close();
}

void analyzeFile(const string& filepath) {
    ifstream in(filepath);
    if (!in.is_open()) {
        cerr << "Error: Could not open file '" << filepath << "'.\n";
        return;
    }

    map<string, int> summary;
    string line;
    int lineNumber = 0;

    cout << "================= LEXICAL ANALYSIS OUTPUT =================\n";
    cout << left << setw(28) << "TOKEN" << "CATEGORY\n";
    cout << "-----------------------------------------------------------\n";

    while (getline(in, line)) {
        lineNumber++;
        vector<Token> lineTokens = scanLine(line);
        for (const Token& tk : lineTokens) {
            cout << left << setw(28) << tk.lexeme << "-> " << tk.category << "\n";
            summary[tk.category]++;
        }
    }

    cout << "-----------------------------------------------------------\n";
    cout << "Lines Processed: " << lineNumber << "\n";
    cout << "Token Summary:\n";
    for (const auto& entry : summary) {
        cout << "  " << left << setw(30) << entry.first << ": " << entry.second << "\n";
    }
    cout << "===========================================================\n";
}

int main() {
    const string inputFile = "token.txt";
    writeSampleSourceFile(inputFile);
    analyzeFile(inputFile);
    return 0;
}
