# 🎮 Cub3D

Un moteur de raycasting 3D inspiré de Wolfenstein 3D, réalisé dans le cadre du cursus 42.

## 📹 Démo

https://github.com/user-attachments/assets/demo.mp4

https://github.com/user-attachments/assets/demo.mp4

> *Naviguez dans un labyrinthe en 3D avec gestion des textures, minimap et portes !*

## 🚀 Fonctionnalités

- **Raycasting** : Rendu 3D en temps réel basé sur l'algorithme DDA
- **Textures** : Support des fichiers XPM pour les murs (Nord, Sud, Est, Ouest)
- **Minimap** : Vue de dessus pour faciliter la navigation
- **Portes** : Système de portes interactives (version bonus)
- **Contrôles fluides** : Déplacement WASD + rotation souris

## 🛠️ Compilation

```bash
# Version standard
make

# Version bonus (avec portes et entités)
make bonus

# Nettoyer les fichiers objets
make clean

# Nettoyer tout
make fclean

# Recompiler
make re
```

## 🎯 Utilisation

```bash
./cub3D maps/test.cub
```

### Format des maps (.cub)

```
NO ./textures/wall_1.xpm
SO ./textures/wall_2.xpm
WE ./textures/wall_3.xpm
EA ./textures/wall_4.xpm

F 220,100,0
C 135,206,235

        1111111111111111111111111
        1000000000110000000000001
1111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
1100000011010101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

## 🎮 Contrôles

| Touche | Action |
|--------|--------|
| `W` | Avancer |
| `S` | Reculer |
| `A` | Aller à gauche |
| `D` | Aller à droite |
| `←` `→` | Tourner |
| `Souris` | Regarder autour |
| `E` | Ouvrir/Fermer porte |
| `ESC` | Quitter |

## 📁 Structure du projet

```
Cub3d/
├── assets/          # Ressources (démo vidéo)
├── inc/             # Headers version standard
├── inc_bonus/       # Headers version bonus
├── libft/           # Bibliothèque personnelle
├── maps/            # Fichiers de cartes
├── minilibx-linux/  # Bibliothèque graphique MLX
├── src/             # Sources version standard
├── src_bonus/       # Sources version bonus
└── textures/        # Textures XPM
```

## 🔧 Dépendances

- **GCC** ou **Clang**
- **Make**
- **X11** (libx11-dev, libxext-dev)

```bash
# Installation sur Debian/Ubuntu
sudo apt install build-essential libx11-dev libxext-dev
```

## 👥 Auteurs

- **sacgarci** - [42](https://42.fr)
- **judescha** - [42](https://42.fr)

## 📜 Licence

Projet réalisé dans le cadre du cursus 42.

---
