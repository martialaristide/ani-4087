#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Mur {
    int id;
    long long x1, z1, x2, z2;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    std::map<int, Mur> lieu;      // les murs du lieu, par identifiant
    std::vector<Mur> faites;      // pile des murs poses
    std::vector<Mur> defaites;    // pile des murs annules
    int prochainId = 1;           // ne redonne jamais un numero
    int boutonAvant = 0;
    long long coinX = 0, coinZ = 0, courX = 0, courZ = 0;

    for (int t = 1; t <= n; t++) {
        std::string mot;
        std::cin >> mot;
        std::string phase;

        if (mot == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                Mur m = faites.back();
                faites.pop_back();
                lieu.erase(m.id);
                defaites.push_back(m);
                phase = "ANNULE";
            }
        } else if (mot == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                Mur m = defaites.back();
                defaites.pop_back();
                lieu[m.id] = m;       // meme identifiant qu'avant
                faites.push_back(m);
                phase = "REFAIT";
            }
        } else {
            int b = std::stoi(mot);
            long long x = 0, z = 0;
            std::cin >> x >> z;
            if (b == 1 && boutonAvant == 0) {
                coinX = x; coinZ = z; courX = x; courZ = z;
                phase = "DEBUT";
            } else if (b == 1) {
                courX = x; courZ = z;   // l'apercu : rien n'est cree
                phase = "APERCU";
            } else if (boutonAvant == 1) {
                // Relache : le point de cette image ne compte pas.
                long long dx = courX - coinX, dz = courZ - coinZ;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    Mur m = {prochainId++, coinX, coinZ, courX, courZ};
                    lieu[m.id] = m;
                    faites.push_back(m);
                    defaites.clear();
                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }
            boutonAvant = b;
        }
        std::cout << t << " " << phase << " " << lieu.size() << " "
                  << faites.size() << " " << defaites.size() << "\n";
    }

    if (lieu.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& e : lieu) {
            const Mur& m = e.second;
            std::cout << "MUR " << m.id << " " << m.x1 << " " << m.z1 << " "
                      << m.x2 << " " << m.z2 << "\n";
        }
    }
    return 0;
}
