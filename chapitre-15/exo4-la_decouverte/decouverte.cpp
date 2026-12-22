// Liste des hotes visibles cote client : balises recues, age de chaque hote,
// retrait des hotes silencieux avant chaque evenement.
#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string ip;
    std::string code;
    long long derniere; // instant de la derniere balise recue
};

int main() {
    long long delai = 0, nombre = 0;
    std::cin >> delai >> nombre;

    std::vector<Hote> liste;
    long long arrivees = 0, partis = 0;

    for (long long i = 0; i < nombre; ++i) {
        long long t = 0;
        std::string genre;
        std::cin >> t >> genre;

        // Retrait des hotes silencieux, dans l'ordre de la liste : l'age doit
        // etre strictement plus grand que le delai.
        for (std::size_t k = 0; k < liste.size();) {
            if (t - liste[k].derniere > delai) {
                std::cout << t << " PARTI " << liste[k].ip << " " << liste[k].code << "\n";
                liste.erase(liste.begin() + static_cast<std::ptrdiff_t>(k));
                ++partis;
            } else {
                ++k;
            }
        }

        if (genre == "BALISE") {
            std::string ip, code;
            std::cin >> ip >> code;
            bool connu = false;
            for (Hote &h : liste) {
                if (h.ip == ip && h.code == code) { // un hote = adresse ET code
                    h.derniere = t;
                    connu = true;
                    break;
                }
            }
            if (!connu) {
                liste.push_back({ip, code, t});
                ++arrivees;
            }
        } else if (genre == "LISTE") {
            if (liste.empty()) {
                std::cout << t << " VIDE\n";
            }
            for (const Hote &h : liste) {
                std::cout << t << " HOTE " << h.ip << " " << h.code << " " << t - h.derniere << "\n";
            }
        }
    }

    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << "\n";
    return 0;
}
