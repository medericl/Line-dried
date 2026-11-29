#include "scene.hpp"

#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace cgp;

static void ajouter_face(mesh& m, vec3 a, vec3 b, vec3 c, vec3 d, vec2 ua, vec2 ub, vec2 uc, vec2 ud)
{
	int k = (int)m.position.size();
	m.position.push_back(a); m.uv.push_back(ua);
	m.position.push_back(b); m.uv.push_back(ub);
	m.position.push_back(c); m.uv.push_back(uc);
	m.position.push_back(d); m.uv.push_back(ud);
	m.connectivity.push_back({ k, k + 1, k + 2 });
	m.connectivity.push_back({ k, k + 2, k + 3 });
}

static mesh creer_plancher(float demi_cote, float pente, float bas)
{
	mesh m;
	float const a = demi_cote;
	float const b = demi_cote + pente;

	float const u_haut = 0.0f;
	float const u_bas = -pente / (2 * demi_cote);
	float const u_haut2 = 1.0f;
	float const u_bas2 = 1.0f + pente / (2 * demi_cote);

	ajouter_face(m, { -a,-a,0 }, { a,-a,0 }, { a,a,0 }, { -a,a,0 }, { 0,0 }, { 1,0 }, { 1,1 }, { 0,1 });

	ajouter_face(m, { -b,-b,bas }, { b,-b,bas }, { a,-a,0 }, { -a,-a,0 }, { u_bas,u_bas }, { u_bas2,u_bas }, { u_haut2,u_haut }, { u_haut,u_haut });
	ajouter_face(m, { -a,a,0 }, { a,a,0 }, { b,b,bas }, { -b,b,bas }, { u_haut,u_haut2 }, { u_haut2,u_haut2 }, { u_bas2,u_bas2 }, { u_bas,u_bas2 });
	ajouter_face(m, { -b,b,bas }, { -b,-b,bas }, { -a,-a,0 }, { -a,a,0 }, { u_bas,u_bas2 }, { u_bas,u_bas }, { u_haut,u_haut }, { u_haut,u_haut2 });
	ajouter_face(m, { a,a,0 }, { a,-a,0 }, { b,-b,bas }, { b,b,bas }, { u_haut2,u_haut2 }, { u_haut2,u_haut }, { u_bas2,u_bas }, { u_bas2,u_bas2 });

	m.fill_empty_field();
	return m;
}

