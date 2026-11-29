#pragma once

#include "cgp/cgp.hpp"
#include "../cloth/cloth.hpp"

struct position_contraint {
	int ku;
	int kv;
	cgp::vec3 position;
};

struct constraint_structure
{
	float ground_z = 0.0f;

	std::map<size_t, position_contraint> fixed_sample;

	void add_fixed_position(int ku, int kv, cloth_structure const& cloth);
};
