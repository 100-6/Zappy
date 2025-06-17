# Architecture du Système de Menu - Thème Clash of Clans

## Vue d'ensemble

Le système de menu a été conçu avec une architecture modulaire pour séparer les responsabilités et faciliter la maintenance. Toute l'interface utilise maintenant un **thème Clash of Clans cohérent** avec des couleurs naturelles (forêt, bois, or) et une ambiance médiévale.

## Architecture Modulaire

### 1. MenuState (`MenuState.hpp/cpp`)
**Responsabilité** : Gestion centralisée de l'état des menus
- État d'ouverture/fermeture des menus
- Activation/désactivation des infos debug
- Protection contre la fermeture immédiate des popups
- Gestion des demandes de fermeture de l'application

### 2. MenuRenderer (`MenuRenderer.hpp/cpp`)
**Responsabilité** : Moteur de rendu stylisé avec thème Clash of Clans
- **Dégradés naturels** : Fond brun-orange (crépuscule forestier)
- **Panels bois** : Dégradé brun chaud avec bordures sculptées
- **Particules thématiques** : Étincelles dorées et poussière brune
- **Lignes décoratives** : Dégradé or/bronze
- **Texte parchemin** : Couleur blanc antique avec ombres prononcées

#### Fonctions principales :
```cpp
void render_gradient_background()    
void render_panel_with_shadow()     
void render_panel_borders()         
void render_particle_effect()       
void render_gradient_line()         
```

### 3. EscapeMenu (`EscapeMenu.hpp/cpp`)
**Responsabilité** : Menu principal avec thème "Taverne"
- **Titre** : "Taverne" (au lieu de "Menu Options")
- **Bouton Debug** : Vert forêt (ON) / Brun selle (OFF)
- **Bouton Keybinds** : Bronze/Or (couleur jaune brun)
- **Bouton Quitter** : Orange foncé (feu de camp)
- **Layout automatique** et gestion des clics

### 4. KeybindsPopup (`KeybindsPopup.hpp/cpp`)
**Responsabilité** : Popup des contrôles avec thème "Parchemin"
- **Titre** : "Parchemin des Contrôles"
- **Sections thématiques** :
  - CAMÉRA : Vert forêt `(34, 139, 34)`
  - INTERFACE : Or foncé `(218, 165, 32)`
- **Touches** : Couleur bronze `(184, 134, 11)`
- **Descriptions** : Couleur parchemin `(245, 235, 215)`
- **Taille adaptative** basée sur le contenu

### 5. MenuManager (`MenuManager.hpp/cpp`)
**Responsabilité** : Coordinateur principal (60 lignes seulement)
- Orchestration simple des composants
- Délégation vers les modules spécialisés
- Interface publique claire

## Thème Clash of Clans

### 🌲 Palette de Couleurs Naturelles

#### Couleurs de Base
- **Fond principal** : Dégradé brun `(20,15,10)` (crépuscule)
- **Overlay** : Brun sombre `(15,10,5)` (au lieu du noir)
- **Panels** : Dégradé bois `(45,35,25)` → `(25,20,15)`
- **Bordures** : Brun clair `(139,115,85)` et brun moyen `(101,82,62)`

#### Couleurs de Texte
- **Titres** : Or foncé `(218,165,32)`
- **Instructions** : Blanc antique `(245,235,215)`
- **Touches** : Bronze `(184,134,11)`
- **Sections** : Vert forêt `(34,139,34)` et Or `(218,165,32)`

#### Couleurs de Boutons
- **Debug ON** : Vert forêt `(34,139,34)` avec bordure olive `(107,142,35)`
- **Debug OFF** : Brun selle `(160,82,45)` avec bordure foncée `(139,69,19)`
- **Keybinds** : Jaune brun `(184,134,11)` avec bordure or `(218,165,32)`
- **Quitter** : Orange foncé `(255,140,0)` avec bordure Pérou `(205,133,63)`

### 🏰 Éléments Visuels Médiévaux

#### Effets de Particules
- **Étincelles dorées** : `(218,165,32)` (alternance paire)
- **Poussière brune** : `(160,82,45)` (alternance impaire)
- **Animation** : Mouvement vertical lent et élégant

#### Effets de Texte
- **Ombres prononcées** : `(0,0,0,120)` pour effet gravé
- **Couleur parchemin** : Tons chauds et anciens
- **Style médiéval** : Terminologie thématique ("Taverne", "Parchemin")

## Cohérence Thématique

### Interface Unifiée
L'ensemble de l'interface suit maintenant le même thème :

1. **Affichage des Clans** : Cartes avec emblèmes losange, couleurs forestières
2. **Menu Principal** : "Taverne" avec boutons thématiques
3. **Popup Contrôles** : "Parchemin" avec sections colorées
4. **Effets Visuels** : Particules dorées, dégradés bois

### Terminologie Cohérente
- ~~"Menu Options"~~ → **"Taverne"**
- ~~"Contrôles"~~ → **"Parchemin des Contrôles"**
- ~~"Équipes"~~ → **"Clans"**
- ~~"X équipes"~~ → **"X clans"**

## Avantages de l'Architecture

### Modularité
- **Séparation claire** des responsabilités
- **Composants spécialisés** pour chaque fonctionnalité
- **Réutilisabilité** du moteur de rendu

### Maintenabilité
- **Code organisé** et facile à comprendre
- **Modifications isolées** dans leurs modules respectifs
- **Débogage simplifié**

### Extensibilité
- **Ajout facile** de nouveaux menus
- **Thème centralisé** dans MenuRenderer
- **Interface standardisée** entre composants

### Performance
- **Délégation efficace** sans duplication
- **Rendu optimisé** avec effets cohérents
- **Gestion d'état centralisée**

## Structure des Fichiers

```
GUI/src/Graphics/Input/
├── MenuManager.cpp        (60 lignes - Coordinateur)
├── MenuState.cpp          (État centralisé)
├── MenuRenderer.cpp       (Moteur de rendu thématique)
├── EscapeMenu.cpp         (Menu "Taverne")
└── KeybindsPopup.cpp      (Popup "Parchemin")
```

Le système est maintenant **complètement thématisé Clash of Clans** avec une architecture modulaire robuste qui facilite la maintenance et l'extension future de l'interface utilisateur.