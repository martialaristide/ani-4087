// Reception d'un premier echange : decoder des paquets de huit octets
// (identifiant puis compteur, octet de poids fort d'abord) et reconnaitre
// ceux que l'on a soi-meme envoyes.
#include <cstdint>
#include <iostream>
#include <string>

// Lit quatre octets a partir de debut et rend l'entier de 32 bits sans signe
// dont le premier octet est le plus significatif.
static std::uint32_t lire32(const unsigned octets[], int debut) {
    std::uint32_t valeur = 0;
    for (int i = 0; i < 4; ++i) {
        valeur = (valeur << 8) | static_cast<std::uint32_t>(octets[debut + i] & 0xFFu);
    }
    return valeur;
}

int main() {
    unsigned long long moi = 0;
    long long total = 0;
    if (!(std::cin >> moi >> total)) {
        std::cout << "RECUS 0 SOI 0 INVALIDES 0\n";
        return 0;
    }
    const std::uint32_t monId = static_cast<std::uint32_t>(moi);

    long long affiches = 0, miens = 0, invalides = 0;
    for (long long i = 1; i <= total; ++i) {
        long long n = 0;
        std::cin >> n;
        unsigned octets[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        for (long long k = 0; k < n; ++k) {
            std::string mot;
            std::cin >> mot;
            if (k < 8) {
                octets[k] = static_cast<unsigned>(std::stoul(mot, nullptr, 16));
            }
        }
        if (n != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }
        const std::uint32_t id = lire32(octets, 0);
        const std::uint32_t compteur = lire32(octets, 4);
        if (id == monId) {
            std::cout << i << " SOI\n";
            ++miens;
        } else {
            std::cout << i << " " << id << " " << compteur << "\n";
            ++affiches;
        }
    }
    std::cout << "RECUS " << affiches << " SOI " << miens << " INVALIDES " << invalides << "\n";
    return 0;
}
