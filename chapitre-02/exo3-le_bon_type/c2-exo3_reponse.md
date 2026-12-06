# Exercice 3 — Le bon type

Les choix ci-dessous supposent des types entiers de largeur fixe (comme en C avec `<stdint.h>`) et des températures pouvant comporter des décimales.

| Valeur | Type adapté | Pourquoi | Opération que le type refuse |
|---|---|---|---|
| Âge | `uint8_t` (entier non signé sur 8 bits) | Un âge exprimé en années est entier et tient largement dans l’intervalle 0 à 255. | Il refuse une valeur négative, par exemple `-3`. |
| Nombre d’habitants de la Terre | `uint64_t` (entier non signé sur 64 bits) | Un compte d’habitants est entier, positif, et peut dépasser la limite d’un entier 32 bits. | Il refuse une valeur fractionnaire, par exemple `8,2` habitants. |
| Température en degrés | `double` | Une température peut être négative et comporter des décimales. | Elle ne peut pas être utilisée directement comme indice entier d’un tableau sans conversion. |
| Caractère saisi au clavier | `char` | Un seul caractère est stocké, par exemple `'A'`. | Il refuse une chaîne de plusieurs caractères comme `"Bonjour"`. |
| Nombre de pixels d’une image de 4000 × 3000 | `uint32_t` | Le produit vaut 12 000 000 pixels, un entier positif qui tient dans 32 bits. | Il refuse un nombre fractionnaire de pixels, par exemple `12 000 000,5`. |
| Solde bancaire en francs CFA | `int64_t` | Le montant en francs CFA est entier ; le signe permet de représenter un découvert et 64 bits offrent une grande plage. | Il refuse une somme avec une fraction de franc, par exemple `2500,75` francs. |

Un entier non signé convient aux quantités qui ne peuvent pas être négatives. Le solde bancaire est signé pour pouvoir représenter un montant négatif. Pour une température, `double` est préférable à un entier car il conserve les fractions de degré.
