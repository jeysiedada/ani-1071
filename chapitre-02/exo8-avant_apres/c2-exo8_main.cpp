#include <iostream>

int main()
{
    int a = 3;
    int b = a++ + 1;
    int c = ++a + 2;

    std::cout << "a = " << a << '\n';
    std::cout << "b = " << b << '\n';
    std::cout << "c = " << c << '\n';

    return 0;
}
