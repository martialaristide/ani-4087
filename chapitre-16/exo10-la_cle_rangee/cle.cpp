#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

// \ devient /, minuscules, pas de / a la fin.
static std::string normaliser(std::string chemin) {
    for (char& c : chemin) {
        if (c == '\\') c = '/';
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    while (!chemin.empty() && chemin.back() == '/') chemin.pop_back();
    return chemin;
}

// Le dossier : ce qui precede le dernier /.
static std::string dossier(const std::string& chemin) {
    size_t p = chemin.rfind('/');
    return p == std::string::npos ? "" : chemin.substr(0, p);
}

int main() {
    std::string machine, depot;
    int k = 0;
    std::cin >> machine >> depot >> k;
    depot = normaliser(depot);
    const std::string prefixe = depot + "/";

    typedef std::pair<std::string, std::string> Endroit;   // (machine, dossier)
    std::set<Endroit> endroits;
    bool toutesIci = true, copieDansDepot = false;

    for (int i = 1; i <= k; i++) {
        std::string m, chemin;
        std::cin >> m >> chemin;
        chemin = normaliser(chemin);
        bool ici = (m == machine);
        bool dansDepot = ici && chemin.compare(0, prefixe.size(), prefixe) == 0;
        if (!ici) toutesIci = false;
        if (dansDepot) copieDansDepot = true;
        endroits.insert(Endroit(m, dossier(chemin)));
        std::cout << i << " " << (ici ? "ICI" : "AILLEURS") << " "
                  << (dansDepot ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << "\n";
    }

    std::string mMdp, cMdp;
    std::cin >> mMdp >> cMdp;
    Endroit endroitMdp(mMdp, dossier(normaliser(cMdp)));

    int e = static_cast<int>(endroits.size());
    std::cout << "ENDROITS " << e << "\n";

    bool probleme = copieDansDepot;           // une cle dans le depot est compromise
    if (e < 3) {
        std::cout << "MANQUE_ENDROITS\n";
        probleme = true;
    }
    if (toutesIci) {                          // y compris quand k vaut zero
        std::cout << "AUCUNE_COPIE_AILLEURS\n";
        probleme = true;
    }
    if (endroits.count(endroitMdp)) {
        std::cout << "MOT_DE_PASSE_A_COTE\n";
        probleme = true;
    }
    std::cout << (probleme ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE") << "\n";
    return 0;
}
