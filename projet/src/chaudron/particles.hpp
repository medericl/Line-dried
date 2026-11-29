#pragma once

#include "cgp/cgp.hpp"

struct particle_billboard
{
	cgp::vec3 p0;
	float t0;
	float phase;

	cgp::vec3 vitesse_vent = { 0,0,0 };
	cgp::vec3 decalage_vent = { 0,0,0 };

	particle_billboard(float creation_time = 0);
	cgp::vec3 evaluate_position(float absolute_time) const;
};

struct particle_feu
{
	cgp::vec3 p0;
	float t0;
	float phase;

	particle_feu(float creation_time = 0);
	cgp::vec3 evaluate_position(float absolute_time) const;
};

struct particle_system_structure
{
	std::vector<particle_billboard> billboards;
	std::vector<particle_feu> feux;

	void remove_old_particles(float current_time);
};
