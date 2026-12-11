#include <cstdio>
#include <iostream>

int main() {
    long long limite = 0;
    long long px = 0;
    long long pz = 0;
    long long n = 0;
    if (!(std::cin >> limite >> px >> pz >> n)) {
        return 0;
    }

    bool tenue = false;
    bool viseValide = false;
    long long viseX = 0;
    long long viseZ = 0;
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i) {
        long long g = 0;
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            // On vise : on retient le point de CETTE image, valide ou non.
            viseValide = false;
            if (dy < 0) {
                // Produit d'abord, division à la fin, tronquée vers zéro.
                const long long x = ox + dx * oy / (-dy);
                const long long z = oz + dz * oy / (-dy);
                if (x >= -limite && x <= limite && z >= -limite && z <= limite) {
                    viseValide = true;
                    viseX = x;
                    viseZ = z;
                }
            }
            if (viseValide) {
                std::printf("%lld VISE %lld %lld\n", i, viseX, viseZ);
            } else {
                std::printf("%lld VISE HORS\n", i);
            }
            tenue = true;
        } else {
            // Relâchement : la gâchette était tenue à l'image précédente.
            if (tenue) {
                if (viseValide) {
                    px = viseX;
                    pz = viseZ;
                    ++sauts;
                    std::printf("%lld SAUT %lld %lld\n", i, px, pz);
                } else {
                    std::printf("%lld ANNULE\n", i);
                }
            }
            tenue = false;
        }
    }

    std::printf("POSITION %lld %lld\n", px, pz);
    std::printf("SAUTS %lld\n", sauts);
    return 0;
}
