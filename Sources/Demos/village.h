#pragma once
#include "SDL3/SDL.h"
#include "graphics/drawing.h"
#include "graphics/color.h"
#include "Core/maths/Pvector2.h"
#include <vector>
#include "Core/Application.h"


namespace process{

    struct batiment{
        maths::Pvector2 position;
        maths::Pvector2 dim;
    };


    struct House {
        batiment forme;
        graphics::Color couleurVive; // Utilisation de notre classe Color
    };

    struct Road {
        std::vector<maths::Pvector2> Points;
        graphics::Color Couleur;
        float epaisseur; 
    };

    struct GreenSpaces{
        batiment forme;
        graphics::Color Couleur;
    };


    class Village{
        private:
            std::vector <House> mMaison;
            std::vector <Road> mVoies;
            std::vector <GreenSpaces> mParc;

            int mLargeurFenetre;
            int mHauteurFenetre;

        public:

            bool DemandeResetAgents = false;

            //Constructeur :: initialise le village
            Village(maths::Pvector2 dimensions);

            //Methode pour generer le village
            void GenererVillage();

            //Trouve le point le plus proche sur une voie
            maths::Pvector2 FindPointOnRoad(const maths::Pvector2& point);

            //Dessiner le village 
            void DrawVillage(SDL_Renderer* Render);

            //Affichage via interface imgui
            void Affiche(int nbAgents);

            //Obtenir un point aléatoire sur une voie
            maths::Pvector2 RandomPointOnRoad();

            //Utilitaires pour le calcul géometrique
            maths::Pvector2 FindPoint(const maths::Pvector2& point, const maths::Pvector2& startroad, const maths::Pvector2& endRoad);
            float PointDistance(const maths::Pvector2& p1, const maths::Pvector2& p2);
    };
    
}