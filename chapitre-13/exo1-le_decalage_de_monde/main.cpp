#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;

    long long v = 0;
    long long dz = 0;
    long long n = 0;
    if (!(std::cin >> v >> dz >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }

    double x = 0.0;
    double z = 0.0;
    double distance = 0.0;
    const double m = static_cast<double>(dz) / 1000.0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long sx = 0;
        long long sy = 0;
        long long dt = 0;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const char *etat = "MARCHE";

        if (sx * sx + sy * sy < dz * dz) {
            etat = "ZONE_MORTE";
        } else {
            const double yaw = static_cast<double>(lacet) * PI / 180.0;
            const double pitch = static_cast<double>(tangage) * PI / 180.0;

            // L'avant du regard, sans sa composante verticale (aplatissement).
            double fx = -std::sin(yaw) * std::cos(pitch);
            double fz = -std::cos(yaw) * std::cos(pitch);
            const double len = std::sqrt(fx * fx + fz * fz);

            if (len <= 0.0001) {
                etat = "VERTICAL";
            } else {
                // Renormalisation, puis la droite dans le plan du sol.
                fx /= len;
                fz /= len;
                const double rx = -fz;
                const double rz = fx;

                const double a = std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double d = static_cast<double>(v) * u * static_cast<double>(dt) / 1000.0;

                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);

                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;

                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }

        std::printf("%lld %lld %lld %s\n", i, std::llround(x), std::llround(z), etat);
    }

    std::printf("DISTANCE %lld\n", std::llround(distance));
    return 0;
}
