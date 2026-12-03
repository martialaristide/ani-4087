#include <iostream>
#include <string>
#include <vector>

struct Objet {
    long long x, z, hx, hz;
};

// Tourne (x, z) de k quarts de tour : apres ce calcul, la camera regarde vers -z.
static void tourner(long long k, long long& x, long long& z) {
    const long long ox = x, oz = z;
    switch (k % 4) {
        case 0: x = ox;  z = oz;  break;
        case 1: x = oz;  z = -ox; break;
        case 2: x = -ox; z = -oz; break;
        default: x = -oz; z = ox; break;
    }
}

// Vrai si l'objet est elimine : ses quatre coins sont dehors d'un meme bord.
// (xmin, xmax, zmin, zmax) est la boite, deja retranchee de la position de la camera.
static bool elimine(long long xmin, long long xmax, long long zmin, long long zmax,
                    long long k, long long fond) {
    const long long cx[4] = {xmin, xmax, xmin, xmax};
    const long long cz[4] = {zmin, zmin, zmax, zmax};
    bool tousDroite = true, tousGauche = true, tousFond = true;
    for (int i = 0; i < 4; ++i) {
        long long x = cx[i], z = cz[i];
        tourner(k, x, z);
        if (!(x + z > 0)) tousDroite = false;
        if (!(z - x > 0)) tousGauche = false;
        if (!(z < -fond)) tousFond = false;
    }
    return tousDroite || tousGauche || tousFond;
}

int main() {
    long long f = 0, nbVues = 0;
    std::cin >> f >> nbVues;

    struct Vue { long long cx, cz, k; };
    std::vector<Vue> vues;
    for (long long j = 0; j < nbVues; ++j) {
        Vue v{0, 0, 0};
        if (!(std::cin >> v.cx >> v.cz >> v.k)) break;
        vues.push_back(v);
    }

    long long n = 0;
    std::cin >> n;
    std::vector<Objet> objets;
    for (long long i = 0; i < n; ++i) {
        Objet o{0, 0, 0, 0};
        if (!(std::cin >> o.x >> o.z >> o.hx >> o.hz)) break;
        objets.push_back(o);
    }

    if (nbVues <= 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (size_t j = 0; j < vues.size(); ++j) {
        const Vue& v = vues[j];
        long long elimJuste = 0, elimOubli = 0;
        for (const Objet& o : objets) {
            // Boite juste : dans l'espace du monde, moins la position de la camera.
            if (elimine(o.x - o.hx - v.cx, o.x + o.hx - v.cx,
                        o.z - o.hz - v.cz, o.z + o.hz - v.cz, v.k, f)) ++elimJuste;
            // Boite oubliee : restee a l'origine, moins la position de la camera.
            if (elimine(-o.hx - v.cx, o.hx - v.cx,
                        -o.hz - v.cz, o.hz - v.cz, v.k, f)) ++elimOubli;
        }
        const long long total = static_cast<long long>(objets.size());
        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << elimJuste
                  << " DESSINES " << (total - elimJuste) << "\n";
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << elimOubli
                  << " DESSINES " << (total - elimOubli) << "\n";
    }
    return 0;
}
