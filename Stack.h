#pragma once
// Stack.h — own stack class for infix to postfix conversion (Phase 2: Stack and postfix).
#include <stdexcept>

template <typename T>
class Stack {
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) {}
    };
    Node* topNode = nullptr;
    int count = 0;

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack() { while (!isEmpty()) pop(); }

    void push(const T& value) { topNode = new Node(value, topNode); ++count; }

    T pop() {
        if (isEmpty()) throw std::runtime_error("Stack is empty");
        Node* old = topNode;
        T value = old->data;
        topNode = old->next;
        delete old;
        --count;
        return value;
    }

    T& peek() {
        if (isEmpty()) throw std::runtime_error("Stack is empty");
        return topNode->data;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }
};
