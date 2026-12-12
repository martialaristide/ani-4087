// Le decalage oublie : un visiteur se deplace au manche (on ajoute un decalage au
// monde, la camera ne bouge pas). On compare ce qu'entend l'auditeur qui recoit ce
// decalage (AVEC) a celui qui ne le recoit pas (SANS). Vu de dessus, en millimetres.
#include <cstdio>
#include <iostream>

// Racine carree entiere, arrondie vers le bas, sans nombres a virgule.
static long long RacineEntiere(long long n) {
	if (n <= 0) {
		return 0;
	}
	long long bas = 0;
	long long haut = 3037000499LL; // plus grande valeur dont le carre tient dans un long long
	while (bas < haut) {
		const long long milieu = bas + (haut - bas + 1) / 2;
		if (milieu * milieu <= n) {
			bas = milieu;
		} else {
			haut = milieu - 1;
		}
	}
	return bas;
}

// Le reste positif de la division par 4.
static int Quarts(long long k) {
	long long reste = k % 4;
	if (reste < 0) {
		reste += 4;
	}
	return static_cast<int>(reste);
}

struct Ecoute {
	long long distance;
	const char *cote;
};

// Ce qu'entend un auditeur place en (ax, az), la tete ayant le lacet k (en quarts de tour).
static Ecoute Ecouter(long long ax, long long az, long long sx, long long sz, int k) {
	const long long vx = sx - ax; // de l'auditeur vers la source
	const long long vz = sz - az;
	// La droite de la tete : (1,0), (0,-1), (-1,0), (0,1) pour k = 0, 1, 2, 3.
	static const long long droiteX[4] = {1, 0, -1, 0};
	static const long long droiteZ[4] = {0, -1, 0, 1};
	const long long R = vx * droiteX[k] + vz * droiteZ[k];
	Ecoute e;
	e.distance = RacineEntiere(vx * vx + vz * vz);
	e.cote = (R > 0) ? "DROITE" : ((R < 0) ? "GAUCHE" : "AXE");
	return e;
}

int main() {
	long long sx = 0, sz = 0, total = 0;
	if (!(std::cin >> sx >> sz >> total)) {
		return 0;
	}

	long long decalX = 0; // le decalage de monde, nul au depart
	long long decalZ = 0;
	long long ecartMax = 0;

	for (long long t = 1; t <= total; ++t) {
		long long hx = 0, hz = 0, lacet = 0, mx = 0, mz = 0;
		if (!(std::cin >> hx >> hz >> lacet >> mx >> mz)) {
			break;
		}

		// Le deplacement demande s'ajoute au decalage avant tout autre calcul.
		decalX += mx;
		decalZ += mz;

		const int k = Quarts(lacet);
		// AVEC : la position de la tete PLUS le decalage. SANS : la tete seule (l'oubli).
		const Ecoute avec = Ecouter(hx + decalX, hz + decalZ, sx, sz, k);
		const Ecoute sans = Ecouter(hx, hz, sx, sz, k);

		long long ecart = avec.distance - sans.distance;
		if (ecart < 0) {
			ecart = -ecart;
		}
		if (ecart > ecartMax) {
			ecartMax = ecart;
		}

		std::printf("%lld AVEC %lld %s SANS %lld %s\n", t, avec.distance, avec.cote, sans.distance, sans.cote);
	}

	std::printf("ECART_MAX %lld\n", ecartMax);
	return 0;
}
