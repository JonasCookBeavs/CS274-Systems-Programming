#include "llist.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    LinkedList llist;
    for(int i = 1; i < argc; i++)
    {
        if(std::string(argv[i]) == "push")
            llist.push(stoi(std::string(argv[++i])));
        else if(std::string(argv[i]) == "pop")
            llist.pop();
        else if(std::string(argv[i]) == "pushback")
            llist.pushback(stoi(std::string(argv[++i])));
        else if(std::string(argv[i]) == "popback")
            llist.popback();
        else if(std::string(argv[i]) == "delete")
            llist.del(stoi(std::string(argv[++i])));
        else if(std::string(argv[i]) == "print")
            llist.print();
    }  
    return 0;
}