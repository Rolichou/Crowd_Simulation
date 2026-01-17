#include "Agent.h"
#include "village.h"
#include "Core/maths/Pvector2.h"
#include <cstdlib>

namespace process {

    Agent::Agent(Village* v, graphics::Color couleurAgent, maths::Pvector2 dir) 
        : village(v), couleur(couleurAgent), direction(dir) {}


    void Agent::UpdateAgent() {
        if (state == AgentState::ATTRACTED) {

            maths::Pvector2 toExplosion = targetExplosion - position;
            float dist = toExplosion.Magnitude();

            if (dist > 5.0f) {
                toExplosion.Normalized();
                // Vitesse augmentée pour arriver en 5 secondes
                position += toExplosion * 6.0f; 
            } else {
                state = AgentState::WAITING;
            }
        } 
        else if (state == AgentState::WAITING) {
        // EFFET VISUEL : Les agents vibrent légèrement sur place
        position.x += (rand() % 3 - 1) * 0.5f;
        position.y += (rand() % 3 - 1) * 0.5f;
        }
        else if (state == AgentState::NORMAL) {
            position += direction * vitesse;
            // Bouclage écran
            if (position.x > 820) position.x = -20;
            if (position.x < -20) position.x = 820;
            if (position.y > 620) position.y = -20;
            if (position.y < -20) position.y = 620;

            if (village) position = village->FindPointOnRoad(position);
        }
        
    }

    void Agent::AttractTo(maths::Pvector2 pos) {
        targetExplosion = pos;
        state = AgentState::ATTRACTED;
    }

    void Agent::ResumeNormal() {

        state = AgentState::NORMAL;

        //impulsion pour reprendre la direction apres l'explosion
        position += direction * 5.0f;
    }



    void Agent::drawAgent(SDL_Renderer* Render) {
        // Corps de l'agent : on utilise les composants de ta classe Color
        SDL_SetRenderDrawColor(Render, couleur.r, couleur.g, couleur.b, 255);
        
        SDL_FRect rectAgent = {
            position.x - 6.0f,
            position.y - 6.0f,
            12.0f, 12.0f
        };
        SDL_RenderFillRect(Render, &rectAgent);

        // Contour noir pour le détacher du sol
        SDL_SetRenderDrawColor(Render, 0, 0, 0, 255);
        SDL_RenderRect(Render, &rectAgent);
    }

    void Agent::EchangerComportement(Agent& autre) {
        // Sauvegarde temporaire
        maths::Pvector2 tempDir = this->direction;
        graphics::Color tempCol = this->couleur;

        // Transfert
        this->direction = autre.GetDirection();
        this->couleur = autre.GetCouleur();

        autre.SetDirection(tempDir);
        autre.SetCouleur(tempCol);
    }

    void Agent::Separer(Agent& autre) {
        // On avance chaque agent d'un pas pour sortir de la zone de collision
        this->position += this->direction * this->vitesse;
        autre.position += autre.direction * autre.vitesse;
    }

    void Agent::ForceRandomPosition(){
        if (village) {
        position = village->RandomPointOnRoad();
        state = AgentState::NORMAL; // On s'assure qu'il repasse en mode normal
        }
    }
} //namespace process