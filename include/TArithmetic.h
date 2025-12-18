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
