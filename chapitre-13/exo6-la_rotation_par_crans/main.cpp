#include <cstdio>
#include <iostream>

int main() {
    long long seuil = 0;
    long long cran = 0;
    long long n = 0;
    if (!(std::cin >> seuil >> cran >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    long long crans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        std::cin >> a;

        const long long absA = a < 0 ? -a : a;
        long long pivot = 0;

        if (absA > seuil) {
            ++sansArmement;
        }

        if (!arme && absA > seuil) {
            // Franchissement du seuil : un cran, puis le manche est armé.
            pivot = a > 0 ? cran : -cran;
            arme = true;
        } else if (arme && 2 * absA < seuil) {
            // Il faut relâcher sous la moitié du seuil pour recommencer.
            arme = false;
        }

        if (pivot != 0) {
            ++crans;
        }
        cumul += pivot;

        const long long lacet = ((cumul % 360) + 360) % 360;
        std::printf("%lld %lld %lld\n", i, pivot, lacet);
    }

    std::printf("CRANS %lld SANS_ARMEMENT %lld\n", crans, sansArmement);
    return 0;
}
