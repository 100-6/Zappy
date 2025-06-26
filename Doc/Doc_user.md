# 🎮 Zappy - Guide utilisateur

> *Maîtrisez l'interface graphique et devenez un stratège accompli dans l'univers de Zappy*

## 📑 Table des matières

1. [Premiers pas](#-premiers-pas)
2. [Interface graphique](#-interface-graphique)
3. [Comprendre le jeu](#-comprendre-le-jeu)
4. [Lancer des clients IA](#-lancer-des-clients-ia)
5. [Contrôles et navigation](#-contrôles-et-navigation)
6. [Stratégie et tactiques](#-stratégie-et-tactiques)
7. [Résolution de problèmes](#-résolution-de-problèmes)

## 🚀 Premiers pas

### Installation rapide

1. **Compiler le serveur** :
   ```bash
   cd Server/
   make
   ```

2. **Compiler l'interface graphique** :
   ```bash
   cd GUI/
   make
   ```

3. **Lancer une partie test** :
   ```bash
   # Terminal 1 : Serveur
   cd Server/
   ./zappy_server -p 4242 -x 15 -y 15 -n Gryffindor Slytherin -c 2 -f 100

   # Terminal 2 : Interface graphique
   cd GUI/
   ./zappy_gui -p 4242 -h localhost

   # Terminal 3 : Client IA (optionnel)
   cd AI/
   python3 src/main.py -p 4242 -n Gryffindor -H localhost -i 1
   ```

### 🎯 Premier lancement

Au démarrage, vous verrez :
- **Message d'attente** : "Waiting for server map data..."
- **Chargement automatique** : Réception des données du serveur
- **Monde 3D** : Visualisation de la carte en perspective

## 🖥️ Interface graphique

### 🏰 Thème Clash of Clans

L'interface utilise un thème médiéval immersif :
- **Couleurs naturelles** : Tons bois, forêt et or
- **Terminologie thématique** : "Taverne", "Clans", "Parchemins"
- **Effets visuels** : Particules dorées, dégradés bois, coins arrondis
- **Ambiance forestière** : Palette de 10 couleurs naturelles pour les clans

### 📊 Éléments de l'interface

#### 1. **Vue 3D principale**
- **Monde** : Grille 3D avec cases colorées (vert alterné)
- **Joueurs** : Modèles 3D blancs orientés selon leur direction
- **Ressources** : Cubes colorés sur les cases
- **Effets spéciaux** : Anneaux magiques lors des incantations
- **Arbres décoratifs** : Éléments de décor aux coins de la carte

#### 2. **Panel des Clans** (droite de l'écran)
- **Titre** : "Clans" avec style or foncé
- **Cartes arrondies** : Une par équipe avec coins doux
- **Emblèmes losange** : Couleurs forestières distinctives
- **Organisation** : Colonnes automatiques (max 6 clans par colonne)
- **Badge de comptage** : "X clans" si plus de 5 équipes

#### 3. **Panel des Ressources**
- **Titre** : "Ressources"
- **Légende colorée** : Chaque ressource avec sa couleur
- **Quantités totales** : Comptage en temps réel sur toute la carte
- **Style** : Carrés colorés + nom + quantité

#### 4. **Statistiques de jeu**
- **Joueurs** : Nombre total de joueurs vivants
- **Œufs** : Nombre d'œufs en attente d'éclosion
- **Style cohérent** : Thème bois avec coins arrondis

#### 5. **Informations de case sélectionnée**
- **Titre** : "Case sélectionnée (X, Y)"
- **Ressources** : Détail par type avec quantités
- **Joueurs** : Liste des joueurs présents (ID, équipe, niveau)
- **Œufs** : Œufs sur la case
- **Position** : Centre de l'écran

### 🎨 Couleurs des ressources

| Ressource | Couleur | Code RGB | Usage |
|-----------|---------|----------|--------|
| **Nourriture** | 🟤 Marron | Survie quotidienne |
| **Linemate** | ⚪ Gris | Incantations niveau 1+ |
| **Deraumere** | 🟣 Magenta | Incantations niveau 2+ |
| **Sibur** | 🔵 Cyan | Incantations niveau 3+ |
| **Mendiane** | 🟠 Orange | Incantations niveau 4+ |
| **Phiras** | 🔵 Bleu | Incantations niveau 5+ |
| **Thystame** | 🔴 Rouge | Incantations niveau 6+ |

## 🎯 Comprendre le jeu

### 🏆 Objectif principal
**Gagner la partie** : Être la première équipe à avoir **6 joueurs de niveau 8**

### 👥 Concept des clans
- **Équipes** : Plusieurs clans s'affrontent (ex: team1, team2)
- **Membres** : Chaque clan a un nombre limité de joueurs
- **Couleurs** : Chaque clan a une couleur distinctive dans l'interface
- **Coordination** : Les joueurs d'un clan doivent collaborer

### 📈 Système de progression

#### Niveaux et évolution
```
Niveau 1 → Niveau 2 → ... → Niveau 8 (Victoire!)
```

#### Conditions d'incantation (exemples)
- **Niveau 1→2** : 1 joueur + 1 linemate + 1 deraumere + 1 sibur
- **Niveau 2→3** : 2 joueurs + 2 linemate + 1 sibur + 2 phiras
- **Niveau 7→8** : 6 joueurs + 2 linemate + 2 deraumere + 2 sibur + 2 mendiane + 2 phiras + 1 thystame

### 🔄 Mécaniques de jeu

#### 1. **Survie automatique**
- **Consommation** : Chaque joueur consomme 1 nourriture toutes les 126 unités de temps
- **Mort** : Un joueur sans nourriture meurt automatiquement
- **Indicateur** : Joueurs morts marqués en rouge dans la liste

#### 2. **Cycle de ressources**
- **Spawn automatique** : Le serveur génère des ressources périodiquement
- **Densité** : Plus de nourriture que de pierres précieuses
- **Distribution** : Ressources réparties aléatoirement sur la carte

#### 3. **Système d'œufs**
- **Reproduction** : Commande `Fork` pour pondre un œuf
- **Éclosion** : Nouveaux joueurs naissent des œufs
- **Stratégie** : Maintenir une population stable

### 🎮 Actions des joueurs IA

Les joueurs contrôlés par IA peuvent :
- **Se déplacer** : `Forward`, `Right`, `Left`
- **Observer** : `Look` (vision en cône selon le niveau)
- **Manipuler** : `Take` et `Set` pour collecter/déposer ressources
- **Collaborer** : `Broadcast` pour communiquer (messages cryptés par équipe)
- **Évoluer** : `Incantation` pour monter de niveau
- **Reproduire** : `Fork` pour pondre des œufs
- **Interaction** : `Eject` pour pousser d'autres joueurs

### 🤖 Comportement des IA

#### Intelligence artificielle
- **Survie** : Priorité absolue à la collecte de nourriture
- **Stratégie** : Collecte intelligente des ressources nécessaires
- **Coordination** : Communication cryptée entre membres d'équipe
- **Reproduction** : Fork automatique pour maintenir la population
- **Adaptation** : Comportement qui s'adapte selon le niveau et les ressources

#### Communication inter-IA
- **Broadcast crypté** : Messages chiffrés par nom d'équipe
- **Partage d'inventaire** : Synchronisation des ressources d'équipe
- **Coordination d'incantation** : Système maître/esclave pour les montées de niveau
- **Navigation** : Guidage par directions de broadcast

## 🤖 Lancer des clients IA

### 🐍 Installation des IA Python

1. **Prérequis** :
   ```bash
   # Python 3.7+
   python3 --version

   # Aucune dépendance externe nécessaire
   ```

2. **Lancer une IA** :
   ```bash
   cd AI/
   python3 src/main.py -p 4242 -n NomEquipe -H localhost -i 1
   ```

### 🎯 Paramètres des IA

| Option | Description | Exemple |
|--------|-------------|---------|
| `-p` | Port du serveur | `-p 4242` |
| `-n` | Nom de l'équipe | `-n Gryffindor` |
| `-H` | Adresse du serveur | `-H localhost` |
| `-i` | ID du client (unique) | `-i 1` |

### 🚀 Exemple de lancement complet

```bash
# Terminal 1 : Serveur
cd Server/
./zappy_server -p 4242 -x 20 -y 20 -n TeamA TeamB -c 3 -f 100

# Terminal 2 : Interface graphique
cd GUI/
./zappy_gui -p 4242 -h localhost

# Terminal 3-5 : IA TeamA
cd AI/
python3 src/main.py -p 4242 -n TeamA -H localhost -i 1
python3 src/main.py -p 4242 -n TeamA -H localhost -i 2
python3 src/main.py -p 4242 -n TeamA -H localhost -i 3

# Terminal 6-8 : IA TeamB
python3 src/main.py -p 4242 -n TeamB -H localhost -i 1
python3 src/main.py -p 4242 -n TeamB -H localhost -i 2
python3 src/main.py -p 4242 -n TeamB -H localhost -i 3
```

### 🧠 Observer le comportement des IA

#### Signaux d'activité intelligente
- ✅ **Mouvements coordonnés** : IA se regroupent pour incantations
- ✅ **Collecte ciblée** : Priorité nourriture puis ressources spécifiques
- ✅ **Communication visible** : Effets de broadcast fréquents
- ✅ **Reproduction stratégique** : Fork quand des slots sont disponibles
- ✅ **Progression rapide** : Montées de niveau efficaces

#### Utiliser l'interface pour analyser
- **Broadcasts** : Surveillez les effets de communication (anneaux colorés)
- **Regroupements** : Observez les IA se rassembler avant incantations
- **Inventaires** : Cliquez sur les joueurs pour voir leurs ressources
- **Mouvements** : IA plus directes que des joueurs humains aléatoires

## 🕹️ Contrôles et navigation

### 🎥 Contrôles de caméra

| Touche | Action | Description |
|--------|--------|-------------|
| `W` | Avancer | Déplace la caméra vers l'avant |
| `S` | Reculer | Déplace la caméra vers l'arrière |
| `A` | Gauche | Déplace la caméra vers la gauche |
| `D` | Droite | Déplace la caméra vers la droite |
| `Espace` | Monter | Élève la caméra |
| `Ctrl gauche` | Descendre | Abaisse la caméra |
| `Souris` | Rotation | Rotation libre de la vue |
| `F` | Verrouiller | Active/désactive le verrouillage caméra |

### 🖱️ Interaction souris

#### Sélection de cases
- **Clic gauche** : Sélectionner une case de la grille
- **Information** : Affichage détaillé dans le panel central
- **Surbrillance** : Case sélectionnée mise en évidence avec effet doré

#### Sélection de joueurs
- **Clic sur joueur** : Ouvre l'inventaire du joueur sélectionné
- **Popup inventaire** : Détails complets (équipe, niveau, position, ressources)
- **Fermeture** : Clic n'importe où ou `Échap`

### ⌨️ Raccourcis clavier

| Touche | Action | Description |
|--------|--------|-------------|
| `Échap` | Menu | Ouvre la "Taverne" (menu principal) |
| `Tab` | Liste joueurs | Affiche tous les joueurs avec statistiques |
| `T` | Time Unit | Modifie la vitesse du serveur |
| `H` | Hitboxes | Active/désactive les contours des joueurs |
| `G` | Herbe | Active/désactive l'affichage de l'herbe |

### 🏰 Navigation dans la Taverne

Appuyez sur `Échap` pour ouvrir le menu principal :

#### Options d'affichage
- **Infos Debug** : Informations techniques (position caméra, etc.)
- **Affichage Clans** : Masquer/afficher le panel des clans
- **Affichage Ressources** : Masquer/afficher le panel des ressources
- **Statistiques Jeu** : Masquer/afficher les stats globales
- **Affichage Chiffres** : Masquer/afficher les quantités numériques

#### Options visuelles
- **Verrouillage Caméra** : Fige la caméra (utile pour observer)
- **Arbres** : Masquer/afficher les éléments décoratifs
- **Hitboxes** : Contours colorés autour des joueurs par équipe
- **Herbe** : Textures d'herbe sur la grille

#### Autres options
- **Raccourcis Clavier** : "Parchemin des Contrôles" - aide complète
- **Quitter le Jeu** : Fermeture propre de l'application

## 📊 Analyser une partie

### 🔍 Observation stratégique

#### 1. **Surveiller les clans**
- **Population** : Nombre de joueurs par équipe
- **Répartition** : Distribution des joueurs sur la carte
- **Niveaux** : Progression de chaque clan vers la victoire
- **Couleurs** : Identification rapide par les emblèmes

#### 2. **Analyser les ressources**
- **Zones riches** : Cases avec beaucoup de ressources
- **Pénurie** : Types de ressources rares
- **Concurrence** : Clans en compétition pour les mêmes zones

#### 3. **Détecter les incantations**
- **Effets visuels** : Anneaux magiques dorés
- **Regroupements** : Plusieurs joueurs même niveau sur une case
- **Progression** : Montées de niveau réussies

### 📈 Indicateurs de performance

#### Signaux de domination d'un clan
- ✅ **Population stable** : Beaucoup de joueurs vivants
- ✅ **Niveaux élevés** : Plusieurs joueurs niveau 5+
- ✅ **Contrôle territorial** : Présence sur zones riches
- ✅ **Coordination** : Incantations fréquentes réussies

#### Signaux de difficulté
- ❌ **Population faible** : Peu de joueurs
- ❌ **Niveaux bas** : Majoritairement niveau 1-2
- ❌ **Éparpillement** : Joueurs isolés
- ❌ **Échecs d'incantation** : Tentatives interrompues

## 🎯 Stratégie et tactiques

### 🧠 Comprendre les IA

#### Comportements typiques attendus
1. **Exploration** : Recherche de ressources
2. **Collection** : Priorité à la nourriture puis pierres
3. **Regroupement** : Tentatives de coordination pour incantations
4. **Évitement** : Fuite des zones dangereuses
5. **Communication** : Utilisation du broadcast

### 📊 Analyse en temps réel

#### Utiliser l'interface pour prédire
- **Mouvement des joueurs** : Anticipez les regroupements
- **Spawn de ressources** : Observez les nouvelles apparitions
- **Tentatives d'incantation** : Regardez les effets magiques

#### Modification du Time Unit
- **Touche T** : Ouvre la boîte de dialogue
- **Ralentir** : Valeurs basses (ex: 10) pour analyse détaillée
- **Accélérer** : Valeurs hautes (ex: 500) pour vue d'ensemble
- **Standard** : 100 unités/seconde

### 🏆 Reconnaître la fin de partie

#### Signaux d'approche de victoire
- **Clan proche** : 4-5 joueurs niveau 7-8
- **Ressources suffisantes** : Accumulation pour incantations finales
- **Coordination visible** : Regroupements stratégiques

#### Écran de victoire
- **Annonce automatique** : "VICTORY!" avec nom du clan
- **Effets spéciaux** : Feux d'artifice et confettis
- **Statistiques finales** : Récapitulatif de la partie

## ❓ Résolution de problèmes

### Problèmes courants

#### L'interface ne se lance pas
```bash
# Vérifier Raylib
sudo apt install libraylib-dev  # Ubuntu
brew install raylib            # macOS

# Recompiler
cd GUI/ && make clean && make
```

#### Connexion impossible au serveur
1. **Vérifier le serveur** : Est-il lancé sur le bon port ?
2. **Tester la connexion** : `telnet localhost 4242`
3. **Firewall** : Autoriser le port si nécessaire
4. **Arguments** : Vérifier `-p` et `-h` de la GUI

#### Les IA ne se connectent pas
1. **Vérifier Python** : `python3 --version` (minimum 3.7)
2. **Arguments corrects** : `-p`, `-n`, `-H`, `-i` tous spécifiés
3. **Serveur plein** : Vérifier nombre de slots disponibles (`-c`)
4. **Nom d'équipe** : Doit correspondre aux équipes du serveur (`-n`)

#### Performance dégradée
1. **Désactiver les effets** : Arbres, herbe, particules
2. **Réduire la résolution** : Fenêtre plus petite
3. **Fermer autres applications** : Libérer RAM/GPU
4. **Vérifier drivers graphiques** : Mise à jour si nécessaire

#### Affichage incorrect
- **Coins arrondis manquants** : Version Raylib trop ancienne
- **Couleurs bizarres** : Problème de drivers
- **Texte illisible** : Problème de police système

### 🔧 Mode debug

#### Activation
1. Appuyer sur `Échap`
2. Cliquer sur "Infos Debug: OFF" → "ON"
3. Observer les informations techniques

#### Informations affichées
- **Position caméra** : Coordonnées 3D actuelles
- **Cible caméra** : Point visé
- **Taille carte** : Dimensions reçues du serveur
- **Time Unit** : Fréquence actuelle

### 🤖 Debug des IA

#### Messages de debug typiques
```bash
# Connexion réussie
✅ Connected to localhost:4242

# Progression de l'IA
Je fork 1                    # Reproduction
Je suis mort, id : 2        # Mort par manque de nourriture
Current level: 3            # Montée de niveau réussie
```

#### Problèmes IA courants
- **Connexion refusée** : Serveur non démarré ou port incorrect
- **Mort prématurée** : Manque de nourriture sur la carte
- **Pas de progression** : Équipe mal coordonnée ou ressources insuffisantes

### Support

#### Informations utiles à fournir
- Version OS et architecture (x64, ARM, etc.)
- Version Raylib installée
- Version Python (pour les IA)
- Paramètres de lancement du serveur
- Message d'erreur exact si présent

---

Zappy offre une expérience visuelle riche où stratégie et esthétique se rencontrent. Observez les clans évoluer, analysez leurs stratégies et appréciez les effets visuels dans cette immersion unique.

**Bon jeu et que le meilleur clan gagne ! 🏆**
