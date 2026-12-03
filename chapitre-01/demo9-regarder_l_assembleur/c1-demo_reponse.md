# Regarder l'assembleur

Pour produire le fichier assembleur lisible sans créer d'exécutable :

```sh
clang++ -S bonjour.cpp -o bonjour.s
```

Dans `bonjour.s`, repérez ces trois éléments. Leur écriture précise varie selon le système et le compilateur :

1. **L'étiquette `main`** : elle marque le début du code de la fonction `main` (par exemple `main:`).
2. **L'appel à `printf`** : il correspond à l'appel de la fonction qui affiche le texte (par exemple `call printf` ou `call printf@PLT`).
3. **La valeur de retour** : dans l'assembleur x86-64 courant, `return 0;` se traduit généralement par le placement de `0` dans le registre de retour (`eax` ou `rax`) avant l'instruction de retour (`ret`).

Le compilateur a traduit les instructions C++ en opérations machine représentées ici sous une forme textuelle. Les noms de registres, les directives et la forme exacte de l'appel dépendent de la cible choisie ; il suffit de constater la présence de ces trois éléments.
