#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Entier positif ecrit en chiffres seulement (pas de signe, pas de point).
static bool entierPositif(const std::string& mot, long long& valeur) {
    if (mot.empty() || mot.size() > 18) return false;
    for (char c : mot)
        if (c < '0' || c > '9') return false;
    valeur = std::stoll(mot);
    return valeur > 0;
}

// Nombre a virgule lisible en entier, fini.
static bool nombre(const std::string& mot, double& valeur) {
    if (mot.empty()) return false;
    for (char c : mot)
        if (!((c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.' ||
              c == 'e' || c == 'E'))
            return false;
    char* fin = nullptr;
    valeur = std::strtod(mot.c_str(), &fin);
    if (*fin != '\0') return false;
    return std::isfinite(valeur);
}

static std::vector<std::string> mots(const std::string& ligne) {
    std::istringstream flux(ligne);
    std::vector<std::string> m;
    std::string w;
    while (flux >> w) m.push_back(w);
    return m;
}

static int refuser(const char* raison) {
    std::printf("REFUS %s\n", raison);
    std::printf("LIEU_PRECEDENT_GARDE\n");
    return 0;
}

int main() {
    std::string ligne;

    // Ligne 1 : l'en-tete.
    if (!std::getline(std::cin, ligne)) return refuser("ENTETE");
    std::vector<std::string> e = mots(ligne);
    long long prochain = 0;
    if (e.size() != 4 || e[0] != "lieu" || !entierPositif(e[3], prochain))
        return refuser("ENTETE");
    long long version = 0;
    if (!entierPositif(e[2], version) || version != 1) return refuser("VERSION");

    std::set<long long> charges;
    long long plusGrand = 0;
    int nbCharges = 0, nbIgnores = 0, nbCorriges = 0;

    for (int k = 2; std::getline(std::cin, ligne); k++) {
        std::vector<std::string> m = mots(ligne);

        // 1. TRONQUEE : forme du fichier, id et nombres lisibles.
        long long id = 0;
        double v[10];
        bool lisible = (m.size() == 13 && m[0] == "element" &&
                        entierPositif(m[1], id));
        for (int i = 0; lisible && i < 10; i++)
            lisible = nombre(m[3 + i], v[i]);
        const char* raison = nullptr;
        if (!lisible) {
            raison = "TRONQUEE";
        } else if (m[2] != "cube" && m[2] != "plan" && m[2] != "sphere") {
            raison = "FORME";                       // 2. forme inconnue
        } else if (charges.count(id)) {
            raison = "DOUBLON";                     // 3. id deja charge
        } else if (v[7] <= 0 || v[8] <= 0 || v[9] <= 0) {
            raison = "TAILLE";                      // 4. taille nulle ou negative
        }
        double n = 0;
        if (!raison) {
            n = std::sqrt(v[3] * v[3] + v[4] * v[4] + v[5] * v[5] + v[6] * v[6]);
            if (n < 0.000001) raison = "ORIENTATION"; // 5. pas de direction
        }

        if (raison) {
            std::printf("%d IGNOREE %s\n", k, raison);
            nbIgnores++;
            continue;
        }

        // Element charge : son id est reserve, et il compte pour PROCHAIN.
        charges.insert(id);
        if (id > plusGrand) plusGrand = id;
        nbCharges++;
        if (std::fabs(n - 1.0) > 0.001) {
            std::printf("%d CORRIGEE %.4f %.4f %.4f %.4f\n", k, v[3] / n,
                        v[4] / n, v[5] / n, v[6] / n);
            nbCorriges++;
        } else {
            std::printf("%d OK\n", k);
        }
    }

    long long p = plusGrand + 1 > prochain ? plusGrand + 1 : prochain;
    std::printf("CHARGES %d IGNORES %d CORRIGES %d\n", nbCharges, nbIgnores,
                nbCorriges);
    std::printf("PROCHAIN %lld\n", p);
    return 0;
}