void scene_structure::initialize()
{
	camera_control.initialize(inputs, window);
	camera_control.set_rotation_axis_z();
	vec3 const camera_position_depart = { 4.89f, -7.3f, 3.61f };
	vec3 const camera_direction_depart = normalize(vec3(-0.49f, 0.79f, -0.36f));
	camera_control.look_at(camera_position_depart, camera_position_depart + 8.0f * camera_direction_depart, { 0,0,1 });

	constraint.ground_z = plancher_z;
	obstacle_floor.initialize_data_on_gpu(creer_plancher(plancher_demi_cote, plancher_pente, plancher_bas - plancher_z));
	obstacle_floor.texture.load_and_initialize_texture_2d_on_gpu(project::path+"assets/wood.jpg");
	obstacle_floor.model.translation = { 0,0,constraint.ground_z };
	obstacle_floor.material.texture_settings.two_sided = true;

	sphere_fixed_position.initialize_data_on_gpu(mesh_primitive_sphere());
	sphere_fixed_position.model.scaling = 0.02f;
	sphere_fixed_position.material.color = { 0.3f,0.3f,0.3f };

	clothesline.initialize_data_on_gpu(mesh_primitive_cylinder(0.008f, { -line_x,0,line_z }, { line_x,0,line_z }, 10, 40));
	clothesline.material.color = { 0.9f,0.9f,0.9f };

	pole_left.initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { -line_x,0,-0.5f }, { -line_x,0,line_z + 0.1f }, 10, 10, true));
	pole_left.material.color = { 0.45f,0.3f,0.2f };
	pole_right.initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line_x,0,-0.5f }, { line_x,0,line_z + 0.1f }, 10, 10, true));
	pole_right.material.color = { 0.45f,0.3f,0.2f };

	clothesline2.initialize_data_on_gpu(mesh_primitive_cylinder(0.008f, { -line_x,line2_y,line_z }, { line_x,line2_y,line_z }, 10, 40));
	clothesline2.material.color = { 0.9f,0.9f,0.9f };
	pole_left2.initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { -line_x,line2_y,-0.5f }, { -line_x,line2_y,line_z + 0.1f }, 10, 10, true));
	pole_left2.material.color = { 0.45f,0.3f,0.2f };
	pole_right2.initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line_x,line2_y,-0.5f }, { line_x,line2_y,line_z + 0.1f }, 10, 10, true));
	pole_right2.material.color = { 0.45f,0.3f,0.2f };

	clothesline3.initialize_data_on_gpu(mesh_primitive_cylinder(0.008f, { -line_x,line3_y,line_z }, { line_x,line3_y,line_z }, 10, 40));
	clothesline3.material.color = { 0.9f,0.9f,0.9f };
	pole_left3.initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { -line_x,line3_y,-0.5f }, { -line_x,line3_y,line_z + 0.1f }, 10, 10, true));
	pole_left3.material.color = { 0.45f,0.3f,0.2f };
	pole_right3.initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line_x,line3_y,-0.5f }, { line_x,line3_y,line_z + 0.1f }, 10, 10, true));
	pole_right3.material.color = { 0.45f,0.3f,0.2f };

	clothesline4.initialize_data_on_gpu(mesh_primitive_cylinder(0.008f, { line4_x,line45_y_debut,line_z }, { line4_x,line45_y_fin,line_z }, 10, 40));
	clothesline4.material.color = { 0.9f,0.9f,0.9f };
	clothesline5.initialize_data_on_gpu(mesh_primitive_cylinder(0.008f, { line5_x,line45_y_debut,line_z }, { line5_x,line45_y_fin,line_z }, 10, 40));
	clothesline5.material.color = { 0.9f,0.9f,0.9f };
	poles_45[0].initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line4_x,line45_y_debut,-0.5f }, { line4_x,line45_y_debut,line_z + 0.1f }, 10, 10, true));
	poles_45[1].initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line4_x,line45_y_fin,-0.5f }, { line4_x,line45_y_fin,line_z + 0.1f }, 10, 10, true));
	poles_45[2].initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line5_x,line45_y_debut,-0.5f }, { line5_x,line45_y_debut,line_z + 0.1f }, 10, 10, true));
	poles_45[3].initialize_data_on_gpu(mesh_primitive_cylinder(0.04f, { line5_x,line45_y_fin,-0.5f }, { line5_x,line45_y_fin,line_z + 0.1f }, 10, 10, true));
	for (int k = 0; k < 4; ++k)
		poles_45[k].material.color = { 0.45f,0.3f,0.2f };

	jour_nuit.initialize();

	landscape.zone_sans_herbe = plancher_demi_cote + plancher_pente;
	landscape.zone_plancher = plancher_demi_cote;
	landscape.initialize();

	float const chaudron_x = -0.7f;
	float const chaudron_y = -2.4f;
	chaudron.initialize({ chaudron_x, chaudron_y, plancher_z });

	vetements.clear();
	std::vector<float> tailles = { 0.6f, 0.45f, 0.7f, 0.4f, 0.55f };
	float const espace = 0.05f;

	float x = -line_x + 0.1f;
	for (size_t k = 0; k < tailles.size(); ++k) {
		vetement_structure v;
		v.size = tailles[k];
		v.x_start = x;
		vetements.push_back(v);

		x += tailles[k] + espace;
	}

	vetement_structure tissu;
	tissu.size = 1.0f;
	tissu.x_start = -0.5f;
	tissu.y_line = line2_y;
	tissu.tissu_de_base = true;
	tissu.longueur = 1.0f;
	vetements.push_back(tissu);

	for (int k = 0; k < 4; ++k) {
		vetement_structure t;
		t.y_line = line2_y;
		t.tissu_de_base = true;
		t.aleatoire = true;
		vetements.push_back(t);
	}
	for (int k = 0; k < 3; ++k) {
		vetement_structure t;
		t.x_start = line4_x;
		t.tissu_de_base = true;
		t.aleatoire = true;
		t.perpendiculaire = true;
		if (k == 0)
			t.drap = true;
		vetements.push_back(t);
	}

	{
		vetement_structure t;
		t.tissu_de_base = true;
		t.aleatoire = true;
		t.drap = true;
		t.drap_fils_12 = true;
		vetements.push_back(t);
	}

	std::srand((unsigned int)std::time(nullptr));
	choisir_couleurs_aleatoires();
	placer_tissus_aleatoires();
	placer_pinces_aleatoires();

	initialize_cloth(gui.N_sample_edge);
}

