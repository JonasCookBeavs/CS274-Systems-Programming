#include "llist.h"
#include <iostream>
#include <stdexcept>
#include <memory>

void LinkedList::push(int value)
{
    auto n = std::make_unique<Node>(value, nullptr);
    n->next = std::move(head);
    head = std::move(n);
}

int LinkedList::pop()
{
    if (head == nullptr)
        throw std::out_of_range("pop on empty list");
    int val = head->data;
    head = std::move(head->next);
    return val;
}

void LinkedList::pushback(int value)
{
    if (head == nullptr)
    {
        push(value);
        return;
    }
    Node* n = head.get();
    while (n->next != nullptr)
    {
        n = n->next.get();
    }
    n->next = std::move(std::make_unique<Node>(value, nullptr));
}

int LinkedList::popback()
{
    if (head == nullptr)
        throw std::out_of_range("popback on empty list");

    if (head->next == nullptr)
    {
        int value = head->data;
        auto remove = std::move(head);
        return value;
    }

    Node *prev = head.get();
    Node *n = head->next.get();
    while (n->next != nullptr)
    {
        prev = n;
        n = n->next.get();
    }

    int value = n->data;
    auto remove = std::move(prev->next);
    return value;
}

bool LinkedList::del(int value)
{
    if (head == nullptr)
        return false;
    if (head->data == value)
    {
        head = std::move(head->next);
        return true;
    }
    if (head->next == nullptr)
        return false;

    Node *prev = head.get();
    Node *n = head->next.get();
    while (n->next != nullptr && n->data != value)
    {
        n = n->next.get();
        prev = prev->next.get();
    }
    if (n->data == value)
    {
        prev->next = std::move(n->next);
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

    Node *n = head.get();
    std::cout << "(" << n->data << ")";
    if (n->next != nullptr)
    {
        n = n->next.get();
        while (n->next != nullptr)
        {
            std::cout << "->(" << n->data << ")";
            n = n->next.get();
        }
        std::cout << "->(" << n->data << ")";
    }
    std::cout << "\n";
}