// L'interface qui fuit : un visiteur essaie de regarder un compteur, d'abord ancre
// au monde, puis ancre a la tete.
#include <cstdio>
#include <iostream>

// Le pas du visiteur : l'ecart divise par 2, tronque vers zero (comme la division
// entiere du C++), et au moins 1 dans le sens de l'ecart s'il n'est pas nul.
static long long Pas(long long ecart) {
	long long pas = ecart / 2;
	if (pas == 0 && ecart != 0) {
		pas = (ecart > 0) ? 1 : -1;
	}
	return pas;
}

static long long ValeurAbsolue(long long v) {
	return (v < 0) ? -v : v;
}

int main() {
	long long depart = 0; // A : ecart de depart du compteur, en degres
	long long tolerance = 0; // T
	long long essais = 0; // K
	if (!(std::cin >> depart >> tolerance >> essais)) {
		return 0;
	}

	// Lacets des deux simulations : jamais ramenes entre 0 et 360.
	long long lacetMonde = 0;
	long long lacetTete = 0;
	long long ecartMonde = depart - lacetMonde; // ancre au monde : A - lacet
	long long ecartTete = depart; // ancre a la tete : toujours A

	long long luMonde = -1; // -1 : jamais lu
	long long luTete = -1;

	for (long long t = 0; t <= essais; ++t) {
		if (t > 0) {
			// Chaque simulation tourne d'un pas tire de l'ecart qu'elle voit,
			// puis on recalcule l'ecart.
			lacetMonde += Pas(ecartMonde);
			lacetTete += Pas(ecartTete);
			ecartMonde = depart - lacetMonde;
			ecartTete = depart;
		}
		std::printf("%lld %lld %lld %lld %lld\n", t, lacetMonde, ecartMonde, lacetTete, ecartTete);

		// La lecture compte au premier essai qui passe, l'essai 0 compris.
		if (luMonde < 0 && ValeurAbsolue(ecartMonde) <= tolerance) {
			luMonde = t;
		}
		if (luTete < 0 && ValeurAbsolue(ecartTete) <= tolerance) {
			luTete = t;
		}
	}

	if (luMonde >= 0) {
		std::printf("MONDE LU %lld\n", luMonde);
	} else {
		std::printf("MONDE JAMAIS\n");
	}
	if (luTete >= 0) {
		std::printf("TETE LU %lld\n", luTete);
	} else {
		std::printf("TETE JAMAIS\n");
	}
	return 0;
}
