#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Appareil {
    std::string serie, etat, abi;
};

// Pour comparer deux chemins : \ devient /, minuscules, pas de / a la fin.
static std::string normaliser(std::string chemin) {
    for (char& c : chemin) {
        if (c == '\\') c = '/';
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    while (!chemin.empty() && chemin.back() == '/') chemin.pop_back();
    return chemin;
}

// Deroule un scenario et affiche ses lignes ; s'arrete a la premiere qui echoue.
static void derouler(int s, const std::string& config, const std::string& depot,
                     const std::string& cle, const std::string& journal,
                     const std::vector<Appareil>& appareils,
                     const std::string& mode, const int codes[4]) {
    const std::string p = std::to_string(s) + " ";

    if (config != "Release") {
        std::cout << p << "ARRET CONFIGURATION\n";
        return;
    }
    std::cout << p << "OK CONFIGURATION\n";

    if (cle == "AUCUNE") {
        std::cout << p << "ARRET CLE_ABSENTE\n";
        return;
    }
    // La cle est dans le depot si son chemin commence par depot + "/".
    std::string prefixe = normaliser(depot) + "/";
    if (normaliser(cle).compare(0, prefixe.size(), prefixe) == 0) {
        std::cout << p << "ARRET CLE_DANS_LE_DEPOT\n";
        return;
    }
    std::cout << p << "OK CLE\n";

    if (journal == "OUI") std::cout << p << "OK JOURNAL\n";
    else std::cout << p << "REMARQUE JOURNAL\n";   // une remarque n'arrete rien

    std::vector<Appareil> prets;
    bool nonAutorise = false, horsLigne = false;
    for (const Appareil& a : appareils) {
        if (a.etat == "device") prets.push_back(a);
        else if (a.etat == "unauthorized") nonAutorise = true;
        else if (a.etat == "offline") horsLigne = true;
    }
    if (prets.empty()) {
        if (nonAutorise) std::cout << p << "ARRET NON_AUTORISE\n";
        else if (horsLigne) std::cout << p << "ARRET HORS_LIGNE\n";
        else std::cout << p << "ARRET AUCUN_APPAREIL\n";
        return;
    }
    std::cout << p << "OK APPAREILS " << prets.size() << "\n";

    // Seuls les appareils prets comptent pour l'architecture.
    for (const Appareil& a : prets) {
        if (a.abi != prets[0].abi) {
            std::cout << p << "ARRET ABI_MELANGEES\n";
            return;
        }
    }
    std::cout << p << "OK ABI " << prets[0].abi << "\n";
    std::cout << p << "TOUT_PASSE\n";

    if (mode == "VERIFIER") {
        std::cout << p << "RIEN_FAIT\n";
        return;
    }
    const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
    for (int i = 0; i < 4; i++) {
        if (codes[i] != 0) {
            std::cout << p << "ECHEC " << etapes[i] << "\n";
            return;
        }
        std::cout << p << "FAIT " << etapes[i] << "\n";
    }
    std::cout << p << "LIVRE\n";
}

int main() {
    int nbScenarios = 0;
    if (!(std::cin >> nbScenarios)) nbScenarios = 0;
    if (nbScenarios <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int s = 1; s <= nbScenarios; s++) {
        std::string config, depot, cle, journal, mode;
        int d = 0;
        std::cin >> config >> depot >> cle >> journal >> d;
        std::vector<Appareil> appareils(d > 0 ? d : 0);
        for (Appareil& a : appareils) std::cin >> a.serie >> a.etat >> a.abi;
        std::cin >> mode;
        int codes[4] = {0, 0, 0, 0};
        if (mode == "POUR_DE_VRAI")
            std::cin >> codes[0] >> codes[1] >> codes[2] >> codes[3];
        derouler(s, config, depot, cle, journal, appareils, mode, codes);
    }
    return 0;
}
