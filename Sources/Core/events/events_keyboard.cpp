#include "events_keyboard.h"

namespace process {
    namespace events {

        std::unordered_map<CodeKey, bool> Keyboard::sCurrentState;
        std::unordered_map<CodeKey, bool> Keyboard::sPreviousState;

        void Keyboard::Update() {
            // Sauvegarder l'état précédent
            sPreviousState = sCurrentState;
            
            // Mettre à jour l'état actuel
            const bool* keyboardState = SDL_GetKeyboardState(nullptr);
        
            if (keyboardState) {
                // Mettre à jour toutes les touches en utilisant les scancodes
                sCurrentState[CodeKey::A] = keyboardState[SDL_SCANCODE_A];
                sCurrentState[CodeKey::B] = keyboardState[SDL_SCANCODE_B];
                sCurrentState[CodeKey::C] = keyboardState[SDL_SCANCODE_C];
                sCurrentState[CodeKey::D] = keyboardState[SDL_SCANCODE_D];
                sCurrentState[CodeKey::E] = keyboardState[SDL_SCANCODE_E];
                sCurrentState[CodeKey::F] = keyboardState[SDL_SCANCODE_F];
                sCurrentState[CodeKey::G] = keyboardState[SDL_SCANCODE_G];
                sCurrentState[CodeKey::H] = keyboardState[SDL_SCANCODE_H];
                sCurrentState[CodeKey::I] = keyboardState[SDL_SCANCODE_I];
                sCurrentState[CodeKey::J] = keyboardState[SDL_SCANCODE_J];
                sCurrentState[CodeKey::K] = keyboardState[SDL_SCANCODE_K];
                sCurrentState[CodeKey::L] = keyboardState[SDL_SCANCODE_L];
                sCurrentState[CodeKey::M] = keyboardState[SDL_SCANCODE_M];
                sCurrentState[CodeKey::N] = keyboardState[SDL_SCANCODE_N];
                sCurrentState[CodeKey::O] = keyboardState[SDL_SCANCODE_O];
                sCurrentState[CodeKey::P] = keyboardState[SDL_SCANCODE_P];
                sCurrentState[CodeKey::Q] = keyboardState[SDL_SCANCODE_Q];
                sCurrentState[CodeKey::R] = keyboardState[SDL_SCANCODE_R];
                sCurrentState[CodeKey::S] = keyboardState[SDL_SCANCODE_S];
                sCurrentState[CodeKey::T] = keyboardState[SDL_SCANCODE_T];
                sCurrentState[CodeKey::U] = keyboardState[SDL_SCANCODE_U];
                sCurrentState[CodeKey::V] = keyboardState[SDL_SCANCODE_V];
                sCurrentState[CodeKey::W] = keyboardState[SDL_SCANCODE_W];
                sCurrentState[CodeKey::X] = keyboardState[SDL_SCANCODE_X];
                sCurrentState[CodeKey::Y] = keyboardState[SDL_SCANCODE_Y];
                sCurrentState[CodeKey::Z] = keyboardState[SDL_SCANCODE_Z];
                
                sCurrentState[CodeKey::Num0] = keyboardState[SDL_SCANCODE_0];
                sCurrentState[CodeKey::Num1] = keyboardState[SDL_SCANCODE_1];
                sCurrentState[CodeKey::Num2] = keyboardState[SDL_SCANCODE_2];
                sCurrentState[CodeKey::Num3] = keyboardState[SDL_SCANCODE_3];
                sCurrentState[CodeKey::Num4] = keyboardState[SDL_SCANCODE_4];
                sCurrentState[CodeKey::Num5] = keyboardState[SDL_SCANCODE_5];
                sCurrentState[CodeKey::Num6] = keyboardState[SDL_SCANCODE_6];
                sCurrentState[CodeKey::Num7] = keyboardState[SDL_SCANCODE_7];
                sCurrentState[CodeKey::Num8] = keyboardState[SDL_SCANCODE_8];
                sCurrentState[CodeKey::Num9] = keyboardState[SDL_SCANCODE_9];
                
                sCurrentState[CodeKey::F1] = keyboardState[SDL_SCANCODE_F1];
                sCurrentState[CodeKey::F2] = keyboardState[SDL_SCANCODE_F2];
                sCurrentState[CodeKey::F3] = keyboardState[SDL_SCANCODE_F3];
                sCurrentState[CodeKey::F4] = keyboardState[SDL_SCANCODE_F4];
                sCurrentState[CodeKey::F5] = keyboardState[SDL_SCANCODE_F5];
                sCurrentState[CodeKey::F6] = keyboardState[SDL_SCANCODE_F6];
                sCurrentState[CodeKey::F7] = keyboardState[SDL_SCANCODE_F7];
                sCurrentState[CodeKey::F8] = keyboardState[SDL_SCANCODE_F8];
                sCurrentState[CodeKey::F9] = keyboardState[SDL_SCANCODE_F9];
                sCurrentState[CodeKey::F10] = keyboardState[SDL_SCANCODE_F10];
                sCurrentState[CodeKey::F11] = keyboardState[SDL_SCANCODE_F11];
                sCurrentState[CodeKey::F12] = keyboardState[SDL_SCANCODE_F12];
                
                sCurrentState[CodeKey::Escape] = keyboardState[SDL_SCANCODE_ESCAPE];
                sCurrentState[CodeKey::Tab] = keyboardState[SDL_SCANCODE_TAB];
                sCurrentState[CodeKey::CapsLock] = keyboardState[SDL_SCANCODE_CAPSLOCK];
                sCurrentState[CodeKey::Shift] = keyboardState[SDL_SCANCODE_LSHIFT];
                sCurrentState[CodeKey::Ctrl] = keyboardState[SDL_SCANCODE_LCTRL];
                sCurrentState[CodeKey::Alt] = keyboardState[SDL_SCANCODE_LALT];
                sCurrentState[CodeKey::Space] = keyboardState[SDL_SCANCODE_SPACE];
                sCurrentState[CodeKey::Enter] = keyboardState[SDL_SCANCODE_RETURN];
                sCurrentState[CodeKey::Backspace] = keyboardState[SDL_SCANCODE_BACKSPACE];
                sCurrentState[CodeKey::Delete] = keyboardState[SDL_SCANCODE_DELETE];
                
                sCurrentState[CodeKey::Up] = keyboardState[SDL_SCANCODE_UP];
                sCurrentState[CodeKey::Down] = keyboardState[SDL_SCANCODE_DOWN];
                sCurrentState[CodeKey::Left] = keyboardState[SDL_SCANCODE_LEFT];
                sCurrentState[CodeKey::Right] = keyboardState[SDL_SCANCODE_RIGHT];
                
                sCurrentState[CodeKey::LeftShift] = keyboardState[SDL_SCANCODE_LSHIFT];
                sCurrentState[CodeKey::RightShift] = keyboardState[SDL_SCANCODE_RSHIFT];
                sCurrentState[CodeKey::LeftCtrl] = keyboardState[SDL_SCANCODE_LCTRL];
                sCurrentState[CodeKey::RightCtrl] = keyboardState[SDL_SCANCODE_RCTRL];
                sCurrentState[CodeKey::LeftAlt] = keyboardState[SDL_SCANCODE_LALT];
                sCurrentState[CodeKey::RightAlt] = keyboardState[SDL_SCANCODE_RALT];
            }
        }

        bool Keyboard::IsKeyDown(CodeKey key) {
            auto it = sCurrentState.find(key);
            return it != sCurrentState.end() && it->second;
        }

        bool Keyboard::IsKeyPressed(CodeKey key) {
            auto currentIt = sCurrentState.find(key);
            auto previousIt = sPreviousState.find(key);
            
            bool current = (currentIt != sCurrentState.end()) && currentIt->second;
            bool previous = (previousIt != sPreviousState.end()) && previousIt->second;
            
            return current && !previous;
        }

        bool Keyboard::IsKeyReleased(CodeKey key) {
            auto currentIt = sCurrentState.find(key);
            auto previousIt = sPreviousState.find(key);
            
            bool current = (currentIt != sCurrentState.end()) && currentIt->second;
            bool previous = (previousIt != sPreviousState.end()) && previousIt->second;
            
            return !current && previous;
        }

        void Keyboard::Reset() {
            sCurrentState.clear();
            sPreviousState.clear();
        }

    } // namespace events
} // namespace process