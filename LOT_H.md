# LOT H

## Description

L'objectif est de transformer le simulateur de particules développé lors des lots précédents en une application interactive temps réel.

Alors que les versions précédentes produisaient uniquement des images hors-ligne au format `.pbm`, ce lot introduit un moteur de rendu 3D OpenGL permettant de visualiser la simulation en direct. Il ajoute également une interface graphique pour modifier les paramètres pendant l'exécution, ainsi qu'une couche d'abstraction des entrées et du système de fenêtrage afin de faciliter l'interaction avec l'application.

## Répartition des taches

### Tache H.1 : Bibliothèque de calcul matricielle

**Responsable** : Antonin GUILLOT

L'objectif de cette tâche est de mettre en place une bibliothèque de calcul matriciel supportant des matrices de taille 4x4 et 3x3 afin de faciliter les calculs du rendu 3D, notamment pour les matrices de modèle, vue et projection (modèle MVP).

Les matrices devront pouvoir effectuer :
- des additions,
- des soustractions,
- des multiplications par une autre matrice de même taille,
- des multiplicationq par un nombre,
- des transpositions.

Il y a également des tests fonctionnels qui ont été écrits dans la branche lot_h_test.

### Tache H.2 : Mise en place d'un moteur de rendu 3D

**Responsable** : Arthur PINEL

Dans cette partie, il s'agit de remplacer le rendu hors-ligne (export en `.pbm`) par un affichage 3D en temps réel dans une fenêtre. Le moteur de rendu doit être développé from scratch en C avec OpenGL.

**Caméra** : Mettre en place une caméra 3D perspective permettant de naviguer librement dans la scène :
- Calcul des matrices de vue et de projection à partir de la bibliothèque matricielle développée en H.1

**Pipeline de rendu** : Mettre en place un pipeline de rendu 3D complet,

- **Rendu instancié** : les particules et les sources doivent être envoyées au GPU en un seul appel afin de limiter la charge de rendu
- **Éclairage Phong** : implémenter un éclairage en shader GLSL avec les composantes ambiante, diffuse et spéculaire. La position et la couleur de la lumière doivent être modifiables en temps réel
- **Skybox** : mettre en place un fond panoramique via une cubemap, avec 4 environnements disponibles : Skyvoid, Powerlines, San Francisco et Yokohama
- **Maillages procéduraux** : les géométries (sphères, cubes, lignes) doivent être générées directement en mémoire sans chargement de fichiers externes

**Gestion des ressources** : Mettre en place un gestionnaire de ressources (shaders, textures) supportant deux modes de chargement 

- en *runtime* depuis le disque
- en *compile-time* avec les ressources intégrées directement dans l'exécutable via `incbin`.

### Tache H.3 : Interface utilisateur graphique

**Responsable** : Tony UY

Le but est d'intégrer la lib Nuklear (GUI immédiat) branchée sur GLFW et OpenGL pour pouvoir piloter toute la simu 3D en temps réel.
- **Panneau de contrôle** : boutons Start/Pause/Restart, sliders pour la vitesse temporelle, et inputs pour ajuster la taille de la boîte (largeur, hauteur, longueur).
- **Contrôle particules & sources** : affichage et édition directe au clavier (avec des boutons +/- à côté) pour changer le nombre de particules/sources à la volée. Réglages des masses, rayon et intensité, plus un bouton pour choisir la loi de génération (uniforme ou normale).
- **Graphisme & Lumière** : sliders de scale en % pour la taille d'affichage, sélecteur de skybox, réglages de la position de la lumière (X, Y, Z) et choix de sa couleur avec un vrai color picker visuel.
- **HUD de Performances** : petite fenêtre à part en haut à droite pour checker les FPS en temps réel, fixer un Max FPS, et afficher la latence en ms du rendu et de la physique (pratique pour voir ce qui fait ramer la machine).

*(Précision importante : mon travail s'est concentré à 100% sur le design, l'implémentation graphique et le comportement visuel de l'interface (GUI). Je n'ai pas codé le fonctionnement interne ni la logique physique ou de rendu derrière les méthodes, ces parties étant gérées par les autres tâches).*


### Tache H.4 : Refactorisation du logicielle pour le temps réelle

**Responsable** : Maxence TOURNAUD

Développement du lien entre l'GUI et l'environement avec l'ajout de fonctionnalité de l'environement 

- Ajout / suppression de particule
- Ajout / suppression de source
- Mise en place d'un buffer dinamique pour la creation de perticule et des sources 
- Modification en temps réel de la masse (loi normal avec min/max)/ rayon d'interaction / intensité des sources
- Gestion du temps en temps réelle avec un delta time dépendant des images par seconde.
- Modification facteur temps sur la simulation (simulation x2 plus rapide plus lente)
- Rénitialisation de la simulation.
- Mise en pause / Start de la simulation
- Modification des paramêtre de l'env en temps réel
- Changement de la taille de l'environement


### Tache H.5 : Bibliothèque d'abstraction entrée et sortie système

**Responsable** : Soan GVOKA

L'objectif de cette tâche est de mettre en place une couche d'abstraction au-dessus de GLFW afin d'isoler le reste de l'application des détails liés à la gestion de la fenêtre, des événements système et des périphériques d'entrée.

Cette bibliothèque fournit une API indépendante de GLFW permettant aux autres modules du projet d'interagir avec le système de fenêtrage sans dépendre directement d'une bibliothèque externe.

Structure `window` :

- Créer une fenêtre avec ses dimensions, son titre et son contexte OpenGL
- Gérer l'initialisation et la destruction des ressources associées
- Détecter les événements système (fermeture de fenêtre, redimensionnement, etc.)
- Mettre à jour les dimensions du framebuffer lors d'un redimensionnement
- Fournir les informations nécessaires aux autres modules (taille de la fenêtre, temps écoulé, handle natif, etc.)
- Centraliser la gestion de la boucle d'événements du système d'exploitation

Structure `input` :

- Associer un gestionnaire d'entrées à une fenêtre
- Mettre à jour l'état des entrées à chaque image
- Exposer les actions de déplacement de la caméra : avancer, reculer, gauche, droite, monter et descendre
- Exposer les actions de rotation de la caméra : lacet (*yaw*) et tangage (*pitch*)
- Masquer l'utilisation directe des codes de touches GLFW au reste de l'application
- Permettre une éventuelle modification des contrôles sans impact sur les autres modules

