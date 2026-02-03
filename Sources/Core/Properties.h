#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "maths/Pvector2.h"
#include "Log.h"

namespace process {
    constexpr int WINDOWPOS_CENTERED = 0x2FFF0000;

    /**
     * @brief Propriétés de configuration de l'application
     */
    struct Properties {
            // Configuration de la fenêtre
            std::string windowTitle = "Crowd Simulation";
            int windowWidth = 800;
            int windowHeight = 600;
            maths::Pvector2 windowPosition = {WINDOWPOS_CENTERED, WINDOWPOS_CENTERED};
            
            // Options de fenêtre
            bool resizable = false;
            bool fullscreen = false;
            bool borderless = false;
            bool highDPI = false;
            
            // Configuration de l'application
            std::string applicationName = "CrowdApp";
            std::string organizationName = "CrowdSystem";
            
            // Configuration du rendu
            bool vsync = true;
            int targetFPS = 60;
            
            // Chemins des ressources
            std::string iconPath;
            std::string fontPath;
            
            // Arguments de ligne de commande
            std::vector<std::string> commandLineArgs;
            
            /**
             * @brief Crée des propriétés à partir d'arguments de ligne de commande
             */
            static Properties FromCommandLine(const std::vector<std::string>& args);
            
            /**
             * @brief Charge les propriétés depuis un fichier de configuration
             */
            static Properties FromConfigFile(const std::string& configPath);
            
            /**
             * @brief Combine les propriétés de la ligne de commande et du fichier de config
             * Les valeurs de la ligne de commande ont priorité sur le fichier de config
             */
            static Properties FromCommandLineAndConfig(const std::vector<std::string>& args);
            
        private:
            /**
             * @brief Parse une ligne de configuration
             */
            static void ParseConfigLine(Properties& props, const std::string& line);
    };

} // namespace process


