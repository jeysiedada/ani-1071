# Exercice 11 — Les nombres premiers

Le programme parcourt les entiers de 2 à 99. Pour chacun, il essaie les diviseurs à partir de 2. Dès qu’un diviseur exact est trouvé, `estPremier` passe à `false` et `break` arrête la boucle intérieure. Si aucun diviseur n’est trouvé, le nombre est affiché.

Il suffit de tester jusqu’à la racine carrée du nombre : si un nombre possède un diviseur supérieur à sa racine carrée, il possède aussi un diviseur correspondant plus petit que cette racine. La condition `diviseur * diviseur <= nombre` évite d’avoir à calculer la racine carrée.
