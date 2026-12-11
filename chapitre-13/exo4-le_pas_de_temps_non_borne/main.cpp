#include <cstdio>
#include <iostream>

int main() {
    long long v = 0;
    long long borne = 0;
    long long remplacement = 0;
    long long t0 = 0;
    long long n = 0;
    if (!(std::cin >> v >> borne >> remplacement >> t0 >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }

    long long precedent = t0;

    long long distSans = 0;
    long long sautSans = 0;
    long long imageSans = 0;

    long long distAvec = 0;
    long long sautAvec = 0;
    long long imageAvec = 0;

    long long remplaces = 0;

    for (long long i = 1; i <= n; ++i) {
        long long t = 0;
        long long p = 0;
        std::cin >> t >> p;

        const long long pas = t - precedent;
        precedent = t;

        // Sans borne : le pas tel quel, même négatif ou énorme.
        const long long depSans = v * pas * p;
        distSans += depSans;
        const long long absSans = depSans < 0 ? -depSans : depSans;
        if (absSans > sautSans) {
            sautSans = absSans;
            imageSans = i;
        }

        // Avec borne : un pas négatif ou plus grand que B est remplacé par D.
        long long pasBorne = pas;
        if (pas < 0 || pas > borne) {
            pasBorne = remplacement;
            ++remplaces;
        }
        const long long depAvec = v * pasBorne * p;
        distAvec += depAvec;
        const long long absAvec = depAvec < 0 ? -depAvec : depAvec;
        if (absAvec > sautAvec) {
            sautAvec = absAvec;
            imageAvec = i;
        }
    }

    std::printf("SANS_BORNE DISTANCE %lld SAUT %lld IMAGE ", distSans, sautSans);
    if (sautSans == 0) {
        std::printf("AUCUNE\n");
    } else {
        std::printf("%lld\n", imageSans);
    }

    std::printf("AVEC_BORNE DISTANCE %lld SAUT %lld IMAGE ", distAvec, sautAvec);
    if (sautAvec == 0) {
        std::printf("AUCUNE\n");
    } else {
        std::printf("%lld\n", imageAvec);
    }

    std::printf("REMPLACES %lld\n", remplaces);
    return 0;
}
