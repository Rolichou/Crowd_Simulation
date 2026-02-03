#pragma once
#include <SDL3/SDL.h>
#include "Core/maths/Pvector2.h"
#include "../graphics/color.h"
#include "../Core/Application.h"


namespace process {
    class Village;

    //état potentiel de l'agent
    enum class AgentState { NORMAL, ATTRACTED, WAITING };

    class Agent {
    private:
        maths::Pvector2 mPosition;
        maths::Pvector2 mDirection; // Direction fixe selon la couleur
        graphics::Color mCouleur;
        float mVitesse = 2.0f;
        Village* mVillage;

        AgentState state = AgentState::NORMAL;
        maths::Pvector2 mTargetExplosion;

    public:
        // Constructeur pour accepter la Direction
        Agent(Village* v, graphics::Color couleurAgent, maths::Pvector2 dir);

        // Mise à jour : mouvement rectiligne et bouclage écran
        void UpdateAgent();
        
        // Rendu : avec forçage de l'alpha et contour
        void DrawAgent(SDL_Renderer* Render);

        //comportements apres collisions
        void EchangerComportement(Agent& autre);
        void Separer(Agent& autre);

        //setters pour les Directions
        void SetDirection(maths::Pvector2 d) { mDirection = d; }
        void SetCouleur(graphics::Color c) { mCouleur = c; }

        //getters pour les collisions
        maths::Pvector2 GetDirection() const { return mDirection; }
        graphics::Color GetCouleur() const { return mCouleur; }
        maths::Pvector2 GetPosition() const { return mPosition; }

        // méthodes pour l'explosion
        void AttractTo(maths::Pvector2 pos);

        void ForceRandomPosition();
        void ResumeNormal();
        AgentState GetState() const { return state; }

    };
}//namespace process