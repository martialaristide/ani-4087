#include <iostream>
#include <string>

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
    std::string mode;
    long long w = 0, h = 0;
    std::cin >> mode >> w >> h;
    // Un casque recommande W x H ; le simulateur, une moitie de fenetre par oeil.
    if (mode == "SIM") w = w / 2;

    long long a = 0, b = 0, budget = 0, n = 0;
    std::cin >> a >> b >> budget;
    if (!(std::cin >> n)) n = 0;

    std::cout << "RECOMMANDE " << w << " " << h << "\n";

    long long meilleure = -1;
    for (long long i = 0; i < n; ++i) {
        long long s = 0;
        if (!(std::cin >> s)) break;
        if (s < 20) s = 20;
        if (s > 200) s = 200;

        long long largeur = w * s / 100;
        long long hauteur = h * s / 100;
        if (largeur < 64) largeur = 64;
        if (hauteur < 64) hauteur = 64;

        const grand p = static_cast<grand>(largeur) * hauteur;
        const grand gpu = a + static_cast<grand>(b) * p / 1000000;  // division a la fin
        const bool ok = gpu <= budget;
        if (ok && s > meilleure) meilleure = s;

        std::cout << s << " " << largeur << " " << hauteur << " " << texte(p) << " "
                  << texte(gpu) << " " << (ok ? "OK" : "TROP") << "\n";
    }

    if (meilleure < 0) std::cout << "MEILLEURE AUCUNE\n";
    else std::cout << "MEILLEURE " << meilleure << "\n";
    return 0;
}
