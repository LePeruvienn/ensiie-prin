# PRIM - EQUIPE 1

- Maxence TOURNAUD
- Soan GVOKA
- Antonin GUILLOT
- Tony UY
- Arthur PINEL

## TODO

- A chaque itération, si, au cours du déplacement, une particule vient à rencontrer le bord de l'espace, elle rebondit dessus et sa vitesse est modifiée comme une réflexion sur un miroir. Si une particule rencontre une autre particule au cours de son déplacement, il ne se passe rien. \

- A l'issue d'un déplacement, si deux particules sont à une distance inférieure à R, elles se repoussent. Plus précisément, chaque particule regarde l'ensemble de ses voisines à distance inférieure à R, calcule le barycentre de leurs positions (autrement dit la position égale à la moyenne de ces positions) et modifie sa vitesse pour s'éloigner de ce barycentre. Si le barycentre est exactement sur l'emplacement de la particule, la nouvelle vitesse est choisie aléatoirement. Attention, on rappelle que la vitesse est toujours un vecteur unitaire.\

- Spawn aléatoirement les particules sur l'env




## Conventions

### GIT

#### Branches

Les noms des branches doivent respecter respecter la nomanclature suivante :

```
lot_x
```

Avec `x` la **lettre du lot**.

Exemple :

```
lot_a
```

#### Commits

Tout les commits et commentaire doivent être écrit en **français**.

Voci un exemple de commits :

```bash
git commit -m "Tache X.Y: Description de mon commit"
```

- Avec `X` la **lettre** associé à votre lot.
- Et `Y` le numéro de tâche associé.

Exemple :

```bash
git commit -m "Tache A.1: Ajout du fichier gantt.gan"
```

### Code

#### Variables

```c
#define FOO 1
#define FOO_BAR 2

int foo = 1;
int foo_bar = 2;
```

#### Fonctions

```c
int foo()
{
    // Contenue de la fonction
}
```


#### Boucles, conditions

```c
for (unsigned int i = 0; i < 10; i++)
{
    // Contenue de la boucle
}

if(true)
{
    // Contenue de la condition
}

if(true) // si seulement sur une ligne
    foo();

if(true)
{
    // Contenue de la condition
}
else if (false)
{

}
else
{

}
```

#### Headers

Exemple fichier `foo.h`.

```h
#ifndef FOO_H
#define FOO_H

// Contenue du fichier ...

#endif // FOO_H
```
