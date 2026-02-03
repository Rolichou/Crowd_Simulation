#include "Application.h"
#include <iostream>
#include <chrono>

#include "Core/maths/MathConstants.h"

namespace process{

    Application::Application(const Properties& props) 
    : mProperties(props), mTransformMatrix(maths::Matrix3x3::Identity()) {
        Log.Info("Application created with properties:");
        Log.Info("  Title: {0}", mProperties.windowTitle);
        Log.Info("  Size: {0}x{1}", mProperties.windowWidth, mProperties.windowHeight);
        Log.Info("  Name: {0}", mProperties.applicationName);
    }

    Application::~Application() {
        Log.Info("Application destroyed");
        Close();
    }

    bool Application::Initialize() {
        if (mIsInitialized) return true;

        Logger::Instance().SetName("CrowdSystem"); 
        Log.Info("Initializing application...");

        // Initialiser SDL
        int sdlResult = SDL_Init(SDL_INIT_VIDEO);
        if (sdlResult < 0) {
            Log.Error("SDL_Init failed: {0}", SDL_GetError());
            return false;
        }

        // Configurer les flags de la fenêtre
        Uint32 windowFlags = 0;
        if (mProperties.resizable) windowFlags |= SDL_WINDOW_RESIZABLE;
        if (mProperties.borderless) windowFlags |= SDL_WINDOW_BORDERLESS;
        if (mProperties.highDPI) windowFlags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
        if (mProperties.fullscreen) windowFlags |= SDL_WINDOW_FULLSCREEN;

        // Créer la fenêtre
        mWindow = SDL_CreateWindow(mProperties.windowTitle.c_str(), 
                                mProperties.windowWidth, 
                                mProperties.windowHeight, 
                                windowFlags);
        if (!mWindow) {
            Log.Error("SDL_CreateWindow failed: {0}", SDL_GetError());
            SDL_Quit();
            return false;
        }

        // Positionner la fenêtre si nécessaire
        if (mProperties.windowPosition.x != SDL_WINDOWPOS_CENTERED || 
            mProperties.windowPosition.y != SDL_WINDOWPOS_CENTERED) {
            SDL_SetWindowPosition(mWindow, 
                                static_cast<int>(mProperties.windowPosition.x), 
                                static_cast<int>(mProperties.windowPosition.y));
        }

        // Créer le renderer
        mRenderer = SDL_CreateRenderer(mWindow, nullptr);
        if (!mRenderer) {
            Log.Error("SDL_CreateRenderer failed: {0}", SDL_GetError());
            SDL_DestroyWindow(mWindow);
            SDL_Quit();
            return false;
        }

        Initialize_Imgui();

        mIsInitialized = true;
        Log.Info("Application initialized successfully");
        return true;
    }

    void Application::Close() {
        Log.Info("Closing application...");
        
        if (mRenderer) {
            SDL_DestroyRenderer(mRenderer);
            mRenderer = nullptr;
            Log.Debug("Renderer destroyed");
        }
        if (mWindow) {
            SDL_DestroyWindow(mWindow);
            mWindow = nullptr;
            Log.Debug("Window destroyed");
        }
        SDL_Quit();
        mIsInitialized = false;
        
        Log.Info("Application closed");
    }

    void Application::Initialize_Imgui(){

        IMGUI_CHECKVERSION(); 
        ImGui :: CreateContext();

        ImGui_ImplSDL3_InitForSDLRenderer (mWindow , mRenderer);
        ImGui_ImplSDLRenderer3_Init(mRenderer);
        ImGui :: StyleColorsDark() ; 

    }

