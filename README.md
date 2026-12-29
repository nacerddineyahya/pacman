<h1 align="center">Pac-Man</h1>

<p align="center">
  Une version de Pac-Man écrite en C avec SDL3, avec un labyrinthe différent à chaque partie.
</p>

<p align="center">
  <img src="docs/capture.png" alt="Une partie en cours en mode difficile" width="480">
</p>

## Fonctionnalités

- **Labyrinthe aléatoire** : une nouvelle carte est générée à chaque partie, sans zone fermée.
- **Quatre fantômes** qui ont chacun leur façon de poursuivre Pac-Man.
- **Deux niveaux de difficulté.**
- **Bonus de puissance** : pendant quelques secondes, les fantômes ralentissent, se déplacent au hasard et peuvent être mangés.
- **Images intégrées à l'exécutable** : le jeu n'a pas besoin du dossier `assets` pour fonctionner.

## Commandes

| Touche | Action |
| --- | --- |
| `1` | Lancer une partie facile |
| `2` | Lancer une partie difficile |
| Flèches | Diriger Pac-Man |
| `Échap` | Revenir au menu |

## Règles

Mangez toutes les pastilles sans vous faire attraper.

| Élément | Points |
| --- | --- |
| Pastille | 10 |
| Bonus de puissance | 50 |
| Fantôme mangé | 200 |

| | Facile | Difficile |
| --- | --- | --- |
| Fantômes | 3 | 4 |
| Délai entre deux déplacements des fantômes | 270 ms | 230 ms |
| Durée du bonus de puissance | 8 s | 7 s |

## Les fantômes

| | Comportement |
| --- | --- |
| <img src="assets/ghost_0.png" alt="Fantôme 1" width="32"> | Vise directement Pac-Man. |
| <img src="assets/ghost_1.png" alt="Fantôme 2" width="32"> | Vise quatre cases devant lui pour lui couper la route. |
| <img src="assets/ghost_2.png" alt="Fantôme 3" width="32"> | Vise le côté opposé au premier fantôme pour le prendre en tenaille. |
| <img src="assets/ghost_3.png" alt="Fantôme 4" width="32"> | Poursuit Pac-Man, mais repart vers son coin quand il est trop près. Présent seulement en mode difficile. |

Toutes les 27 secondes, les fantômes se dirigent quelques instants vers leurs coins. Leur chemin est calculé à partir de la distance entre chaque case et leur cible.

## Compilation

Il faut :

- GCC 15 ou plus récent (le code utilise `#embed`, ajouté par la norme C23) ;
- SDL 3.4 ou plus récent ;
- CMake 3.21 ou plus récent, et Ninja.

### Windows (MSYS2)

Dans le terminal **MSYS2 UCRT64** :

```bash
pacman -S --needed git mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,sdl3}

git clone https://github.com/nacerddineyahya/pacman.git
cd pacman
cmake -S . -B build -G Ninja
cmake --build build
./build/pacman.exe
```

`SDL3.dll` est copié automatiquement à côté de l'exécutable.

## Structure du projet

```text
pacman/
├── assets/          Images du jeu
├── docs/            Capture d'écran du README
├── include/         Fichiers d'en-tête
├── src/
│   ├── core/        Boucle principale, clavier et images intégrées
│   ├── ghost/       Déplacement et comportement des fantômes
│   ├── map/         Génération et affichage du labyrinthe
│   ├── menu/        Menu, chargement des images et affichage
│   └── player/      Pac-Man, score et bonus de puissance
└── CMakeLists.txt   Configuration de la compilation
```

## Auteurs

Voir la [liste des contributeurs](https://github.com/nacerddineyahya/pacman/graphs/contributors).
