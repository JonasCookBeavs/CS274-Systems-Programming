#include <iostream>
#include <format>
#include <algorithm>

/*

Q1: Foo edits a copy instead of the actual thing
Q2: We have to delete the data to account for different size data being assigned

*/

class MyData {
    int *data;
    int size;
public:
    MyData(int size) : data{new int[size]}, size{size} { std::cout << std::format("=== CTOR: size {}\n", size); }
    ~MyData() { std::cout << "=== DTOR\n"; delete[] data; }
    MyData(const MyData& other) : data{ new int[other.size] } {
        std::copy(other.data, other.data + other.size, data);
        std::cout << "== Copy constructor\n";
    }
    MyData& operator=(const MyData& other) {
        std::cout << "== Copy assignment operator\n";
        if (this == &other) return *this;
        if (this->data != nullptr) delete this->data;
        std::copy(other.data, other.data + other.size, data);
        return *this;
    }

    int& at(int i) { return data[i]; }
};

void foo(MyData d)
{
    d.at(2) = 3;
}

int main()
{
    // SECTION I

    std::cout << "Creating d0\n";
    auto d0 = MyData(5);
    std::cout << "Calling foo(d0)\n";
    foo(d0);

    std::cout << std::format("d0.at(2) = {}\n", d0.at(2));

    // SECTION II

    
    d0.at(3) = 99;

    std::cout << "Creating d1\n";
    auto d1 = d0;

    std::cout << std::format("d0.at(3) = {}, d1.at(3) = {}\n", d0.at(3), d1.at(3));
    

    // SECTION III

    
    std::cout << "Creating d2\n";
    MyData d2(10);
    std::cout << "Assigning d2 = d0\n";
    d2 = d0;

    std::cout << std::format("d0.at(3) = {}, d2.at(3) = {}\n", d0.at(3), d2.at(3));

    std::cout << "Exiting\n";
    
}