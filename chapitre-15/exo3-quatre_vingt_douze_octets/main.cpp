// Taille reelle d'un paquet decrit par ses champs (decalages, remplissage),
// puis debit qu'il coute pour un nombre de personnes et une cadence.
#include <iostream>
#include <string>

// Taille et alignement d'un type, en octets. Rend faux si le nom est inconnu.
static bool propriete(const std::string &nom, long long &taille, long long &alignement) {
    if (nom == "U8" || nom == "BOOL") { taille = 1;  alignement = 1; return true; }
    if (nom == "U16")                 { taille = 2;  alignement = 2; return true; }
    if (nom == "U32" || nom == "F32") { taille = 4;  alignement = 4; return true; }
    if (nom == "F64")                 { taille = 8;  alignement = 8; return true; }
    if (nom == "VEC3")                { taille = 12; alignement = 4; return true; }
    if (nom == "QUAT")                { taille = 16; alignement = 4; return true; }
    if (nom == "POSE")                { taille = 28; alignement = 4; return true; }
    return false;
}

// Premier multiple de pas qui est superieur ou egal a x.
static long long arrondir_au_multiple(long long x, long long pas) {
    return (x + pas - 1) / pas * pas;
}

int main() {
    long long k = 0;
    std::cin >> k;

    long long fin = 0;       // fin du dernier champ, remplissage compris
    long long brut = 0;      // somme des tailles, sans remplissage
    long long plus_grand = 1;
    for (long long i = 1; i <= k; ++i) {
        std::string nom;
        std::cin >> nom;
        long long taille = 0, alignement = 1;
        propriete(nom, taille, alignement);
        const long long debut = arrondir_au_multiple(fin, alignement);
        std::cout << i << " " << nom << " " << debut << "\n";
        fin = debut + taille;
        brut += taille;
        if (alignement > plus_grand) {
            plus_grand = alignement;
        }
    }

    const long long structure = (k == 0) ? 0 : arrondir_au_multiple(fin, plus_grand);
    std::cout << "BRUT " << brut << "\n";
    std::cout << "STRUCTURE " << structure << "\n";
    std::cout << "DATAGRAMME " << structure + 28 << "\n";

    long long lignes = 0;
    if (!(std::cin >> lignes)) {
        return 0;
    }
    for (long long i = 0; i < lignes; ++i) {
        long long personnes = 0, cadence = 0;
        std::cin >> personnes >> cadence;
        const long long octets = structure * personnes * cadence;
        const long long dixiemes = (octets * 10 + 512) / 1024;
        std::cout << personnes << " " << cadence << " " << octets << " "
                  << dixiemes / 10 << "." << dixiemes % 10 << "\n";
    }
    return 0;
}
