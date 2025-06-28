# 🏰 Zappy - A TRIBUTE TO ZAPHOD BEEBLEBROX

> *Un jeu de stratégie multijoueur en temps réel dans un univers médiéval inspiré de Clash of Clans*

## 📖 Vue d'ensemble

Zappy est un jeu de stratégie multijoueur où des équipes (clans) s'affrontent dans un monde virtuel 3D. Les joueurs collectent des ressources, évoluent en niveau grâce à des incantations et tentent d'atteindre la victoire en ayant 6 joueurs de niveau 8 dans leur équipe.

### 🎯 Objectif du jeu
- **But principal** : Être la première équipe à avoir 6 joueurs de niveau 8
- **Mécaniques** : Collection de ressources, incantations collaboratives, survie
- **Stratégie** : Gestion des ressources, coordination d'équipe, positionnement tactique

## 🏗️ Architecture du projet

```
Zappy/
├── Server/          # Serveur de jeu (C)
├── GUI/            # Interface graphique 3D (C++ + Raylib)
└── AI/             # Clients IA intelligents (Python)
```

### 🔧 Composants

| Composant | Langage | Description |
|-----------|---------|-------------|
| **Serveur** | C | Moteur de jeu, gestion du monde, protocole réseau |
| **GUI** | C++ + Raylib | Interface 3D temps réel, thème Clash of Clans |
| **IA** | Python | Clients intelligents avec stratégies avancées |

## 🚀 Installation et compilation

### Prérequis
```bash
# Ubuntu/Debian
sudo apt update
sudo apt install build-essential libraylib-dev python3

# macOS (avec Homebrew)
brew install raylib python3

# Arch Linux
sudo pacman -S raylib python
```

### Compilation

#### 🖥️ Serveur
```bash
cd Server/
make
# ou pour debug
make debug
```

#### 🎮 Interface graphique
```bash
cd GUI/
make
# ou pour debug
make debug
```

#### 🤖 Client IA
```bash
cd AI/
# Aucune compilation nécessaire (Python)
# Vérifier Python 3.7+
python3 --version
```

## 🎮 Lancement rapide

### 1. Démarrer le serveur
```bash
cd Server/
./zappy_server -p 4242 -x 10 -y 10 -n team1 team2 team3 -c 2 -f 100
```

### 2. Lancer l'interface graphique
```bash
cd GUI/
./zappy_gui -p 4242 -h 127.0.0.1
```

### 3. Connexion des clients IA
```bash
cd AI/
python3 src/main.py -p 4242 -H 127.0.0.1 -n team1
python3 src/main.py -p 4242 -H 127.0.0.1 -n team2
```

### 🤖 Paramètres clients IA

| Option | Description | Exemple |
|--------|-------------|---------|
| `-p` | Port du serveur | `-p 4242` |
| `-H` | Adresse du serveur | `-H localhost` |
| `-n` | Nom de l'équipe | `-n team1` |
| `-i` | ID client (unique) | `-i 1` |

## 🎯 Paramètres du serveur

| Option | Description | Exemple |
|--------|-------------|---------|
| `-p` | Port du serveur | `-p 4242` |
| `-x` | Largeur du monde | `-x 20` |
| `-y` | Hauteur du monde | `-y 20` |
| `-n` | Noms des équipes | `-n team1 team2 team3` |
| `-c` | Clients par équipe | `-c 2` |
| `-f` | Fréquence (ticks/sec) | `-f 100` |

## 🌟 Fonctionnalités principales

### 🖥️ Serveur
- ✅ **Monde virtuel** : Carte 2D avec système de ressources
- ✅ **Gestion multi-équipes** : Support de plusieurs clans
- ✅ **Protocole réseau** : Communication client-serveur robuste
- ✅ **Système de vie** : Consommation de nourriture automatique
- ✅ **Incantations** : Montée de niveau collaborative
- ✅ **Spawn d'œufs** : Reproduction des joueurs

### 🎮 Interface graphique
- ✅ **Rendu 3D** : Visualisation temps réel avec Raylib
- ✅ **Thème Clash of Clans** : Interface médiévale immersive
- ✅ **Panels informatifs** : Statistiques des clans, ressources, joueurs
- ✅ **Contrôles caméra** : Navigation 3D fluide
- ✅ **Effets visuels** : Particules, incantations, broadcasts
- ✅ **Interface adaptive** : S'adapte au nombre de clans

