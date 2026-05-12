# PRIM - EQUIPE 1

- Maxence TOURNAUD
- Soan GVOKA
- Antonin GUILLOT
- Tony UY
- Arthur PINEL

## Répartition des taches LOT_E

- Antonin : Tache E.1
- Arthur : Tache E.2
- Tony : Tache E.3
- Soan : Tache E.4
- Maxence : Tache E.5


## Lien sujet
[https://prim.pedago.ensiie.fr](https://prim.pedago.ensiie.fr)


## TODO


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
