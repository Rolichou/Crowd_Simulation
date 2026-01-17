#include "CollisionSystem.h"
#include "Core/maths/Pvector2.h"

namespace process {

    void CollisionSystem::HandleCollisions(std::vector<Agent>& agents) {
        if (agents.size() < 2) return;

        for (size_t i = 0; i < agents.size(); ++i) {
            for (size_t j = i + 1; j < agents.size(); ++j) {
                
                // Calcul de la distance au carré entre agents
                maths::Pvector2 diff = agents[i].Getposition() - agents[j].Getposition();
                float distSq = diff.x * diff.x + diff.y * diff.y;

                // Si collision détectée
                if (distSq < COLLISION_DISTANCE_SQ) {
                    
                    // Échange des couleurs et directions
                    agents[i].EchangerComportement(agents[j]);

                    // On les sépare immédiatement pour éviter qu'ils restent bloqués
                    agents[i].Separer(agents[j]);
                }
            }
        }
    }
}