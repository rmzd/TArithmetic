#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdexcept>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cctype>

const int MaxMemSize = 25;
const int MaxLength = 255;

template <class T>
class TStack {
protected:
    T* pMem;
    int MemSize;
    int DataCount;
    int Hi;

    virtual int GetNextIndex(int index) {
        return ++index;
    }

public:
    TStack(int Size = MaxMemSize) {
        if (Size <= 0) throw std::invalid_argument("Invalid stack size");
        MemSize = Size;
        pMem = new T[MemSize];
        DataCount = 0;
        Hi = -1;
    }

    TStack(const TStack<T>& obj) {
        MemSize = obj.MemSize;
        DataCount = obj.DataCount;
        Hi = obj.Hi;
        pMem = new T[MemSize];
        for (int i = 0; i <= Hi; i++) {
            pMem[i] = obj.pMem[i];
        }
    }

    TStack& operator=(const TStack<T>& obj) {
        if (this != &obj) {
            delete[] pMem;
            MemSize = obj.MemSize;
            DataCount = obj.DataCount;
            Hi = obj.Hi;
            pMem = new T[MemSize];
            for (int i = 0; i <= Hi; i++) {
                pMem[i] = obj.pMem[i];
            }
        }
        return *this;
    }

    ~TStack() {
        delete[] pMem;
    }

    void Put(const T& Val) {
        if (IsFull()) throw std::overflow_error("Stack is full");
        Hi = GetNextIndex(Hi);
        pMem[Hi] = Val;
        DataCount++;
    }

    T Get() {
        if (IsEmpty()) throw std::underflow_error("Stack is empty");
        T val = pMem[Hi];
        Hi--;
        DataCount--;
        return val;
    }

    int IsEmpty() const { return DataCount == 0; }
    int IsFull() const { return DataCount == MemSize; }

    T Top() const {
        if (IsEmpty()) throw std::underflow_error("Stack is empty");
        return pMem[Hi];
    }

    int GetDataCount() const { return DataCount; }
    void Push(const T& val) { Put(val); }
    T Pop() { return Get(); }
    bool isEmpty() const { return IsEmpty() == 1; }
    bool isFull() const { return IsFull() == 1; }
};

class TFormula {
private:
    char Formula[MaxLength];
    char PostfixForm[MaxLength];

    struct BracketPair { int open; int close; };
    BracketPair brackets[MaxLength / 2];
    int bracketCount;
    int errorCount;

    static int GetPriority(char op) {
        switch (op) {
        case '(': return 0;
        case ')': return 1;
        case '+': case '-': return 2;
        case '*': case '/': return 3;
        default: return -1;
        }
    }

    static bool IsOperator(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }
    static bool IsDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)); }
    static bool IsPoint(char c) { return c == '.'; }
    static double StringToDouble(const char* str) { return std::atof(str); }

