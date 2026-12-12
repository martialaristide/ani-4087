// L'auditeur qui suit : ce qu'entendent les deux oreilles quand la tete tourne
// devant une source immobile.
#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
	const double PI = std::acos(-1.0);

	long long hx = 0, hy = 0, hz = 0, sx = 0, sy = 0, sz = 0;
	if (!(std::cin >> hx >> hy >> hz >> sx >> sy >> sz)) {
		return 0;
	}
	std::string mode;
	long long total = 0;
	if (!(std::cin >> mode >> total)) {
		return 0;
	}
	const bool figee = (mode == "FIGEE");

	std::vector<long long> lacets;
	for (long long i = 0; i < total; ++i) {
		long long l = 0;
		if (!(std::cin >> l)) {
			break;
		}
		lacets.push_back(l);
	}

	// Le vecteur de la tete a la source, en metres (les positions sont en centimetres).
	const double vx = static_cast<double>(sx - hx) / 100.0;
	const double vy = static_cast<double>(sy - hy) / 100.0;
	const double vz = static_cast<double>(sz - hz) / 100.0;
	const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
	const bool memePosition = (sx == hx && sy == hy && sz == hz);

	// Plancher d'un metre : au plus 1 d'attenuation, pour proteger l'oreille.
	const double att = (dist > 1.0) ? 1.0 / dist : 1.0;

	std::set<std::pair<long long, long long>> couples; // les couples g d, sur les valeurs arrondies

	for (std::size_t i = 0; i < lacets.size(); ++i) {
		// En mode FIGEE, l'auditeur garde le premier lacet ; la ligne affiche le lacet lu.
		const long long lacetLu = lacets[i];
		const long long lacetEcoute = figee ? lacets[0] : lacetLu;

		double g = 1.0;
		double d = 1.0;
		if (!memePosition) {
			// Les lacets sont en degres : conversion en radians pour cos et sin.
			const double rad = static_cast<double>(lacetEcoute) * PI / 180.0;
			double c = (vx * std::cos(rad) - vz * std::sin(rad)) / dist;
			if (c > 1.0) {
				c = 1.0;
			}
			if (c < -1.0) {
				c = -1.0;
			}
			g = att * (1.0 - c) / 2.0;
			d = att * (1.0 + c) / 2.0;
		}

		const char *cote = "INCERTAIN";
		if (d > 1.3 * g) {
			cote = "DROITE";
		} else if (g > 1.3 * d) {
			cote = "GAUCHE";
		}

		// Arrondi au millieme : le compte des couples se fait sur ces valeurs arrondies.
		const long long gMilli = static_cast<long long>(std::llround(g * 1000.0));
		const long long dMilli = static_cast<long long>(std::llround(d * 1000.0));
		couples.insert(std::make_pair(gMilli, dMilli));

		std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lacetLu, gMilli / 1000, gMilli % 1000, dMilli / 1000, dMilli % 1000, cote);
	}

	std::printf("DIFFERENTES %zu\n", couples.size());
	return 0;
}
