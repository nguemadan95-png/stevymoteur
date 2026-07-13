# MonMoteur

Squelette de départ pour un moteur de jeu 3D en C++ / OpenGL.

## Étape 1 — Installer les outils de base

**Windows**
- Visual Studio 2022 (workload "Développement Desktop en C++")
- [CMake](https://cmake.org/download/)
- [vcpkg](https://github.com/microsoft/vcpkg) pour gérer les dépendances :
  ```
  git clone https://github.com/microsoft/vcpkg
  .\vcpkg\bootstrap-vcpkg.bat
  .\vcpkg\vcpkg install glfw3 glm
  ```

**Linux (Ubuntu/Debian)**
```bash
sudo apt update
sudo apt install build-essential cmake libglfw3-dev libglm-dev libgl1-mesa-dev
```

**macOS**
```bash
brew install cmake glfw glm
```

## Étape 2 — Générer GLAD (chargeur OpenGL)

GLAD ne se télécharge pas comme une lib classique : il se génère sur mesure.

1. Va sur https://glad.dav1d.de/
2. Configure :
   - Language: **C/C++**
   - Specification: **OpenGL**
   - API gl: **Version 3.3**
   - Profile: **Core**
   - Coche **Generate a loader**
3. Clique "Generate", télécharge le zip
4. Extrais le contenu dans `external/glad/` de ce projet, de façon à obtenir :
   ```
   external/glad/include/glad/glad.h
   external/glad/include/KHR/khrplatform.h
   external/glad/src/glad.c
   ```

## Étape 3 — Compiler

```bash
mkdir build && cd build

# Sans vcpkg (Linux/Mac avec libs installées via le gestionnaire de paquets)
cmake ..

# Avec vcpkg (Windows)
cmake .. -DCMAKE_TOOLCHAIN_FILE=[chemin_vers_vcpkg]/scripts/buildsystems/vcpkg.cmake

cmake --build .
```

## Étape 4 — Lancer

```bash
./MonMoteur        # Linux/Mac
.\Debug\MonMoteur.exe   # Windows
```

Un triangle rouge/vert/bleu doit apparaître sur fond gris foncé.
Appuie sur **Echap** pour quitter.

## Structure du projet

```
MonMoteur/
├── CMakeLists.txt       # Configuration de build
├── src/
│   ├── main.cpp         # Point d'entrée : fenêtre + boucle de rendu
│   └── Shader.h         # Classe qui charge/compile/lie les shaders
├── shaders/
│   ├── basic.vert       # Vertex shader (position de chaque sommet)
│   └── basic.frag       # Fragment shader (couleur de chaque pixel)
└── external/
    └── glad/            # Chargeur OpenGL (à générer, voir Étape 2)
```

## Comment ça marche (le pipeline de rendu)

1. **VBO (Vertex Buffer Object)** : on envoie les données brutes du triangle (position + couleur de chaque sommet) dans la mémoire du GPU.
2. **VAO (Vertex Array Object)** : on décrit au GPU comment lire ces données (3 floats pour la position, puis 3 floats pour la couleur).
3. **Vertex shader** : tourne une fois par sommet, fixe sa position finale à l'écran.
4. **Rasterisation** (automatique, faite par le GPU) : remplit les pixels entre les 3 sommets.
5. **Fragment shader** : tourne une fois par pixel, décide de sa couleur finale (ici, interpolée entre les couleurs des sommets).

## Prochaine étape

Ajouter une caméra 3D (matrices vue/projection avec GLM) pour passer d'un triangle en 2D
à un vrai cube texturé qu'on peut observer sous différents angles.
