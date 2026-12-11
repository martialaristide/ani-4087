#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;

    long long v = 0;
    long long n = 0;
    if (!(std::cin >> v >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::printf("AUCUNE POSE\n");
        return 0;
    }

    long long nbPlonge = 0;
    long long nbMonte = 0;
    long long nbLent = 0;
    long long nbRoule = 0;
    long long nbGarde = 0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long roulis = 0;
        std::cin >> lacet >> tangage >> roulis;

        const double yaw = static_cast<double>(lacet) * PI / 180.0;
        const double pitch = static_cast<double>(tangage) * PI / 180.0;
        const double roll = static_cast<double>(roulis) * PI / 180.0;

        const double fx = -std::cos(pitch) * std::sin(yaw);
        const double fy = std::sin(pitch);
        const double fz = -std::cos(pitch) * std::cos(yaw);
        const double ry = std::sin(roll) * std::cos(pitch);

        const double plat = std::sqrt(fx * fx + fz * fz);
        const double vd = static_cast<double>(v);

        const long long vy = std::llround(vd * fy);
        const long long h = std::llround(vd * plat);
        const long long ly = std::llround(vd * ry);

        const bool plonge = vy < 0;
        const bool monte = vy > 0;
        const bool lent = h < v;
        const bool roule = ly != 0;
        const bool garde = plat <= 0.0001;

        std::printf("%lld %lld %lld %lld", i, vy, h, ly);
        if (plonge) {
            std::printf(" PLONGE");
            ++nbPlonge;
        }
        if (monte) {
            std::printf(" MONTE");
            ++nbMonte;
        }
        if (lent) {
            std::printf(" LENT");
            ++nbLent;
        }
        if (roule) {
            std::printf(" ROULE");
            ++nbRoule;
        }
        if (garde) {
            std::printf(" GARDE");
            ++nbGarde;
        }
        if (!plonge && !monte && !lent && !roule && !garde) {
            std::printf(" AUCUNE");
        }
        std::printf("\n");
    }

    std::printf("PLONGE %lld MONTE %lld LENT %lld ROULE %lld GARDE %lld\n", nbPlonge, nbMonte, nbLent, nbRoule,
                nbGarde);
    return 0;
}
