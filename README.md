# PRIN

**Équipe 1 :** Maxence TOURNAUD · Soan GVOKA · Antonin GUILLOT · Tony UY · Arthur PINEL

PRIN est un simulateur de particules en temps réel développé en C avec OpenGL. Il s'agit du dernier lot d'un projet académique, le **lot H**, qui était un lot libre nous avons choisi de faire évoluer le simulateur existant vers une application interactive en temps réel.

> La branche `lot_h_test` contient les tests associés à ce lot.

## Présentation

### Contexte

Les lots précédents posaient les bases du simulateur : la physique, les particules, les sources. Le rendu était alors **hors-ligne** la simulation tournait sans affichage et produisait des images au format `.pbm` en sortie. Avec le lot H, nous avons ajouté un affichage en direct, une interface utilisateur et la possibilité d'interagir avec la simulation pendant qu'elle tourne.

L'objectif du lot H était de transformer le simulateur hors-ligne développé dans les lots précédents en une application interactive temps réel permettant de visualiser et de modifier la simulation pendant son exécution.

### Simulation

Chaque particule possède une **masse**, une **vitesse** et un **rayon de répulsion** lorsque deux particules sont trop proches, elles se repoussent.

Les **sources** sont des points fixes dans la scène qui n'obéissent pas à la physique. Elles exercent une force sur les particules environnantes, attractive ou répulsive, selon leur intensité. Les particules et les sources sont placées à des positions aléatoires dans la scène.

La distribution initiale des particules peut suivre une loi **uniforme** ou une loi **normale**.

### Contrôles

| Action            | Touche                  |
|-------------------|-------------------------|
| Se déplacer       | Z S Q D                 |
| Tourner la caméra | Touches directionnelles |

### Interface utilisateur

Un panneau de contrôle flottant permet de modifier l'environnement en temps réel :

- **Simulation** nombre de particules et de sources, facteur de vitesse, pause, réinitialisation
- **Particules** masse minimale et maximale, taille, rayon de répulsion, type de distribution
- **Sources** intensité de la force, taille
- **Environnement** dimensions de la scène
- **Rendu** skybox, lumière ambiante, position et couleur de la source lumineuse, FPS maximum
- **Statistiques** FPS en temps réel, temps de calcul physique et temps de rendu par image

### Moteur de rendu

Le rendu est géré par un moteur 3D maison utilisant OpenGL 3.3 Core.

Le moteur repose sur un pipeline de rendu basé sur OpenGL et le pipeline programmable du GPU, composé de shaders GLSL, de buffers de sommets (VBO), d'index (EBO) et d'objets de sommets (VAO). La scène est affichée à l'aide d'une caméra perspective permettant de naviguer librement dans l'environnement.

Il s'appuie également sur une bibliothèque de calcul vectoriel et matriciel développée dans le cadre du projet. Celle-ci fournit les opérations nécessaires aux transformations 3D, au calcul des matrices de vue et de projection ainsi qu'aux différents calculs géométriques utilisés par le moteur.

Le moteur implémente notamment les fonctionnalités suivantes :

- **Caméra 3D perspective** : navigation libre dans la scène à l’aide de matrices de vue et de projection
- **Instanced rendering** : toutes les particules partagent la même géométrie et sont dessinées en un unique appel OpenGL, réduisant fortement le coût CPU du rendu
- **Éclairage de Phong** : calcul des composantes ambiante, diffuse et spéculaire afin d'améliorer la perception du relief et de la profondeur
- **Skybox** : rendu d'un environnement panoramique entourant la scène, avec quatre environnements disponibles
- **Maillages procéduraux** : génération de sphères et de cubes directement en mémoire sans chargement de modèles externes
- **Clipping GPU (near/far planes)** : élimination automatique des fragments hors du volume de vue lors de la transformation en clip space

Le détail de ces implémentation est dans la documentation.

### Performances

L'application commence à ralentir au-delà de **1000 particules**. Le calcul physique, en particulier le calcul des distances entre chaque paire de particules, est l'opération la plus coûteuse son coût augmente quadratiquement avec le nombre de particules.

Voici le résultat des tests que nous avont réaliser sur les machines de l'école :

| Particules | FPS | Physic time | Render time |
|------------|-----|-------------|-------------|
| TODO       | 000 | TODO        |             |
| TODO       | 000 | TODO        |             |
| TODO       | 000 | TODO        |             |
| TODO       | 000 | TODO        |             |
| TODO       | 000 | TODO        |             |

> Pour chaque test de nombre de source est à 10

