// La tete de l'autre : un quaternion de tete voyage en x y z w ; le recepteur
// le relit dans un ordre, et l'on regarde si le cube dessine regarde au bon
// endroit (avant ET haut de la tete).
#include <cmath>
#include <iostream>
#include <string>

struct Vec { double x, y, z; };
struct Quat { double x, y, z, w; };

static Vec produit_vectoriel(const Vec &p, const Vec &q) {
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

// Tourne v par (x, y, z, w) : v' = v + 2 w (u x v) + 2 (u x (u x v)).
static Vec tourner(const Quat &q, const Vec &v) {
    const Vec u = {q.x, q.y, q.z};
    const Vec c1 = produit_vectoriel(u, v);
    const Vec c2 = produit_vectoriel(u, c1);
    return {v.x + 2 * q.w * c1.x + 2 * c2.x, v.y + 2 * q.w * c1.y + 2 * c2.y,
            v.z + 2 * q.w * c1.z + 2 * c2.z};
}

static long milliemes(double valeur) {
    return std::lround(valeur * 1000.0);
}

struct Pose { long ax, ay, az, hx, hy, hz; };

static Pose mesurer(const Quat &q) {
    const Vec avant = tourner(q, {0, 0, -1});
    const Vec haut = tourner(q, {0, 1, 0});
    return {milliemes(avant.x), milliemes(avant.y), milliemes(avant.z),
            milliemes(haut.x),  milliemes(haut.y),  milliemes(haut.z)};
}

int main() {
    std::string ordre;
    long long n = 0;
    std::cin >> ordre >> n;

    const double pi = std::acos(-1.0);
    long long erreurs = 0;
    for (long long i = 1; i <= n; ++i) {
        double lacet = 0, tangage = 0;
        std::cin >> lacet >> tangage;
        // Moities des angles, en radians.
        const double ha = lacet * pi / 180.0 / 2.0;
        const double hb = tangage * pi / 180.0 / 2.0;

        // Quaternion envoye, dans l'ordre x y z w.
        const double envoye[4] = {std::cos(ha) * std::sin(hb), std::sin(ha) * std::cos(hb),
                                  -std::sin(ha) * std::sin(hb), std::cos(ha) * std::cos(hb)};
        Quat qe = {envoye[0], envoye[1], envoye[2], envoye[3]};
        Quat qr = qe; // relu dans le meme ordre
        if (ordre == "WXYZ") {
            // Le premier nombre est pris pour w, les trois suivants pour x, y, z.
            qr = {envoye[1], envoye[2], envoye[3], envoye[0]};
        }

        const Pose pe = mesurer(qe);
        const Pose pr = mesurer(qr);
        const bool avant_egal = pe.ax == pr.ax && pe.ay == pr.ay && pe.az == pr.az;
        const bool haut_egal = pe.hx == pr.hx && pe.hy == pr.hy && pe.hz == pr.hz;
        const char *verdict = "JUSTE";
        if (!avant_egal) {
            verdict = "FAUX";
        } else if (!haut_egal) {
            verdict = "RENVERSE";
        }
        if (!avant_egal || !haut_egal) {
            ++erreurs;
        }

        std::cout << i << " ENVOYE " << pe.ax << " " << pe.ay << " " << pe.az << " " << pe.hx
                  << " " << pe.hy << " " << pe.hz << "\n";
        std::cout << i << " RECU " << pr.ax << " " << pr.ay << " " << pr.az << " " << pr.hx << " "
                  << pr.hy << " " << pr.hz << " " << verdict << "\n";
    }
    std::cout << "ERREURS " << erreurs << " SUR " << n << "\n";
    return 0;
}
