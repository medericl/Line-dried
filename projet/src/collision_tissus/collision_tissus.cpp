#include "collision_tissus.hpp"

#include <unordered_map>

using namespace cgp;

struct element_tissu {
	int tissu;
	int type;
	int ku, kv;
};

static long long cle_case(int ix, int iy, int iz)
{
	long long x = ix + 100000;
	long long y = iy + 100000;
	long long z = iz + 100000;
	return (x * 200003LL + y) * 200003LL + z;
}

static vec3 position_element(std::vector<cloth_structure*> const& tissus, element_tissu const& e)
{
	cloth_structure const& c = *tissus[e.tissu];
	if (e.type == 0)
		return c.position(e.ku, e.kv);
	return 0.25f * (c.position(e.ku, e.kv) + c.position(e.ku + 1, e.kv) + c.position(e.ku, e.kv + 1) + c.position(e.ku + 1, e.kv + 1));
}

static vec3 vitesse_element(std::vector<cloth_structure*> const& tissus, element_tissu const& e)
{
	cloth_structure const& c = *tissus[e.tissu];
	if (e.type == 0)
		return c.velocity(e.ku, e.kv);
	return 0.25f * (c.velocity(e.ku, e.kv) + c.velocity(e.ku + 1, e.kv) + c.velocity(e.ku, e.kv + 1) + c.velocity(e.ku + 1, e.kv + 1));
}

static void deplacer_element(std::vector<cloth_structure*> const& tissus, element_tissu const& e, vec3 const& dp, vec3 const& dv)
{
	cloth_structure& c = *tissus[e.tissu];
	if (e.type == 0) {
		c.position(e.ku, e.kv) += dp;
		c.velocity(e.ku, e.kv) += dv;
		return;
	}
	c.position(e.ku, e.kv) += dp;         c.velocity(e.ku, e.kv) += dv;
	c.position(e.ku + 1, e.kv) += dp;     c.velocity(e.ku + 1, e.kv) += dv;
	c.position(e.ku, e.kv + 1) += dp;     c.velocity(e.ku, e.kv + 1) += dv;
	c.position(e.ku + 1, e.kv + 1) += dp; c.velocity(e.ku + 1, e.kv + 1) += dv;
}

void collision_entre_tissus(std::vector<cloth_structure*> const& tissus, float distance_min)
{
	std::vector<element_tissu> elements;
	for (int t = 0; t < (int)tissus.size(); ++t) {
		int const N = tissus[t]->N_samples();
		for (int ku = 0; ku < N; ++ku)
			for (int kv = 0; kv < N; ++kv)
				elements.push_back({ t, 0, ku, kv });
		for (int ku = 0; ku < N - 1; ++ku)
			for (int kv = 0; kv < N - 1; ++kv)
				elements.push_back({ t, 1, ku, kv });
	}

	std::unordered_map<long long, std::vector<int>> grille;
	std::vector<vec3> positions(elements.size());
	for (int i = 0; i < (int)elements.size(); ++i) {
		positions[i] = position_element(tissus, elements[i]);
		int ix = (int)std::floor(positions[i].x / distance_min);
		int iy = (int)std::floor(positions[i].y / distance_min);
		int iz = (int)std::floor(positions[i].z / distance_min);
		grille[cle_case(ix, iy, iz)].push_back(i);
	}

	for (int i = 0; i < (int)elements.size(); ++i) {
		element_tissu const& a = elements[i];
		if (a.type != 0)
			continue;

		vec3 const pa0 = positions[i];
		int ix = (int)std::floor(pa0.x / distance_min);
		int iy = (int)std::floor(pa0.y / distance_min);
		int iz = (int)std::floor(pa0.z / distance_min);

		for (int dx = -1; dx <= 1; ++dx) {
		for (int dy = -1; dy <= 1; ++dy) {
		for (int dz = -1; dz <= 1; ++dz) {
			auto it = grille.find(cle_case(ix + dx, iy + dy, iz + dz));
			if (it == grille.end())
				continue;

			std::vector<int> const& voisins = it->second;
			for (size_t k = 0; k < voisins.size(); ++k) {
				element_tissu const& b = elements[voisins[k]];
				if (b.tissu == a.tissu)
					continue;
				if (b.type == 0 && b.tissu < a.tissu)
					continue;

				vec3 const pa = position_element(tissus, a);
				vec3 const pb = position_element(tissus, b);
				vec3 const d = pa - pb;
				float const dist = norm(d);
				if (dist >= distance_min || dist < 1e-6f)
					continue;

				vec3 const n = d / dist;
				float const correction = 0.5f * (distance_min - dist);

				vec3 dv = { 0,0,0 };
				float const vn = dot(vitesse_element(tissus, a) - vitesse_element(tissus, b), n);
				if (vn < 0.0f)
					dv = -0.5f * vn * n;

				deplacer_element(tissus, a, correction * n, dv);
				deplacer_element(tissus, b, -correction * n, -dv);
			}
		}
		}
		}
	}
}
