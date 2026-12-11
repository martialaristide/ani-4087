#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Essai {
    int config;
    long long note;
};

int main() {
    long long p = 0;
    long long c = 0;
    if (!(std::cin >> p >> c)) {
        return 0;
    }

    std::vector<std::string> noms(static_cast<std::size_t>(c));
    for (long long j = 0; j < c; ++j) {
        std::cin >> noms[static_cast<std::size_t>(j)];
    }

    if (p <= 0) {
        std::printf("AUCUNE PERSONNE\n");
        return 0;
    }

    std::vector<std::string> personnes;
    std::vector<std::vector<Essai>> essais;      // dans l'ordre des essais
    std::vector<std::vector<int>> classements;   // du mieux noté au moins bien noté
    std::vector<long long> sommeConfig(static_cast<std::size_t>(c), 0);
    std::vector<long long> sommeRang(static_cast<std::size_t>(c), 0);

    for (long long i = 0; i < p; ++i) {
        std::string nom;
        std::cin >> nom;
        personnes.push_back(nom);

        std::vector<Essai> liste;
        std::vector<long long> noteDe(static_cast<std::size_t>(c), 0);
        for (long long k = 0; k < c; ++k) {
            std::string cfg;
            long long note = 0;
            std::cin >> cfg >> note;
            int idx = -1;
            for (long long j = 0; j < c; ++j) {
                if (noms[static_cast<std::size_t>(j)] == cfg) {
                    idx = static_cast<int>(j);
                }
            }
            if (idx < 0) {
                continue;
            }
            liste.push_back({idx, note});
            noteDe[static_cast<std::size_t>(idx)] = note;
            sommeConfig[static_cast<std::size_t>(idx)] += note;
            sommeRang[static_cast<std::size_t>(k)] += note;
        }
        essais.push_back(liste);

        std::vector<int> ordre;
        for (long long j = 0; j < c; ++j) {
            ordre.push_back(static_cast<int>(j));
        }
        // Tri stable : à note égale, l'ordre de la ligne des noms est gardé.
        std::stable_sort(ordre.begin(), ordre.end(), [&](int a, int b) {
            return noteDe[static_cast<std::size_t>(a)] > noteDe[static_cast<std::size_t>(b)];
        });
        classements.push_back(ordre);
    }

    for (std::size_t i = 0; i < personnes.size(); ++i) {
        std::printf("%s", personnes[i].c_str());
        for (int idx : classements[i]) {
            std::printf(" %s", noms[static_cast<std::size_t>(idx)].c_str());
        }
        std::printf("\n");
    }

    bool identiques = true;
    for (std::size_t i = 1; i < classements.size(); ++i) {
        if (classements[i] != classements[0]) {
            identiques = false;
        }
    }
    std::printf(identiques ? "IDENTIQUES OUI\n" : "IDENTIQUES NON\n");

    for (long long j = 0; j < c; ++j) {
        std::printf("MOYENNE %s %lld\n", noms[static_cast<std::size_t>(j)].c_str(),
                    sommeConfig[static_cast<std::size_t>(j)] * 10 / p);
    }
    for (long long k = 0; k < c; ++k) {
        std::printf("PASSAGE %lld %lld\n", k + 1, sommeRang[static_cast<std::size_t>(k)] * 10 / p);
    }

    for (int place = 0; place < 2; ++place) {
        const char *etiquette = place == 0 ? "PREMIER_PARTOUT" : "SECOND_PARTOUT";
        int commun = -1;
        bool partout = c > place;
        for (std::size_t i = 0; partout && i < classements.size(); ++i) {
            const int idx = classements[i][static_cast<std::size_t>(place)];
            if (i == 0) {
                commun = idx;
            } else if (idx != commun) {
                partout = false;
            }
        }
        if (partout) {
            std::printf("%s %s\n", etiquette, noms[static_cast<std::size_t>(commun)].c_str());
        } else {
            std::printf("%s AUCUNE\n", etiquette);
        }
    }
    return 0;
}
