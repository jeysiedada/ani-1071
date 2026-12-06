# Exercice 2 — Somme et moyenne

```python
nombres = [int(input(f"Entier {i} : ")) for i in range(1, 6)]

somme = sum(nombres)
moyenne = somme / 5

print(f"Somme : {somme}")
print(f"Moyenne : {moyenne}")
```

La division `/` conserve la partie décimale. Par exemple, pour `7, 8, 9, 10, 10`, la somme vaut `44` et la moyenne vaut `8.8`.
