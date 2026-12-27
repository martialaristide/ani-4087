#include <iostream>
#include <string>
#include <vector>

// Rapport a/b arrondi au plus proche, avec deux chiffres apres le point,
// calcule en entiers (a, b >= 0) : pas d'erreur d'arrondi des flottants.
static std::string rapport(long long a, long long b) {
    if (b <= 0) return "0.00";
    long long centiemes = (a * 200 + b) / (2 * b);   // arrondi a la moitie vers le haut
    long long ent = centiemes / 100;
    long long dec = centiemes % 100;
    return std::to_string(ent) + "." + (dec < 10 ? "0" : "") + std::to_string(dec);
}

int main() {
    long long f = 0, sd = 0, sr = 0, td = 0, tr = 0;
    int n = 0;
    std::cin >> f >> sd >> sr >> td >> tr >> n;
    if (n < 0) n = 0;

    long long sommeD = 0, sommeR = 0;
    int fausses = 0, vrais = 0;

    for (int i = 1; i <= n; i++) {
        long long d = 0, r = 0;
        std::cin >> d >> r;
        sommeD += d;
        sommeR += r;

        // Dans le budget si t * F <= 10000, en entiers.
        bool okD = d * f <= 10000;
        bool okR = r * f <= 10000;

        std::string verdict;
        if (okD && okR) verdict = "RIEN";
        else if (!okD && okR) verdict = "FAUSSE_ALERTE";
        else if (!okD && !okR) verdict = "VRAI_PROBLEME";
        else verdict = "A_VERIFIER";
        if (verdict == "FAUSSE_ALERTE") fausses++;
        if (!okR) vrais++;                    // la livrable est TROP

        std::cout << i << " " << (okD ? "OK" : "TROP") << " "
                  << (okR ? "OK" : "TROP") << " " << verdict << "\n";
    }

    std::cout << "TAILLE " << rapport(sd, sr) << "\n";
    std::cout << "DEMARRAGE " << rapport(td, tr) << "\n";
    if (n > 0)                                // le rapport des sommes, pas la moyenne
        std::cout << "IMAGE " << rapport(sommeD, sommeR) << "\n";
    std::cout << "FAUSSES_ALERTES " << fausses << " VRAIS_PROBLEMES " << vrais << "\n";
    return 0;
}