    void Application::Run() {

        if (!mIsInitialized) {
            Log.Error("Cannot run application: not initialized");
            return;
        }

        mIsRunning = true;
        Log.Info("Starting main loop");
    
        // Initialisation utilisateur 
        Log.Debug("Calling user Setup()");
        Setup();

        auto lastTime = std::chrono::high_resolution_clock::now();
    
        // Boucle principale 
        while (mIsRunning) {
            // Calcul du deltaTime 
            auto currentTime = std::chrono::high_resolution_clock::now();
            float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
            lastTime = currentTime;

        
            ProcessEvents();
            UpdateInput();
        
            // Mise à jour logique utilisateur 
            Update(deltaTime);

            // Rendu
        
            // 1. Préparation de la nouvelle frame ImGui
            ImGui_ImplSDLRenderer3_NewFrame(); 
            ImGui_ImplSDL3_NewFrame();         
            ImGui::NewFrame();                 

            // 2. Appel du dessin utilisateur (Village, Agents, etc.)
            Draw(); 

            // 3. Finalisation et rendu des données ImGui sur le Renderer
            ImGui::Render(); 
            ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), mRenderer);
        
            // 4. Affichage final à l'écran
            SDL_RenderPresent(mRenderer); // 

            // SOUS-ÉTAPE 4D : Limitation FPS (Environ 60 FPS) 
            SDL_Delay(16); 
        }

        Log.Info("Main loop ended");
    }


    void Application::ProcessEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {

            ImGui_ImplSDL3_ProcessEvent(&event);
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    mIsRunning = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    mIsRunning = false;
                    break;
                default:
                    break;
            }
            switch (event.key.key){
                case SDLK_ESCAPE : 
                    mIsRunning = false;
                    break;
                default:
                    break;
            }
        }
    }

    void Application::UpdateInput() {
        events::Mouse::Update();
        events::Keyboard::Update();
    }

    void Application::Exit() {
        mIsRunning = false;
    }

    void Application::SetWindowSize(int width, int height) {
        mProperties.windowWidth = width;
        mProperties.windowHeight = height;
        if (mWindow) {
            SDL_SetWindowSize(mWindow, width, height);
        }
    }

    void Application::SetWindowTitle(const char* title) {
        mProperties.windowTitle = title;
        if (mWindow) {
            SDL_SetWindowTitle(mWindow, title);
        }
    }

    maths::Pvector2 Application::GetMousePosition() const {
        return events::Mouse::GetPosition();
    }

    bool Application::IsKeyPressed(events::CodeKey key) const {
        return events::Keyboard::IsKeyPressed(key);
    }

    bool Application::IsMouseButtonPressed(events::MouseButton button) const {
        return events::Mouse::IsButtonPressed(button);
    }

    void Application::PushMatrix() {
        mTransformStack.push(mTransformMatrix);
    }

    void Application::PopMatrix() {
        if (!mTransformStack.empty()) {
            mTransformMatrix = mTransformStack.top();
            mTransformStack.pop();
        }
    }

    void Application::ResetMatrix() {
        mTransformMatrix = maths::Matrix3x3::Identity();
    }

    void Application::Translate(float x, float y) {
        mTransformMatrix = mTransformMatrix * maths::Matrix3x3::Translation(x, y);
    }

    void Application::Translate(const maths::Pvector2& translation) {
        Translate(translation.x, translation.y);
    }

    void Application::Rotate(float angle) {
        mTransformMatrix = mTransformMatrix * maths::Matrix3x3::Rotation(angle);
    }

    void Application::RotateDegrees(float degrees) {
        Rotate(degrees * maths::PI / 180.0f);
    }

    void Application::Scale(float sx, float sy) {
        mTransformMatrix = mTransformMatrix * maths::Matrix3x3::Scaling(sx, sy);
    }

    void Application::Scale(float scale) {
        Scale(scale, scale);
    }

    void Application::Scale(const maths::Pvector2& scale) {
        Scale(scale.x, scale.y);
    }

    maths::Matrix3x3 Application::GetCurrentMatrix() const {
        return mTransformMatrix;
    }

    maths::Pvector2 Application::TransformPoint(const maths::Pvector2& point) const {
        return mTransformMatrix.TransformPoint(point);
    }

} // namespace process