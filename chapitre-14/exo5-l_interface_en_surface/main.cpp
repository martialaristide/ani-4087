// L'interface en surface : un rayon parti de la main devient une position de
// pointeur, en pixels, sur une interface posee dans le monde.
#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
	long long cx = 0, cy = 0, zp = 0, largeur = 0, hauteur = 0;
	long long px = 0, py = 0;
	long long total = 0;
	if (!(std::cin >> cx >> cy >> zp >> largeur >> hauteur >> px >> py >> total)) {
		return 0;
	}

	long long touches = 0;
	long long lues = 0;

	for (long long i = 1; i <= total; ++i) {
		long long ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
		if (!(std::cin >> ox >> oy >> oz >> dx >> dy >> dz)) {
			break;
		}
		++lues;

		// Les trois refus, dans l'ordre, avant tout calcul.
		if (oz <= zp) {
			std::printf("%lld DOS\n", i);
			continue;
		}
		if (dz == 0) {
			std::printf("%lld PARALLELE\n", i);
			continue;
		}
		if (dz > 0) {
			std::printf("%lld OPPOSE\n", i);
			continue;
		}

		// Le rayon touche le plan en t = (zp - oz) / dz, calcule en nombres a virgule.
		const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
		const double x = static_cast<double>(ox) + t * static_cast<double>(dx);
		const double y = static_cast<double>(oy) + t * static_cast<double>(dy);

		// u : 0 au bord gauche, 1 au bord droit. v : 0 en haut, 1 en bas (y monte, la ligne descend).
		const double w = static_cast<double>(largeur);
		const double h = static_cast<double>(hauteur);
		const double u = (x - (static_cast<double>(cx) - w / 2.0)) / w;
		const double v = ((static_cast<double>(cy) + h / 2.0) - y) / h;

		// Le bord droit et le bord bas sont exclus.
		if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
			std::printf("%lld HORS\n", i);
			continue;
		}

		const long long col = static_cast<long long>(std::floor(u * static_cast<double>(px)));
		const long long lig = static_cast<long long>(std::floor(v * static_cast<double>(py)));
		std::printf("%lld PIXEL %lld %lld\n", i, col, lig);
		++touches;
	}

	std::printf("TOUCHES %lld SUR %lld\n", touches, lues);
	return 0;
}
