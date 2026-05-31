# PRIM - EQUIPE 1

- Maxence TOURNAUD
- Soan GVOKA
- Antonin GUILLOT
- Tony UY
- Arthur PINEL

## Dépendances

- [OpenGL](https://www.opengl.org/) / [GLAD](https://glad.dav1d.de/) : API pour le rendu graphique sur le GPU.
- [GFLW](https://www.glfw.org/) : Gère les inputs utilisateur et la fenêtre sur Windows, Mac et Linux.
- [stb_image](https://github.com/nothings/stb) : Permet de charger les données RGBA d'images de tout types (png, jpeg, ...)
- [Nuklear](https://github.com/Immediate-Mode-UI/Nuklear) : Interface utilisateur (boutons, widgets, ...)

# Compilation

### Avec `Make`

```bash
make clean
make
```

**IMPORTANT ! Le système doit avir obligatoirement installer ces libraries :**

- OpenGL
- GLFW

### Avec `CMake`

```bash
# Wrapper CMake
make cmake

# Ou executer les commandes manuellement
cmake -B build
cmake --build build
```

**IMPORTANT ! Le système doit avir obligatoirement installer ces libraries :**

- OpenGL

Cette fois ci GLFW peut être compiler localement avec la commande :

```bash
git submodule init 
git submodule update
```

# Captures d'écran

<img src="assets/image/screenshot/particule_skyvoid_2.png"/>
<img src="assets/image/screenshot/particule_skyvoid_1.png"/>
