// Le dessin des personnes presentes : une couleur par identifiant, un repere
// de regard sur la face avant du cube de tete, et le piege de sa propre tete
// qui colore tout l'ecran quand les yeux sont dans le cube.
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long moi = 0;
    std::string mode;
    std::cin >> moi >> mode;
    const bool filtre = (mode == "FILTRE");

    long long ex = 0, ey = 0, ez = 0;
    std::cin >> ex >> ey >> ez;

    long long nb_couleurs = 0;
    std::cin >> nb_couleurs;
    std::vector<std::string> couleurs(static_cast<std::size_t>(nb_couleurs));
    for (std::string &c : couleurs) {
        std::cin >> c;
    }

    // Vu de dessus, en (x, z) : avant et droite de la tete selon le quart de tour.
    const long long avant_x[4] = {0, -1, 0, 1};
    const long long avant_z[4] = {-1, 0, 1, 0};
    const long long droite_x[4] = {1, 0, -1, 0};
    const long long droite_z[4] = {0, -1, 0, 1};

    long long n = 0;
    std::cin >> n;

    std::vector<long long> vus; // identifiants dessines, dans l'ordre de premiere apparition
    long long dessines = 0;
    bool uni = false;

    for (long long i = 0; i < n; ++i) {
        long long id = 0, hx = 0, hy = 0, hz = 0, k = 0;
        std::cin >> id >> hx >> hy >> hz >> k;

        if (filtre && id == moi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        // Rang de l'identifiant : seuls les identifiants dessines comptent.
        std::size_t rang = vus.size();
        for (std::size_t r = 0; r < vus.size(); ++r) {
            if (vus[r] == id) {
                rang = r;
                break;
            }
        }
        if (rang == vus.size()) {
            vus.push_back(id);
        }

        // Le reste d'un lacet negatif est negatif en C++ : on ajoute 4 avant de le prendre.
        const int q = static_cast<int>(((k % 4) + 4) % 4);
        const long long rx = hx + 100 * avant_x[q];
        const long long rz = hz + 100 * avant_z[q];
        std::cout << id << " COULEUR " << couleurs[rang % couleurs.size()] << " REGARD " << rx << " " << hy
                  << " " << rz << "\n";
        ++dessines;

        // Les yeux sont-ils dans le cube de tete (180 de large, 220 de haut, 200 de profondeur) ?
        const long long vx = ex - hx, vy = ey - hy, vz = ez - hz;
        const long long g = vx * droite_x[q] + vz * droite_z[q];
        const long long f = vx * avant_x[q] + vz * avant_z[q];
        if (std::llabs(g) < 90 && std::llabs(vy) < 110 && std::llabs(f) < 100) {
            uni = true;
        }
    }

    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines << "\n";
    std::cout << (uni ? "ECRAN UNI" : "ECRAN NORMAL") << "\n";
    return 0;
}
