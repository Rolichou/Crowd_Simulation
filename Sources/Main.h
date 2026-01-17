#include "Core/Application.h"
#include <SDL3/SDL_main.h>
#include "Core/Log.h"

// Déclaration de la fonction utilisateur
process::Application* Main(process::Args args);

int main(int argc, char* argv[]) {
    // Initialiser le système de logging
    process::Logger::Initialize();
    
    // Convertir les arguments
    process::Args args;
    for (int i = 0; i < argc; ++i) {
        args.push_back(argv[i]);
    }
    
    process::Log.Info("Starting Crowd application");
    process::Log.Info("Arguments count: {0}", args.size());
    
    // Appeler la fonction principale de l'utilisateur
    process::Application* app = Main(args);
    
    if (!app) {
        process::Log.Error("Main() function returned null pointer");
        process::Log.Shutdown();
        return 1;
    }
    
    // Initialiser l'application
    if (!app->Initialize()) {
        process::Log.Error("Failed to initialize application");
        delete app;
        process::Log.Shutdown();
        return 1;
    }
    
    // Exécuter la boucle principale
    app->Run();
    
    // Nettoyer
    delete app;
    process::Logger::Shutdown();
    
    return 0;
}

