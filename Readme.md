
## CrowdSystem
Framework graphique C++20 et simulation de comportements de foule (Steering Behaviors).

## Présentation

CrowdSystem est un environnement de simulation 2D conçu pour modéliser des flux d'agents autonomes. Le projet s'appuie sur les concepts de Daniel Shiffman (The Nature of Code) pour implémenter des mécaniques de regroupement, d'évitement de collisions et de suivi de chemins dynamiques.

## Description
CrowdSystem est une plateforme d'expérimentation pour la simulation de foules en milieu urbain 2D. Le projet vise à recréer des comportements collectifs émergents à partir de règles individuelles simples.

L'environnement simule un village composé de zones de circulation (routes), de secteurs résidentiels et d'espaces verts. Chaque agent est autonome et réagit en temps réel à son entourage, permettant d'observer des phénomènes de flux, de congestion et de réorganisation après des perturbations extérieures. Le framework est conçu pour être facilement extensible, permettant l'ajout de nouveaux types d'agents ou de nouvelles logiques de navigation.

## Fonctionnalités
- **Engine 2D**  : Gestion des transformations matricielles et pipeline de rendu optimisé.

- **Comportements IA** : Algorithmes de séparation, d'alignement et de cohésion.

- **Cross-Platform** : Systèmes de build automatisés pour Windows (MinGW/Clang) et Linux (Clang++).

- **Architecture** : Gestionnaire d'événements, moteur mathématique propriétaire et système de log thread-safe.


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
├── pros.                   # Scripts principaux de gestion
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

## Mécaniques de Simulation

# Flux directionnels

Les agents sont répartis en 4 catégories avec des directions prédéfinies :

**Rouge** : Ouest → Est.

**Magenta** : Sud → Nord.

**Cyan** : Est → Ouest.

**Jaune** : Nord → Sud.

# Interactions

**Collisions** : En cas de contact entre agents de groupes différents, une inversion d'énergie et de direction est appliquée.

**Panic Event** : Si le curseur reste immobile 5 secondes sur une voie, une dispersion forcée est déclenchée (fond orange).

**Régulation** : Les agents retrouvent leur état initial 2 secondes après une perturbation.