### 🤖 Client IA
- ✅ **Intelligence stratégique** : IA avec machine à états finis
- ✅ **Communication cryptée** : Messages chiffrés par équipe
- ✅ **Coordination d'équipe** : Système maître/esclave pour incantations
- ✅ **Gestion des ressources** : Inventaire partagé et stratégie adaptative
- ✅ **Reproduction automatique** : Fork intelligent selon disponibilité
- ✅ **Survie prioritaire** : Gestion automatique de la nourriture

### 🏰 Thème graphique
- **Ambiance** : Forêt médiévale avec tons bois et or
- **Interface** : Coins arrondis, dégradés naturels

## 📊 Système de jeu

### 🔮 Ressources
| Ressource | Utilité | Couleur |
|-----------|---------|---------|
| **Nourriture** | Survie (consommée automatiquement) | Marron |
| **Linemate** | Incantation niveau 1+ | Gris |
| **Deraumere** | Incantation niveau 2+ | Magenta |
| **Sibur** | Incantation niveau 3+ | Cyan |
| **Mendiane** | Incantation niveau 4+ | Orange |
| **Phiras** | Incantation niveau 5+ | Bleu |
| **Thystame** | Incantation niveau 6+ | Rouge |

### 📈 Progression
1. **Niveau 1** → **Niveau 2** : 1 joueur, 1 linemate, 1 deraumere, 1 sibur
2. **Niveau 2** → **Niveau 3** : 2 joueurs, 2 linemate, 1 sibur, 2 phiras
3. **Niveau 3** → **Niveau 4** : 2 joueurs, 1 linemate, 1 deraumere, 2 sibur, 1 phiras
4. **...** (voir tables d'élévation complètes)

### 🏆 Conditions de victoire
- **Objectif** : 6 joueurs de niveau 8 dans une équipe
- **Fin de partie** : Annonce automatique du clan vainqueur
- **Effets** : Écran de victoire avec feux d'artifice

## 🎮 Contrôles (Interface graphique)

### 🎥 Caméra
| Touche | Action |
|--------|--------|
| `W/A/S/D` | Déplacement |
| `Espace` | Monter |
| `Ctrl` | Descendre |
| `Souris` | Rotation |
| `F` | Verrouiller/déverrouiller |
| `V` | Basculer vue 2D/3D |

### 🖥️ Interface
| Touche | Action |
|--------|--------|
| `Échap` | Ouvrir la taverne |
| `T` | Modifier le Time Unit |
| `Tab` | Liste des joueurs |
| `H` | Activer/désactiver hitboxes |
| `G` | Activer/désactiver herbe |

## 🔧 Architecture technique

### 📡 Protocole serveur
- **Communication** : TCP/IP
- **Format** : Messages texte ligne par ligne
- **Commandes GUI** : `msz`, `bct`, `mct`, `tna`, `ppo`, `plv`, `pin`, etc.
- **Commandes joueur** : `Forward`, `Right`, `Left`, `Look`, `Take`, `Set`, etc.

### 🎯 Modularité
- **Serveur** : Architecture par modules (commandes, carte, réseau)
- **GUI** : Séparation Graphics/Network/Commands/Game
- **Rendu** : System modulaire (Scene, UI, Input, Effects)

## 🐛 Debug et développement

### Serveur
```bash
# Compilation debug
make debug

# Logs détaillés
./zappy_server -p 4242 -x 10 -y 10 -n test1 test2 -c 1 -f 10
```

### GUI
```bash
# Mode debug avec informations
./zappy_gui -p 4242 -h localhost
# Puis appuyer sur Échap > Activer "Infos Debug"
```

### Client IA
```bash
# Logs de debug Python
cd AI/
python3 src/main.py -p 4242 -n TeamDebug -H localhost -i 1
# Messages de debug dans la console
```

## 📝 Protocole de communication

### Messages serveur → GUI
```
msz 20 20                    # Taille de la carte
bct 5 3 2 1 0 1 0 0 0       # Contenu d'une case
pnw #1 5 3 2 1 team1        # Nouveau joueur
tna team1                    # Nom d'équipe
```

### Messages joueur → serveur
```
Forward                          # Avancer
Right                           # Tourner droite
Left                            # Tourner gauche
Look                            # Observer
Take object                     # Prendre objet
Set object                      # Déposer objet
Inventory                       # Voir inventaire
Incantation                     # Commencer incantation
Broadcast message               # Diffuser message
Connect_nbr                     # Connexions disponibles
Fork                           # Pondre œuf
Eject                          # Expulser joueurs
```

## 🤝 Contribution

Bastian CAROU
Eric LE ROUX
Adam LARKEM
Elias DRISSI
Dylan TAKOUGNADI
Dryss MARGUERITTE

---
