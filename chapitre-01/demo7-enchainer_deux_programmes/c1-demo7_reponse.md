# Démonstration — enchaîner deux programmes

Le programme précédent lit un entier et renvoie `0` s'il est pair, `1` s'il est impair. En lui envoyant `4`, le programme suivant n'affiche `pair` que si le premier a renvoyé zéro.

Unix (une ligne) :

```sh
printf '4\n' | ./programme && echo pair
```

Windows `cmd.exe` (une ligne) :

```bat
echo 4 | programme.exe & if not errorlevel 1 echo pair
```

La condition Windows `if not errorlevel 1` signifie que le code de sortie est inférieur à 1 ; pour ce programme, cela correspond au code `0`. Si l'entrée est impaire, le premier programme renvoie `1` et `pair` n'est pas affiché. Cette chaîne conditionnelle est le principe utilisé par un système de construction pour lancer une étape seulement si la précédente a réussi.