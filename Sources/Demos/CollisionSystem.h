#pragma once
#include <vector>
#include "Agent.h"

namespace process {

    class CollisionSystem {
    public:
        /**
         * @brief Vérifie les collisions entre tous les agents d'un vecteur
         * @param agents Référence vers la liste des agents à traiter
         */
        static void HandleCollisions(std::vector<Agent>& agents);

    private:
        // Distance de collision (12 pixels car agents de 12x12)
        static constexpr float COLLISION_DISTANCE = 12.0f;
        static constexpr float COLLISION_DISTANCE_SQ = COLLISION_DISTANCE * COLLISION_DISTANCE;
    };
}