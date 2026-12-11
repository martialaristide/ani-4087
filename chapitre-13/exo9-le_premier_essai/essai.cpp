#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static const char *risque(const std::string &genre) {
    if (genre == "TETE" || genre == "MARCHE") {
        return "NUL";
    }
    if (genre == "CONSTANTE") {
        return "FAIBLE";
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    return "TRES_FORT"; // ROTATION et SUBI
}

struct Mouvement {
    long long debut;
    std::string genre;
};

int main() {
    long long duree = 0;
    long long n = 0;
    if (!(std::cin >> duree >> n)) {
        return 0;
    }

    std::vector<Mouvement> mouvements;
    bool signeVu = false;
    long long instantSigne = 0;
    std::string genreSigne;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string type;
        std::string genre;
        std::cin >> t >> type >> genre;

        if (type == "MOUVEMENT") {
            mouvements.push_back({t, genre});
        } else if (type == "SIGNE" && !signeVu) {
            // Seul le premier signe compte : c'est lui qui donne l'arrêt.
            signeVu = true;
            instantSigne = t;
            genreSigne = genre;
        }
    }

    const long long arret = signeVu ? instantSigne : duree;

    long long conflit = 0;

    if (mouvements.empty()) {
        std::printf("SEGMENT AUCUN\n");
    }
    for (std::size_t k = 0; k < mouvements.size(); ++k) {
        const long long debut = mouvements[k].debut;
        // Un segment dure jusqu'au mouvement suivant, ou jusqu'à T.
        const long long fin = (k + 1 < mouvements.size()) ? mouvements[k + 1].debut : duree;
        const char *r = risque(mouvements[k].genre);
        std::printf("SEGMENT %lld %lld %s %s\n", debut, fin, mouvements[k].genre.c_str(), r);

        const std::string rs = r;
        if (rs == "FORT" || rs == "TRES_FORT") {
            // Seules comptent les secondes qui précèdent l'arrêt.
            const long long a = debut;
            const long long b = fin < arret ? fin : arret;
            if (b > a) {
                conflit += b - a;
            }
        }
    }

    if (signeVu) {
        std::printf("PREMIER_SIGNE %lld %s\n", instantSigne, genreSigne.c_str());
    } else {
        std::printf("PREMIER_SIGNE AUCUN\n");
    }
    std::printf("ARRET %lld\n", arret);
    std::printf("CONFLIT %lld\n", conflit);
    std::printf("DE_TROP %lld\n", duree - arret);
    return 0;
}
