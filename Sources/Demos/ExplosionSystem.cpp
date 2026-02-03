#include "ExplosionSystem.h"
#include "village.h"

namespace process {

    ExplosionSystem::ExplosionSystem() {}

    ExplosionSystem::~ExplosionSystem() {}

    void ExplosionSystem::Update(float deltaTime, const maths::Pvector2& mousePos, Village* village,
                     std::vector<Agent>& agents) {
                        
        if (!mIsExploding) {

            //On calcule la distance entre l'agent et l'onde
            maths::Pvector2 roadPoint = village->FindPointOnRoad(mousePos);
            float distToRoad = (mousePos - roadPoint).Magnitude();
            bool immobile = (mousePos - mLastMousePos).Magnitude() < 2.0f;

            if (distToRoad < 15.0f && immobile) {
                mMouseTimer += deltaTime;
                if (mMouseTimer >= 3.0f) {
                    mIsExploding = true;
                    mExplosionPos = mousePos;
                    mExplosionTimeLeft = 5.0f; // 2s pour arriver, 3s d'attente

                    for(auto& a : agents) {

                    // Dispersion plus grande (rayon de 40) pour que le groupe soit visible

                    float angle = (float)(rand() % 360) * (3.14159f / 180.0f);
                    float radius = (float)(rand() % 40); 
                    maths::Pvector2 dispersion = { cosf(angle) * radius, sinf(angle) * radius };

                    // On donne la cible AVEC dispersion
                    a.AttractTo(mExplosionPos + dispersion);
                    }

                    mMouseTimer = 0;
                }

            } else { mMouseTimer = 0; }

        } else {

            mExplosionTimeLeft -= deltaTime;

            if (mExplosionTimeLeft <= 0) {
                mIsExploding = false;
                for(auto& a : agents){
                    a.ForceRandomPosition();
                }
            }
        }
        
        mLastMousePos = mousePos;
    }

    void ExplosionSystem::Draw(SDL_Renderer* renderer) {
        if (!mIsExploding) return;

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    
        // Un grand cercle (carré) d'onde de choc qui s'étend selon le temps restant
        float waveSize = (5.0f - mExplosionTimeLeft) * 20.0f; 
        SDL_SetRenderDrawColor(renderer, 255, 255, 200, 100);
        SDL_FRect shockwave = { mExplosionPos.x - waveSize, mExplosionPos.y - waveSize, waveSize*2, waveSize*2 };
        SDL_RenderRect(renderer, &shockwave);

        // Dégradé orange pour l'explosion
        for(int i=0; i<6; i++) {
            SDL_SetRenderDrawColor(renderer, 255, 120 - i*20, 0, 150 - i*20);
            float r = 10.0f + i*8.0f;
            SDL_FRect rect = { mExplosionPos.x - r, mExplosionPos.y - r, r*2, r*2 };
            SDL_RenderFillRect(renderer, &rect);
        }
    }

}

