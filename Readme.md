# CrowdSystem -Framework graphique et Simulation d'agent de foule

    Crowd simulation system  est un framework graphique conçu en C++ comportant une démo principale basé sur « The nature of code » 
    de Daniel Shiffman. C'est un système de simulation d'agent de foule constitué de 4 catégories d'individu se mouvant dans un village 
    en deux dimensions. Ce système englobe les regroupements, l'évitement (collisions) ainsi que les chemins suivis pour chaque individu.

## Fonctionnalités

- **Moteur graphique 2D** avec transformations matricielles
- **Simulation d'agents de foule** avec mecanisme de regroupement, d'évitement
- **Système de logging** avancé avec couleurs et timestamps
- **Gestion d'événements** (souris, clavier)
- **Mathématiques 2D** (vecteurs, matrices, transformations)
- **Build system cross-platform** (Windows et Linux)

## 📦 Structure du Projet

```
Crowd/
├── Build/                  # Fichiers de compilation
├── external/                # Bibliothèques externes
├── Sources/
│   ├── Core/               # Cœur du framework
│   │   ├── events/         # Gestion événements
│   │   ├── maths/          # Mathématiques 2D
│   │   └── Application.h   # Classe principale
│   ├── Demos/              # Coeur de la demo Crowd
│   └── Graphics/           # Graphismes et couleurs
├── Tools/Commands/         # Scripts de build
├── pros.*                  # Scripts principaux de gestion
├── Resources
    ├── app.config              # Configuration de l'application
    └── demos.config            # Configuration de la démo principale
```

### Compilation et Exécution

    Utilisez le script `pros` pour gérer le projet :

    ```bash
    # Compiler le projet
    ./pros build

    # Exécuter avec la démo par défaut
    ./pros run

    # Nettoyer les fichiers de compilation
    ./pros clean

    # Afficher l'aide
    ./pros help
    ```

## Description du projet

    CrowdSimulationSystem est un système de simulation d'agent de foule avec comportement de regroupement, d'évitement et de chemin
    suivi. Il est constitué de 04 catégories d'agents représenté sous diverses couleurs (rouge, jaune, magenta, cyan) pouvant se
    mouvoir dans un village en 2D composé de routes(chemins gris bitume), de maisons, et d'espaces verts. 

    # Direction des agents
        - **Rouge**  deplacement de la gauche vers la droite
        - **Magenta**  déplacement ascendant
        - **Cyan** déplacement de la droite vers la gauche
        - **Jaune** déplacement descendant

    # Système de collisions 

        Lorsque deux (02) agents de couleurs différentes se rencontrent, il se produit un changement d'energie. Autrement dit, il y'a
        échange de propriétés directionnelles. Lorsqu'un agent atteint le bord de l'écran, il est directement redirigé vers le bord opposé.

    # Systéme de regroupement
        Les agents se regroupent après une explosion déclenchée lorsque le curseur de la souris reste immobile sur une voie pendant exactement
        05 secondes. elle se matérialise par un fond orangé. 02 secondes après, les agents retrouvent leur position initiale.

