#include "village.h"
#include "../external/imgui/imgui.h"
#include <cstdlib>
#include <ctime>
#include "../Core/Application.h"
#include <vector>
#include <algorithm>
#include "../graphics/color.h"

namespace process {

    Village::Village(maths::Pvector2 dimensions) 
        : mLargeurFenetre(static_cast<int>(dimensions.x)), 
          mHauteurFenetre(static_cast<int>(dimensions.y)) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        GenererVillage();
    }

    void Village::GenererVillage() {
        mMaison.clear();
        mVoies.clear();

        float espacement = 100.0f; 
        float largeurRoute = 16.0f;

        // 1. GÉNÉRATION DES ROUTES

        for (float x = espacement; x < mLargeurFenetre; x += espacement) {
            Road r;
            r.Points.push_back({x, 0});
            r.Points.push_back({x, (float)mHauteurFenetre});
            r.Couleur = graphics::Color::BlackGray;
            r.epaisseur = largeurRoute;
            mVoies.push_back(r);
        }

        for (float y = espacement; y < mHauteurFenetre; y += espacement) {
            Road r;
            r.Points.push_back({0, y});
            r.Points.push_back({(float)mLargeurFenetre, y});
            r.Couleur = graphics::Color::BlackGray;
            r.epaisseur = largeurRoute;
            mVoies.push_back(r);
        }

        // 2. GÉNÉRATION DES MAISONS COLORÉES

        std::vector<graphics::Color> palette = {
            graphics::Color::Red, graphics::Color::Blue, 
            graphics::Color::Yellow, graphics::Color::Magenta, 
            graphics::Color::Cyan, graphics::Color::White
        };

        for (float x = 0; x < mLargeurFenetre - espacement; x += espacement) {
            for (float y = 0; y < mHauteurFenetre - espacement; y += espacement) {
                if (std::rand() % 100 < 60) { // 60% de chance d'avoir une maison
                    House h;
                    h.forme.position = { x + 35, y + 35 };
                    h.forme.dim = { 30, 30 };
                    h.couleurVive = palette[std::rand() % palette.size()];
                    mMaison.push_back(h);
                }
            }
        }
    }

    void Village::DrawVillage(SDL_Renderer* Render) {
        for (const auto& road : mVoies) {
            SDL_SetRenderDrawColor(Render, road.Couleur.r, road.Couleur.g, road.Couleur.b, 255);
            if (std::abs(road.Points[0].x - road.Points[1].x) < 1.0f) {
                SDL_FRect r = { road.Points[0].x - road.epaisseur/2, 0, road.epaisseur, (float)mHauteurFenetre };
                SDL_RenderFillRect(Render, &r);
            } else {
                SDL_FRect r = { 0, road.Points[0].y - road.epaisseur/2, (float)mLargeurFenetre, road.epaisseur };
                SDL_RenderFillRect(Render, &r);
            }
        }

        for (const auto& h : mMaison) {
            SDL_SetRenderDrawColor(Render, h.couleurVive.r, h.couleurVive.g, h.couleurVive.b, 255);
            SDL_FRect rect = { h.forme.position.x, h.forme.position.y, h.forme.dim.x, h.forme.dim.y };
            SDL_RenderFillRect(Render, &rect);
            SDL_SetRenderDrawColor(Render, 0, 0, 0, 255);
            SDL_RenderRect(Render, &rect);
        }
    }

    maths::Pvector2 Village::RandomPointOnRoad() {
        if (mVoies.empty()) return { 400, 300 };
        const Road& r = mVoies[std::rand() % mVoies.size()];
        float t = (float)std::rand() / (float)RAND_MAX;
        return {
            r.Points[0].x + t * (r.Points[1].x - r.Points[0].x),
            r.Points[0].y + t * (r.Points[1].y - r.Points[0].y)
        };
    }

    maths::Pvector2 Village::FindPointOnRoad(const maths::Pvector2& point) {
        float minDistance = 10000.0f;
        maths::Pvector2 result = point;
        for (const auto& road : mVoies) {
            if (std::abs(road.Points[0].x - road.Points[1].x) < 1.0f) {
                if (std::abs(point.x - road.Points[0].x) < minDistance) {
                    minDistance = std::abs(point.x - road.Points[0].x);
                    result = { road.Points[0].x, point.y };
                }
            } else {
                if (std::abs(point.y - road.Points[0].y) < minDistance) {
                    minDistance = std::abs(point.y - road.Points[0].y);
                    result = { point.x, road.Points[0].y };
                }
            }
        }
        return result;
    }

    void Village::Affiche(int nbAgents) {

        ImGui::Begin("Statistiques du Village");
        
        ImGui::Text("Infrastructures :");
        ImGui::Separator();
        ImGui::Text("Nombre de mMaison : %zu", mMaison.size());
        ImGui::Text("Nombre de Rues : %zu", mVoies.size());
        ImGui::Text("Population (Agents) : %d", nbAgents);
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (ImGui::Button("Generer Nouveau Village", ImVec2(-1, 30))) {
            GenererVillage();
            DemandeResetAgents = true; 
        }

        ImGui::End();
    }

} // namespace process