#include "events_mouse.h"
#include <SDL3/SDL.h>

namespace process {
    namespace events {

        MouseState Mouse::Current_state;
        MouseState Mouse::Previous_state;

        void Mouse::Update() {
            // Sauvegarder l'état précédent
            Previous_state = Current_state;
            
            // Mettre à jour la position
            float x, y;
            SDL_GetMouseState(&x, &y);
            Current_state.PreviousPosition = Current_state.Position;
            Current_state.Position = maths::Pvector2(x, y);
            Current_state.Delta = Current_state.Position - Current_state.PreviousPosition;
            
            // Mettre à jour les boutons
            Uint32 buttonState = SDL_GetMouseState(nullptr, nullptr);
            Current_state.LeftButton = (buttonState & SDL_BUTTON_LMASK) != 0;
            Current_state.MiddleButton = (buttonState & SDL_BUTTON_MMASK) != 0;
            Current_state.RightButton = (buttonState & SDL_BUTTON_RMASK) != 0;
            Current_state.X1Button = (buttonState & SDL_BUTTON_X1MASK) != 0;
            Current_state.X2Button = (buttonState & SDL_BUTTON_X2MASK) != 0;
        }

        bool Mouse::IsButtonDown(MouseButton button) {
            switch (button) {
                case MouseButton::Left: return Current_state.LeftButton;
                case MouseButton::Middle: return Current_state.MiddleButton;
                case MouseButton::Right: return Current_state.RightButton;
                case MouseButton::X1: return Current_state.X1Button;
                case MouseButton::X2: return Current_state.X2Button;
                default: return false;
            }
        }

        bool Mouse::IsButtonPressed(MouseButton button) {
            bool current = false;
            bool previous = false;
            
            switch (button) {
                case MouseButton::Left:
                    current = Current_state.LeftButton;
                    previous = Previous_state.LeftButton;
                    break;
                case MouseButton::Middle:
                    current = Current_state.MiddleButton;
                    previous = Previous_state.MiddleButton;
                    break;
                case MouseButton::Right:
                    current = Current_state.RightButton;
                    previous = Previous_state.RightButton;
                    break;
                case MouseButton::X1:
                    current = Current_state.X1Button;
                    previous = Previous_state.X1Button;
                    break;
                case MouseButton::X2:
                    current = Current_state.X2Button;
                    previous = Previous_state.X2Button;
                    break;
            }
            
            return current && !previous;
        }

        bool Mouse::IsButtonReleased(MouseButton button) {
            bool current = false;
            bool previous = false;
            
            switch (button) {
                case MouseButton::Left:
                    current = Current_state.LeftButton;
                    previous = Previous_state.LeftButton;
                    break;
                case MouseButton::Middle:
                    current = Current_state.MiddleButton;
                    previous = Previous_state.MiddleButton;
                    break;
                case MouseButton::Right:
                    current = Current_state.RightButton;
                    previous = Previous_state.RightButton;
                    break;
                case MouseButton::X1:
                    current = Current_state.X1Button;
                    previous = Previous_state.X1Button;
                    break;
                case MouseButton::X2:
                    current = Current_state.X2Button;
                    previous = Previous_state.X2Button;
                    break;
            }
            
            return !current && previous;
        }

    } // namespace events
} // namespace process