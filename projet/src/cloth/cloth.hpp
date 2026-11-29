#pragma once

#include "cgp/cgp.hpp"
#include "../environment.hpp"

struct cloth_structure
{
	cgp::grid_2D<cgp::vec3> position;
	cgp::grid_2D<cgp::vec3> velocity;
	cgp::grid_2D<cgp::vec3> force;
	cgp::grid_2D<cgp::vec3> normal;

	cgp::numarray<cgp::uint3> triangle_connectivity;

	float size_ku = 1.0f;
	float size_kv = 1.0f;

	void initialize(int N_samples_edge, cgp::vec3 const& top_left, float size_arg);
	void initialize_a_plat(int N_samples_edge, cgp::vec3 const& top_left, float longueur_x, float largeur_y);
	void initialize_a_plat_y(int N_samples_edge, cgp::vec3 const& top_left, float longueur_y, float largeur_x);
	void initialize_drap(int N_samples_edge, cgp::vec3 const& coin, cgp::vec3 const& vers_autre_fil, cgp::vec3 const& le_long_du_fil, float longueur_tissu);
	void update_normal();
	int N_samples() const;
};

struct cloth_structure_drawable
{
	cgp::mesh_drawable drawable;

	void initialize(int N_sample_edge);
	void update(cloth_structure const& cloth);
};

void draw(cloth_structure_drawable const& cloth_drawable, environment_generic_structure const& environment);
