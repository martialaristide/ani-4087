// Le mur qui etouffe : combien de rayons un mur coupe entre un auditeur et une
// source, avec un rayon puis avec trois, et ce que cela fait au volume et aux
// aigus. Vu de dessus, en centimetres, tout en entiers.
#include <cstdio>
#include <iostream>
#include <vector>

struct Point {
	long long x;
	long long z;
};

struct Mur {
	Point a;
	Point b;
};

// Signe du produit vectoriel (b - a) x (c - a) : 1, -1 ou 0 (points alignes).
static int Orientation(const Point &a, const Point &b, const Point &c) {
	const long long v = (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
	if (v > 0) {
		return 1;
	}
	if (v < 0) {
		return -1;
	}
	return 0;
}

static long long Min(long long a, long long b) {
	return (a < b) ? a : b;
}

static long long Max(long long a, long long b) {
	return (a > b) ? a : b;
}

// Le point c, deja aligne avec a et b, est-il sur le segment [a, b], bouts compris ?
static bool SurSegment(const Point &a, const Point &b, const Point &c) {
	return Min(a.x, b.x) <= c.x && c.x <= Max(a.x, b.x) && Min(a.z, b.z) <= c.z && c.z <= Max(a.z, b.z);
}

// Les segments [p1, p2] et [q1, q2] se coupent-ils ou se touchent-ils, meme par un bout ?
static bool Touche(const Point &p1, const Point &p2, const Point &q1, const Point &q2) {
	const int o1 = Orientation(p1, p2, q1);
	const int o2 = Orientation(p1, p2, q2);
	const int o3 = Orientation(q1, q2, p1);
	const int o4 = Orientation(q1, q2, p2);

	if (o1 != o2 && o3 != o4) {
		return true;
	}
	// Cas des points alignes : on teste si un bout tombe sur l'autre segment.
	if (o1 == 0 && SurSegment(p1, p2, q1)) {
		return true;
	}
	if (o2 == 0 && SurSegment(p1, p2, q2)) {
		return true;
	}
	if (o3 == 0 && SurSegment(q1, q2, p1)) {
		return true;
	}
	if (o4 == 0 && SurSegment(q1, q2, p2)) {
		return true;
	}
	return false;
}

// Un rayon est bloque s'il coupe ou touche au moins un mur.
static bool Bloque(const std::vector<Mur> &murs, const Point &depart, const Point &cible) {
	for (std::size_t i = 0; i < murs.size(); ++i) {
		if (Touche(depart, cible, murs[i].a, murs[i].b)) {
			return true;
		}
	}
	return false;
}

static long long Absolue(long long v) {
	return (v < 0) ? -v : v;
}

int main() {
	long long e = 0;
	Point source;
	if (!(std::cin >> e >> source.x >> source.z)) {
		return 0;
	}

	long long nbMurs = 0;
	if (!(std::cin >> nbMurs)) {
		return 0;
	}
	std::vector<Mur> murs;
	for (long long i = 0; i < nbMurs; ++i) {
		Mur m;
		if (!(std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z)) {
			break;
		}
		murs.push_back(m);
	}

	long long n = 0;
	if (!(std::cin >> n)) {
		n = 0;
	}

	// Les trois cibles : la source, puis (sx + e, sz), puis (sx, sz + e).
	const Point cibles[3] = {source, {source.x + e, source.z}, {source.x, source.z + e}};

	long long dernierV1 = 0;
	long long dernierV3 = 0;
	long long saut1 = 0;
	long long saut3 = 0;

	for (long long i = 1; i <= n; ++i) {
		Point auditeur;
		if (!(std::cin >> auditeur.x >> auditeur.z)) {
			break;
		}

		bool bloque[3];
		long long b3 = 0;
		for (int r = 0; r < 3; ++r) {
			bloque[r] = Bloque(murs, auditeur, cibles[r]);
			if (bloque[r]) {
				++b3;
			}
		}
		const long long b1 = bloque[0] ? 1 : 0;

		// A un rayon : v1 = 1000 - 700 b1 et c1 = 1000 - 900 b1.
		const long long v1 = 1000 - 700 * b1;
		const long long c1 = 1000 - 900 * b1;
		// A trois rayons : v3 = 1000 - 700 b3 / 3 arrondi au plus proche, c3 = 1000 - 300 b3.
		const long long v3 = 1000 - (1400 * b3 + 3) / 6;
		const long long c3 = 1000 - 300 * b3;

		if (i > 1) {
			const long long d1 = Absolue(v1 - dernierV1);
			const long long d3 = Absolue(v3 - dernierV3);
			if (d1 > saut1) {
				saut1 = d1;
			}
			if (d3 > saut3) {
				saut3 = d3;
			}
		}
		dernierV1 = v1;
		dernierV3 = v3;

		std::printf("%lld UN %lld %lld %lld TROIS %lld %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
	}

	std::printf("SAUT_MAX UN %lld TROIS %lld\n", saut1, saut3);
	return 0;
}
