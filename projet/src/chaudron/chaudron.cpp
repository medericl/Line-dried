#include "chaudron.hpp"

using namespace cgp;

void chaudron_structure::initialize(vec3 const& position_sol)
{
	position = position_sol;

	float const bas_du_chaudron = 2.355f * 0.43f + 0.3f;

	placement.rotation = rotation_transform::from_axis_angle({ 1,0,0 }, Pi / 2.0f);
	placement.scaling = echelle;
	placement.translation = position + vec3(0, 0, bas_du_chaudron * echelle);
	placement_matrix = placement.matrix();

	float const L = 0.35f;
	billboard.initialize_data_on_gpu(mesh_primitive_quadrangle({ -L,-L,0 }, { L,-L,0 }, { L,L,0 }, { -L,L,0 }));
	billboard.texture.load_and_initialize_texture_2d_on_gpu(project::path + "assets/smoke.png");
	billboard.supplementary_model_matrix = placement_matrix;

	flamme.initialize_data_on_gpu(mesh_primitive_quadrangle({ -L,-L,0 }, { L,-L,0 }, { L,L,0 }, { -L,L,0 }));
	flamme.texture = billboard.texture;
	flamme.supplementary_model_matrix = placement_matrix;
	flamme.material.phong = { 1.0f, 0.0f, 0.0f, 1 };

	buche.initialize_data_on_gpu(mesh_primitive_cylinder(0.07f, { -0.75f, -1.24f, 0 }, { 0.75f, -1.24f, 0 }, 10, 10, true));
	buche.material.color = { 0.35f, 0.22f, 0.12f };
	buche.supplementary_model_matrix = placement_matrix;

	cooking_pot.initialize_data_on_gpu(mesh_load_file_obj(project::path + "assets/cauldron.obj"));
	cooking_pot.material.color = { 0.9f, 0.8f, 0.6f };
	cooking_pot.model.translation = { -0.1f, -0.3f, 0.0f };
	cooking_pot.model.scaling = 0.43f;
	cooking_pot.supplementary_model_matrix = placement_matrix;

	spoon.initialize_data_on_gpu(mesh_load_file_obj(project::path + "assets/spoon.obj"));
	spoon.material.color = { 0.9f, 0.8f, 0.6f };
	spoon.model.translation = { -0.1f, -0.3f, 0 };
	spoon.model.scaling = 0.43f;
	spoon.supplementary_model_matrix = placement_matrix;

	int N_liquid_sample = 60;
	liquid_surface.initialize_data_on_gpu(mesh_primitive_grid({ -1,0,-1 }, { -1,0,1 }, { 1,0,1 }, { 1,0,-1 }, N_liquid_sample, N_liquid_sample));
	liquid_surface.shader.load(project::path + "shaders/chaudron/water.vert.glsl", project::path + "shaders/chaudron/water.frag.glsl");
	liquid_surface.material.color = { 0.5f,0.6f,0.8f };
	liquid_surface.material.phong = { 0.7f, 0.3f, 0.0f, 128 };
	liquid_surface.supplementary_model_matrix = placement_matrix;

	timer_billboard.event_period = 0.05f;
	timer_feu.event_period = 0.01f;
}

void chaudron_structure::update(vec3 const& vent_scene, float dt)
{
	float n = noise_perlin(vec2(0.6f * timer.t, 0.71f), 3, 0.4f, 2.0f);
	float f = (n - 0.1f) / 0.8f;
	if (f < 0.0f)
		f = 0.0f;
	if (f > 1.0f)
		f = 1.0f;
	timer_billboard.event_period = fumee_periode_min + (fumee_periode_max - fumee_periode_min) * f * f;

	timer_billboard.update();
	timer_feu.update();
	timer.update();

	if (timer_billboard.event)
		particle_system.billboards.push_back(particle_billboard(timer_billboard.t));
	if (timer_feu.event) {
		particle_system.feux.push_back(particle_feu(timer_feu.t));
		particle_system.feux.push_back(particle_feu(timer_feu.t));
	}

	particle_system.remove_old_particles(timer_billboard.t);

	vec3 const vent_local = inverse(placement.rotation) * vent_scene / echelle;

	if (dt > 0.05f)
		dt = 0.05f;

	for (size_t k = 0; k < particle_system.billboards.size(); ++k) {
		particle_billboard& particle = particle_system.billboards[k];
		particle.vitesse_vent += dt * (vent_local - particle.vitesse_vent) / fumee_temps_reaction;
		particle.decalage_vent += dt * particle.vitesse_vent;
	}
}

void chaudron_structure::draw_objets(environment_structure const& environment)
{
	draw(spoon, environment);
	draw(cooking_pot, environment);

	for (int k = 0; k < 3; ++k) {
		buche.model.rotation = rotation_transform::from_axis_angle({ 0,1,0 }, k * Pi / 3.0f);
		draw(buche, environment);
	}

	uniform_generic_structure uniforms;
	uniforms.uniform_float["time"] = timer.t;
	draw(liquid_surface, environment, 1, true, uniforms);
}

void chaudron_structure::draw_fumee(environment_structure const& environment, rotation_transform const& camera_orientation, vec3 const& couleur_lumiere)
{
	billboard.material.color = couleur_lumiere;

	glEnable(GL_BLEND);
	glDepthMask(false);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	rotation_transform const rotation_face_camera = inverse(placement.rotation) * camera_orientation;

	int const N = particle_system.billboards.size();
	for (int k = 0; k < N; ++k)
	{
		particle_billboard& particle = particle_system.billboards[k];
		vec3 const p = particle.evaluate_position(timer_billboard.t) + particle.decalage_vent;
		billboard.model.translation = p;

		billboard.model.rotation = rotation_face_camera;

		float const age = timer_billboard.t - particle.t0;
		float const duree_vie = 3.0f;

		float apparition = age / 0.3f;
		if (apparition > 1.0f)
			apparition = 1.0f;
		float disparition = 1.0f - age / duree_vie;
		if (disparition < 0.0f)
			disparition = 0.0f;
		billboard.material.alpha = 0.6f * apparition * disparition;

		billboard.model.scaling = 1.0f + 0.6f * age;

		draw(billboard, environment);
	}

	glDepthMask(true);
	glDisable(GL_BLEND);
}

void chaudron_structure::draw_feu(environment_structure const& environment, rotation_transform const& camera_orientation)
{
	glEnable(GL_BLEND);
	glDepthMask(false);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	rotation_transform const rotation_face_camera = inverse(placement.rotation) * camera_orientation;
	float const duree_vie = 0.8f;

	int const N = particle_system.feux.size();
	for (int k = 0; k < N; ++k)
	{
		particle_feu& particle = particle_system.feux[k];
		float const age = timer_feu.t - particle.t0;
		float s = age / duree_vie;
		if (s > 1.0f)
			s = 1.0f;
		if (s < 0.0f)
			s = 0.0f;

		flamme.model.translation = particle.evaluate_position(timer_feu.t);
		flamme.model.rotation = rotation_face_camera;

		flamme.model.scaling = 0.7f * (1.0f - s) + 0.15f;

		vec3 const jaune = { 1.0f, 0.85f, 0.3f };
		vec3 const rouge = { 1.0f, 0.15f, 0.02f };
		flamme.material.color = (1.0f - s) * jaune + s * rouge;

		flamme.material.alpha = 0.5f * (1.0f - s);

		draw(flamme, environment);
	}

	glDepthMask(true);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_BLEND);
}
