#include <cstdio>
#include <cstring>
#include <vector>

int main() {
    char format[4096];
    if (std::scanf("%4095[^\n]", format) != 1) {
        format[0] = '\0';
    }

    int nb_args = 0;
    if (std::scanf("%d", &nb_args) != 1) {
        nb_args = 0;
    }

    std::vector<int> args(nb_args);
    for (int i = 0; i < nb_args; ++i) {
        std::scanf("%d", &args[i]);
    }

    int remplaces = 0;
    int manquants = 0;
    std::size_t len = std::strlen(format);

    for (std::size_t i = 0; i < len; ) {
        if (i + 2 < len && format[i] == '{' &&
            format[i + 1] >= '0' && format[i + 1] <= '9' &&
            format[i + 2] == '}') {
            
            int index = format[i + 1] - '0';
            if (index < nb_args) {
                std::printf("%d", args[index]);
                ++remplaces;
            } else {
                std::printf("{%d}", index);
                ++manquants;
            }
            i += 3;
        } else {
            std::putchar(format[i]);
            ++i;
        }
    }

    std::printf("\nREMPLACES %d\nMANQUANTS %d\n", remplaces, manquants);

    return 0;
}
