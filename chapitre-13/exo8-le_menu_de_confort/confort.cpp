#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// Un entier ne s'écrit qu'avec des chiffres : ni signe, ni point, ni lettre.
static bool entierValide(const std::string &texte, long long bas, long long haut) {
    if (texte.empty() || texte.size() > 9) {
        return false;
    }
    long long valeur = 0;
    for (char c : texte) {
        if (c < '0' || c > '9') {
            return false;
        }
        valeur = valeur * 10 + (c - '0');
    }
    return valeur >= bas && valeur <= haut;
}

static bool dans(const std::string &valeur, const std::vector<std::string> &permises) {
    for (const std::string &p : permises) {
        if (valeur == p) {
            return true;
        }
    }
    return false;
}

int main() {
    // Les cinq réglages, dans l'ordre d'affichage, avec leur défaut prudent.
    std::string valeur[5] = {"teleportation", "crans", "30", "modere", "2500"};
    bool choisi[5] = {false, false, false, false, false};
    const char *cle[5] = {"deplacement", "rotation", "angle", "vignettage", "vitesse"};

    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    for (long long i = 0; i < n; ++i) {
        std::string k;
        std::string v;
        std::cin >> k >> v;

        int indice = -1;
        for (int j = 0; j < 5; ++j) {
            if (k == cle[j]) {
                indice = j;
            }
        }

        if (indice < 0) {
            inconnues.push_back(k);
            continue;
        }

        bool permise = false;
        if (indice == 0) {
            permise = dans(v, {"teleportation", "continu"});
        } else if (indice == 1) {
            permise = dans(v, {"crans", "continue"});
        } else if (indice == 2) {
            permise = entierValide(v, 15, 90);
        } else if (indice == 3) {
            permise = dans(v, {"aucun", "leger", "modere", "fort"});
        } else {
            permise = entierValide(v, 1000, 3000);
        }

        if (permise) {
            valeur[indice] = v;
            choisi[indice] = true;
        } else {
            // Une valeur refusée garde le défaut de sa clé.
            refuses.push_back(k);
        }
    }

    for (int j = 0; j < 5; ++j) {
        std::printf("%s %s %s\n", cle[j], valeur[j].c_str(), choisi[j] ? "CHOISI" : "DEFAUT");
    }
    std::printf("acceleration aucune FIXE\n");
    std::printf("vertical jamais FIXE\n");

    std::printf("REFUSES");
    if (refuses.empty()) {
        std::printf(" AUCUN");
    }
    for (const std::string &k : refuses) {
        std::printf(" %s", k.c_str());
    }
    std::printf("\n");

    std::printf("INCONNUES");
    if (inconnues.empty()) {
        std::printf(" AUCUNE");
    }
    for (const std::string &k : inconnues) {
        std::printf(" %s", k.c_str());
    }
    std::printf("\n");
    return 0;
}
