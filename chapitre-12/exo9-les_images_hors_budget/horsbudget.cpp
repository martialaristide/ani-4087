#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long b = 0, l = 1, n = 0;
    std::cin >> b >> l >> n;
    if (n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    if (l < 1) l = 1;

    std::vector<long long> temps;
    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        if (!(std::cin >> t)) break;
        temps.push_back(t);
    }
    if (temps.empty()) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    const long long total = static_cast<long long>(temps.size());

    long long somme = 0;
    for (long long t : temps) somme += t;

    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());
    const long long mediane = tries[(tries.size() - 1) / 2];
    const long long mini = tries.front();
    const long long maxi = tries.back();

    long long horsBudget = 0;
    for (long long t : temps)
        if (t > b) ++horsBudget;

    std::cout << "MOYENNE " << somme / total << "\n";
    std::cout << "MEDIANE " << mediane << "\n";
    std::cout << "MAX " << maxi << "\n";
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << horsBudget * 1000 / total << "\n";

    // Histogramme : de la classe du plus petit temps a celle du maximum, classes vides comprises.
    const long long premiere = (mini / l) * l;
    for (long long a = premiere; a <= maxi; a += l) {
        long long compte = 0;
        for (long long t : temps)
            if (t >= a && t < a + l) ++compte;
        std::cout << "HISTO " << a << " " << compte << "\n";
    }

    // Plus longue suite d'images hors budget consecutives (la premiere en cas d'egalite).
    long long meilleure = 0, debutMeilleure = 0, courante = 0, debutCourante = 0;
    for (long long i = 0; i < total; ++i) {
        if (temps[static_cast<size_t>(i)] > b) {
            if (courante == 0) debutCourante = i + 1;
            ++courante;
            if (courante > meilleure) {
                meilleure = courante;
                debutMeilleure = debutCourante;
            }
        } else {
            courante = 0;
        }
    }
    if (meilleure == 0) std::cout << "SERIE 0\n";
    else std::cout << "SERIE " << meilleure << " DEBUT " << debutMeilleure << "\n";
    return 0;
}
