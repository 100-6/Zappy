# Structure Modulaire du Projet Zappy GUI

## 📁 Organisation des modules

### **Core** - Noyau de l'application
```
src/Core/
├── Application.cpp         # Point d'entrée et coordination générale
└── Utils/                  # Utilitaires généraux (future expansion)

include/Core/
├── Application.hpp         # Interface principale de l'application
├── Types.hpp              # Définitions de types globaux
└── Utils/                 # Headers d'utilitaires
```

### **Graphics** - Module graphique modulaire
```
src/Graphics/
├── RaylibRenderer.cpp     # Interface Raylib (adaptateur)
├── GraphicsModule.cpp     # Coordinateur des sous-modules graphiques
├── Rendering/
│   └── SceneRenderer.cpp  # Rendu 3D de la scène de jeu
├── UI/
│   └── UIRenderer.cpp     # Interface utilisateur 2D
└── Input/
    ├── MenuManager.cpp    # Gestion du menu d'échappement
    └── CameraController.cpp # Contrôles de caméra 3D

include/Graphics/
├── RaylibRenderer.hpp
├── GraphicsModule.hpp
├── Rendering/
│   └── SceneRenderer.hpp
├── UI/
│   └── UIRenderer.hpp
└── Input/
    ├── MenuManager.hpp
    └── CameraController.hpp
```

### **Network** - Module de communication réseau
```
src/Network/
├── TcpClient.cpp          # Implémentation TCP/IP
├── NetworkModule.cpp      # Coordinateur réseau avec statistiques
└── Protocol/              # Analyseurs de protocole (future expansion)

include/Network/
├── TcpClient.hpp
├── NetworkModule.hpp
└── Protocol/
```

### **Commands** - Module de traitement des commandes
```
src/Commands/
├── BaseCommand.cpp        # Classe de base pour toutes les commandes
├── CommandFactory.cpp     # Factory pattern pour création
├── CommandModule.cpp      # Coordinateur avec statistiques
├── Handlers/
│   └── NameOfTeams.cpp    # Gestionnaire de noms d'équipes (tna)
├── Map/
│   ├── MapSizeCommand.cpp # Commandes liées à la carte (msz, bct)
│   └── TileContentCommand.cpp
└── Game/
    └── PlayerNewCommand.cpp # Commandes liées aux joueurs (pnw)

include/Commands/
├── BaseCommand.hpp
├── CommandFactory.hpp
├── CommandModule.hpp
├── Handlers/
│   └── NameOfTeams.hpp
├── Map/
│   ├── MapSizeCommand.hpp
│   └── TileContentCommand.hpp
└── Game/
    └── PlayerNewCommand.hpp
```

### **Game** - État et entités du jeu
```
src/Game/
├── GameState.cpp          # État global du jeu
└── Entities/              # Entités de jeu (future expansion)

include/Game/
├── GameState.hpp
└── Entities/
```

### **Interfaces** - Contrats d'interface
```
include/Interfaces/
├── IRenderer.hpp          # Interface de rendu
├── INetworkClient.hpp     # Interface réseau
├── ICommandFactory.hpp    # Interface factory commandes
├── IGameState.hpp         # Interface état de jeu
└── ICommand.hpp           # Interface commande de base
```

### **Config** - Configuration et arguments
```
src/Config/
└── ArgumentParser.cpp     # Analyse des arguments CLI

include/Config/
└── ArgumentParser.hpp
```

## 🔧 Avantages de cette structure

### **Séparation des responsabilités :**
- **Graphics** : Tout ce qui concerne l'affichage (3D, 2D, input)
- **Network** : Communication avec le serveur
- **Commands** : Traitement des messages serveur
- **Game** : État et logique métier
- **Core** : Coordination générale

### **Extensibilité :**
- Chaque module peut évoluer indépendamment
- Nouveaux types de commandes facilement ajoutables
- Sous-modules Graphics séparés (Rendering, UI, Input)

### **Maintenance :**
- Code mieux organisé et plus lisible
- Responsabilités claires pour chaque composant
- Interfaces bien définies entre modules

### **Modularité :**
- **GraphicsModule** coordonne tous les aspects visuels
- **NetworkModule** gère communication avec statistiques
- **CommandModule** centralise le traitement des commandes

## 🎯 Points d'entrée principaux

1. **Application** (Core) - Point d'entrée unique
2. **GraphicsModule** (Graphics) - Coordination visuelle
3. **NetworkModule** (Network) - Communication serveur
4. **CommandModule** (Commands) - Traitement messages

Cette structure prépare le projet pour une maintenance et une extension futures plus faciles. 