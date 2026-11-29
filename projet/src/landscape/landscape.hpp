#pragma once

#include "cgp/cgp.hpp"
#include "../environment.hpp"

float terrainHeight(float px, float pz);

struct landscape_structure
{
	float height_offset = 1.2f;

	int terrain_resolution = 100;
	float terrain_size = 100.0f;

	int grass_count = 15000;
	float grass_spread = 10.0f;
	float grass_spread_loin = 35.0f;
	float grass_part_loin = 0.5f;

	float grass_taille = 3.659f;
	float grass_debut_fondu = 15.0f;
	float grass_fin_fondu = 40.0f;

	float zone_sans_herbe = 0.0f;
	float zone_plancher = 0.0f;

	float force_vent = 1.0f;
	cgp::vec2 direction_vent = { 0,-1 };

	cgp::mesh_drawable terrain;
	cgp::mesh_drawable grass;

	cgp::opengl_shader_structure shader_terrain;
	cgp::opengl_shader_structure shader_grass;

	void initialize();
	void draw(environment_structure const& environment, cgp::vec3 const& camera_position, float time);
};
