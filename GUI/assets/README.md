# Organisation des Assets Zappy GUI

## Structure des Répertoires

```
assets/
├── models/          # Modèles 3D (.glb, .gltf, .obj)
│   ├── players/     # Modèles des joueurs
│   ├── resources/   # Modèles des ressources (pierres, nourriture)
│   └── environment/ # Modèles d'environnement
└── textures/        # Textures (.png, .jpg, .bmp)
    ├── materials/   # Textures de matériaux
    └── ui/          # Textures d'interface utilisateur
```

## Fichiers .GLB (glTF Binary)

### Où placer vos fichiers .glb :

1. **Modèles de joueurs** : `assets/models/players/`
   - `player.glb` - Modèle 3D du joueur
   - `player_walking.glb` - Animation de marche

2. **Modèles de ressources** : `assets/models/resources/`
   - `food.glb` - Nourriture
   - `linemate.glb` - Pierre linemate
   - `deraumere.glb` - Pierre deraumere
   - `sibur.glb` - Pierre sibur
   - `mendiane.glb` - Pierre mendiane
   - `phiras.glb` - Pierre phiras
   - `thystame.glb` - Pierre thystame

3. **Modèles d'environnement** : `assets/models/environment/`
   - `tile.glb` - Tuile de base du terrain
   - `altar.glb` - Autel pour les rituels

## Utilisation dans le Code

```cpp
// Charger un modèle .glb
asset_manager.load_model("player", "assets/models/players/player.glb");

// Récupérer le modèle chargé
auto player_model = asset_manager.get_model("player");
if (player_model.has_value()) {
    DrawModel(player_model.value(), position, 1.0f, WHITE);
}
```

## Formats Supportés

- **.glb** / **.gltf** - Format glTF (recommandé pour les modèles complexes)
- **.obj** - Format Wavefront OBJ (simple)
- **.iqm** - Format Inter-Quake Model (Raylib natif)

## Recommandations

1. **Nommage** : Utilisez des noms descriptifs et cohérents
2. **Taille** : Optimisez vos modèles pour le temps réel (< 10k triangles)
3. **Textures** : Embedez les textures dans les .glb ou placez-les dans `assets/textures/`
4. **Animation** : Préférez les .glb pour les modèles animés
5. **Validation** : Testez vos modèles avec un visualiseur glTF avant intégration

## Outils Recommandés

- **Blender** - Export glTF/GLB
- **glTF Viewer** - Validation des modèles
- **Draco** - Compression des géométries 