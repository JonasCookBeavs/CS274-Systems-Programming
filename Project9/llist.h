 #pragma once

class Node
{
    private:
    public:
        int data;
        Node* next = nullptr;
        Node(int data, Node* next) : data{data}, next{next} {};
        ~Node() = default;
};

class LinkedList
{
    private:
    public:
        Node* head = nullptr;
        LinkedList() {};
        ~LinkedList(); // TODO
        void push(int value);
        int pop();
        void pushback(int value);
        int popback();
        bool del(int value);
        void print();
};