Une piste d'amélioration serait l'implémentation d'une structure spatiale de type **octree**, qui permettrait de réduire significativement le nombre de distances à calculer en ne considérant que les particules proches.

## Répartition des tâches

Voici une vision globale de la répartition des taches vous pouvez les consulter plus en détail dans le fichier [LOG_H.md](LOT_H.md)

| Tâche | Responsable | Description                                  |
|-------|-------------|----------------------------------------------|
| H.1   | Antonin     | Bibliothèque de calcul matriciel (4×4, 3×3)  |
| H.2   | Arthur      | Moteur de rendu 3D OpenGL                    |
| H.3   | Tony        | Interface utilisateur temps réel             |
| H.4   | Maxence     | Fonctionnalités de simulation temps réel     |
| H.5   | Soan        | Bibliothèque d'abstraction fenêtre et inputs |

## Dépendances

| Bibliothèque                                                       | Rôle                                                      |
|--------------------------------------------------------------------|-----------------------------------------------------------|
| [OpenGL](https://www.opengl.org/) / [GLAD](https://glad.dav1d.de/) | API de rendu graphique sur le GPU                         |
| [GLFW](https://www.glfw.org/)                                      | Gestion des inputs et de la fenêtre (Windows, Mac, Linux) |
| [stb_image](https://github.com/nothings/stb)                       | Chargement d'images (PNG, JPEG, …) en données RGBA        |
| [Nuklear](https://github.com/Immediate-Mode-UI/Nuklear)            | Interface utilisateur (boutons, widgets, …)               |
| [incbin](https://github.com/graphitemaster/incbin)                 | Intégration de ressources directement dans l'exécutable   |

## Compilation

### Avec Make

> **Prérequis système :** OpenGL et GLFW doivent être installés.

**Linux :**
```bash
sudo apt install libgl-dev libglfw3-dev       # Debian/Ubuntu
sudo pacman -S mesa glfw                       # Arch Linux
```

**Windows :** rien à installer, OpenGL est fourni par les drivers GPU et GLFW par le submodule.

```bash
make clean && make
```

### Avec CMake

> **Prérequis système :** OpenGL doit être installé.

**Linux :**
```bash
sudo apt install libgl-dev       # Debian/Ubuntu
sudo pacman -S mesa              # Arch Linux
```

**Windows / Mac :** rien à installer.

GLFW peut être compilé localement via le submodule :
```bash
git submodule init
git submodule update
```

Puis :
```bash
cmake -B build
cmake --build build
```

Ou via le wrapper fourni :
```bash
make cmake
```

## Configuration

Au lancement, le programme demande interactivement les paramètres de la simulation. Il est possible de les définir à l'avance via des variables d'environnement pour éviter cette étape.

### Variables d'environnement

| Variable          | Description                                                   |
|-------------------|---------------------------------------------------------------|
| `nb_particules`   | Nombre de particules initial                                  |
| `rayon_particule` | Rayon de répulsion des particules                             |
| `nb_sources`      | Nombre de sources initial                                     |
| `force_sources`   | Intensité de la force des sources                             |
| `env_width`       | Largeur de l'environnement                                    |
| `env_height`      | Hauteur de l'environnement                                    |
| `loi`             | Type de distribution (`1` = uniforme, `2` = normale)          |
| `print_config`    | Afficher la configuration au lancement (`1` = oui, `0` = non) |

### Utilisation

Les variables peuvent être définies manuellement :

```bash
export nb_particules=100
export nb_sources=10
# ...
```

Ou en utilisant le fichier de configuration fourni dans `utils/` :

```bash
source utils/config.sh
```
## Documentation

La documentation du projet est générée avec Doxygen.

On peut la générer à l'aide de la commande :

```bash
doxygen Doxyfile
```

On peut ensuite ouvrir dans un navigateur web le fichier `index.html` pour consulter la documentation :

```bash
doxygen/html/index.html
```

## Captures d'écran

Les captures d'écran vont des plus récente aux plus ancienne

<img src="assets/image/screenshot/particule_skyvoid_4.png"/>

<img src="assets/image/screenshot/particule_skyvoid_3.png"/>

<img src="assets/image/screenshot/yokohama.png"/>

<img src="assets/image/screenshot/sanfransisco.png"/>

<img src="assets/image/screenshot/sanfransisco_2.png"/>

<img src="assets/image/screenshot/powerlines.png"/>

<img src="assets/image/screenshot/particule_skyvoid_5.png"/>

<img src="assets/image/screenshot/particule_skyvoid_2.png"/>

<img src="assets/image/screenshot/particule_skyvoid_1.png"/>
