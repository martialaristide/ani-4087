#include <cstdio>
#include <iostream>

int main() {
    long long vmax = 0;
    long long ferme = 0;
    long long gain = 0;
    long long perte = 0;
    long long hz = 0;
    long long n = 0;
    if (!(std::cin >> vmax >> ferme >> gain >> perte >> hz >> n)) {
        return 0;
    }

    long long c = 0;
    long long maxi = 0;
    long long assombries = 0;

    for (long long i = 1; i <= n; ++i) {
        long long vitesse = 0;
        std::cin >> vitesse;

        // Une vitesse plus grande que vmax compte comme vmax.
        if (vitesse > vmax) {
            vitesse = vmax;
        }
        const long long cible = ferme * vitesse / vmax;

        // La fermeture ne saute jamais d'un coup à la cible.
        if (cible > c) {
            c += gain;
            if (c > cible) {
                c = cible;
            }
        } else if (cible < c) {
            c -= perte;
            if (c < cible) {
                c = cible;
            }
        }

        if (c > maxi) {
            maxi = c;
        }
        if (c > 0) {
            ++assombries;
        }

        std::printf("%lld %lld %lld\n", i, cible, c);
    }

    const long long imagesFermeture = (ferme + gain - 1) / gain;
    const long long imagesOuverture = (ferme + perte - 1) / perte;

    std::printf("FERMETURE %lld IMAGES %lld MS\n", imagesFermeture, imagesFermeture * 1000 / hz);
    std::printf("OUVERTURE %lld IMAGES %lld MS\n", imagesOuverture, imagesOuverture * 1000 / hz);
    std::printf("MAX %lld IMAGES_ASSOMBRIES %lld\n", maxi, assombries);
    return 0;
}