static float hasard(float a, float b)
{
	return a + (b - a) * (float)std::rand() / (float)RAND_MAX;
}

void scene_structure::placer_tissus_aleatoires()
{
	float const ecart_min = 0.3f;

	std::vector<float> places_prises_perp;

	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];
		if (!v.drap_fils_12)
			continue;
		v.size = hasard(0.7f, 0.8f);
		v.x_start = 1.2f;
		v.y_line = 0.0f;
	}
	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];
		if (!v.drap || v.drap_fils_12)
			continue;
		v.size = hasard(0.6f, 0.9f);
		v.y_line = line45_y_debut + 0.15f;
		for (float y = v.y_line; y <= v.y_line + v.size; y += 0.1f)
			places_prises_perp.push_back(y);
	}

	std::vector<int> fil23;
	for (size_t k = 0; k < vetements.size(); ++k) {
		if (vetements[k].tissu_de_base && !vetements[k].perpendiculaire && !vetements[k].drap)
			fil23.push_back((int)k);
	}
	for (int i = (int)fil23.size() - 1; i > 0; --i) {
		int j = std::rand() % (i + 1);
		std::swap(fil23[i], fil23[j]);
	}
	if (fil23.size() > 0) {
		float const debut = -line_x + 0.15f;
		float const fin = 1.2f - 0.25f;
		float pas = 0.0f;
		if (fil23.size() > 1)
			pas = (fin - debut) / (fil23.size() - 1);
		for (size_t i = 0; i < fil23.size(); ++i)
			vetements[fil23[i]].x_start = debut + i * pas + hasard(-0.06f, 0.06f);
	}

	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];
		if (!v.aleatoire || v.drap)
			continue;

		if (v.perpendiculaire) {
			float const mini = line45_y_debut + 0.15f;
			float const maxi = line45_y_fin - 0.15f;

			float y = 0.0f;
			for (int essai = 0; essai < 100; ++essai) {
				y = hasard(mini, maxi);
				bool libre = true;
				for (size_t i = 0; i < places_prises_perp.size(); ++i) {
					if (std::abs(places_prises_perp[i] - y) < ecart_min)
						libre = false;
				}
				if (libre)
					break;
			}
			places_prises_perp.push_back(y);
			v.y_line = y;
		}

		float longueur = hasard(0.3f, 1.25f);
		if (hasard(0.0f, 1.0f) < 0.5f)
			longueur = -longueur;

		if (v.perpendiculaire) {
			float const longueur_max = std::min(1.25f, -0.15f - v.y_line);
			longueur = hasard(0.3f, std::max(0.3f, longueur_max));
		}
		v.longueur = longueur;
		v.size = std::abs(longueur);
	}
}

void scene_structure::placer_pinces_aleatoires()
{
	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];
		if (v.tissu_de_base)
			continue;

		v.pinces.clear();

		int nb_pinces = 1;
		if (hasard(0.0f, 1.0f) < 0.4f)
			nb_pinces = 2;

		float p1 = hasard(0.0f, 1.0f);
		v.pinces.push_back(p1);

		if (nb_pinces == 2) {
			float p2 = hasard(0.0f, 1.0f);
			int essai = 0;
			while (std::abs(p2 - p1) < 0.3f && essai < 100) {
				p2 = hasard(0.0f, 1.0f);
				essai++;
			}
			v.pinces.push_back(p2);
		}
	}
}

void scene_structure::choisir_couleurs_aleatoires()
{
	std::vector<vec3> palette = {
		{ 0.87f, 0.80f, 0.66f },
		{ 0.58f, 0.43f, 0.31f },
		{ 0.95f, 0.89f, 0.62f },
		{ 0.88f, 0.56f, 0.52f },
		{ 0.62f, 0.75f, 0.88f },
		{ 0.66f, 0.76f, 0.60f },
		{ 0.95f, 0.93f, 0.86f },
		{ 0.89f, 0.73f, 0.72f },
		{ 0.77f, 0.72f, 0.86f },
		{ 0.80f, 0.80f, 0.78f },
		{ 0.85f, 0.66f, 0.47f }
	};

	int derniere = -1;
	for (size_t k = 0; k < vetements.size(); ++k) {
		int i = std::rand() % (int)palette.size();
		if (i == derniere)
			i = (i + 1) % (int)palette.size();
		derniere = i;

		vec3 c = palette[i];
		float const variation = hasard(-0.04f, 0.04f);
		c = c + vec3(variation, variation, variation);
		vetements[k].color = c;
	}
}

