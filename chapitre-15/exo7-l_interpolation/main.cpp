// Pose affichee d'une personne distante, image par image : la derniere pose
// recue (BRUT) contre une pose interpolee entre deux receptions (LISSE).
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Pose {
    long long t;
    long long x;
    long long lacet;
};

struct Affichee {
    double x;
    double lacet;
};

// Ecart de lacet par le chemin le plus court, entre -180 et 180 (exclu 180 en haut).
static long long ecart_court(long long de, long long vers) {
    long long reste = (vers - de + 540) % 360;
    if (reste < 0) {
        reste += 360;
    }
    return reste - 180;
}

static Affichee lisser(const std::vector<Pose> &poses, long long u) {
    const Pose &premiere = poses.front();
    const Pose &derniere = poses.back();
    if (u <= premiere.t) {
        return {static_cast<double>(premiere.x), static_cast<double>(premiere.lacet)};
    }
    if (u >= derniere.t) {
        return {static_cast<double>(derniere.x), static_cast<double>(derniere.lacet)};
    }
    // Premier t strictement plus grand que u : c'est B, et A est juste avant.
    std::size_t b = 0;
    while (poses[b].t <= u) {
        ++b;
    }
    const Pose &pa = poses[b - 1];
    const Pose &pb = poses[b];
    const double f = static_cast<double>(u - pa.t) / static_cast<double>(pb.t - pa.t);
    const double x = static_cast<double>(pa.x) + f * static_cast<double>(pb.x - pa.x);
    double lacet = static_cast<double>(pa.lacet) + f * static_cast<double>(ecart_court(pa.lacet, pb.lacet));
    lacet = std::fmod(lacet, 360.0);
    if (lacet < 0) {
        lacet += 360.0;
    }
    return {x, lacet};
}

int main() {
    long long n = 0;
    std::cin >> n;
    std::vector<Pose> poses(static_cast<std::size_t>(n));
    for (Pose &p : poses) {
        std::cin >> p.t >> p.x >> p.lacet;
    }

    long long m = 0;
    std::cin >> m;

    double saut_brut = 0.0, saut_lisse = 0.0;
    bool a_precedent = false;
    double brut_precedent = 0.0, lisse_precedent = 0.0;

    for (long long i = 0; i < m; ++i) {
        long long u = 0;
        std::cin >> u;

        // BRUT : la derniere pose recue a l'instant u, ou la premiere s'il n'y en a pas.
        std::size_t k = 0;
        while (k + 1 < poses.size() && poses[k + 1].t <= u) {
            ++k;
        }
        const Pose &brut = poses[k];
        const Affichee lisse = lisser(poses, u);

        std::printf("%lld BRUT %lld %lld LISSE %.1f %.1f\n", u, brut.x, brut.lacet, lisse.x, lisse.lacet);

        const double brut_x = static_cast<double>(brut.x);
        if (a_precedent) {
            saut_brut = std::max(saut_brut, std::fabs(brut_x - brut_precedent));
            saut_lisse = std::max(saut_lisse, std::fabs(lisse.x - lisse_precedent));
        }
        a_precedent = true;
        brut_precedent = brut_x;
        lisse_precedent = lisse.x;
    }

    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", saut_brut, saut_lisse);
    return 0;
}
