// Prolonge le mouvement d'une personne distante quand plus aucun paquet
// n'arrive : sans borne, puis avec la borne d'extrapolation et le delai de
// disparition.
#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    long long borne = 0, delai = 0, demi_largeur = 0;
    long long t1 = 0, x1 = 0, t2 = 0, x2 = 0, m = 0;
    std::cin >> borne >> delai >> demi_largeur >> t1 >> x1 >> t2 >> x2 >> m;

    // Vitesse en millimetres par milliseconde, en nombre a virgule.
    const double vitesse = (t2 == t1) ? 0.0 : static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    long long dehors_sans = 0, dehors_avec = 0;
    for (long long i = 0; i < m; ++i) {
        long long u = 0;
        std::cin >> u;
        const long long silence = u - t2;

        // Sans borne : le silence entier multiplie la vitesse.
        const long long pos_sans = std::llround(static_cast<double>(x2) + vitesse * static_cast<double>(silence));
        const bool dehors_s = std::llabs(pos_sans) > demi_largeur;
        if (dehors_s) {
            ++dehors_sans;
        }
        std::cout << u << " SANS " << pos_sans << " " << (dehors_s ? "DEHORS" : "DEDANS") << " AVEC ";

        if (silence > delai) {
            std::cout << "ABSENT\n";
        } else {
            // Avec borne : on borne le temps ecoule, pas la position.
            const long long borne_ecoulee = std::min(silence, borne);
            const long long pos_avec = std::llround(static_cast<double>(x2) + vitesse * static_cast<double>(borne_ecoulee));
            const bool dehors_a = std::llabs(pos_avec) > demi_largeur;
            if (dehors_a) {
                ++dehors_avec;
            }
            std::cout << pos_avec << " " << (dehors_a ? "DEHORS" : "DEDANS") << "\n";
        }
    }
    std::cout << "DEHORS SANS " << dehors_sans << " AVEC " << dehors_avec << "\n";
    return 0;
}
