#include "drawing.h"
#include "../Core/maths/MathConstants.h" // Important pour TWO_PI
#include "../Core/maths/Pvector2.h"
#include <cmath>

namespace process {
    namespace graphics {

        // --- INTERNE ---
        maths::Pvector2 geometry::TransformPoint(const maths::Pvector2& point) {
            // Implémentation basique (à enrichir si tu utilises mTransformMatrix)
            return point;
        }

        // --- CONFIGURATION ---
        void geometry::Background(const Color& color, bool useInternalClear) {
            SDL_SetRenderDrawColor(mRenderer, color.r, color.g, color.b, color.a);
            if (useInternalClear) SDL_RenderClear(mRenderer);
            SDL_FRect rect = { 0, 0, (float)mProperties.windowWidth, (float)mProperties.windowHeight };
            SDL_RenderFillRect(mRenderer, &rect);
        }

        void geometry::Fill(const Color& color) { mFillColor = color; mUseFill = true; }
        void geometry::Stroke(const Color& color) { mStrokeColor = color; mUseStroke = true; }
        void geometry::NoFill() { mUseFill = false; }
        void geometry::NoStroke() { mUseStroke = false; }
        void geometry::StrokeWeight(float weight) { mStrokeWeight = weight; }

        // --- DESSIN DE BASE ---
        void geometry::Line(const maths::Pvector2& start, const maths::Pvector2& end) {
            SDL_SetRenderDrawColor(mRenderer, mStrokeColor.r, mStrokeColor.g, mStrokeColor.b, mStrokeColor.a);
            SDL_RenderLine(mRenderer, start.x, start.y, end.x, end.y);
        }

        void geometry::ThickLine(const maths::Pvector2& start, const maths::Pvector2& end, float thickness) {
            // Version simplifiée : dessine une ligne simple si l'épaisseur est faible
            Line(start, end);
        }

        void geometry::Polygon(const std::vector<maths::Pvector2>& vertices, bool closed) {
            if (vertices.size() < 2) return;
            if (mUseFill) {
                SDL_SetRenderDrawColor(mRenderer, mFillColor.r, mFillColor.g, mFillColor.b, mFillColor.a);
                // Note : SDL_RenderGeometry serait nécessaire ici pour un vrai remplissage
            }
            if (mUseStroke) {
                SDL_SetRenderDrawColor(mRenderer, mStrokeColor.r, mStrokeColor.g, mStrokeColor.b, mStrokeColor.a);
                for (size_t i = 0; i < vertices.size() - 1; i++) {
                    SDL_RenderLine(mRenderer, vertices[i].x, vertices[i].y, vertices[i+1].x, vertices[i+1].y);
                }
                if (closed) {
                    SDL_RenderLine(mRenderer, vertices.back().x, vertices.back().y, vertices.front().x, vertices.front().y);
                }
            }
        }

        void geometry::Rect(const maths::Pvector2& position, const maths::Pvector2& dim) {
            std::vector<maths::Pvector2> pts = { position, {position.x+dim.x, position.y}, {position.x+dim.x, position.y+dim.y}, {position.x, position.y+dim.y} };
            Polygon(pts, true);
        }

        // --- FONCTIONS TRIGONOMÉTRIQUES (Intégrées à geometry) ---
        void geometry::Arc(const maths::Pvector2& center, float radius, float startAngle, float endAngle, int mode) {
            int segments = 32;
            std::vector<maths::Pvector2> points;
            maths::Pvector2 transCenter = TransformPoint(center);

            for (int i = 0; i <= segments; i++) {
                float angle = startAngle + (endAngle - startAngle) * (float)i / (float)segments;
                points.push_back({ transCenter.x + radius * std::cos(angle), transCenter.y + radius * std::sin(angle) });
            }

            if (mUseFill && mode == 2) { // Mode Pie
                std::vector<maths::Pvector2> piePoints = { transCenter };
                piePoints.insert(piePoints.end(), points.begin(), points.end());
                Polygon(piePoints, true);
            } else {
                Polygon(points, false);
            }

            if (mUseStroke && mode == 2) {
                Line(transCenter, points.front());
                Line(transCenter, points.back());
            }
        }

        void geometry::Circle(const maths::Pvector2& center, float radius) {
            Arc(center, radius, 0, maths::TWO_PI, 0);
        }

        void geometry::Pie(const maths::Pvector2& center, float radius, float startAngle, float endAngle) {
            Arc(center, radius, startAngle, endAngle, 2);
        }

        void geometry::Ring(const maths::Pvector2& center, float interRadius, float extraRadius) {
            // Dessine deux cercles concentriques
            Circle(center, extraRadius);
            Circle(center, interRadius);
        }

    } // namespace graphics
} // namespace process