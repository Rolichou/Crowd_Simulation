#pragma once
#include "Core/Application.h"
#include "village.h"
#include "Agent.h"
#include "ExplosionSystem.h"
#include <vector>
#include <memory>


namespace process{

    class Village;

    class CrowdApp : public Application {
    private:
        std::unique_ptr<Village> mVillage; // Instance du village 
        std::vector<Agent> mAgents;        // Liste des agents 

        ExplosionSystem mExplosionSystem;

        void SpawnAgents();

    public:
        CrowdApp(const Properties& props);

        void Setup() override;               // Initialisation 
        void Update(float deltaTime) override; // Mise à jour 
        void Draw() override;                 // Rendu 
    };
}//  namespace process