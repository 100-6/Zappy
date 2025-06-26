# 🛠️ Zappy - Documentation développeur

> *Documentation technique complète pour contribuer au projet Zappy*

## 📑 Table des matières

1. [Architecture globale](#-architecture-globale)
2. [Serveur (C)](#-serveur-c)
3. [GUI (C++ + Raylib)](#-gui-c--raylib)
4. [Client IA (Python)](#-client-ia-python)
5. [Protocole de communication](#-protocole-de-communication)
6. [Structures de données](#-structures-de-données)
7. [Flux d'exécution](#-flux-dexécution)
8. [Tests et debugging](#-tests-et-debugging)
9. [Contribution](#-contribution)

## 🏛️ Architecture globale

```mermaid
graph TB
    subgraph "Client IA"
        AI[AI Logic]
        AI_NET[Network Client]
    end

    subgraph "GUI Client"
        GRAPHICS[Graphics Module]
        UI[UI Renderer]
        INPUT[Input Handler]
        GUI_NET[Network Module]
    end

    subgraph "Serveur"
        GAME[Game Engine]
        MAP[Map System]
        PROTO[Protocol Handler]
        NET[Network Server]
    end

    AI_NET <-->|TCP/IP| NET
    GUI_NET <-->|TCP/IP| NET
    PROTO --> GAME
    GAME --> MAP
```

### 🎯 Principes de conception

- **Modularité** : Chaque composant a une responsabilité claire
- **Séparation** : Logique métier séparée de la présentation
- **Scalabilité** : Architecture supportant plusieurs clients
- **Maintenabilité** : Code organisé et documenté

## 🖥️ Serveur (C)

### 📁 Structure modulaire

```
Server/src/
├── cmd_handling/          # Gestion des commandes
│   ├── gui/              # Commandes interface graphique
│   └── player/           # Commandes joueurs IA
├── gui_protocol/         # Événements pour l'interface
├── tool/                 # Utilitaires généraux
└── main modules          # Modules principaux
```

### 🔧 Modules principaux

#### 1. **Gestion des clients** (`client_management.c`)
```c
typedef struct client_base_s {
    int fd;
    int id;
    struct pollfd pollfd;
    client_type_t type;
} client_base_t;

typedef struct player_client_s {
    client_base_t base;
    int x, y;
    orientation_t orientation;
    int level;
    int life_units;
    int inventory[7];
    char team_name[MAX_NAME_LEN];
    queued_action_t *action_queue;
    bool is_alive;
} player_client_t;
```

#### 2. **Système de carte** (`map.c`)
```c
typedef struct tile_s {
    int resources[RESOURCE_TYPE_COUNT];
    int player_count;
} tile_t;

typedef struct map_s {
    int width, height;
    tile_t **tiles;
} map_t;
```

#### 3. **Gestion des commandes** (`cmd_handling/`)

**Commandes GUI** :
- `msz` : Taille de la carte
- `bct` : Contenu d'une case
- `mct` : Contenu de toute la carte
- `ppo` : Position d'un joueur
- `pin` : Inventaire d'un joueur
- `tna` : Noms des équipes

**Commandes Joueur** :
- `Forward/Right/Left` : Mouvement
- `Look` : Vision autour du joueur
- `Take/Set` : Manipulation de ressources
- `Incantation` : Montée de niveau
- `Broadcast` : Communication entre joueurs

#### 4. **Système d'œufs** (`tool/eggs_handling.c`)
```c
typedef struct egg_s {
    int id;
    int x, y;
    char team_name[MAX_NAME_LEN];
    bool is_available;
    int id_player;
    struct egg_s *next;
} egg_t;
```

### ⚙️ Cycle de vie du serveur

1. **Initialisation** :
   ```c
   parse_arguments(argc, argv, &config);

   init_server(&server);

   init_map(&config.map, width, height);
   init_eggs(&server);
   ```

2. **Boucle principale** :
   ```c
   while (!server.game_ended) {
       poll(pollfds, nb_clients + 2, tick_duration);

       process_player_actions(&server);

       process_player_life_consumption(&server);

       if (server.tick % SPAWN_INTERVAL == 0)
           spawn_resources(&server);

       server.tick++;
   }
   ```

### 🔄 Gestion des actions asynchrones

```c
typedef struct queued_action_s {
    char *command;
    char **args;
    int remaining_ticks;
    void (*handler)(server_t *, player_client_t *, char **);
    struct queued_action_s *next;
} queued_action_t;
```

Chaque joueur a une file d'actions qui sont exécutées après un délai :
- `Forward` : 7 ticks
- `Look` : 7 ticks
- `Incantation` : 300 ticks
- `Broadcast` : 7 ticks

## 🎮 GUI (C++ + Raylib)

### 📁 Architecture modulaire

```
GUI/src/
├── Core/              # Noyau application
├── Graphics/          # Module graphique
│   ├── Rendering/     # Rendu 3D
│   ├── UI/           # Interface 2D
│   └── Input/        # Gestion des entrées
├── Network/          # Communication réseau
├── Commands/         # Traitement des commandes
└── Game/            # État du jeu
```

### 🏗️ Architecture des modules

#### 1. **GraphicsModule** - Coordinateur principal
```cpp
class GraphicsModule {
private:
    std::unique_ptr<MenuManager> menu_manager_;
    std::unique_ptr<CameraController> camera_controller_;
    std::unique_ptr<UIRenderer> ui_renderer_;
    std::unique_ptr<SceneRenderer> scene_renderer_;

public:
    void render_complete_scene();
    void handle_input();
    void update_camera_for_grid();
};
```

#### 2. **SceneRenderer** - Rendu 3D
```cpp
class SceneRenderer {
private:
    std::unique_ptr<ModelManager> model_manager_;
    std::unique_ptr<EntityRenderer> entity_renderer_;
    std::unique_ptr<EffectRenderer> effect_renderer_;
    std::unique_ptr<InputHandler> input_handler_;

public:
    void render_scene(const Camera& camera, int grid_width, int grid_height);
    void add_level_up_effect(int x, int y);
    void add_broadcast_effect(core::PlayerId player_id, const std::string& message);
};
```

#### 3. **UIRenderer** - Interface 2D
```cpp
class UIRenderer {
private:
    std::unique_ptr<InstructionCard> instruction_card;
    std::unique_ptr<TeamListPanel> team_list_panel;
    std::unique_ptr<DebugInfoPanel> debug_info_panel;
    std::unique_ptr<ResourceLegendPanel> resource_legend_panel;
    std::unique_ptr<GameStatsPanel> game_stats_panel;
    std::unique_ptr<TileInfoPanel> tile_info_panel;
    std::unique_ptr<VictoryScreen> victory_screen;
};
```

### 🎨 Système de thème Clash of Clans

#### Palette de couleurs
```cpp
namespace UIShapeUtils::ClashTheme {
    Color background_top = {45, 35, 25, 240};
    Color background_bottom = {25, 20, 15, 240};
    Color border_wood = {139, 115, 85, 180};
    Color text_parchment = {245, 235, 215, 255};

    Color team_colors[10] = {
        {34, 139, 34, 255},
        {160, 82, 45, 255},
        {218, 165, 32, 255},
    };
}
```

#### Rendu avec coins arrondis
```cpp
class UIShapeUtils {
public:
    static void draw_rounded_rectangle(int x, int y, int width, int height,
                                     int radius, Color color);
    static void draw_rounded_gradient(int x, int y, int width, int height,
                                    int radius, Color top, Color bottom);
};
```

### 🕹️ Système de menu modulaire

#### MenuManager - Coordinateur
```cpp
class MenuManager {
private:
    std::unique_ptr<MenuState> state_;
    std::unique_ptr<MenuRenderer> renderer_;
    std::unique_ptr<EscapeMenu> escape_menu_;
    std::unique_ptr<KeybindsPopup> keybinds_popup_;
    std::unique_ptr<PlayerListPopup> player_list_popup_;
    std::unique_ptr<PlayerInventoryPopup> player_inventory_popup_;

public:
    void update();
    void render();
};
```

#### Rendu thématique
- **Particules** : Étincelles dorées et poussière brune
- **Dégradés** : Transitions bois naturelles
- **Bordures** : Effet bois sculpté
- **Texte** : Ombres prononcées pour effet gravé

### 🌐 Module réseau

#### NetworkModule
```cpp
class NetworkModule {
private:
    std::unique_ptr<TcpClient> tcp_client_;
    size_t messages_received_count_;
    size_t messages_sent_count_;

public:
    bool send_command(const std::string& command);
    std::optional<std::string> get_next_message();
    bool send_map_content_request();
    bool send_player_inventory_request(core::PlayerId player_id);
};
```

#### CommandModule - Traitement des messages
```cpp
class CommandModule {
private:
    std::unique_ptr<CommandFactory> command_factory_;

public:
    std::unique_ptr<ICommand> create_command(const std::string& message);
};
```

## 🤖 Client IA (Python)

### 📁 Structure modulaire

```
AI/src/
├── main.py              # Point d'entrée du client IA
├── ai/                  # Intelligence artificielle
│   └── ai.py           # Logique principale de l'IA
├── client/             # Gestion client
│   ├── client.py       # Communication réseau
│   ├── inventory.py    # Gestion inventaire
│   ├── communication.py # Broadcast et messages
│   └── vision.py       # Analyse de la vision
└── utils/              # Utilitaires
    ├── constants.py    # Constantes du jeu
    └── utils.py        # Fonctions utilitaires
```

### 🧠 Architecture de l'IA

#### 1. **Classe IA principale** (`ai.py`)
```python
class IA:
    def __init__(self, name):
        self.inventory = {...}              # Inventaire du joueur
        self.level = 1                      # Niveau actuel
        self.step = -2                      # État de l'algorithme
        self.team = name                    # Nom de l'équipe
        self.shared_inventory = {}          # Inventaire partagé équipe
        self.incantation = 0               # État incantation
        self.master_incantation = 0        # Maître d'incantation

        # Modules spécialisés
        self.inventory_manager = InventoryManager()
        self.communication_manager = CommunicationManager(name)
        self.vision_manager = VisionManager()
```

#### 2. **Machine à états finis**
```python
def algorithm(self):
    # État -2: Obtenir nombre de connexions
    # État -1: Fork si nécessaire
    # État 0: Exécuter commandes en file
    # État 1: Broadcast inventaire
    # État 2-3: Recherche ressources
    # État 4-7: Coordination incantation
    # État 8-10: Post-incantation
```

### 🎯 Système de comportement

#### 1. **Phases de jeu**
1. **Initialisation** : Connexion et setup
2. **Survie** : Collecte de nourriture (priorité absolue)
3. **Collection** : Recherche ressources pour incantation
4. **Coordination** : Communication avec l'équipe
5. **Incantation** : Montée de niveau collaborative

#### 2. **Stratégies adaptatives**
- **Survie prioritaire** : Si nourriture < 45, focus nourriture
- **Reproduction** : Fork automatique si slots disponibles
- **Coordination** : Système de broadcast crypté par équipe
- **Hiérarchie** : Système maître/esclave pour incantations

### 📡 Système de communication

#### 1. **Chiffrement XOR**
```python
def sxor(self, s1: str, s2: str):
    return ''.join(chr(ord(c)^ord(k)) for c,k in zip(s2, cycle(s1)))
```

#### 2. **Types de messages**
```python
# Partage d'inventaire
"inventory{id};{level};{json_inventory}"

# Demande d'incantation
"{id};incantation;{level}"

# Confirmation de présence
"ready"

# En route vers incantation
"{id} on my way"
```

#### 3. **Direction par broadcast**
- **Direction 0** : Sur la même case (ready)
- **Directions 1,2,8** : Avancer
- **Directions 5,6,7** : Tourner à droite puis avancer
- **Directions 3,4** : Tourner à gauche puis avancer

### 👁️ Système de vision

#### 1. **Parsing de Look**
```python
def parse_look(self, data: str, object: str) -> list:
    # Convertit la réponse Look en carte 17x9
    # Trouve l'objet désiré
    # Retourne séquence de mouvements
```

#### 2. **Carte de vision**
```
Level 1: Vision 3x3 (cases adjacentes)
Level 2+: Vision élargie selon le niveau
Représentation: map[17][9] centrée sur le joueur
```

### 🎒 Gestion d'inventaire

#### 1. **Inventaire personnel**
```python
inventory = {
    "food": 0, "linemate": 0, "deraumere": 0,
    "sibur": 0, "mendiane": 0, "phiras": 0, "thystame": 0
}
```

#### 2. **Inventaire partagé équipe**
```python
shared_inventory = {
    "0": {...},      # Inventaire joueur 0
    "1": {...},      # Inventaire joueur 1
    "total": {...}   # Somme des inventaires
}
```

#### 3. **Vérification d'incantation**
```python
def check_incantation(self, level, shared_inventory, to_search) -> bool:
    required_ressources = LVLS[level].copy()
    # Vérifie si l'équipe a assez de ressources
```

### 🔄 Cycle de vie du client IA

1. **Connexion** :
   ```python
   client.connect_to_server()
   # Envoi WELCOME + nom équipe
   ```

2. **Initialisation** :
   ```python
   # Réception nb connexions disponibles
   # Réception taille carte
   # Premier Fork si nécessaire
   ```

3. **Boucle principale** :
   ```python
   while True:
       # Lecture messages serveur
       # Exécution algorithme IA
       # Envoi commandes
   ```

### ⚙️ Constantes et configuration

#### 1. **Niveaux d'incantation** (`constants.py`)
```python
LVLS = {
    1: {"linemate": 1},
    2: {"linemate": 1, "deraumere": 1, "sibur": 1},
    3: {"linemate": 2, "sibur": 1, "phiras": 2},
    4: {"linemate": 1, "deraumere": 1, "sibur": 2, "phiras": 1},
    5: {"linemate": 1, "deraumere": 2, "sibur": 1, "mendiane": 3},
    6: {"linemate": 1, "deraumere": 2, "sibur": 3, "phiras": 1},
    7: {"linemate": 2, "deraumere": 2, "sibur": 2,
        "mendiane": 2, "phiras": 2, "thystame": 1}
}
```

#### 2. **Seuils de comportement**
- **Nourriture critique** : < 45 (focus survie)
- **Nourriture sécurisée** : > 35 (peut incanter)
- **Fork limite** : Client ID < 6

### 🚀 Lancement des IA

#### Arguments
```bash
python3 src/main.py -p PORT -n TEAM -H HOST -i CLIENT_ID
```

#### Fork automatique
```python
if self.useless_slot != 0 and self.client_num < 6:
    subprocess.Popen([
        "python3", "src/main.py",
        "-p", self.port,
        "-n", self.team,
        "-H", self.hostname,
        "-i", str(self.client_num + 1)
    ])
```

## 📡 Protocole de communication

### 🔄 Messages Serveur → GUI

#### Informations de carte
```
msz 20 20                           # Taille de la carte
bct 5 3 2 1 0 1 0 0 0              # Contenu case (x y food linemate ...)
mct                                 # Demande tout le contenu
```

#### Informations des joueurs
```
pnw #1 5 3 2 1 team1               # Nouveau joueur (id x y orientation level team)
ppo #1 5 3 2                       # Position joueur (id x y orientation)
plv #1 3                           # Niveau joueur (id level)
pin #1 5 3 10 2 1 0 1 0 0          # Inventaire (id x y food linemate ...)
pdi #1                             # Mort du joueur
```

#### Événements spéciaux
```
pic 5 3 2 #1 #2                   # Début incantation (x y level players...)
pie 5 3 1                         # Fin incantation (x y result)
pbc #1 hello world                # Broadcast (id message)
enw #10 #1 5 3                    # Nouvel œuf (egg_id player_id x y)
ebo #10                           # Éclosion œuf
seg team1                         # Fin de partie (team)
```

### 🔄 Messages GUI → Serveur

#### Requêtes d'information
```
msz                               # Demander taille carte
bct 5 3                          # Demander contenu case
mct                              # Demander toute la carte
tna                              # Demander noms équipes
ppo #1                           # Demander position joueur
pin #1                           # Demander inventaire joueur
sgt                              # Demander fréquence
```

#### Modifications
```
sst 200                          # Changer fréquence serveur
```

### 🔄 Messages Joueur IA → Serveur

#### Actions de base
```
Forward                          # Avancer d'une case
Right                           # Tourner à droite (90°)
Left                            # Tourner à gauche (90°)
Look                            # Observer l'environnement
Take object                     # Prendre un objet
Set object                      # Déposer un objet
```

#### Actions avancées
```
Inventory                       # Consulter inventaire
Incantation                     # Commencer incantation
Broadcast text                  # Diffuser un message
Connect_nbr                     # Nombre de connexions disponibles
Fork                           # Pondre un œuf
Eject                          # Expulser joueurs de la case
```

## 🧪 Tests et debugging

### 🔍 Debug serveur

```bash
# Compilation avec symboles
make debug

# Valgrind pour fuites mémoire
valgrind --leak-check=full ./zappy_server -p 4242 -x 10 -y 10 -n test -c 1 -f 10

# Debug avec GDB
gdb ./zappy_server
(gdb) set args -p 4242 -x 10 -y 10 -n test -c 1 -f 10
(gdb) run
```

### 🔍 Debug GUI

```bash
# Compilation debug
make debug

# Exécution avec logs
./zappy_gui -p 4242 -h localhost

# Dans le jeu : Échap > "Infos Debug: ON"
# Affiche : position caméra, taille carte, time unit
```

### 🔍 Debug IA

```bash
# Exécution avec logs Python
cd AI/
python3 src/main.py -p 4242 -n TeamDebug -H localhost -i 1

# Messages de debug dans la console :
# - Connexion au serveur
# - Messages reçus/envoyés
# - États de la machine à états
# - Décisions de l'IA
```

## 🔧 Outils de développement

### 📦 Dependencies

#### Serveur (C)
```bash
# Aucune dépendance externe
gcc -Wall -Wextra -Werror -std=c99
```

#### GUI (C++)
```bash
# Raylib pour le rendu 3D
sudo apt install libraylib-dev  # Ubuntu
brew install raylib            # macOS

# C++17 minimum
g++ -Wall -Wextra -Werror -std=c++17 -lraylib
```

#### IA (Python)
```bash
# Python 3.7+ requis
python3 --version

# Aucune dépendance externe
# Modules standards : socket, json, random, subprocess
```

### 🛠️ Makefile

#### Configuration serveur
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -I./include
SRC = main.c src/server.c src/client_management.c ...
TARGET = zappy_server

debug: CFLAGS += -g -DDEBUG
debug: re
```

#### Configuration GUI
```makefile
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -I./include
LDFLAGS = -lraylib
TARGET = zappy_gui

debug: CXXFLAGS += -g -DDEBUG
debug: re
```

## 📈 Performance et optimisation

### ⚡ Serveur

1. **Éviter les fuites** : Toujours free les malloc
2. **Pool de connexions** : Limiter MAX_CLIENTS
3. **Algorithmes efficaces** : O(n) pour les lookups fréquents
4. **Buffer réseau** : Gérer les messages partiels

### ⚡ GUI

1. **Frustum culling** : Ne rendre que les objets visibles
2. **LOD (Level of Detail)** : Modèles moins détaillés à distance
3. **Batch rendering** : Grouper les appels de rendu
4. **Texture atlasing** : Réduire les changements de texture

### ⚡ IA

1. **Algorithme optimisé** : Machine à états efficace
2. **Communication minimale** : Broadcast seulement si nécessaire
3. **Parsing rapide** : Éviter les regex coûteuses
4. **Mémoire** : Réutiliser les structures de données

## 🤝 Contribution

### 📋 Workflow

1. **Fork** le repository
2. **Créer une branche** : `feature/nom-fonctionnalite`
3. **Développer** en suivant les conventions
4. **Tester** exhaustivement
5. **Pull Request** avec description détaillée

### 📝 Conventions de code

#### C (Serveur)
```c
void process_player_actions(server_t *server);
int player_count = 0;

typedef struct player_s {
    int id;
    char name[MAX_NAME_LEN];
} player_t;

#define MAX_CLIENTS 100
#define RESOURCE_TYPE_COUNT 7
```

---