void scene_structure::initialize_cloth(int N_sample)
{
	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];

		if (v.drap_fils_12) {
			v.cloth.initialize_drap(N_sample, { v.x_start, 0.0f, line_z }, { 0, line2_y, 0 }, { v.size, 0, 0 }, drap12_longueur);
		}
		else if (v.drap) {
			v.cloth.initialize_drap(N_sample, { line4_x, v.y_line, line_z }, { line5_x - line4_x, 0, 0 }, { 0, v.size, 0 }, drap_longueur);
		}
		else if (v.tissu_de_base && v.perpendiculaire) {
			v.cloth.initialize_a_plat_y(N_sample, { line4_x, v.y_line, line_z }, v.longueur, line5_x - line4_x);
		}
		else if (v.tissu_de_base) {
			v.cloth.initialize_a_plat(N_sample, { v.x_start, v.y_line, line_z }, v.longueur, line3_y - line2_y);
		}
		else {
			v.cloth.initialize(N_sample, { v.x_start, v.y_line, line_z }, v.size);
		}
		v.cloth_drawable.initialize(N_sample);
		v.cloth_drawable.drawable.material.texture_settings.two_sided = true;
		v.cloth_drawable.drawable.material.color = v.color;
		v.cloth_drawable.drawable.material.texture_settings.active = false;

		v.constraint.ground_z = constraint.ground_z;

		v.constraint.fixed_sample.clear();
		if (v.drap) {
			v.constraint.add_fixed_position(0, 0, v.cloth);
			v.constraint.add_fixed_position(0, N_sample - 1, v.cloth);
			v.constraint.add_fixed_position(N_sample - 1, 0, v.cloth);
			v.constraint.add_fixed_position(N_sample - 1, N_sample - 1, v.cloth);
		}
		else if (v.tissu_de_base) {
			v.constraint.add_fixed_position(0, 0, v.cloth);
			v.constraint.add_fixed_position(N_sample - 1, 0, v.cloth);
		}
		else {
			for (size_t i = 0; i < v.pinces.size(); ++i) {
				int kv = (int)std::round(v.pinces[i] * (N_sample - 1));
				v.constraint.add_fixed_position(0, kv, v.cloth);
			}
		}
	}
}

float scene_structure::force_rafale(float t, float x)
{
	float const n1 = noise_perlin(vec2(vent_frequence_rafales * t - 0.25f * x, 0.37f), 3, 0.4f, 2.0f);
	float const n2 = noise_perlin(vec2(2.7f * vent_frequence_rafales * t - 0.4f * x + 31.4f, 7.13f), 2, 0.4f, 2.0f);
	float const rafale = 0.65f * (n1 - 0.5f) / 0.4f + 0.35f * (n2 - 0.5f) / 0.4f;

	float force = 0.6f + 0.5f * rafale;

	float const n3 = noise_perlin(vec2(0.05f * t + 57.0f, 3.29f), 2, 0.4f, 2.0f);
	float const seuil = 0.1f + 0.5f * (n3 - 0.1f) / 0.8f;
	if (rafale > seuil) {
		float const r = (rafale - seuil) / (1.0f - seuil);
		force += vent_force_rafales * r * r;
	}

	if (force < 0.0f)
		force = 0.0f;
	return force;
}

vec3 scene_structure::direction_vent(float t, float x)
{
	vec3 const base = normalize(parameters.wind.direction);
	if (!vent_naturel)
		return base;

	float const n_lent = noise_perlin(vec2(0.08f * t + 100.0f, 5.61f), 2, 0.4f, 2.0f);
	float angle = vent_amplitude_direction * (n_lent - 0.5f) / 0.4f;

	float const n_local = noise_perlin(vec2(0.5f * t - 0.3f * x + 200.0f, 9.83f), 2, 0.4f, 2.0f);
	angle += 0.3f * (n_local - 0.5f) / 0.4f;

	return rotation_transform::from_axis_angle({ 0,0,1 }, angle) * base;
}

