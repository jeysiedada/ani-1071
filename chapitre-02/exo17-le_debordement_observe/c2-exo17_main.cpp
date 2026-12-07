#include <iostream>
#include <iomanip>
#include <limits>
#include <type_traits>
#include <string>

// Le calcul est fait dans le type non signe de meme largeur.
// Son debordement est defini modulo 2^N en C++.
template <typename Signed>
void observer(const std::string& nom, bool decalage)
{
    using Unsigned = typename std::make_unsigned<Signed>::type;
    Unsigned x = 1;
    const int bits = std::numeric_limits<Unsigned>::digits;

    std::cout << "\n" << nom << " (" << bits << " bits), "
              << (decalage ? "x <<= 1" : "x *= 2") << '\n';

    for (int tour = 1; tour <= bits + 1; ++tour)
    {
        std::cout << "Tour " << std::setw(2) << tour << " : " << x << '\n';
        if (decalage)
            x <<= 1;
        else
            x *= 2;
    }
}

int main()
{
    std::cout << "OBSERVATION DU DEBORDEMENT\n";
    std::cout << "Calculs effectues avec les types non signes correspondants.\n";

    observer<int>("int", false);
    observer<long long>("long long", false);
    observer<unsigned int>("unsigned int", false);

    observer<int>("int", true);
    observer<long long>("long long", true);
    observer<unsigned int>("unsigned int", true);

    return 0;
}
