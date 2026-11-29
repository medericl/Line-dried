#include "simulation.hpp"

using namespace cgp;

vec3 spring_force(vec3 const& pi, vec3 const& pj, float L0, float K)
{
	vec3 const u = pi - pj;
	float const L = norm(u);
	if (L < 1e-6f)
		return { 0,0,0 };
	return -K * (L - L0) * u / L;
}

void simulation_compute_force(cloth_structure& cloth, simulation_parameters const& parameters)
{
	grid_2D<vec3>& force = cloth.force;

	grid_2D<vec3> const& position = cloth.position;
	grid_2D<vec3> const& velocity = cloth.velocity;
	grid_2D<vec3> const& normal = cloth.normal;

	size_t const N_total = cloth.position.size();
	size_t const N = cloth.N_samples();

	float const K = parameters.K;
	float const m = parameters.mass_total / N_total;
	float const mu = parameters.mu;
	float const L0_ku = cloth.size_ku / (N - 1.0f);
	float const L0_kv = cloth.size_kv / (N - 1.0f);
	const vec3 g = { 0,0,-9.81f };
	for (int ku = 0; ku < N; ++ku)
		for (int kv = 0; kv < N; ++kv)
			force(ku, kv) = m * g;

	for (int ku = 0; ku < N; ++ku)
		for (int kv = 0; kv < N; ++kv)
			force(ku, kv) += -mu * m * velocity(ku, kv);

	for (int ku = 0; ku < N; ++ku) {
		for (int kv = 0; kv < N; ++kv) {
			vec3 const& p = position(ku, kv);

			if (ku + 1 < N)
				force(ku, kv) += spring_force(p, position(ku + 1, kv), L0_ku, K);
			if (ku - 1 >= 0)
				force(ku, kv) += spring_force(p, position(ku - 1, kv), L0_ku, K);
			if (kv + 1 < N)
				force(ku, kv) += spring_force(p, position(ku, kv + 1), L0_kv, K);
			if (kv - 1 >= 0)
				force(ku, kv) += spring_force(p, position(ku, kv - 1), L0_kv, K);

			float const L0_diag = std::sqrt(L0_ku * L0_ku + L0_kv * L0_kv);
			if (ku + 1 < N && kv + 1 < N)
				force(ku, kv) += spring_force(p, position(ku + 1, kv + 1), L0_diag, K);
			if (ku + 1 < N && kv - 1 >= 0)
				force(ku, kv) += spring_force(p, position(ku + 1, kv - 1), L0_diag, K);
			if (ku - 1 >= 0 && kv + 1 < N)
				force(ku, kv) += spring_force(p, position(ku - 1, kv + 1), L0_diag, K);
			if (ku - 1 >= 0 && kv - 1 >= 0)
				force(ku, kv) += spring_force(p, position(ku - 1, kv - 1), L0_diag, K);

			float const L0_bend_ku = 2.0f * L0_ku;
			float const L0_bend_kv = 2.0f * L0_kv;
			if (ku + 2 < N)
				force(ku, kv) += spring_force(p, position(ku + 2, kv), L0_bend_ku, K);
			if (ku - 2 >= 0)
				force(ku, kv) += spring_force(p, position(ku - 2, kv), L0_bend_ku, K);
			if (kv + 2 < N)
				force(ku, kv) += spring_force(p, position(ku, kv + 2), L0_bend_kv, K);
			if (kv - 2 >= 0)
				force(ku, kv) += spring_force(p, position(ku, kv - 2), L0_bend_kv, K);
		}
	}

	float const wind_magnitude = parameters.wind.magnitude;
	if (wind_magnitude > 0.0f && norm(parameters.wind.direction) > 1e-6f) {
		vec3 const wind_dir = normalize(parameters.wind.direction);
		float const area = L0_ku * L0_kv;
		for (int ku = 0; ku < N; ++ku) {
			for (int kv = 0; kv < N; ++kv) {
				vec3 const& n = normal(ku, kv);
				float const d = dot(n, wind_dir);
				force(ku, kv) += wind_magnitude * area * d * n;
			}
		}
	}
}

void simulation_numerical_integration(cloth_structure& cloth, simulation_parameters const& parameters, float dt)
{
	int const N = cloth.N_samples();
	int const N_total = cloth.position.size();
	float const m = parameters.mass_total/ static_cast<float>(N_total);
	for (int ku = 0; ku < N; ++ku) {
		for (int kv = 0; kv < N; ++kv) {
			vec3& v = cloth.velocity(ku, kv);
			vec3& p = cloth.position(ku, kv);
			vec3 const& f = cloth.force(ku, kv);

			v = v + dt * f / m;
			p = p + dt * v;
		}
	}
}

void simulation_apply_constraints(cloth_structure& cloth, constraint_structure const& constraint)
{
	for (auto const& it : constraint.fixed_sample) {
		position_contraint c = it.second;
		cloth.position(c.ku, c.kv) = c.position;
	}

	int const N = cloth.N_samples();

	float const epsilon = 0.005f;

	float const ground_z = constraint.ground_z;
	for (int ku = 0; ku < N; ++ku) {
		for (int kv = 0; kv < N; ++kv) {
			vec3& p = cloth.position(ku, kv);
			vec3& v = cloth.velocity(ku, kv);

			if (p.z < ground_z + epsilon) {
				p.z = ground_z + epsilon;
				if (v.z < 0.0f)
					v.z = 0.0f;
				v.x = 0.9f * v.x;
				v.y = 0.9f * v.y;
			}
		}
	}
}

bool simulation_detect_divergence(cloth_structure const& cloth)
{
	bool simulation_diverged = false;
	const size_t N = cloth.position.size();
	for (size_t k = 0; simulation_diverged == false && k < N; ++k)
	{
		const float f = norm(cloth.force.data[k]);
		const vec3& p = cloth.position.data[k];

		if (std::isnan(f))
		{
			std::cout << "\n **** NaN detected in forces" << std::endl;
			simulation_diverged = true;
		}

		if (f > 600.0f)
		{
			std::cout << "\n **** Warning : Strong force magnitude detected " << f << " at vertex " << k << " ****" << std::endl;
			simulation_diverged = true;
		}

		if (std::isnan(p.x) || std::isnan(p.y) || std::isnan(p.z))
		{
			std::cout << "\n **** NaN detected in positions" << std::endl;
			simulation_diverged = true;
		}
	}

	return simulation_diverged;
}
