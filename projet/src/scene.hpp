#pragma once

#include "cgp/cgp.hpp"
#include "environment.hpp"

#include "cloth/cloth.hpp"
#include "simulation/simulation.hpp"
#include "landscape/landscape.hpp"
#include "chaudron/chaudron.hpp"
#include "jour_nuit/jour_nuit.hpp"
#include "collision_tissus/collision_tissus.hpp"

using cgp::mesh_drawable;

struct gui_parameters {
	int N_sample_edge = 15;
};

struct vetement_structure {
	cloth_structure cloth;
	cloth_structure_drawable cloth_drawable;
	constraint_structure constraint;

	cgp::vec3 color;
	float size;
	float x_start;
	float y_line = 0;

	bool tissu_de_base = false;
	float longueur = 1.0f;
	bool aleatoire = false;

	std::vector<float> pinces;

	bool perpendiculaire = false;
	bool drap = false;
	bool drap_fils_12 = false;
	float rafale_lissee = 1.0f;
};

struct scene_structure : scene_inputs_generic {
	camera_controller_orbit_euler camera_control;
	camera_projection_perspective camera_projection;
	window_structure window;

	environment_structure environment;
	input_devices inputs;
	gui_parameters gui;

	cgp::mesh_drawable obstacle_floor;
	cgp::mesh_drawable sphere_fixed_position;

	cgp::mesh_drawable clothesline;
	cgp::mesh_drawable pole_left;
	cgp::mesh_drawable pole_right;
	float const line_z = 1.6f;
	float const line_x = 2.1f;

	float const plancher_demi_cote = 3.0f;
	float const plancher_z = 0.1f;
	float const plancher_pente = 0.25f;
	float const plancher_bas = -0.2f;

	cgp::mesh_drawable clothesline2;
	cgp::mesh_drawable pole_left2;
	cgp::mesh_drawable pole_right2;
	float const line2_y = 1.5f;

	cgp::mesh_drawable clothesline3;
	cgp::mesh_drawable pole_left3;
	cgp::mesh_drawable pole_right3;
	float const line3_y = line2_y + 1.0f;

	cgp::mesh_drawable clothesline4;
	cgp::mesh_drawable clothesline5;
	cgp::mesh_drawable poles_45[4];
	float const line4_x = 0.4f;
	float const line5_x = line4_x + 1.0f;
	float const line45_y_debut = -2.8f;
	float const line45_y_fin = -0.8f;
	float const drap_longueur = 1.15f;
	float const drap12_longueur = 1.725f;

	landscape_structure landscape;

	chaudron_structure chaudron;

	jour_nuit_structure jour_nuit;

	bool vent_naturel = true;
	float vent_force_affichee = 1.0f;
	float vent_force_rafales = 2.5f;
	float vent_frequence_rafales = 0.6f;
	float vent_duree_rafales = 7.0f;
	float vent_amplitude_direction = 2.0f;
	cgp::vec3 vent_direction_actuelle = { 0,-1,0 };

	float const distance_collision = 0.06f;
	float temps_depuis_restart = 0.0f;

	std::vector<vetement_structure> vetements;
	simulation_parameters parameters;
	constraint_structure constraint;

	bool simulation_running = true;

	void initialize();
	void display_frame();
	void display_gui();

	void initialize_cloth(int N_sample);
	void placer_tissus_aleatoires();
	void placer_pinces_aleatoires();
	float force_rafale(float t, float x);
	void choisir_couleurs_aleatoires();
	cgp::vec3 direction_vent(float t, float x);
	simulation_parameters parametres_avec_vent(vetement_structure const& v, float t);

	void mouse_move_event();
	void mouse_click_event();
	void keyboard_event();
	void idle_frame();
};
