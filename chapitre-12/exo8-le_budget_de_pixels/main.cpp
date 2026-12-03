#include <iostream>
#include <string>
#include <vector>

// Les produits passent par un entier 128 bits : ils ne debordent pas.
typedef __int128 grand;

static std::string texte(grand v) {
    if (v == 0) return "0";
    const bool negatif = v < 0;
    if (negatif) v = -v;
    std::string s;
    while (v > 0) {
        s.insert(s.begin(), static_cast<char>('0' + static_cast<int>(v % 10)));
        v /= 10;
    }
    return negatif ? "-" + s : s;
}

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<std::string> noms;
    std::vector<grand> debits;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long w = 0, h = 0, y = 0, f = 0;
        if (!(std::cin >> nom >> w >> h >> y >> f)) break;
        // Pixels par seconde : largeur x hauteur x images par rafraichissement x frequence.
        const grand debit = static_cast<grand>(w) * h * y * f;
        noms.push_back(nom);
        debits.push_back(debit);
    }

    if (noms.empty()) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    for (size_t i = 0; i < noms.size(); ++i)
        std::cout << noms[i] << " DEBIT " << texte(debits[i]) << "\n";

    // Rapport a la PREMIERE configuration, division tronquee.
    for (size_t i = 0; i < noms.size(); ++i) {
        const grand rapport = (debits[0] == 0) ? 0 : debits[i] * 100 / debits[0];
        std::cout << "RAPPORT " << noms[i] << " " << texte(rapport) << "\n";
    }

    size_t meilleur = 0;  // en cas d'egalite, la premiere rencontree
    for (size_t i = 1; i < noms.size(); ++i)
        if (debits[i] > debits[meilleur]) meilleur = i;
    std::cout << "PLUS_GOURMAND " << noms[meilleur] << "\n";
    return 0;
}
