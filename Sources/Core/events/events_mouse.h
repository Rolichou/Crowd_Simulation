#pragma once
#include "../maths/Pvector2.h"

namespace process {
    namespace events {

        /**
         * @brief Énumération des boutons de la souris
         */
        enum class MouseButton {
            Left = 1,
            Middle = 2,
            Right = 3,
            X1 = 4,
            X2 = 5
        };

        /**
         * @brief État de la souris
         */
        struct MouseState {
            maths::Pvector2 Position;
            maths::Pvector2 PreviousPosition;
            maths::Pvector2 Delta;
            bool LeftButton : 1;
            bool MiddleButton : 1;
            bool RightButton : 1;
            bool X1Button : 1;
            bool X2Button : 1;
        };

        /**
         * @brief Classe de gestion des événements souris
         */
        class Mouse {
            private:
                static MouseState Current_state;
                static MouseState Previous_state;

            public:
                static void Update();
                
                static const maths::Pvector2& GetPosition() { return Current_state.Position; }
                static const maths::Pvector2& GetDelta() { return Current_state.Delta; }
                
                static bool IsButtonDown(MouseButton button);
                static bool IsButtonPressed(MouseButton button);
                static bool IsButtonReleased(MouseButton button);
        };

    } // namespace events
} // namespace process