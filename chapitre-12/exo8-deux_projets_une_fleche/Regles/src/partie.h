#pragma once

#include <vector>

struct Partie {
    long long largeurMonde;
    long long hauteurBriques;
    std::vector<long long> briques;
    long long balleX;
    long long balleY;
    long long balleVx;
    long long balleVy;
    int score;
    int rebonds;
};

Partie creerPartie(long long largeurMonde, long long hauteurBriques,
                   const std::vector<long long>& briques,
                   long long balleX, long long balleY,
                   long long balleVx, long long balleVy);

void avancerTour(Partie& partie);
