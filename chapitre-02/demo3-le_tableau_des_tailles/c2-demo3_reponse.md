# Démo — tailles des types C++ avec `sizeof`

## Programme

Le programme affiche la taille en octets des onze types de la liste. `void` est le douzième type évoqué dans l’exercice, mais `sizeof(void)` n’est pas valide en C++ standard : `void` ne représente pas un objet dont on peut mesurer la taille.

```cpp
#include <iostream>

int main() {
    std::cout << "bool          : " << sizeof(bool) << " octet(s)\n";
    std::cout << "char          : " << sizeof(char) << " octet(s)\n";
    std::cout << "unsigned char : " << sizeof(unsigned char) << " octet(s)\n";
    std::cout << "short         : " << sizeof(short) << " octet(s)\n";
    std::cout << "int           : " << sizeof(int) << " octet(s)\n";
    std::cout << "long          : " << sizeof(long) << " octet(s)\n";
    std::cout << "long long     : " << sizeof(long long) << " octet(s)\n";
    std::cout << "unsigned int  : " << sizeof(unsigned int) << " octet(s)\n";
    std::cout << "float         : " << sizeof(float) << " octet(s)\n";
    std::cout << "double        : " << sizeof(double) << " octet(s)\n";
    std::cout << "long double   : " << sizeof(long double) << " octet(s)\n";
}
```

Pour essayer `void`, ajouter temporairement cette ligne dans `main`, puis compiler :

```cpp
std::cout << sizeof(void) << '\n';
```

Avec GCC, on peut demander une vérification stricte ainsi :

```sh
g++ -std=c++17 -pedantic-errors demo.cpp
```

Diagnostic GCC typique :

```text
error: invalid application of ‘sizeof’ to a void type
```

Le message exact dépend du compilateur. Microsoft Visual C++ signale cette erreur sous le code C2070, « 'void': illegal sizeof operand ». [Documentation Microsoft Learn — C2070](https://learn.microsoft.com/en-us/cpp/error-messages/compiler-errors-1/compiler-error-c2070?view=msvc-170)

## Exemple de tailles observées

Sur des configurations x86-64 courantes, on obtient généralement :

| Type | Linux x86-64 (GCC) | Windows x64 (MSVC) |
|---|---:|---:|
| `bool` | 1 | 1 |
| `char` | 1 | 1 |
| `unsigned char` | 1 | 1 |
| `short` | 2 | 2 |
| `int` | 4 | 4 |
| `long` | 8 | 4 |
| `long long` | 8 | 8 |
| `unsigned int` | 4 | 4 |
| `float` | 4 | 4 |
| `double` | 8 | 8 |
| `long double` | 16 | 8 |

Ces tailles sont des exemples courants, pas des constantes garanties par C++. Il faut comparer les valeurs réellement affichées sur les machines utilisées. Sur ces deux configurations, `long` change de taille. Un programme qui suppose que `long` fait toujours 8 octets peut donc mal représenter des données ou calculer incorrectement la taille d’une structure sous Windows.

## Nombre de valeurs représentables

Un espace de `n` octets contient `8n` bits et donc `2^(8n)` configurations de bits. Un type entier non signé de `n` octets représente `2^(8n)` valeurs, de `0` à `2^(8n) - 1`. Si le plus petit type entier observé occupe un octet, `unsigned char` peut représenter 256 valeurs distinctes.

La taille en octets ne détermine toutefois pas à elle seule le nombre de valeurs d’un type. `bool` occupe généralement un octet, mais ne représente que `false` et `true`, soit deux valeurs. Les types flottants utilisent également leurs bits selon une représentation différente de celle d’un entier non signé.