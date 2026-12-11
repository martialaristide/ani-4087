// Le panneau ancre au monde : un visiteur se deplace autour d'un panneau fixe,
// on dit d'ou il se lit et quelle hauteur de lettre se lit de partout.
#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
	const double PI = std::acos(-1.0);
	const double RAD_EN_DEG = 180.0 / PI;

	long long pixelsLargeur = 0;
	long long champDegres = 0;
	long long px = 0, pz = 0, nx = 0, nz = 0, h = 0;
	long long total = 0;
	if (!(std::cin >> pixelsLargeur >> champDegres >> px >> pz >> nx >> nz >> h >> total)) {
		return 0;
	}

	const double densite = static_cast<double>(pixelsLargeur) / static_cast<double>(champDegres);

	long long lisibles = 0;
	long long plusGrandCarre = -1; // carre de la plus grande distance retenue, en entiers
	long long lues = 0;

	for (long long i = 1; i <= total; ++i) {
		long long x = 0, z = 0;
		if (!(std::cin >> x >> z)) {
			break;
		}
		++lues;

		const long long vx = x - px;
		const long long vz = z - pz;

		// Le dos du panneau, ou son plan : produit scalaire negatif ou nul.
		if (vx * nx + vz * nz <= 0) {
			std::printf("%lld DOS\n", i);
			continue;
		}

		// Comparaison des carres, en entiers : 500 mm pile n'est pas trop pres.
		const long long carre = vx * vx + vz * vz;
		const double d = std::sqrt(static_cast<double>(carre));
		const long long dArrondie = static_cast<long long>(std::llround(d));
		if (carre < 250000) {
			std::printf("%lld %lld TROP_PRES\n", i, dArrondie);
			continue;
		}

		// Cette position compte pour la hauteur minimale, lisible ou non.
		if (carre > plusGrandCarre) {
			plusGrandCarre = carre;
		}

		const double angle = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * RAD_EN_DEG;
		const double pixels = angle * densite;

		const char *verdict = "LISIBLE";
		if (pixels < 12.0) {
			verdict = "ILLISIBLE";
		} else if (pixels < 20.0) {
			verdict = "PENIBLE";
		} else {
			++lisibles;
		}
		std::printf("%lld %lld %.1f %s\n", i, dArrondie, pixels, verdict);
	}

	std::printf("LISIBLE %lld SUR %lld\n", lisibles, lues);

	if (plusGrandCarre < 0) {
		std::printf("HAUTEUR_MIN AUCUNE\n");
	} else {
		const double dMax = std::sqrt(static_cast<double>(plusGrandCarre));
		const double angleMin = 20.0 / densite; // en degres
		const double minimale = 2.0 * dMax * std::tan((angleMin / RAD_EN_DEG) / 2.0);
		std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(minimale)));
	}
	return 0;
}
