#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Mediane d'une colonne : on trie la colonne seule, puis on prend la place (n - 1) / 2.
static long long mediane(std::vector<long long> colonne) {
    if (colonne.empty()) return 0;
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

int main() {
    long long budget = 0, r = 0;
    std::cin >> budget >> r;
    if (r <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (long long s = 0; s < r; ++s) {
        std::string nom;
        long long n = 0;
        if (!(std::cin >> nom >> n)) break;

        std::vector<long long> g, c, intervalle;
        for (long long i = 0; i < n; ++i) {
            long long a = 0, b = 0, d = 0;
            if (!(std::cin >> a >> b >> d)) break;
            g.push_back(a);
            c.push_back(b);
            intervalle.push_back(d);
        }

        const long long mg = mediane(g);
        const long long mc = mediane(c);
        const long long mi = mediane(intervalle);
        const long long cadence = (mi > 0) ? 1000000 / mi : 0;

        // Un temps est grand quand deux fois sa mediane depasse le budget.
        const bool grandG = 2 * mg > budget;
        const bool grandC = 2 * mc > budget;

        const char* verdict;
        if (grandG && grandC) verdict = "LES_DEUX";
        else if (grandG) verdict = "CARTE";
        else if (grandC) verdict = "PROCESSEUR";
        else if (mi > budget) verdict = "ATTENTE";
        else verdict = "DANS_LE_BUDGET";

        std::cout << nom << " GPU " << mg << " CPU " << mc << " INTERVALLE " << mi
                  << " CADENCE " << cadence << " " << verdict << "\n";
    }
    return 0;
}
