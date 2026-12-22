// Compte des pertes cote reception : paquets distincts, doublons, pertes,
// taux, plus longue rafale de pertes et verdict sur la borne d'extrapolation.
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long intervalle = 0, borne = 0, n = 0;
    std::cin >> intervalle >> borne >> n;

    std::vector<long long> numeros;
    for (long long i = 0; i < n; ++i) {
        long long x = 0;
        std::cin >> x;
        numeros.push_back(x);
    }

    // Chaque numero n'est compte qu'une fois, et l'ordre d'arrivee n'importe pas.
    std::sort(numeros.begin(), numeros.end());
    numeros.erase(std::unique(numeros.begin(), numeros.end()), numeros.end());

    const long long recus = static_cast<long long>(numeros.size());
    const long long doublons = n - recus;

    long long attendus = 0, perdus = 0, rafale = 0, silence = 0, centiemes = 0;
    if (recus > 0) {
        attendus = numeros.back() - numeros.front() + 1;
        perdus = attendus - recus;
        // La rafale est le plus grand ecart entre deux numeros recus voisins.
        for (std::size_t i = 1; i < numeros.size(); ++i) {
            rafale = std::max(rafale, numeros[i] - numeros[i - 1] - 1);
        }
        silence = (rafale + 1) * intervalle;
        // Taux en centiemes de pour cent, arrondi a la moitie vers le haut :
        // floor((p * 10000 * 2 + a) / (2 * a)), tout en entiers.
        const __int128 haut = static_cast<__int128>(perdus) * 20000 + attendus;
        centiemes = static_cast<long long>(haut / (2 * static_cast<__int128>(attendus)));
    }

    std::cout << "RECUS " << recus << "\n";
    std::cout << "DOUBLONS " << doublons << "\n";
    std::cout << "ATTENDUS " << attendus << "\n";
    std::cout << "PERDUS " << perdus << "\n";
    std::cout << "TAUX " << centiemes / 100 << "." << (centiemes % 100 < 10 ? "0" : "") << centiemes % 100 << "\n";
    std::cout << "RAFALE " << rafale << "\n";
    std::cout << "SILENCE " << silence << "\n";
    std::cout << "VERDICT " << (recus > 0 && silence > borne ? "FIGE" : "FLUIDE") << "\n";
    return 0;
}
