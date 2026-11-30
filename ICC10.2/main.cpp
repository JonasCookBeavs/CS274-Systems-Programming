#include <iostream>
#include <memory>

/*
P2: You can't copy unique pointers
P3: g is destroyed after the end of main
    I think that the pointer calls delete on itself when it falls out of scope
P4: g is destroyed before the end of main, I think after do_stuff_3 is called. This is because a is the owner now and falls out of scope
P5: g is no longer the owner, so it cannot be passed into do_stuff_2
*/

class Foo {
    std::string id;
public:
    Foo(std::string id) : id{id} { std::cout << id << ": ctor\n"; }
    ~Foo() { std::cout << id << ": dtor\n"; }
    void bar() { std::cout << id << ": bar called\n"; }
};

void do_stuff_function(Foo *a)
{
    a->bar();
}

void do_stuff_function_2(std::unique_ptr<Foo>& a)
{
    a->bar();
}

void do_stuff_function_3(std::unique_ptr<Foo> a)
{
    a->bar();
}

int main()
{
    Foo *f = new Foo("f");
    std::unique_ptr<Foo> g = std::make_unique<Foo>("g");
    do_stuff_function(f);
    do_stuff_function_2(g);
    do_stuff_function_3(std::move(g));
    delete f;
    std::cout << "All done\n";
}