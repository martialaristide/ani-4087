#include <iostream>
#include <map>
#include <string>
#include <vector>

// Un lieu : les elements par numero, et le numero de chaque nom.
struct Lieu {
    std::map<int, std::string> parNumero;
    std::map<std::string, int> parNom;
};

// Ce que retient une commande gardee : des numeros, plus le nom pour verifier.
struct Garde {
    int numStable;
    int numReutilise;
    std::string nom;
};

static std::string chercher(const Lieu& lieu, int numero) {
    auto it = lieu.parNumero.find(numero);
    return it == lieu.parNumero.end() ? "ABSENT" : it->second;
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    Lieu stable, reutilise;
    int compteur = 1;               // STABLE : ne descend jamais
    std::vector<Garde> gardes;
    std::vector<std::string> sortie;
    int erreurs = 0;

    for (int i = 0; i < n; i++) {
        std::string op;
        std::cin >> op;
        if (op == "AJOUT") {
            std::string nom;
            std::cin >> nom;
            int a = compteur++;
            stable.parNumero[a] = nom;
            stable.parNom[nom] = a;
            int b = 1;              // plus petit numero libre
            while (reutilise.parNumero.count(b)) b++;
            reutilise.parNumero[b] = nom;
            reutilise.parNom[nom] = b;
        } else if (op == "SUPPR") {
            std::string nom;
            std::cin >> nom;
            auto s = stable.parNom.find(nom);
            if (s != stable.parNom.end()) {
                stable.parNumero.erase(s->second);
                stable.parNom.erase(s);
            }
            auto r = reutilise.parNom.find(nom);
            if (r != reutilise.parNom.end()) {
                reutilise.parNumero.erase(r->second);
                reutilise.parNom.erase(r);
            }
        } else if (op == "GARDE") {
            std::string nom;
            std::cin >> nom;
            gardes.push_back({stable.parNom[nom], reutilise.parNom[nom], nom});
        } else if (op == "RETROUVE") {
            int g = 0;
            std::cin >> g;
            const Garde& gd = gardes[g - 1];
            std::string x = chercher(stable, gd.numStable);
            std::string y = chercher(reutilise, gd.numReutilise);
            if (y != "ABSENT" && y != gd.nom) erreurs++;
            sortie.push_back(std::to_string(g) + " STABLE " + x + " REUTILISE " + y);
        }
    }

    for (const std::string& l : sortie) std::cout << l << "\n";
    if (stable.parNumero.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& e : stable.parNumero)
            std::cout << e.first << " " << e.second << "\n";
    }
    std::cout << "PROCHAIN " << compteur << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    return 0;
}
