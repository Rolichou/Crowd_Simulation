#include "CrowdApp.h"
#include "CollisionSystem.h"
#include "ExplosionSystem.h"
#include "../Core/Application.h"

namespace process {

    CrowdApp::CrowdApp(const process::Properties& props) : Application(props) {}

    void CrowdApp::Setup() {
        mVillage = std::make_unique<Village>(maths::Pvector2(GetWindowWidth(), GetWindowHeight()));
        SpawnAgents();
    }

    void CrowdApp::SpawnAgents() {
        mAgents.clear();
        for (int i = 0; i < 60; ++i) { // Plus d'agents pour bien couvrir
            graphics::Color c;
            maths::Pvector2 dir;
            int type = std::rand() % 4; 
            if (type == 0) { c = graphics::Color::Red;     dir = {1, 0}; }
            else if (type == 1) { c = graphics::Color::Cyan;    dir = {-1, 0}; }
            else if (type == 2) { c = graphics::Color::Yellow;  dir = {0, 1}; }
            else { c = graphics::Color::Magenta; dir = {0, -1}; }

            mAgents.emplace_back(mVillage.get(), c, dir); 
        }
    }

    void CrowdApp::Update(float deltaTime) {
    // 1. Synchronisation avec le bouton "Générer" du Village
        if (mVillage && mVillage->demandeResetAgents) {
            SpawnAgents();
            mVillage->demandeResetAgents = false;
        }

        // 2. Récupération de la position de la souris via la fonction de ton Application.h
        maths::Pvector2 mousePos = GetMousePosition();

        // 3. Mise à jour du système d'explosion (gestion du timer de 3s et du son)
        // On lui passe la position de la souris et la liste des agents à attirer
        mExplosionSystem.Update(deltaTime, mousePos, mVillage.get(), mAgents);

        // 4. Mise à jour physique de chaque agent
        for (auto& agent : mAgents) {
            agent.UpdateAgent();
        }

        // 5. Gestion des collisions
        // On ne traite les collisions QUE si aucune explosion n'est en cours.
        // De plus, le CollisionSystem filtrera les agents qui ne sont pas en état "NORMAL".
        if (!mExplosionSystem.IsActive()) {
            CollisionSystem::HandleCollisions(mAgents);
        }
    }

    void CrowdApp::Draw() {
        // On récupère le renderer une seule fois pour cette frame
        SDL_Renderer* renderer = GetRenderer();

        // --- ÉTAPE 1 : LE FOND (L'herbe) ---
        // On nettoie l'écran avec la couleur verte
        SDL_SetRenderDrawColor(renderer, 34, 139, 34, 255);
        SDL_RenderClear(renderer);

        // --- ÉTAPE 2 : LE DÉCOR (Routes et Maisons) ---
        if (mVillage) {
            mVillage->drawVillage(renderer);
        }

        // --- ÉTAPE 3 : LES AGENTS ---
        // Dessinés par-dessus les routes
        for (auto& agent : mAgents) {
            agent.drawAgent(renderer);
        }

        // --- ÉTAPE 4 : L'EXPLOSION (Effet visuel) ---
        // On dessine l'effet orange par-dessus les agents pour un effet "réaliste"
        mExplosionSystem.Draw(renderer);

        // --- ÉTAPE 5 : L'INTERFACE (ImGui) ---
        // Toujours en dernier pour être au premier plan
        if (mVillage) {
            mVillage->affiche(static_cast<int>(mAgents.size()));
        }
    }
    
} //namespace process