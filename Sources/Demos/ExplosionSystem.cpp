#include "ExplosionSystem.h"
#include "village.h"

namespace process {

    ExplosionSystem::ExplosionSystem() {
    }

    ExplosionSystem::~ExplosionSystem() {
    }

    void ExplosionSystem::Update(float deltaTime, const maths::Pvector2& mousePos, Village* village,
                     std::vector<Agent>& agents) {
                        
        if (!isExploding) {
            maths::Pvector2 roadPoint = village->FindPointOnRoad(mousePos);
            float distToRoad = (mousePos - roadPoint).Magnitude();
            bool immobile = (mousePos - lastMousePos).Magnitude() < 2.0f;

            if (distToRoad < 15.0f && immobile) {
                mouseTimer += deltaTime;
                if (mouseTimer >= 3.0f) {
                    isExploding = true;
                    explosionPos = mousePos;
                    explosionTimeLeft = 5.0f; // 2s pour arriver, 3s d'attente

                    for(auto& a : agents) {
                    // Dispersion plus grande (rayon de 40) pour que le groupe soit visible
                    float angle = (float)(rand() % 360) * (3.14159f / 180.0f);
                    float radius = (float)(rand() % 40); 
                    maths::Pvector2 dispersion = { cosf(angle) * radius, sinf(angle) * radius };

                    // On donne la cible AVEC dispersion
                    a.AttractTo(explosionPos + dispersion);
                    }
                    mouseTimer = 0;
                }

            } else { mouseTimer = 0; }

        } else {

            explosionTimeLeft -= deltaTime;
            if (explosionTimeLeft <= 0) {
                isExploding = false;
                for(auto& a : agents){
                    a.ForceRandomPosition();
                }
            }
        }
        
        lastMousePos = mousePos;
    }

    void ExplosionSystem::Draw(SDL_Renderer* renderer) {
        if (!isExploding) return;

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    
        // Un grand cercle (carré) d'onde de choc qui s'étend selon le temps restant
        float waveSize = (5.0f - explosionTimeLeft) * 20.0f; 
        SDL_SetRenderDrawColor(renderer, 255, 255, 200, 100);
        SDL_FRect shockwave = { explosionPos.x - waveSize, explosionPos.y - waveSize, waveSize*2, waveSize*2 };
        SDL_RenderRect(renderer, &shockwave);

        // Dégradé orange pour l'explosion
        for(int i=0; i<6; i++) {
            SDL_SetRenderDrawColor(renderer, 255, 120 - i*20, 0, 150 - i*20);
            float r = 10.0f + i*8.0f;
            SDL_FRect rect = { explosionPos.x - r, explosionPos.y - r, r*2, r*2 };
            SDL_RenderFillRect(renderer, &rect);
        }
    }

}