simulation_parameters scene_structure::parametres_avec_vent(vetement_structure const& v, float t)
{
	simulation_parameters p = parameters;

	if (!vent_naturel)
		return p;

	p.wind.magnitude = parameters.wind.magnitude * v.rafale_lissee;

	p.wind.direction = direction_vent(t, v.x_start);

	return p;
}

void scene_structure::display_frame()
{
	environment.camera_view = camera_control.camera_model.matrix_view();

	environment.light = camera_control.camera_model.position();

	jour_nuit.update(inputs.time_interval);
	environment.background_color = jour_nuit.couleur_ciel;

	float const temps = float(glfwGetTime());
	vent_direction_actuelle = direction_vent(temps, 0.0f);

	float const dt_vent = inputs.time_interval;
	float const montee = std::min(1.0f, dt_vent * 2.0f);
	float const descente = std::min(1.0f, dt_vent / vent_duree_rafales);
	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];
		float position_fil = v.x_start;
		if (v.perpendiculaire)
			position_fil = v.x_start + v.y_line;
		float const cible = force_rafale(temps, position_fil);
		if (cible > v.rafale_lissee)
			v.rafale_lissee += (cible - v.rafale_lissee) * montee;
		else
			v.rafale_lissee += (cible - v.rafale_lissee) * descente;
	}
	float const cible_centre = vent_naturel ? force_rafale(temps, 0.0f) : 1.0f;
	if (cible_centre > vent_force_affichee)
		vent_force_affichee += (cible_centre - vent_force_affichee) * montee;
	else
		vent_force_affichee += (cible_centre - vent_force_affichee) * descente;

	landscape.force_vent = vent_force_affichee * parameters.wind.magnitude / 10.0f;
	landscape.direction_vent = { vent_direction_actuelle.x, vent_direction_actuelle.y };

	landscape.draw(environment, camera_control.camera_model.position(), temps);

	draw(obstacle_floor, environment);

	vec3 const vent_fumee = 0.05f * parameters.wind.magnitude * vent_force_affichee * vent_direction_actuelle;
	chaudron.update(vent_fumee, inputs.time_interval);
	chaudron.draw_objets(environment);
	draw(clothesline, environment);
	draw(pole_left, environment);
	draw(pole_right, environment);
	draw(clothesline2, environment);
	draw(pole_left2, environment);
	draw(pole_right2, environment);
	draw(clothesline3, environment);
	draw(pole_left3, environment);
	draw(pole_right3, environment);
	draw(clothesline4, environment);
	draw(clothesline5, environment);
	for (int k = 0; k < 4; ++k)
		draw(poles_45[k], environment);
	for (size_t k = 0; k < vetements.size(); ++k) {
		for (auto const& c : vetements[k].constraint.fixed_sample)
		{
			sphere_fixed_position.model.translation = c.second.position;
			draw(sphere_fixed_position, environment);
		}
	}

	float const dt_image = inputs.time_interval;
	temps_depuis_restart += dt_image;

	std::vector<cloth_structure*> tissus;
	for (size_t k = 0; k < vetements.size(); ++k)
		tissus.push_back(&vetements[k].cloth);

	int const N_step = 3;
	for (int k_step = 0; simulation_running == true && k_step < N_step; ++k_step)
	{
		for (size_t k = 0; k < vetements.size(); ++k) {
			vetement_structure& v = vetements[k];

			simulation_parameters const p = parametres_avec_vent(v, temps);

			simulation_compute_force(v.cloth, p);

			simulation_numerical_integration(v.cloth, p, p.dt);
		}

		if (temps_depuis_restart > 1.5f)
			collision_entre_tissus(tissus, distance_collision);

		for (size_t k = 0; k < vetements.size(); ++k) {
			vetement_structure& v = vetements[k];

			simulation_apply_constraints(v.cloth, v.constraint);

			bool const simulation_diverged = simulation_detect_divergence(v.cloth);
			if (simulation_diverged) {
				std::cout << "\n *** Simulation has diverged (vetement " << k << ") ***" << std::endl;
				std::cout << " > The simulation is stoped" << std::endl;
				simulation_running = false;
			}
		}
	}

	for (size_t k = 0; k < vetements.size(); ++k) {
		vetement_structure& v = vetements[k];

		v.cloth.update_normal();
		v.cloth_drawable.update(v.cloth);

		draw(v.cloth_drawable, environment);
	}

	jour_nuit.appliquer_teinte();

	jour_nuit.draw_astres(environment, camera_control.camera_model.position());

	chaudron.draw_feu(environment, camera_control.camera_model.orientation());

	chaudron.draw_fumee(environment, camera_control.camera_model.orientation(), jour_nuit.couleur_lumiere);
}

