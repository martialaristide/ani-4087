#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Appareil {
    std::string serie, etat, abi;
};

// Retire les sequences de couleur : "^[[" (ou le vrai caractere ESC suivi de "["),
// puis des chiffres et des points-virgules, puis la lettre m.
static std::string sansCouleurs(const std::string& ligne) {
    std::string r;
    size_t i = 0;
    while (i < ligne.size()) {
        size_t debut = 0;
        if (ligne.compare(i, 3, "^[[") == 0) debut = 3;
        else if (ligne[i] == '\x1b' && i + 1 < ligne.size() && ligne[i + 1] == '[')
            debut = 2;
        if (debut > 0) {
            size_t j = i + debut;
            while (j < ligne.size() &&
                   (std::isdigit(static_cast<unsigned char>(ligne[j])) || ligne[j] == ';'))
                j++;
            if (j < ligne.size() && ligne[j] == 'm') {
                i = j + 1;                    // sequence complete : on la retire
                continue;
            }
        }
        r += ligne[i++];
    }
    return r;
}

// Lettres, chiffres, ., _ et - ; puis, ou non, ":" et un port en chiffres.
// Il faut au moins une lettre ou un chiffre.
static bool estSerie(const std::string& champ) {
    std::string base = champ;
    bool contientAlnum = false;
    size_t deuxPoints = champ.find(':');
    if (deuxPoints != std::string::npos) {
        std::string port = champ.substr(deuxPoints + 1);
        if (port.empty()) return false;
        for (char c : port)
            if (!std::isdigit(static_cast<unsigned char>(c))) return false;
        contientAlnum = true;                 // le port est fait de chiffres
        base = champ.substr(0, deuxPoints);
    }
    for (char c : base) {
        if (std::isalnum(static_cast<unsigned char>(c))) contientAlnum = true;
        else if (c != '.' && c != '_' && c != '-') return false;
    }
    return contientAlnum;
}

int main() {
    std::vector<Appareil> appareils;
    bool entete = false;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(sansCouleurs(ligne));
        std::vector<std::string> champs;
        std::string c;
        while (flux >> c) champs.push_back(c);
        if (!entete) {                        // tout ce qui precede SERIAL est ignore
            if (!champs.empty() && champs[0] == "SERIAL") entete = true;
            continue;
        }
        if (champs.size() >= 4 && estSerie(champs[0]))
            appareils.push_back({champs[0], champs[1], champs.back()});
    }

    int n = static_cast<int>(appareils.size());
    std::vector<Appareil> prets;
    bool nonAutorise = false, horsLigne = false;
    for (int i = 0; i < n; i++) {
        std::cout << (i + 1) << " " << appareils[i].serie << " " << appareils[i].etat << "\n";
        if (appareils[i].etat == "device") prets.push_back(appareils[i]);
        else if (appareils[i].etat == "unauthorized") nonAutorise = true;
        else if (appareils[i].etat == "offline") horsLigne = true;
    }
    std::cout << "APPAREILS " << n << " PRETS " << prets.size() << "\n";

    if (prets.empty()) {
        if (nonAutorise) std::cout << "NON_AUTORISE\n";
        else if (horsLigne) std::cout << "HORS_LIGNE\n";
        else std::cout << "AUCUN\n";
        return 0;
    }
    for (const Appareil& a : prets) {
        if (a.abi != prets[0].abi) {
            std::cout << "ABI_MELANGEES\n";
            return 0;
        }
    }
    std::cout << "CIBLE " << prets[0].serie << " " << prets[0].abi << "\n";
    return 0;
}
