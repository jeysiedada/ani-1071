# Demo 2 — Le rebond

## Principe

À chaque pas de temps de `0,01 s`, on met à jour la position et la vitesse sous l’effet de la gravité. Quand la balle passe sous le sol (`y < 0`), on la replace à `y = 0` et on inverse sa vitesse en la multipliant par `-0,8`. On compte alors un rebond. La simulation s’arrête dès que la vitesse juste après un rebond est inférieure à `0,1 m/s`.

## Code à intégrer au programme du cours

Conserver les valeurs initiales `y` et `v` du programme du cours, puis remplacer sa boucle de simulation par cette logique (adapter les noms si le programme emploie d’autres variables) :

```python
dt = 0.01
g = 9.81
coefficient_rebond = 0.8
seuil_vitesse = 0.1

nombre_rebonds = 0
hauteur_max = y
hauteurs_apres_rebond = []

while True:
    # Mise à jour de la vitesse et de la position pendant un pas.
    v -= g * dt
    y += v * dt
    hauteur_max = max(hauteur_max, y)

    if y < 0:
        y = 0
        v *= -coefficient_rebond
        nombre_rebonds += 1

        # La hauteur au sommet du rebond suivant est v² / (2g).
        hauteur_rebond = v**2 / (2 * g)
        hauteurs_apres_rebond.append(hauteur_rebond)
        print(f"Rebond {nombre_rebonds} : hauteur maximale = {hauteur_rebond:.4f} m")

        if abs(v) < seuil_vitesse:
            break

print(f"Nombre de rebonds : {nombre_rebonds}")
```

Si le programme du cours met à jour `y` et `v` dans un ordre différent, garder son schéma d’intégration et placer la détection du contact avec le sol après la mise à jour du pas. Le pas `0,01 s` évite le problème indiqué dans l’énoncé avec `0,1 s`.

## Résultat attendu

Les hauteurs maximales calculées après les rebonds décroissent : après chaque contact, la vitesse verticale est multipliée en valeur absolue par `0,8`, donc la hauteur théorique suivante est multipliée par `0,8² = 0,64`. Le nombre précis de rebonds dépend de la hauteur et de la vitesse initiales du programme du cours ; ces valeurs ne figurent pas dans l’énoncé fourni.
