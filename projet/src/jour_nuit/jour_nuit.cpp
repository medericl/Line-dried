#include "jour_nuit.hpp"

using namespace cgp;

static vec3 melange(vec3 const& a, vec3 const& b, float t)
{
	if (t < 0.0f)
		t = 0.0f;
	if (t > 1.0f)
		t = 1.0f;
	return (1.0f - t) * a + t * b;
}

static float lisse(float a, float b, float x)
{
	float t = (x - a) / (b - a);
	if (t < 0.0f)
		t = 0.0f;
	if (t > 1.0f)
		t = 1.0f;
	return t * t * (3.0f - 2.0f * t);
}

static float ralentir_horizon(float s, float k)
{
	return s - k * std::sin(2.0f * Pi * s) / (2.0f * Pi);
}

void jour_nuit_structure::initialize()
{
	shader_teinte.load(project::path + "shaders/jour_nuit/teinte.vert.glsl",
					   project::path + "shaders/jour_nuit/teinte.frag.glsl");
	glGenVertexArrays(1, &vao);

	soleil.initialize_data_on_gpu(mesh_primitive_sphere(4.0f));
	soleil.material.color = { 1.0f, 0.9f, 0.5f };
	soleil.material.phong = { 1.0f, 0.0f, 0.0f, 1 };

	update(0.0f);
}

void jour_nuit_structure::update(float dt)
{
	if (actif) {
		heure += dt / duree_jour;
		if (heure > 1.0f)
			heure -= 1.0f;
	}

	float angle = 0.0f;
	if (heure < debut_nuit)
		angle = Pi * ralentir_horizon(heure / debut_nuit, 0.6f);
	else
		angle = Pi + Pi * ralentir_horizon((heure - debut_nuit) / (1.0f - debut_nuit), 0.8f);
	hauteur_soleil = std::sin(angle);
	direction_soleil = normalize(vec3(std::cos(angle), 0.6f, std::sin(angle)));

	vec3 const ciel_jour = { 0.55f, 0.75f, 0.95f };
	vec3 const ciel_coucher = { 0.95f, 0.55f, 0.35f };
	vec3 const ciel_crepuscule = { 0.42f, 0.33f, 0.52f };
	vec3 const ciel_nuit = { 0.02f, 0.03f, 0.08f };

	vec3 const lumiere_jour = { 1.0f, 1.0f, 1.0f };
	vec3 const lumiere_coucher = { 1.0f, 0.68f, 0.48f };
	vec3 const lumiere_crepuscule = { 0.62f, 0.52f, 0.68f };
	vec3 const lumiere_nuit = { 0.15f, 0.18f, 0.32f };

	if (hauteur_soleil > 0.0f) {
		float t = lisse(0.0f, 0.5f, hauteur_soleil);
		couleur_ciel = melange(ciel_coucher, ciel_jour, t);
		couleur_lumiere = melange(lumiere_coucher, lumiere_jour, t);
	}
	else if (hauteur_soleil > -0.5f) {
		float t = lisse(0.0f, 0.5f, -hauteur_soleil);
		couleur_ciel = melange(ciel_coucher, ciel_crepuscule, t);
		couleur_lumiere = melange(lumiere_coucher, lumiere_crepuscule, t);
	}
	else {
		float t = lisse(0.5f, 0.95f, -hauteur_soleil);
		couleur_ciel = melange(ciel_crepuscule, ciel_nuit, t);
		couleur_lumiere = melange(lumiere_crepuscule, lumiere_nuit, t);
	}
}

void jour_nuit_structure::appliquer_teinte()
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_DST_COLOR, GL_ZERO);
	glDepthFunc(GL_GREATER);
	glDepthMask(GL_FALSE);

	glUseProgram(shader_teinte.id);
	opengl_uniform(shader_teinte, "couleur_lumiere", couleur_lumiere, false);
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLES, 0, 3);
	glBindVertexArray(0);
	glUseProgram(0);

	glDepthMask(GL_TRUE);
	glDepthFunc(GL_LESS);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_BLEND);
}

void jour_nuit_structure::draw_astres(environment_structure const& environment, vec3 const& camera_position)
{
	vec3 centre = { camera_position.x, camera_position.y, 0.0f };

	soleil.model.translation = centre + distance_astres * direction_soleil;
	draw(soleil, environment);
}

void jour_nuit_structure::display_gui()
{
	ImGui::Checkbox("Day/night cycle", &actif);
	ImGui::SliderFloat("Time of day", &heure, 0.0f, 1.0f);
	ImGui::SliderFloat("Night starts at", &debut_nuit, 0.5f, 0.95f);
	ImGui::SliderFloat("Day duration (s)", &duree_jour, 10.0f, 300.0f);
}
