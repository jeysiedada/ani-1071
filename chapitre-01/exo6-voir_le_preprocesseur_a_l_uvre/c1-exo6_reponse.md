# Réponse — voir le préprocesseur à l'œuvre

La commande `clang++ -E bonjour.cpp > sortie.txt` arrête le traitement après le préprocesseur : elle ne compile pas le programme et ne crée pas d'exécutable. Pour compter les lignes sur la machine utilisée, exécuter `wc -l sortie.txt` (ou, dans PowerShell, `(Get-Content .\sortie.txt).Count`).

Le résultat dépasse largement les six lignes du fichier source, car le préprocesseur remplace chaque `#include` par le contenu de l'en-tête et de ses dépendances. Il ajoute aussi des marqueurs de lignes, qui indiquent l'origine des portions de texte. Le nombre exact dépend de `bonjour.cpp`, de la version de Clang et de sa bibliothèque standard ; il faut donc relever la valeur affichée par la commande de comptage plutôt que supposer un nombre universel.