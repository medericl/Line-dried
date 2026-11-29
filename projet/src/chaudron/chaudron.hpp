#pragma once

#include "cgp/cgp.hpp"
#include "../environment.hpp"
#include "particles.hpp"

struct chaudron_structure
{
	cgp::vec3 position = { 0,0,0 };
	float echelle = 0.4f;
	cgp::affine_rts placement;
	cgp::mat4 placement_matrix;

	cgp::mesh_drawable cooking_pot;
	cgp::mesh_drawable spoon;
	cgp::mesh_drawable liquid_surface;
	cgp::mesh_drawable billboard;
	cgp::mesh_drawable flamme;
	cgp::mesh_drawable buche;

	particle_system_structure particle_system;
	cgp::timer_event_periodic timer_billboard;
	cgp::timer_event_periodic timer_feu;
	cgp::timer_basic timer;

	float fumee_periode_min = 0.02f;
	float fumee_periode_max = 0.15f;

	float fumee_temps_reaction = 0.6f;

	void initialize(cgp::vec3 const& position_sol);
	void update(cgp::vec3 const& vent_scene, float dt);
	void draw_objets(environment_structure const& environment);
	void draw_fumee(environment_structure const& environment, cgp::rotation_transform const& camera_orientation, cgp::vec3 const& couleur_lumiere);
	void draw_feu(environment_structure const& environment, cgp::rotation_transform const& camera_orientation);
};
