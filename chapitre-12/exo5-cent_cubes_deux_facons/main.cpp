#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long n;
};

int main() {
    long long e = 1, m = 1, c = 0, n = 0;
    std::cin >> e >> m >> c;
    if (!(std::cin >> n)) n = 0;
    if (m < 1) m = 1;

    std::vector<Groupe> groupes;                       // dans l'ordre du premier objet
    std::map<std::pair<std::string, std::string>, size_t> indice;
    long long lus = 0;
    for (long long i = 0; i < n; ++i) {
        std::string maillage, materiau;
        if (!(std::cin >> maillage >> materiau)) break;
        ++lus;
        const std::pair<std::string, std::string> cle(maillage, materiau);
        const auto it = indice.find(cle);
        if (it == indice.end()) {
            indice[cle] = groupes.size();
            groupes.push_back(Groupe{maillage, materiau, 1});
        } else {
            ++groupes[it->second].n;
        }
    }

    long long somme = 0;  // somme des k de tous les groupes
    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    } else {
        for (const Groupe& g : groupes) {
            const long long k = (g.n + m - 1) / m;  // paquets d'au plus M instances
            somme += k;
            std::cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.n
                      << " ORDRES " << k << "\n";
        }
    }

    const long long o1 = e * lus;
    const long long o2 = e * somme;
    const long long x1 = o1 * c;
    const long long x2 = o2 * c;
    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << "\n";
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << "\n";
    std::cout << "GAIN " << (x1 - x2) << "\n";
    return 0;
}
