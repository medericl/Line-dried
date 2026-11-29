#pragma once

#include "cgp/cgp.hpp"
#include "../cloth/cloth.hpp"
#include "../constraint/constraint.hpp"

struct simulation_parameters
{
	float dt = 0.002f;
	float mass_total = 0.2f;
	float K = 30.0f;
	float mu = 15.0f;

	struct {
		float magnitude = 10.0f;
		cgp::vec3 direction = { 0,-1,0 };
	} wind;
};

void simulation_compute_force(cloth_structure& cloth, simulation_parameters const& parameters);

void simulation_numerical_integration(cloth_structure& cloth, simulation_parameters const& parameters, float dt);

void simulation_apply_constraints(cloth_structure& cloth, constraint_structure const& constraint);

bool simulation_detect_divergence(cloth_structure const& cloth);
