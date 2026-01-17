#pragma once
#include <SDL3/SDL.h>
#include "Core/maths/Pvector2.h"
#include "../graphics/color.h"


namespace process {
    class Village;

    //état potentiel de l'agent
    enum class AgentState { NORMAL, ATTRACTED, WAITING };

    class Agent {
    private:
        maths::Pvector2 position;
        maths::Pvector2 direction; // Direction fixe selon la couleur
        graphics::Color couleur;
        float vitesse = 2.0f;
        Village* village;

        AgentState state = AgentState::NORMAL;
        maths::Pvector2 targetExplosion;

    public:
        // Constructeur mis à jour pour accepter la direction
        Agent(Village* v, graphics::Color couleurAgent, maths::Pvector2 dir);

        // Mise à jour : mouvement rectiligne et bouclage écran
        void UpdateAgent();
        
        // Rendu : avec forçage de l'alpha et contour
        void drawAgent(SDL_Renderer* Render);

        //comportements apres collisions
        void EchangerComportement(Agent& autre);
        void Separer(Agent& autre);

        //setters pour les directions
        void SetDirection(maths::Pvector2 d) { direction = d; }
        void SetCouleur(graphics::Color c) { couleur = c; }

        //getters pour les collisions
        maths::Pvector2 GetDirection() const { return direction; }
        graphics::Color GetCouleur() const { return couleur; }
        maths::Pvector2 Getposition() const { return position; }

        // méthodes pour l'explosion
        void AttractTo(maths::Pvector2 pos);

        void ForceRandomPosition();
        void ResumeNormal();
        AgentState GetState() const { return state; }

    };
}//namespace process