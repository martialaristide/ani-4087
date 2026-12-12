// Le vecteur haut oublie : de quel cote un auditeur entend une source, selon
// l'avant et le haut qu'on lui a donnes. Tout se calcule en entiers.
#include <cstdio>
#include <iostream>

struct Vec {
	long long x;
	long long y;
	long long z;
};

static long long Scalaire(const Vec &a, const Vec &b) {
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produit vectoriel a x b, dans cet ordre.
static Vec Vectoriel(const Vec &a, const Vec &b) {
	return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

static bool EstNul(const Vec &v) {
	return v.x == 0 && v.y == 0 && v.z == 0;
}

int main() {
	long long total = 0;
	if (!(std::cin >> total)) {
		return 0;
	}

	long long incomplets = 0;
	long long lus = 0;

	for (long long i = 1; i <= total; ++i) {
		Vec f, u, s;
		if (!(std::cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z)) {
			break;
		}
		++lus;

		// La droite : avant puis haut, dans cet ordre.
		const Vec r = Vectoriel(f, u);
		const bool droiteNulle = EstNul(r);
		const bool hautNul = EstNul(u);

		// La droite nulle se teste avant de chercher un cote.
		const char *cote = "MILIEU";
		if (droiteNulle) {
			cote = "SANS_DROITE";
		} else {
			const long long R = Scalaire(s, r);
			if (R > 0) {
				cote = "DROITE";
			} else if (R < 0) {
				cote = "GAUCHE";
			}
		}

		const char *haut = "NIVEAU";
		if (hautNul) {
			haut = "INCONNU";
		} else {
			const long long U = Scalaire(s, u);
			if (U > 0) {
				haut = "DESSUS";
			} else if (U < 0) {
				haut = "DESSOUS";
			}
		}

		const long long F = Scalaire(s, f);
		const char *avant = "TRAVERS";
		if (F > 0) {
			avant = "DEVANT";
		} else if (F < 0) {
			avant = "DERRIERE";
		}

		// Un auditeur incomplet compte une seule fois, meme si r et u sont nuls tous les deux.
		if (droiteNulle || hautNul) {
			++incomplets;
		}

		std::printf("%lld %s %s %s\n", i, cote, haut, avant);
	}

	std::printf("INCOMPLETS %lld SUR %lld\n", incomplets, lus);
	return 0;
}
