#include <iostream>
#include "unique_ptr.cpp"
int main()
{
    VS::unique_ptr<int> tt(10);
    std::cout << *tt.get() << "\n";
    std::cout << "Hello World" << "\n";
    return 0;
}
