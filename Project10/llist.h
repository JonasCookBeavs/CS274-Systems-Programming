#include <memory>

#pragma once

class Node
{
    private:
    public:
        int data;
        std::unique_ptr<Node> next = nullptr;
        Node(int data, std::unique_ptr<Node> next_input) : data{data} {
            next = std::move(next_input);
        };
        ~Node() = default;
};

class LinkedList
{
    private:
    public:
        std::unique_ptr<Node> head = nullptr;
        LinkedList() {};
        ~LinkedList() = default;
        void push(int value);
        int pop();
        void pushback(int value);
        int popback();
        bool del(int value);
        void print();
};