# Fonctionnalité d'Affichage d'Inventaire de Joueur

Cette fonctionnalité permet d'afficher l'inventaire d'un joueur en cliquant dessus dans l'interface 3D du jeu Zappy.

## Comment utiliser

### Affichage de l'inventaire d'un joueur
1. **Cliquer sur un joueur** : Dans la vue 3D du jeu, cliquez avec le bouton gauche de la souris sur n'importe quel joueur
2. **Popup d'inventaire** : Un popup s'affiche automatiquement montrant :
   - L'ID du joueur et son équipe
   - Son niveau actuel
   - Sa position sur la carte
   - Son inventaire complet avec toutes les ressources

### Fermeture du popup
- **Clic gauche** : Cliquer n'importe où ferme le popup
- **Clic droit** : Ferme également le popup
- **Échap** : Ferme le popup

## Protocole réseau utilisé

Quand vous cliquez sur un joueur, l'interface envoie automatiquement la commande `pin #<id>` au serveur, selon le protocole GUI Zappy :

```
Client → Serveur: pin #42
Serveur → Client: pin #42 5 3 10 2 1 0 1 3 0
```

Où les paramètres de la réponse sont :
- `#42` : ID du joueur
- `5 3` : Position (x, y) du joueur  
- `10 2 1 0 1 3 0` : Inventaire (food, linemate, deraumere, sibur, mendiane, phiras, thystame)

## Architecture technique

### Nouveaux fichiers ajoutés
- `GUI/include/Graphics/UI/PlayerInventoryPopup.hpp`
- `GUI/src/Graphics/UI/PlayerInventoryPopup.cpp`

### Modifications apportées
- **InputHandler** : Détection des clics sur les joueurs
- **NetworkModule** : Ajout de `send_player_inventory_request()`
- **MenuManager** : Intégration du popup d'inventaire
- **GraphicsModule** : Configuration des callbacks
- **Application** : Connexion du système de demandes d'inventaire

### Flux de données
1. **Clic utilisateur** → InputHandler détecte le clic sur un joueur
2. **Callback** → GraphicsModule reçoit l'ID du joueur cliqué
3. **Affichage popup** → MenuManager affiche le popup d'inventaire
4. **Demande réseau** → NetworkModule envoie `pin #<id>` au serveur
5. **Réponse serveur** → CommandFactory parse la réponse `pin`
6. **Mise à jour UI** → Le popup affiche l'inventaire mis à jour

## Symboles du protocole GUI

Selon le protocole Zappy, les ressources sont représentées par :
- `q0` : Nourriture (food)
- `q1` : Linemate  
- `q2` : Deraumere
- `q3` : Sibur
- `q4` : Mendiane
- `q5` : Phiras
- `q6` : Thystame

## Interface utilisateur

Le popup d'inventaire affiche :
- **Titre** : "Inventaire du Joueur"
- **Informations joueur** : ID, équipe, niveau, position
- **Inventaire** : Liste des ressources avec icônes colorées et quantités
- **Instructions** : "Cliquez n'importe où pour fermer"

### Couleurs des ressources
- 🟤 **Nourriture** : Marron
- 🟡 **Linemate** : Or
- 🟣 **Deraumere** : Magenta  
- 🔵 **Sibur** : Cyan
- 🟠 **Mendiane** : Orange
- 🟣 **Phiras** : Violet
- 🩷 **Thystame** : Rose

## Compatibilité

Cette fonctionnalité est entièrement compatible avec le protocole GUI Zappy existant et ne nécessite aucune modification côté serveur puisque la commande `pin` était déjà implémentée. 