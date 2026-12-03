#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Poste {
    std::string nom;
    long long cout;
};

int main() {
    long long tout = 0, n = 0;
    std::cin >> tout >> n;

    std::vector<Poste> postes;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long t = 0;
        if (!(std::cin >> nom >> t)) break;
        // Cout d'un poste : ce que l'on gagne en le coupant seul (negatif si on perd).
        postes.push_back(Poste{nom, tout - t});
    }

    // Du plus cher au moins cher ; a cout egal, l'ordre de l'entree est garde.
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste& a, const Poste& b) { return a.cout > b.cout; });

    long long somme = 0;
    for (size_t i = 0; i < postes.size(); ++i) {
        std::cout << (i + 1) << " " << postes[i].nom << " " << postes[i].cout << "\n";
        somme += postes[i].cout;
    }
    std::cout << "TOTAL " << somme << "\n";
    std::cout << "RESTE " << (tout - somme) << "\n";
    return 0;
}