void scene_structure::display_gui()
{
	bool reset = false;

	vec3 const cam_position = camera_control.camera_model.position();
	vec3 const cam_direction = camera_control.camera_model.front();
	float const cap = std::atan2(cam_direction.y, cam_direction.x) * 180.0f / Pi;
	float const inclinaison = std::asin(std::max(-1.0f, std::min(1.0f, cam_direction.z))) * 180.0f / Pi;
	ImGui::Text("Camera");
	ImGui::Text("Position:  (%.2f, %.2f, %.2f)", cam_position.x, cam_position.y, cam_position.z);
	ImGui::Text("Direction: (%.2f, %.2f, %.2f)", cam_direction.x, cam_direction.y, cam_direction.z);
	ImGui::Text("Heading: %.0f deg   Pitch: %.0f deg", cap, inclinaison);

	ImGui::Spacing(); ImGui::Spacing();

	ImGui::Text("Simulation parameters");
	ImGui::SliderFloat("Time step", &parameters.dt, 0.0001f, 0.02f, "%.4f", ImGuiSliderFlags_Logarithmic);
	ImGui::SliderFloat("Stiffness", &parameters.K, 0.2f, 100.0f, "%.3f", ImGuiSliderFlags_Logarithmic);
	ImGui::SliderFloat("Wind magnitude", &parameters.wind.magnitude, 0, 60, "%.3f", ImGuiSliderFlags_Logarithmic);
	ImGui::SliderFloat3("Wind direction", &parameters.wind.direction.x, -1.0f, 1.0f);
	ImGui::Checkbox("Natural wind (Perlin)", &vent_naturel);
	ImGui::SliderFloat("Direction change", &vent_amplitude_direction, 0.0f, 3.14f);
	ImGui::SliderFloat("Gust strength", &vent_force_rafales, 0.0f, 15.0f);
	ImGui::SliderFloat("Gust frequency", &vent_frequence_rafales, 0.05f, 2.0f);
	ImGui::SliderFloat("Gust duration (s)", &vent_duree_rafales, 0.5f, 10.0f);
	ImGui::Text("Current gust: x%.2f", vent_force_affichee);
	float const angle_degres = std::atan2(vent_direction_actuelle.y, vent_direction_actuelle.x) * 180.0f / Pi;
	ImGui::Text("Current direction: %.0f deg", angle_degres);
	ImGui::SliderFloat("Damping", &parameters.mu, 1.0f, 30.0f);
	ImGui::SliderFloat("Mass", &parameters.mass_total, 0.2f, 5.0f, "%.3f", ImGuiSliderFlags_Logarithmic);

	ImGui::Spacing(); ImGui::Spacing();

	reset |= ImGui::SliderInt("Cloth samples", &gui.N_sample_edge, 4, 22);

	ImGui::Spacing(); ImGui::Spacing();
	reset |= ImGui::Button("Restart");

	ImGui::Spacing(); ImGui::Spacing();
	ImGui::Text("Day / night");
	jour_nuit.display_gui();

	if (reset) {
		temps_depuis_restart = 0.0f;
		placer_tissus_aleatoires();
		placer_pinces_aleatoires();
		choisir_couleurs_aleatoires();
		initialize_cloth(gui.N_sample_edge);
		simulation_running = true;
	}
}

void scene_structure::mouse_move_event()
{
	if (!inputs.keyboard.shift)
		camera_control.action_mouse_move();
}
void scene_structure::mouse_click_event()
{
	camera_control.action_mouse_click();
}
void scene_structure::keyboard_event()
{
	camera_control.action_keyboard();
}
void scene_structure::idle_frame()
{
	camera_control.idle_frame();
}
