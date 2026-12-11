#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long ox = 0;
    long long oz = 0;
    for (long long i = 0; i < n; ++i) {
        long long dx = 0;
        long long dz = 0;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx = 0;
    long long ty = 0;
    long long tz = 0;
    std::cin >> tx >> ty >> tz;

    long long m = 0;
    std::cin >> m;

    // La caméra est décalée de la même façon dans les deux versions.
    const long long camX = tx + ox;
    const long long camY = ty;
    const long long camZ = tz + oz;

    std::printf("DECALAGE %lld %lld\n", ox, oz);

    if (m <= 0) {
        std::printf("AUCUN OBJET\n");
        return 0;
    }

    std::vector<std::string> decroches;

    for (long long i = 0; i < m; ++i) {
        std::string nom;
        std::string type;
        long long x = 0;
        long long y = 0;
        long long z = 0;
        std::cin >> nom >> type >> x >> y >> z;

        // Version juste : ce qui est suivi reçoit le décalage, le décor non.
        long long jx = x;
        long long jy = y;
        long long jz = z;
        if (type == "S") {
            jx = x + ox;
            jz = z + oz;
        }

        // Version à moitié : l'objet reste où il était.
        const long long mx = x;
        const long long my = y;
        const long long mz = z;

        std::printf("%s JUSTE %lld %lld %lld MOITIE %lld %lld %lld\n", nom.c_str(), jx - camX, jy - camY, jz - camZ,
                    mx - camX, my - camY, mz - camZ);

        if (jx != mx || jy != my || jz != mz) {
            decroches.push_back(nom);
        }
    }

    if (decroches.empty()) {
        std::printf("DECROCHES AUCUN\n");
    } else {
        std::printf("DECROCHES");
        for (const std::string &nom : decroches) {
            std::printf(" %s", nom.c_str());
        }
        std::printf("\n");
    }
    return 0;
}
