#include <iostream>
#include <string>
#include <vector>

int main() {
    const long long SEUIL = 102400;   // cent kilooctets
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    long long total = 0, gain = 0;
    std::vector<std::string> lignes;

    for (int i = 0; i < n; i++) {
        std::string chemin, type;
        long long octets = 0;
        std::cin >> chemin >> octets >> type;

        std::string verdict;
        long long r = 1;
        if (type == "TEXTURE") {
            long long livree = 0, employee = 1;
            std::cin >> livree >> employee;
            if (employee > 0 && livree > employee) {
                long long rapport = livree / employee;
                r = rapport * rapport;        // des pixels, pas des cotes
                verdict = "REDUIRE " + std::to_string(r);
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (type == "EXECUTABLE") {
            std::string config;
            std::cin >> config;
            verdict = (config == "Release") ? "NECESSAIRE" : "REFAIRE_EN_RELEASE";
        } else {
            verdict = "A_JUSTIFIER";
        }

        total += octets;                      // tous les fichiers, listes ou non
        if (octets > SEUIL) {
            lignes.push_back(chemin + " " + std::to_string(octets) + " " + verdict);
            if (r > 1) gain += octets - octets / r;   // textures listees seulement
        }
    }

    if (lignes.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const std::string& l : lignes) std::cout << l << "\n";
    }
    std::cout << "TOTAL " << total << "\n";
    std::cout << "GAIN " << gain << "\n";
    std::cout << "APRES " << total - gain << "\n";
    return 0;
}
