#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

// Ecrit v avec k chiffres significatifs, comme le ferait un fichier de sauvegarde.
static std::string ecrire(float v, int k) {
    char tampon[64];
    std::snprintf(tampon, sizeof tampon, "%.*g", k, static_cast<double>(v));
    return tampon;
}

int main() {
    int n = 0;
    if (std::scanf("%d", &n) != 1) n = 0;

    std::vector<float> valeurs;
    for (int i = 0; i < n; i++) {
        char mot[64];
        if (std::scanf("%63s", mot) != 1) break;
        valeurs.push_back(std::strtof(mot, nullptr));
    }

    int perdus[2] = {0, 0};
    int differents[2] = {0, 0};
    const int chiffres[2] = {6, 9};

    for (size_t i = 0; i < valeurs.size(); i++) {
        float v = valeurs[i];
        std::string t1[2];
        std::string verdict[2];
        std::string meme[2];
        for (int j = 0; j < 2; j++) {
            t1[j] = ecrire(v, chiffres[j]);
            float r = std::strtof(t1[j].c_str(), nullptr);
            std::string t2 = ecrire(r, chiffres[j]);
            bool garde = (r == v);
            bool pareil = (t2 == t1[j]);
            verdict[j] = garde ? "GARDE" : "PERDU";
            meme[j] = pareil ? "MEME" : "DIFFERENT";
            if (!garde) perdus[j]++;
            if (!pareil) differents[j]++;
        }
        std::printf("%d %s %s %s %s %s %s\n", static_cast<int>(i) + 1,
                    t1[0].c_str(), verdict[0].c_str(), meme[0].c_str(),
                    t1[1].c_str(), verdict[1].c_str(), meme[1].c_str());
    }
    std::printf("SIX PERDUS %d DIFFERENTS %d\n", perdus[0], differents[0]);
    std::printf("NEUF PERDUS %d DIFFERENTS %d\n", perdus[1], differents[1]);
    return 0;
}
