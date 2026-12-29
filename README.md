<h1 align="center">Pac-Man</h1>

<p align="center">
  Une version de Pac-Man écrite en C avec SDL3, avec un labyrinthe différent à chaque partie.
</p>

<p align="center">
  <a href="https://github.com/nacerddineyahya/pacman/releases/latest/download/Pacman-Windows.zip"><strong>Télécharger pour Windows</strong></a>
</p>

<p align="center">
  <img src="docs/menu.png" alt="Le menu du jeu" width="380">
  <img src="docs/capture.png" alt="Une partie en cours" width="380">
</p>

## Jouer

1. Téléchargez [Pacman-Windows.zip](https://github.com/nacerddineyahya/pacman/releases/latest/download/Pacman-Windows.zip) et extrayez-le.
2. Lancez `pacman.exe`. Il n'y a rien à installer.

Windows peut afficher un avertissement, car le programme n'est pas signé : cliquez sur **Informations complémentaires**, puis **Exécuter quand même**.

## Fonctionnalités

- **Labyrinthe aléatoire** : une nouvelle carte est générée à chaque niveau, sans zone fermée.
- **Quatre fantômes** qui ont chacun leur façon de poursuivre Pac-Man.
- **Des niveaux de plus en plus difficiles** : les fantômes accélèrent et le bonus de puissance dure moins longtemps.
- **Bonus de puissance** : pendant quelques secondes, les fantômes ralentissent, se déplacent au hasard et peuvent être mangés.
- **Cerises** qui apparaissent deux fois par niveau.
- **Meilleurs scores** enregistrés pour chaque difficulté.
- **Sons calculés par le programme**, sans fichier audio.
- **Images intégrées à l'exécutable** : le jeu n'a pas besoin du dossier `assets` pour fonctionner.

## Commandes

| Touche | Action |
| --- | --- |
| `Entrée`, `1` ou `2` | Lancer une partie |
| Flèches ou `ZQSD` | Diriger Pac-Man |
| `P` ou `Espace` | Mettre en pause |
| `M` | Couper ou remettre le son |
| `F11` | Plein écran |
| `Échap` | Revenir au menu, ou quitter depuis le menu |

## Règles

Mangez toutes les pastilles pour passer au niveau suivant. Vous avez trois vies.

| Élément | Points |
| --- | --- |
| Pastille | 10 |
| Bonus de puissance | 50 |
| Cerise | 100 × niveau |
| Fantômes mangés avec le même bonus | 200, 400, 800, puis 1600 |

| Au niveau 1 | Facile | Difficile |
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

`SDL3.dll` est copié automatiquement à côté de l'exécutable. Pour obtenir un exécutable qui fonctionne seul, ajoutez `-DPACMAN_STATIC=ON` à la première commande `cmake`.

## Structure du projet

```text
pacman/
├── assets/          Images du jeu
├── docs/            Captures d'écran et textes de la version à télécharger
├── include/         Fichiers d'en-tête
├── src/
│   ├── core/        Boucle principale, clavier, sons, scores et images intégrées
│   ├── ghost/       Déplacement et comportement des fantômes
│   ├── map/         Labyrinthe et cerises
│   ├── menu/        Menu, chargement des images et affichage
│   └── player/      Déplacement et affichage de Pac-Man
└── CMakeLists.txt   Configuration de la compilation
```

## Auteurs

Voir la [liste des contributeurs](https://github.com/nacerddineyahya/pacman/graphs/contributors).
