#pragma once
#include <cmath>

namespace process {
    namespace maths {

        /**
         * @brief Classe de vecteur 2D pour la gestion des positions, dimensions, etc.
         */
        class Pvector2 {
            public:
                // Constructeurs
                Pvector2() : x(0.0f), y(0.0f) {}
                Pvector2(float value) : x(value), y(value) {}
                Pvector2(float x, float y) : x(x), y(y) {}

                // Opérateurs arithmétiques
                Pvector2 operator+(const Pvector2& vect) const { return Pvector2(x + vect.x, y + vect.y); }
                Pvector2 operator-(const Pvector2& vect) const { return Pvector2(x - vect.x, y - vect.y); }
                Pvector2 operator*(const Pvector2& vect) const { return Pvector2(x * vect.x, y * vect.y); }
                Pvector2 operator/(const Pvector2& vect) const { return Pvector2(x / vect.x, y / vect.y); }

                Pvector2 operator*(float scalar) const { return Pvector2(x * scalar, y * scalar); }
                Pvector2 operator/(float scalar) const { return Pvector2(x / scalar, y / scalar); }

                // Opérateurs d'affectation
                Pvector2& operator+=(const Pvector2& vect) { x += vect.x; y += vect.y; return *this; }
                Pvector2& operator-=(const Pvector2& vect) { x -= vect.x; y -= vect.y; return *this; }
                Pvector2& operator*=(const Pvector2& vect) { x *= vect.x; y *= vect.y; return *this; }
                Pvector2& operator/=(const Pvector2& vect) { x /= vect.x; y /= vect.y; return *this; }

                // Opérateurs de comparaison
                bool operator==(const Pvector2& vect) const { return x == vect.x && y == vect.y; }
                bool operator!=(const Pvector2& vect) const { return x != vect.x || y != vect.y; }

                // Méthodes utilitaires
                float Magnitude() const { return std::sqrt(x * x + y * y); }
                Pvector2 Normalized() const { float mag = Magnitude(); return mag > 0.0f ? *this / mag : Zero; }
                float Distance(const Pvector2& vect) const { return (*this - vect).Magnitude(); }
                float Dot(const Pvector2& vect) const { return x * vect.x + y * vect.y; }
                float Scalar(const Pvector2& vect) const { return x* vect.x + y * vect.y; }

                // Accès flexible aux données
                union {
                    struct { float x, y; };
                    struct { float width, height; };
                    struct { float u, v; };
                    float data[2];
                };

                // Constantes statiques
                static const Pvector2 Zero;
                static const Pvector2 One;
                static const Pvector2 Up;
                static const Pvector2 Down;
                static const Pvector2 Left;
                static const Pvector2 Right;
        };

    } // namespace maths 
} // namespace process