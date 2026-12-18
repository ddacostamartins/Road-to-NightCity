#include "Level.h"
#include "LightDrone.h"
#include "HeavyDrone.h"
#include "Navi.h"
#include "Boss.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

bool Level::loadLevel(int numero) {
    // Protection : si ce niveau est deja charge, on ne le recharge pas
    static int dernierNiveauCharge = -1;
    if (dernierNiveauCharge == numero) {
        return true;
    }

    // Nettoyage des anciens ennemis si on change de niveau
    for (Enemy* e : enemies) {
        delete e;
    }
    enemies.clear();
    enemyCount = 0;

    std::string filename = "Level" + std::to_string(numero) + ".txt";
    std::cout << "Chargement du fichier : " << filename << '\n';

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "ERREUR : impossible d'ouvrir " << filename << '\n';
        std::cout << "Verifie que le fichier se trouve dans le repertoire de travail du jeu.\n";
        return false;
    }

    std::cout << "Fichier ouvert avec succes.\n";
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;

        // Retire le '\r' des fichiers Windows (CRLF)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        // Ignore les lignes vides et les commentaires
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream stream(line);
        std::string keyword;
        if (!(stream >> keyword)) {
            continue;
        }

        if (keyword == "ENEMY") {
            std::string enemyType;
            float posX = 0.0f, posY = 0.0f;
            std::string extra;

            // Format attendu : ENEMY <TYPE> <posX> <posY>
            if (!(stream >> enemyType >> posX >> posY) || (stream >> extra)) {
                std::cout << "ERREUR ligne " << lineNumber << " : format ENEMY invalide.\n";
                return false;
            }

            Enemy* enemy = nullptr;

            // Creation avec les stats par defaut de chaque classe
            if (enemyType == "LIGHTDRONE") {
                enemy = new LightDrone(3);
            }
            else if (enemyType == "HEAVYDRONE") {
                enemy = new HeavyDrone(5);
            }
            else if (enemyType == "NAVI") {
                enemy = new Navi(4);
            }
            else if (enemyType == "BOSS") {
                enemy = new Boss(20);
            }
            else {
                std::cout << "ERREUR ligne " << lineNumber << " : type d'ennemi inconnu (" << enemyType << ").\n";
                return false;
            }

            // Application de la position lue dans le fichier
            enemy->SetPositionX(static_cast<int>(posX));
            enemy->SetPositionY(static_cast<int>(posY));

            enemies.push_back(enemy);
            enemyCount++;

            std::cout << "Ennemi cree [" << enemyType << "] | Pos(" << posX << ", " << posY << ")\n";
        }
    }

    file.close();
    dernierNiveauCharge = numero; // Marque ce niveau comme deja charge

    std::cout << "Chargement termine. Total ennemis : " << enemyCount << '\n';
    return true;
}