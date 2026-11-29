#pragma once

#include "cgp/cgp.hpp"
#include "../environment.hpp"

struct jour_nuit_structure
{
	bool actif = true;
	float heure = 0.15f;
	float duree_jour = 60.0f;
	float debut_nuit = 0.65f;

	float hauteur_soleil = 1.0f;
	cgp::vec3 couleur_ciel;
	cgp::vec3 couleur_lumiere;
	cgp::vec3 direction_soleil;

	cgp::mesh_drawable soleil;
	float distance_astres = 90.0f;

	cgp::opengl_shader_structure shader_teinte;
	GLuint vao = 0;

	void initialize();
	void update(float dt);
	void appliquer_teinte();
	void draw_astres(environment_structure const& environment, cgp::vec3 const& camera_position);
	void display_gui();
};
