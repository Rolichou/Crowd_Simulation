#include "Agent.h"
#include "village.h"
#include "Core/maths/Pvector2.h"
#include <cstdlib>


namespace process {

    Agent::Agent(Village* v, graphics::Color couleurAgent, maths::Pvector2 dir) 
        : mVillage(v), mCouleur(couleurAgent), mDirection(dir) {}


    void Agent::UpdateAgent() {
        if (state == AgentState::ATTRACTED) {

            maths::Pvector2 toExplosion = mTargetExplosion - mPosition;
            float dist = toExplosion.Magnitude();

            if (dist > 5.0f) {

                toExplosion.Normalized();
                // mVitesse augmentée pour arriver en 2 secondes
                mPosition += toExplosion * 6.0f; 

            } else {

                state = AgentState::WAITING;
            }
        } 
        else if (state == AgentState::WAITING) {

        // EFFET VISUEL : Les agents vibrent légèrement sur place

        mPosition.x += (rand() % 3 - 1) * 0.5f;
        mPosition.y += (rand() % 3 - 1) * 0.5f;

        }

        else if (state == AgentState::NORMAL) {
            mPosition += mDirection * mVitesse;
            // Bouclage écran
            if (mPosition.x > 1220 ) mPosition.x = -20;
            if (mPosition.x < -20) mPosition.x = 1200;
            if (mPosition.y > 820) mPosition.y = -20;
            if (mPosition.y < -20) mPosition.y = 800;

            if (mVillage) mPosition = mVillage->FindPointOnRoad(mPosition);
        }
        
    }

    void Agent::AttractTo(maths::Pvector2 pos) {
        mTargetExplosion = pos;
        state = AgentState::ATTRACTED;
    }

    void Agent::ResumeNormal() {

        state = AgentState::NORMAL;

        //impulsion pour reprendre la mDirection apres l'explosion
        mPosition += mDirection * 5.0f;
    }



    void Agent::DrawAgent(SDL_Renderer* Render) {
        // Corps de l'agent
        SDL_SetRenderDrawColor(Render, mCouleur.r, mCouleur.g, mCouleur.b, 255);
        
        SDL_FRect rectAgent = {
            mPosition.x - 6.0f,
            mPosition.y - 6.0f,
            12.0f, 12.0f
        };
        SDL_RenderFillRect(Render, &rectAgent);

        // Contour noir pour le détacher du sol
        SDL_SetRenderDrawColor(Render, 0, 0, 0, 255);
        SDL_RenderRect(Render, &rectAgent);
    }

    void Agent::EchangerComportement(Agent& autre) {
        // Sauvegarde temporaire
        maths::Pvector2 tempDir = this->mDirection;
        graphics::Color tempCol = this->mCouleur;

        // Transfert
        this->mDirection = autre.GetDirection();
        this->mCouleur = autre.GetCouleur();

        autre.SetDirection(tempDir);
        autre.SetCouleur(tempCol);
    }

    void Agent::Separer(Agent& autre) {
        // On avance chaque agent d'un pas pour sortir de la zone de collision
        this->mPosition += this->mDirection * this->mVitesse;
        autre.mPosition += autre.mDirection * autre.mVitesse;
    }

    void Agent::ForceRandomPosition(){
        if (mVillage) {
        mPosition = mVillage->RandomPointOnRoad();
        state = AgentState::NORMAL; // On s'assure qu'il repasse en mode normal
        }
    }
} //namespace process