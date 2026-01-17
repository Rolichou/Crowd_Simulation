#include "Main.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <functional>
#include "Demos/CrowdApp.h" 

// Fonction principale pour lancer la simulation de foule
process::Application* Main(process::Args args) {
    process::Log.Info("Lancement de la simulation CrowdApp...");

    // On charge les propriétés depuis le fichier app.config 
    auto props = process::Application::CreatePropertiesFromConfig("app.config");
    
    // On retourne une nouvelle instance de CrowdApp
    return new process::CrowdApp(props); 
}
