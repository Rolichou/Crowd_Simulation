#pragma once
#include <SDL3/SDL.h>
#include "../external/imgui/imgui.h"
#include "../external/imgui/imgui_impl_sdl3.h"
#include "../external/imgui/imgui_impl_sdlrenderer3.h"
#include <memory>
#include <vector>
#include <string>
#include <stack> 
#include "maths/Pvector2.h"
#include "maths/Matrix3x3.h"
#include "Core/events/events_mouse.h"
#include "Core/events/events_keyboard.h"
#include "graphics/color.h"
#include "graphics/drawing.h"
#include "Log.h"
#include "Properties.h"

namespace process{
    // Alias pour les arguments
    using Args = std::vector<std::string>;

    // Déclaration forward
    class Application;

    /**
     * @brief Fonction principale définie par l'utilisateur
     * @param args Arguments de la ligne de commande
     * @return Pointeur vers l'application créée
     */
    Application* Main(Args args);

    /**
     * @brief Classe principale de l'application CrowdSystem
     */
    class Application {
        private:
            SDL_Window* mWindow = nullptr;
            SDL_Renderer* mRenderer = nullptr;
            bool mIsRunning = false;
            bool mIsInitialized = false;
            
            graphics::Color mBgFillColor = graphics::Color::Black;
            graphics::Color mFillColor = graphics::Color::White;
            graphics::Color mStrokeColor = graphics::Color::Black;
            bool mUseFill = true;
            bool mUseStroke = true;
            float mStrokeWeight = 1.0f;
            
            Properties mProperties;

            // Matrice de transformation courante
            maths::Matrix3x3 mTransformMatrix;
            std::stack<maths::Matrix3x3> mTransformStack;

            // Méthodes internes
            void ProcessEvents();
            void UpdateInput();

        protected:
            // Méthodes protégées pour l'utilisateur
            void SetWindowSize(int width, int height);
            void SetWindowTitle(const char* title);
            

        public:
            //Constructeur et destructeur
            Application(const Properties& props = Properties());
            virtual ~Application();

            // Méthodes d'initialisation système

            bool Initialize();  
            void Close();
            void Initialize_Imgui();

            // Méthodes principales
            void Run();
            void Exit();

            // Méthodes virtuelles à override par l'utilisateur
            virtual void Setup() {}              // Initialisation utilisateur
            virtual void Update(float deltaTime) {(void)deltaTime;} // Logique de frame
            virtual void Draw() {}               // Rendu

            maths::Pvector2 GetMousePosition() const;
            bool IsKeyPressed(events::CodeKey key) const;
            bool IsMouseButtonPressed(events::MouseButton button) const;
            int GetWindowWidth() const { return mProperties.windowWidth; }
            int GetWindowHeight() const { return mProperties.windowHeight; }
            SDL_Renderer* GetRenderer() const { return mRenderer; }
            
            // Fonction utilitaire
            bool IsPointInPolygon(const maths::Pvector2& point, const std::vector<maths::Pvector2>& vertices);

            // Méthodes de transformation
            void PushMatrix();
            void PopMatrix();
            void ResetMatrix();
            
            void Translate(float x, float y);
            void Translate(const maths::Pvector2& translation);
            
            void Rotate(float angle); // angle en radians
            void RotateDegrees(float degrees);
            
            void Scale(float sx, float sy);
            void Scale(float scale);
            void Scale(const maths::Pvector2& scale);
            
            // Getters
            maths::Matrix3x3 GetCurrentMatrix() const;
            maths::Pvector2 TransformPoint(const maths::Pvector2& point) const;

            Properties GetProperty() const {
                return mProperties;
            }
            
            // Méthodes utilitaires pour le développeur
            static Properties CreatePropertiesFromArgs(const Args& args) {
                return Properties::FromCommandLineAndConfig(args);
            }
            
            static Properties CreatePropertiesFromConfig(const std::string& configPath) {
                return Properties::FromConfigFile(configPath);
            }
            
            static Properties CreateDefaultProperties() {
                return Properties();
            }
            
            friend Application* ::process::Main(Args args);
    };
} //namesapce process