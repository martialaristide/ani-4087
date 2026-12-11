// Les quatre ancrages : ou se trouve un panneau ancre au monde, au corps, a la main
// ou a la tete, image par image, et est-il dans la vue ? Tout est vu de dessus,
// en millimetres ; les lacets se comptent en quarts de tour.
#include <cstdio>
#include <iostream>

struct Point {
	long long x;
	long long z;
};

// Ramene un lacet entre 0 et 3 par le reste positif de sa division par 4.
static int Quarts(long long lacet) {
	long long reste = lacet % 4;
	if (reste < 0) {
		reste += 4;
	}
	return static_cast<int>(reste);
}

// Un decalage local (a, b) tourne de k quarts de tour :
// (a, b), (b, -a), (-a, -b), (-b, a) pour k = 0, 1, 2, 3.
static Point Tourner(Point d, int k) {
	switch (k) {
	case 1:
		return {d.z, -d.x};
	case 2:
		return {-d.x, -d.z};
	case 3:
		return {-d.z, d.x};
	default:
		return d;
	}
}

static Point Plus(Point a, Point b) {
	return {a.x + b.x, a.z + b.z};
}

static long long Scalaire(Point a, Point b) {
	return a.x * b.x + a.z * b.z;
}

// Avant de la tete : (0,-1), (-1,0), (0,1), (1,0) pour un lacet de 0, 1, 2, 3.
static Point Avant(int k) {
	static const Point t[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
	return t[k];
}

// Droite de la tete : (1,0), (0,-1), (-1,0), (0,1).
static Point Droite(int k) {
	static const Point t[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
	return t[k];
}

// VU si F > 0 et si |G| <= F, F et G etant les produits scalaires du vecteur
// tete -> panneau avec l'avant et avec la droite de la tete.
static bool Vu(Point tete, int lacetTete, Point panneau) {
	const Point v = {panneau.x - tete.x, panneau.z - tete.z};
	const long long f = Scalaire(v, Avant(lacetTete));
	const long long g = Scalaire(v, Droite(lacetTete));
	const long long gAbs = (g < 0) ? -g : g;
	return f > 0 && gAbs <= f;
}

int main() {
	Point monde, decalCorps, decalTete, decalMain;
	if (!(std::cin >> monde.x >> monde.z >> decalCorps.x >> decalCorps.z >> decalTete.x >> decalTete.z >> decalMain.x >> decalMain.z)) {
		return 0;
	}
	long long n = 0;
	if (!(std::cin >> n)) {
		return 0;
	}

	long long vusMonde = 0, vusCorps = 0, vusMain = 0, vusTete = 0;

	for (long long t = 1; t <= n; ++t) {
		Point tete, main;
		long long lacetTeteBrut = 0, lacetMainBrut = 0;
		if (!(std::cin >> tete.x >> tete.z >> lacetTeteBrut >> main.x >> main.z >> lacetMainBrut)) {
			break;
		}
		const int lacetTete = Quarts(lacetTeteBrut);
		const int lacetMain = Quarts(lacetMainBrut);

		// Monde : reste en place. Corps : suit la position de la tete, jamais son lacet.
		// Main : position de la main + decalage tourne du lacet de la main.
		// Tete : position de la tete + decalage tourne du lacet de la tete.
		const Point pMonde = monde;
		const Point pCorps = Plus(tete, decalCorps);
		const Point pMain = Plus(main, Tourner(decalMain, lacetMain));
		const Point pTete = Plus(tete, Tourner(decalTete, lacetTete));

		const bool vMonde = Vu(tete, lacetTete, pMonde);
		const bool vCorps = Vu(tete, lacetTete, pCorps);
		const bool vMain = Vu(tete, lacetTete, pMain);
		const bool vTete = Vu(tete, lacetTete, pTete);

		std::printf("%lld MONDE %lld %lld %s\n", t, pMonde.x, pMonde.z, vMonde ? "VU" : "HORS");
		std::printf("%lld CORPS %lld %lld %s\n", t, pCorps.x, pCorps.z, vCorps ? "VU" : "HORS");
		std::printf("%lld MAIN %lld %lld %s\n", t, pMain.x, pMain.z, vMain ? "VU" : "HORS");
		std::printf("%lld TETE %lld %lld %s\n", t, pTete.x, pTete.z, vTete ? "VU" : "HORS");

		vusMonde += vMonde ? 1 : 0;
		vusCorps += vCorps ? 1 : 0;
		vusMain += vMain ? 1 : 0;
		vusTete += vTete ? 1 : 0;
	}

	std::printf("VU MONDE %lld CORPS %lld MAIN %lld TETE %lld\n", vusMonde, vusCorps, vusMain, vusTete);
	return 0;
}
