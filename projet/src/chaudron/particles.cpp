#include "particles.hpp"

using namespace cgp;
particle_billboard::particle_billboard(float creation_time)
{
	t0 = creation_time;

	float const theta = rand_uniform(0.0f, 2 * Pi);
	float const r = std::sqrt(rand_uniform(0.0f, 0.6f * 0.6f));
	p0 = { r * std::cos(theta), 0.1f, r * std::sin(theta) };

	phase = rand_uniform(0.0f, 2 * Pi);
}

vec3 particle_billboard::evaluate_position(float absolute_time) const
{
	float t = absolute_time - t0;

	float y = 0.9f * t;

	vec3 dehors = { p0.x, 0.0f, p0.z };
	float const longueur = norm(dehors);
	if (longueur > 0.001f)
		dehors = dehors / longueur;
	else
		dehors = { 0,0,0 };
	float const ecartement = 0.15f * t;

	float x_tourbillon = 0.1f * std::sin(2.0f * t + phase) * t;
	float z_tourbillon = 0.1f * std::cos(2.0f * t + phase) * t;

	return p0 + vec3(0, y, 0) + ecartement * dehors + vec3(x_tourbillon, 0, z_tourbillon);
}

particle_feu::particle_feu(float creation_time)
{
	t0 = creation_time;

	float const theta = rand_uniform(0.0f, 2 * Pi);
	float const r = std::sqrt(rand_uniform(0.0f, 0.45f * 0.45f));
	p0 = { r * std::cos(theta), -1.2f, r * std::sin(theta) };

	phase = rand_uniform(0.0f, 2 * Pi);
}

vec3 particle_feu::evaluate_position(float absolute_time) const
{
	float t = absolute_time - t0;

	float y = 1.1f * t;
	float x = 0.06f * std::sin(15.0f * t + phase);
	float z = 0.06f * std::cos(13.0f * t + phase);

	float resserrement = 1.0f - 0.8f * t;
	if (resserrement < 0.2f)
		resserrement = 0.2f;

	return vec3(p0.x * resserrement + x, p0.y + y, p0.z * resserrement + z);
}

template <typename T>
static void remove_old_element(std::vector<T>& container, float current_time, float max_time)
{
	for (auto it = container.begin(); it != container.end();)
	{
		if (current_time - it->t0 > max_time)
			it = container.erase(it);

		if (it != container.end())
			++it;
	}
}

void particle_system_structure::remove_old_particles(float t)
{
	remove_old_element(billboards, t, 3.0f);
	remove_old_element(feux, t, 0.8f);
}
