#include <iostream>
#include <string>
#include <vector>

// Les sommes passent par un entier 128 bits : un produit comme STEREO * 100 ne deborde jamais.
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
    if (!(std::cin >> n)) n = 0;

    grand mono = 0, stereo = 0;
    std::vector<std::string> doublent;

    for (long long i = 0; i < n; ++i) {
        std::string nom, p;
        long long cout_us = 0;
        if (!(std::cin >> nom >> cout_us >> p)) break;
        mono += cout_us;
        if (p == "V") {
            stereo += 2 * static_cast<grand>(cout_us);  // une fois par oeil
            doublent.push_back(nom);
        } else {
            stereo += cout_us;                          // une seule fois par trame
        }
    }

    const grand naif = 2 * mono;
    const grand economie = naif - stereo;

    std::cout << "MONO " << texte(mono) << "\n";
    std::cout << "STEREO " << texte(stereo) << "\n";
    if (mono == 0) std::cout << "RAPPORT AUCUN\n";
    else std::cout << "RAPPORT " << texte(stereo * 100 / mono) << "\n";
    std::cout << "NAIF " << texte(naif) << "\n";
    std::cout << "ECONOMIE " << texte(economie) << "\n";

    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : doublent) std::cout << " " << nom;
    }
    std::cout << "\n";
    return 0;
}
