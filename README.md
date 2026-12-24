# Compiler Design Lab

**Name:** Kazi Tahmidur Rahman  
**Course:** Compiler Design  
**Language:** C++ (C++17)

This repository contains all Compiler Design lab assignments from Midterm through Final.

---

## Repository Structure

```text
Compiler-Design-Lab/
├── Lab_Task_1/
│   └── lab_task_1.cpp        # Midterm: Lexical basics & array/string utilities (7 tasks)
├── Lab_Task_2/
│   └── lab_task_2.cpp        # Lexical Analyzer / File Tokenizer
├── Final_Bonus/
│   └── final_bonus_dfa.cpp   # Final Bonus: 18-State DFA String Acceptance Simulator
├── .gitignore
└── README.md
```

---

## Lab Tasks Overview

### 1. Lab Task 1 — [lab_task_1.cpp](Lab_Task_1/lab_task_1.cpp)
A menu-driven C++ program covering fundamental lexical checks and basic utilities:
1. **Numeric Constant Checker** — validates signed/unsigned integers and floating-point constants.
2. **Operator Extractor** — identifies arithmetic and assignment operators (`+`, `-`, `*`, `/`, `%`, `=`) in an expression.
3. **Comment Detector** — identifies single-line (`//`) and multi-line (`/* ... */`) comments.
4. **Identifier Validator** — verifies whether an input string follows C++ identifier rules.
5. **Array Average Calculator** — computes the average of user-supplied numbers.
6. **Array Min & Max Finder** — finds the smallest and largest elements in an array.
7. **Name Concatenation** — joins a first name and last name into a full name.

### 2. Lab Task 2 — [lab_task_2.cpp](Lab_Task_2/lab_task_2.cpp)
A file-based **Lexical Analyzer (Tokenizer)** that writes a sample C++ snippet to `token.txt`, reads it back, and classifies each token into:
- Keyword
- Identifier
- Operator
- Punctuation
- Numeric Constant
- String Literal
- Unknown Token

### 3. Final Bonus — [final_bonus_dfa.cpp](Final_Bonus/final_bonus_dfa.cpp)
A **Deterministic Finite Automaton (DFA)** simulator built from subset construction (18 states over alphabet `{a, b}`). It traces every state transition step by step and reports whether the input string is **ACCEPTED** or **REJECTED**.

---

## How to Compile & Run

Using `g++`:

```bash
# Lab Task 1
g++ -std=c++17 Lab_Task_1/lab_task_1.cpp -o lab_task_1
./lab_task_1

# Lab Task 2
g++ -std=c++17 Lab_Task_2/lab_task_2.cpp -o lab_task_2
./lab_task_2

# Final Bonus (DFA Simulator)
g++ -std=c++17 Final_Bonus/final_bonus_dfa.cpp -o final_bonus_dfa
./final_bonus_dfa
```
