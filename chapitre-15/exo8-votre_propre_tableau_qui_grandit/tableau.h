#ifndef TABLEAU_H
#define TABLEAU_H

#include <cstddef>
#include <stdexcept>

// Conteneur d'entiers qui grandit tout seul.
// pas == 0 : la capacité double ; sinon on ajoute pas à la capacité.
class Tableau {
public:
    explicit Tableau(std::size_t capaciteInitiale = 1, std::size_t pas = 0)
        : donnees_(new int[capaciteInitiale]),
          taille_(0),
          capacite_(capaciteInitiale),
          pas_(pas),
          agrandissements_(0),
          copies_(0) {}

    // Règle des trois : constructeur de copie (copie profonde)
    Tableau(const Tableau& autre)
        : donnees_(new int[autre.capacite_]),
          taille_(autre.taille_),
          capacite_(autre.capacite_),
          pas_(autre.pas_),
          agrandissements_(0),
          copies_(autre.taille_) {
        for (std::size_t i = 0; i < taille_; ++i) {
            donnees_[i] = autre.donnees_[i];
        }
    }

    // Règle des trois : affectation
    Tableau& operator=(const Tableau& autre) {
        if (this != &autre) {
            int* nouveau = new int[autre.capacite_];
            for (std::size_t i = 0; i < autre.taille_; ++i) {
                nouveau[i] = autre.donnees_[i];
            }
            delete[] donnees_;
            donnees_ = nouveau;
            taille_ = autre.taille_;
            capacite_ = autre.capacite_;
            pas_ = autre.pas_;
            copies_ += autre.taille_;
        }
        return *this;
    }

    // Règle des trois : destructeur
    ~Tableau() { delete[] donnees_; }

    void ajouter(int valeur) {
        if (taille_ == capacite_) {
            agrandir();
        }
        donnees_[taille_] = valeur;
        ++taille_;
    }

    int lire(std::size_t indice) const {
        if (indice >= taille_) {
            throw std::out_of_range("indice hors du tableau");
        }
        return donnees_[indice];
    }

    std::size_t taille() const { return taille_; }
    std::size_t capacite() const { return capacite_; }

    // La capacité est conservée
    void vider() { taille_ = 0; }

    std::size_t agrandissements() const { return agrandissements_; }
    std::size_t copies() const { return copies_; }

private:
    void agrandir() {
        std::size_t nouvelle = (pas_ == 0) ? capacite_ * 2 : capacite_ + pas_;
        if (nouvelle == 0) {
            nouvelle = 1;
        }
        int* nouveau = new int[nouvelle];
        for (std::size_t i = 0; i < taille_; ++i) {
            nouveau[i] = donnees_[i];
            ++copies_;
        }
        delete[] donnees_;
        donnees_ = nouveau;
        capacite_ = nouvelle;
        ++agrandissements_;
    }

    int* donnees_;
    std::size_t taille_;
    std::size_t capacite_;
    std::size_t pas_;
    std::size_t agrandissements_;
    std::size_t copies_;
};

#endif
