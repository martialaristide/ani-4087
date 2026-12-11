// La table des tailles : pour des lettres posees a diverses distances, combien de
// pixels de casque chacune couvre, et peut-on la lire.
#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
	const double PI = std::acos(-1.0);
	const double RAD_EN_DEG = 180.0 / PI;

	long long pixelsLargeur = 0;
	long long champDegres = 0;
	long long nombre = 0;
	if (!(std::cin >> pixelsLargeur >> champDegres >> nombre)) {
		return 0;
	}

	// Densite du casque en pixels par degre, sans arrondi : division en nombres reels.
	const double densite = static_cast<double>(pixelsLargeur) / static_cast<double>(champDegres);

	long long lisibles = 0;
	long long lues = 0;
	for (long long i = 0; i < nombre; ++i) {
		long long h = 0;
		long long d = 0;
		if (!(std::cin >> h >> d)) {
			break;
		}
		++lues;

		// Angle couvert par la lettre, converti en degres avant de multiplier par la densite.
		const double angle = 2.0 * std::atan(static_cast<double>(h) / (2.0 * static_cast<double>(d))) * RAD_EN_DEG;
		const double pixels = angle * densite;

		// Le verdict se juge sur la valeur non arrondie.
		const char *verdict = "LISIBLE";
		if (pixels < 12.0) {
			verdict = "ILLISIBLE";
		} else if (pixels < 20.0) {
			verdict = "PENIBLE";
		} else {
			++lisibles;
		}

		// Hauteur minimale : celle qui couvre exactement 20 pixels, arrondie vers le haut.
		const double angleMin = 20.0 / densite; // en degres
		const double minimale = 2.0 * static_cast<double>(d) * std::tan((angleMin / RAD_EN_DEG) / 2.0);
		const long long minimaleEntiere = static_cast<long long>(std::ceil(minimale));

		std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict, minimaleEntiere);
	}

	std::printf("LISIBLES %lld SUR %lld\n", lisibles, lues);
	return 0;
}
