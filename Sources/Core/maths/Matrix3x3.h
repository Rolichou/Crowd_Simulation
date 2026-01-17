#pragma once 
#include "Pvector2.h"

namespace process {
    namespace maths {
        class Matrix3x3 {
            public:
                float m[3][3];
                
                Matrix3x3();
                // Matrix3x3(const Matrix3x3& other);
                Matrix3x3 operator*(const Matrix3x3& other) const;
                
                // Matrice identité
                static Matrix3x3 Identity();
                
                // Matrices de transformation
                static Matrix3x3 Translation(float x, float y);
                static Matrix3x3 Rotation(float angle);
                static Matrix3x3 Scaling(float sx, float sy);
                
                // Opérations
                Pvector2 TransformPoint(const Pvector2& point) const;
                Pvector2 TransformVector(const Pvector2& vector) const;
                
                // Méthodes utilitaires
                Matrix3x3 Inverse() const;
                Matrix3x3 Transpose() const;
                float Determinant() const;
        };
    }
}