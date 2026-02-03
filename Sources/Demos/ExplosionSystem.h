#pragma once
#include <SDL3/SDL.h>
#include "Core/maths/Pvector2.h"
#include <vector>
#include "Agent.h"

namespace process {
    class Village;

    class ExplosionSystem {
    private:
        float mMouseTimer = 0.0f;
        maths::Pvector2 mLastMousePos; //dernière position occupée par la souris
        bool mIsExploding = false;
        float mExplosionTimeLeft = 0.0f;
        maths::Pvector2 mExplosionPos;


    public:
        ExplosionSystem();
        ~ExplosionSystem(); // Très important pour libérer la mémoire audio
        
        void Update(float deltaTime, const maths::Pvector2& mousePos, Village* village, std::vector<Agent>& agents);
        void Draw(SDL_Renderer* renderer);
        bool IsActive() const { return mIsExploding; }
    };
}