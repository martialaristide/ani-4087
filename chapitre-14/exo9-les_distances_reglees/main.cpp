// Les distances reglees : le gain d'une source selon sa distance, pour quatre
// modeles d'attenuation d'un module audio.
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Configuration {
	std::string modele;
	long long min;
	long long max;
	long long chute; // en centiemes : 100 veut dire 1
};

// Ramene un gain entre 0 et 1.
static double Borner(double g) {
	if (g < 0.0) {
		return 0.0;
	}
	if (g > 1.0) {
		return 1.0;
	}
	return g;
}

static double Gain(const Configuration &c, long long dist) {
	// c = r / 100 sans arrondi : division en nombres reels.
	const double chute = static_cast<double>(c.chute) / 100.0;
	const double d = static_cast<double>(dist);
	const double mn = static_cast<double>(c.min);
	const double mx = static_cast<double>(c.max);

	if (c.modele == "INVERSE") {
		// La coupure n'a lieu qu'au-dela de max : a dist = max exactement, le son passe encore.
		if (dist < c.min) {
			return 1.0;
		}
		if (dist > c.max) {
			return 0.0;
		}
		return mn / (mn + chute * (d - mn));
	}
	if (c.modele == "LINEAIRE") {
		// Sous min la formule depasse 1 : on la ramene entre 0 et 1.
		return Borner(1.0 - chute * (d - mn) / (mx - mn));
	}
	if (c.modele == "EXPONENTIEL") {
		// Ce modele ne coupe pas au-dela de max.
		if (dist < c.min) {
			return 1.0;
		}
		return Borner(std::pow(d / mn, -chute));
	}
	// AUCUN
	return 1.0;
}

int main() {
	long long k = 0;
	if (!(std::cin >> k)) {
		return 0;
	}
	std::vector<Configuration> configs;
	for (long long i = 0; i < k; ++i) {
		Configuration c;
		if (!(std::cin >> c.modele >> c.min >> c.max >> c.chute)) {
			break;
		}
		configs.push_back(c);
	}

	long long n = 0;
	if (!(std::cin >> n)) {
		n = 0;
	}
	std::vector<long long> distances;
	for (long long i = 0; i < n; ++i) {
		long long d = 0;
		if (!(std::cin >> d)) {
			break;
		}
		distances.push_back(d);
	}

	for (std::size_t i = 0; i < configs.size(); ++i) {
		long long plusPetit = 0;
		long long plusGrand = 0;
		bool premier = true;
		for (std::size_t j = 0; j < distances.size(); ++j) {
			// Le gain est arrondi au millieme ; l'ecart se calcule sur ces valeurs arrondies.
			const long long milli = static_cast<long long>(std::llround(Gain(configs[i], distances[j]) * 1000.0));
			if (premier || milli < plusPetit) {
				plusPetit = milli;
			}
			if (premier || milli > plusGrand) {
				plusGrand = milli;
			}
			premier = false;
			std::printf("%zu %lld %lld.%03lld\n", i + 1, distances[j], milli / 1000, milli % 1000);
		}
		const long long ecart = premier ? 0 : (plusGrand - plusPetit);
		std::printf("%zu ECART %lld.%03lld\n", i + 1, ecart / 1000, ecart % 1000);
	}
	return 0;
}
