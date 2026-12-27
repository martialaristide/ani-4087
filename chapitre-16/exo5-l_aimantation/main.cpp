#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Mur {
    long long x1, z1, x2, z2;
};

// Multiple de pas le plus proche ; a egalite, on s'eloigne de zero.
// On travaille sur la valeur absolue : la division entiere tronque vers zero.
static long long aimanter(long long v, long long pas) {
    long long a = v < 0 ? -v : v;
    long long q = a / pas;
    long long reste = a % pas;
    if (2 * reste >= pas) q++;
    long long r = q * pas;
    return v < 0 ? -r : r;
}

// Racine carree entiere, arrondie vers le bas.
static long long racineEntiere(long long s) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(s)));
    while (r * r > s) r--;
    while ((r + 1) * (r + 1) <= s) r++;
    return r;
}

int main() {
    long long pas = 1;
    int n = 0;
    if (!(std::cin >> pas >> n)) n = 0;
    if (pas <= 0) pas = 1;

    std::vector<Mur> murs;
    for (int i = 0; i < n; i++) {
        std::string mode;
        Mur m = {0, 0, 0, 0};
        std::cin >> mode >> m.x1 >> m.z1 >> m.x2 >> m.z2;
        if (mode == "AIMANTE") {
            m.x1 = aimanter(m.x1, pas);
            m.z1 = aimanter(m.z1, pas);
            m.x2 = aimanter(m.x2, pas);
            m.z2 = aimanter(m.z2, pas);
        }
        murs.push_back(m);
        std::cout << (i + 1) << " " << m.x1 << " " << m.z1 << " " << m.x2
                  << " " << m.z2 << "\n";
    }

    int joints = 0;
    long long fenteMax = 0;
    for (int i = 0; i < n; i++) {
        const Mur& a = murs[i];
        const Mur& b = murs[(i + 1) % n];      // la boucle se ferme sur le premier
        long long ex = b.x1 - a.x2;
        long long ez = b.z1 - a.z2;
        if (ex == 0 && ez == 0) joints++;
        long long f = racineEntiere(ex * ex + ez * ez);
        if (f > fenteMax) fenteMax = f;
    }
    std::cout << "JOINTS " << joints << " SUR " << n << "\n";
    std::cout << "FENTE_MAX " << fenteMax << "\n";
    return 0;
}
