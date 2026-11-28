#include "llist.h"
#include <iostream>
#include <stdexcept>

void LinkedList::push(int value)
{
    Node *n = new Node(value, head);
    head = n;
}

int LinkedList::pop()
{
    if (head == nullptr)
        throw std::out_of_range("pop on empty list");
    Node *n = head;
    int val = n->data;
    head = head->next;
    delete n;
    return val;
}

void LinkedList::pushback(int value)
{
    if(head == nullptr)
    {
        head = new Node(value, nullptr);
        return;
    }
    Node *new_node = new Node(value, nullptr);
    Node *n = head;
    while (n->next != nullptr)
    {
        n = n->next;
    }
    n->next = new_node;
}

int LinkedList::popback()
{
    if (head == nullptr)
        throw std::out_of_range("popback on empty list");
    
    if (head->next == nullptr)
    {
        int value = head->data;
        delete head;
        head = nullptr;
        return value;
    }

    Node *prev = head;
    Node *n = head->next;
    while (n->next != nullptr)
    {
        prev = n;
        n = n->next;
    }

    int value = n->data;
    prev->next = nullptr;
    delete n;
    return value;
}

bool LinkedList::del(int value)
{
    if(head == nullptr)
        return false;
    if(head->data == value)
    {
        delete head;
        return true;
    }
    if(head->next == nullptr)
        return false;
    Node *prev = head;
    Node *n = head->next;
    while (n->next != nullptr && n->data != value)
    {
        n = n->next;
        prev = prev->next;
    }
    if (n->data == value)
    {
        prev->next = n->next;
        delete n;
        return true;
    }
    return false;
}

void LinkedList::print()
{
    if (head == nullptr)
    {
        std::cout << "[EMPTY]\n";
        return;
    }

    Node *n = head;
    std::cout << "(" << n->data << ")";
    if (n->next != nullptr)
    {
        n = n->next;
        while (n->next != nullptr)
        {
            std::cout << "->(" << n->data << ")";
            n = n->next;
        }
        std::cout << "->(" << n->data << ")";
    }
    std::cout << "\n";
}

LinkedList::~LinkedList()
{
    Node *current = head;
    while (current != nullptr)
    {
        Node *next = current->next;
        delete current;
        current = next;
    }
}