#include "Level.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

bool Level::loadLevel(int numero) {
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

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream stream(line);
        std::string type;
        stream >> type;

        if (type == "ENEMY") {
            int x, y, life, damage;
            std::string extra;

            if (!(stream >> x >> y >> life >> damage) || (stream >> extra)) {
                std::cout << "ERREUR : format ENEMY invalide.\n";
                return false;
            }

            if (life <= 0 || damage < 0) {
                std::cout << "Caracteristiques ennemi invalides.\n";
                return false;
            }

            Enemy* enemy = new Enemy{ 0, 0, 0, 0, 20, 0, 0 };
            enemy->SetName("Ennemi");
            enemy->SetLife(life);
            enemy->SetDamage(damage);
            enemy->SetPositionX(x);
            enemy->SetPositionY(y);

            enemies.push_back(enemy);
            enemyCount++;
        }
    }
    return true;
}