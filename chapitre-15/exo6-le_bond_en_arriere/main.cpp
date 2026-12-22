// Deux recepteurs de poses : SANS applique tout ce qui arrive, AVEC jette les
// paquets dont le numero est strictement inferieur a celui du dernier applique.
#include <algorithm>
#include <iostream>

// Suit ce qu'un recepteur a applique : dernier numero, derniere position,
// nombre de bonds en arriere et plus grand recul de position.
struct Recepteur {
    bool a_applique = false;
    long long dernier_numero = 0;
    long long derniere_position = 0;
    long long bonds = 0;
    long long recul_max = 0;

    void appliquer(long long numero, long long position) {
        if (a_applique) {
            if (numero < dernier_numero) {
                ++bonds;
            }
            recul_max = std::max(recul_max, derniere_position - position);
        }
        a_applique = true;
        dernier_numero = numero;
        derniere_position = position;
    }
};

int main() {
    long long n = 0;
    std::cin >> n;

    Recepteur sans, avec;
    long long desordre = 0, jetes = 0;
    bool un_recu = false;
    long long plus_grand_recu = 0;

    for (long long i = 1; i <= n; ++i) {
        long long numero = 0, x = 0;
        std::cin >> numero >> x;

        // Le desordre se mesure contre le plus grand numero deja recu.
        if (un_recu && numero < plus_grand_recu) {
            ++desordre;
        }
        plus_grand_recu = un_recu ? std::max(plus_grand_recu, numero) : numero;
        un_recu = true;

        sans.appliquer(numero, x);

        std::cout << i << " " << numero << " SANS " << x << " AVEC ";
        if (avec.a_applique && numero < avec.dernier_numero) {
            std::cout << "JETE\n";
            ++jetes;
        } else {
            avec.appliquer(numero, x);
            std::cout << x << "\n";
        }
    }

    std::cout << "BONDS SANS " << sans.bonds << " AVEC " << avec.bonds << "\n";
    std::cout << "RECUL_MAX SANS " << sans.recul_max << " AVEC " << avec.recul_max << "\n";
    std::cout << "DESORDRE " << desordre << " SUR " << n << "\n";
    std::cout << "JETES " << jetes << "\n";
    return 0;
}
