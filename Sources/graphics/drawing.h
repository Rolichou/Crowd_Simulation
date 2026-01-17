#pragma once 
#include <vector>
#include <string>
#include <stack>
#include <SDL3/SDL.h>
#include "color.h"
#include "../Core/maths/Pvector2.h"
#include "../Core/maths/Matrix3x3.h"
#include "../Core/Properties.h"

namespace process {
    namespace graphics {

        class geometry {
            private:
                SDL_Renderer* mRenderer = nullptr;
                graphics::Color mFillColor = graphics::Color::White;
                graphics::Color mStrokeColor = graphics::Color::Black;
                bool mUseFill = true;
                bool mUseStroke = true;
                float mStrokeWeight = 1.0f;

                Properties mProperties;
                maths::Matrix3x3 mTransformMatrix;
                std::stack<maths::Matrix3x3> mTransformStack;

                // Méthodes internes utiles
                maths::Pvector2 TransformPoint(const maths::Pvector2& point);

            public:
                // Configuration
                void Background(const Color& color, bool useInternalClear = false);
                void Fill(const Color& color);
                void Stroke(const Color& color);
                void NoFill();
                void NoStroke();
                void StrokeWeight(float weight);

                // Dessin de base
                void Line(const maths::Pvector2& start, const maths::Pvector2& end);
                void ThickLine(const maths::Pvector2& start, const maths::Pvector2& end, float thickness);
                void Polygon(const std::vector<maths::Pvector2>& vertices, bool closed);
                void Rect(const maths::Pvector2& position, const maths::Pvector2& dim);

                void Arc(const maths::Pvector2& center, float radius, float startAngle, float endAngle, int mode);
                void Circle(const maths::Pvector2& center, float radius);
                void Pie(const maths::Pvector2& center, float radius, float startAngle, float endAngle);
                void Ring(const maths::Pvector2& center, float interRadius, float extraRadius);
        };
    }
}