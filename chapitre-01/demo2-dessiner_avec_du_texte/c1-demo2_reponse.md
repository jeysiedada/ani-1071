# Réponse — dessiner avec du texte

Le programme ci-dessous dessine un rectangle de 7 lignes sur 20 colonnes, avec une bordure de `#` et un intérieur vide. Il utilise sept appels à `printf`, sans boucle.

```cpp
#include <cstdio>
int main() {
    printf("####################\n");
    printf("#                  #\n");
    printf("#                  #\n");
    printf("#                  #\n");
    printf("#                  #\n");
    printf("#                  #\n");
    printf("####################\n");
    return 0;
}
```

Nombre de lignes de code : **11** (en comptant l'en-tête, la fonction et son retour, sans compter les lignes Markdown).