#include "uincampus/calculs.hpp"
#include <iostream>
#include <array>

int main()
{
    const std::array notes{12.0, 14.0, 16.0};

    std::cout << "Moyenne : "
              << uin::moyenne(notes) << '\n';

    return 0;
}