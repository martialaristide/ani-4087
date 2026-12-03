#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Mediane d'une colonne : on trie la colonne seule, puis on prend la place (n - 1) / 2.
static long long mediane(std::vector<long long> colonne) {
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

static long long maximum(const std::vector<long long>& colonne) {
    return *std::max_element(colonne.begin(), colonne.end());
}

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    // Cinq colonnes : g (carte), c (processeur), o (ordres), e (elimines), l (lots).
    std::vector<std::vector<long long>> colonnes(5);
    for (long long i = 0; i < n; ++i) {
        for (int k = 0; k < 5; ++k) {
            long long v = 0;
            std::cin >> v;
            colonnes[static_cast<size_t>(k)].push_back(v);
        }
    }

    const char* noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    for (int k = 0; k < 5; ++k) {
        const std::vector<long long>& col = colonnes[static_cast<size_t>(k)];
        std::cout << noms[k] << " MEDIANE " << mediane(col) << " MAX " << maximum(col) << "\n";
    }

    const long long medG = mediane(colonnes[0]);
    const long long medC = mediane(colonnes[1]);
    if (medG > medC) std::cout << "LIMITE CARTE\n";
    else if (medC > medG) std::cout << "LIMITE PROCESSEUR\n";
    else std::cout << "LIMITE EGALITE\n";
    return 0;
}
