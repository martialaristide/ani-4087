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
    long long v = 0, dt = 0, t = 0, n = 0;
    std::cin >> v >> dt >> t;
    if (!(std::cin >> n)) n = 0;

    // Vitesse (mm/s) fois duree (ms) : des micrometres.
    const grand attendue = static_cast<grand>(t) * v * dt;
    std::cout << "ATTENDUE " << texte(attendue) << "\n";

    long long fausses = 0;
    for (long long i = 1; i <= n; ++i) {
        long long e = 0, k = 1;
        std::string d;
        if (!(std::cin >> e >> d >> k)) break;

        // Une mise a jour par image dehors, une par oeil dedans.
        const long long u = (d == "DEDANS") ? e : 1;
        // La division se fait a la fin, sur le produit entier (tronquee vers zero).
        const grand position = static_cast<grand>(t) * u * v * dt / k;

        const char* verdict = (u == k) ? "JUSTE" : (u > k ? "TROP_VITE" : "TROP_LENT");
        if (u != k) ++fausses;
        std::cout << i << " MAJ " << u << " POSITION " << texte(position) << " " << verdict << "\n";
    }
    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}