public:
    TFormula(const char* form = "") { SetFormula(form); }

    void SetFormula(const char* form) {
        strncpy(Formula, form, MaxLength - 1);
        Formula[MaxLength - 1] = '\0';
        PostfixForm[0] = '\0';
        bracketCount = 0;
        errorCount = 0;
    }

    const char* GetFormula() const { return Formula; }
    const char* GetPostfixForm() const { return PostfixForm; }
    int GetErrorCount() const { return errorCount; }
    int GetBracketCount() const { return bracketCount; }
    const BracketPair* GetBrackets() const { return brackets; }

    int FormulaChecker() {
        bracketCount = 0; errorCount = 0;
        TStack<int> stack(MaxLength);

        for (int i = 0; Formula[i] != '\0'; i++) {
            if (Formula[i] == '(') stack.Put(i + 1);
            else if (Formula[i] == ')') {
                if (!stack.IsEmpty()) {
                    brackets[bracketCount].open = stack.Get();
                    brackets[bracketCount].close = i + 1;
                    bracketCount++;
                }
                else {
                    brackets[bracketCount].open = 0;
                    brackets[bracketCount].close = i + 1;
                    bracketCount++;
                    errorCount++;
                }
            }
        }

        while (!stack.IsEmpty()) {
            brackets[bracketCount].open = stack.Get();
            brackets[bracketCount].close = 0;
            bracketCount++;
            errorCount++;
        }

        return errorCount;
    }

    int FormulaConverter() {
        if (FormulaChecker() > 0) return -1;

        TStack<char> opStack(MaxLength);
        char tempPostfix[MaxLength * 2] = "";
        int pos = 0;
        bool expectingOperand = true;

        for (int i = 0; Formula[i] != '\0'; i++) {
            char c = Formula[i];
            if (c == ' ') continue;

            if (IsDigit(c) || (c == '.' && IsDigit(Formula[i + 1]))) {
                while (IsDigit(Formula[i]) || Formula[i] == '.') tempPostfix[pos++] = Formula[i++];
                i--;
                tempPostfix[pos++] = ' ';
                expectingOperand = false;
            }
            else if (c == '(') { opStack.Put(c); expectingOperand = true; }
            else if (c == ')') {
                while (!opStack.IsEmpty() && opStack.Top() != '(') { tempPostfix[pos++] = opStack.Get(); tempPostfix[pos++] = ' '; }
                if (!opStack.IsEmpty() && opStack.Top() == '(') opStack.Get();
                expectingOperand = false;
            }
            else if (IsOperator(c)) {
                if (c == '-' && expectingOperand) { tempPostfix[pos++] = '0'; tempPostfix[pos++] = ' '; }
                while (!opStack.IsEmpty() && opStack.Top() != '(' && GetPriority(opStack.Top()) >= GetPriority(c)) { tempPostfix[pos++] = opStack.Get(); tempPostfix[pos++] = ' '; }
                opStack.Put(c);
                expectingOperand = true;
            }
        }

        while (!opStack.IsEmpty()) { tempPostfix[pos++] = opStack.Get(); tempPostfix[pos++] = ' '; }
        if (pos > 0 && tempPostfix[pos - 1] == ' ') pos--;
        tempPostfix[pos] = '\0';
        strcpy(PostfixForm, tempPostfix);
        return 0;
    }

    double FormulaCalculator() {
        if (PostfixForm[0] == '\0') if (FormulaConverter() != 0) throw std::logic_error("Cannot calculate: expression has errors");

        TStack<double> calcStack(MaxLength);
        char token[MaxLength]; int tokenPos = 0;

        for (int i = 0; PostfixForm[i] != '\0'; i++) {
            if (PostfixForm[i] == ' ') {
                if (tokenPos > 0) { token[tokenPos] = '\0'; ProcessToken(token, calcStack); tokenPos = 0; }
                continue;
            }
            if (tokenPos < MaxLength - 1) token[tokenPos++] = PostfixForm[i];
        }

        if (tokenPos > 0) { token[tokenPos] = '\0'; ProcessToken(token, calcStack); }

        if (calcStack.IsEmpty()) throw std::logic_error("No result");
        double result = calcStack.Get();
        if (!calcStack.IsEmpty()) throw std::logic_error("Invalid expression format");
        return result;
    }

private:
    void ProcessToken(const char* token, TStack<double>& stack) {
        if (IsOperator(token[0]) && token[1] == '\0') {
            if (stack.GetDataCount() < 2) throw std::logic_error("Not enough operands for operator");
            double b = stack.Get();
            double a = stack.Get();
            double result;
            switch (token[0]) {
            case '+': result = a + b; break;
            case '-': result = a - b; break;
            case '*': result = a * b; break;
            case '/': if (b == 0.0) throw std::runtime_error("Division by zero"); result = a / b; break;
            }
            stack.Put(result);
        }
        else {
            bool isNumber = true, hasPoint = false;
            for (int j = 0; token[j] != '\0'; j++) {
                if (j == 0 && token[j] == '-' && token[j + 1] != '\0') continue;
                if (!IsDigit(token[j]) && token[j] != '.') { isNumber = false; break; }
                if (token[j] == '.') { if (hasPoint) { isNumber = false; break; } hasPoint = true; }
            }
            if (isNumber) stack.Put(StringToDouble(token));
            else throw std::invalid_argument("Invalid token: " + std::string(token));
        }
    }
};
