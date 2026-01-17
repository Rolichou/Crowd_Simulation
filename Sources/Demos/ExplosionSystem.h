#pragma once
#include <SDL3/SDL.h>
#include "Core/maths/Pvector2.h"
#include <vector>
#include "Agent.h"

namespace process {
    class Village;

    class ExplosionSystem {
    private:
        float mouseTimer = 0.0f;
        maths::Pvector2 lastMousePos;
        bool isExploding = false;
        float explosionTimeLeft = 0.0f;
        maths::Pvector2 explosionPos;


    public:
        ExplosionSystem();
        ~ExplosionSystem(); // Très important pour libérer la mémoire audio
        
        void Update(float deltaTime, const maths::Pvector2& mousePos, Village* village, std::vector<Agent>& agents);
        void Draw(SDL_Renderer* renderer);
        bool IsActive() const { return isExploding; }
    };
}