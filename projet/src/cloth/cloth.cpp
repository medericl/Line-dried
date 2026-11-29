#include "cloth.hpp"

using namespace cgp;

void cloth_structure::initialize(int N_samples_edge_arg, vec3 const& top_left, float size_arg)
{
	assert_cgp(N_samples_edge_arg > 3, "N_samples_edge=" + str(N_samples_edge_arg) + " should be > 3");

	size_ku = size_arg;
	size_kv = size_arg;

	position.clear();
	normal.clear();
	velocity.clear();
	force.clear();

	position.resize(N_samples_edge_arg, N_samples_edge_arg);
	normal.resize(N_samples_edge_arg, N_samples_edge_arg);
	velocity.resize(N_samples_edge_arg, N_samples_edge_arg);
	force.resize(N_samples_edge_arg, N_samples_edge_arg);

	vec3 const p00 = top_left;
	vec3 const p10 = top_left + vec3{ size_arg, 0, 0 };
	vec3 const p11 = top_left + vec3{ size_arg, 0, -size_arg };
	vec3 const p01 = top_left + vec3{ 0, 0, -size_arg };

	mesh const cloth_mesh = mesh_primitive_grid(p00, p10, p11, p01, N_samples_edge_arg, N_samples_edge_arg);
	position = grid_2D<vec3>::from_buffer(cloth_mesh.position, N_samples_edge_arg, N_samples_edge_arg);
	normal = grid_2D<vec3>::from_buffer(cloth_mesh.normal, N_samples_edge_arg, N_samples_edge_arg);
	triangle_connectivity = cloth_mesh.connectivity;
}

void cloth_structure::initialize_a_plat(int N_samples_edge_arg, vec3 const& top_left, float longueur_x, float largeur_y)
{
	assert_cgp(N_samples_edge_arg > 3, "N_samples_edge=" + str(N_samples_edge_arg) + " should be > 3");

	size_ku = largeur_y;
	size_kv = std::abs(longueur_x);

	position.clear();
	normal.clear();
	velocity.clear();
	force.clear();

	position.resize(N_samples_edge_arg, N_samples_edge_arg);
	normal.resize(N_samples_edge_arg, N_samples_edge_arg);
	velocity.resize(N_samples_edge_arg, N_samples_edge_arg);
	force.resize(N_samples_edge_arg, N_samples_edge_arg);

	vec3 const p00 = top_left;
	vec3 const p10 = top_left + vec3{ longueur_x, 0, 0 };
	vec3 const p11 = top_left + vec3{ longueur_x, largeur_y, 0 };
	vec3 const p01 = top_left + vec3{ 0, largeur_y, 0 };

	mesh const cloth_mesh = mesh_primitive_grid(p00, p10, p11, p01, N_samples_edge_arg, N_samples_edge_arg);
	position = grid_2D<vec3>::from_buffer(cloth_mesh.position, N_samples_edge_arg, N_samples_edge_arg);
	normal = grid_2D<vec3>::from_buffer(cloth_mesh.normal, N_samples_edge_arg, N_samples_edge_arg);
	triangle_connectivity = cloth_mesh.connectivity;
}

void cloth_structure::initialize_a_plat_y(int N_samples_edge_arg, vec3 const& top_left, float longueur_y, float largeur_x)
{
	assert_cgp(N_samples_edge_arg > 3, "N_samples_edge=" + str(N_samples_edge_arg) + " should be > 3");

	size_ku = largeur_x;
	size_kv = std::abs(longueur_y);

	position.clear();
	normal.clear();
	velocity.clear();
	force.clear();

	position.resize(N_samples_edge_arg, N_samples_edge_arg);
	normal.resize(N_samples_edge_arg, N_samples_edge_arg);
	velocity.resize(N_samples_edge_arg, N_samples_edge_arg);
	force.resize(N_samples_edge_arg, N_samples_edge_arg);

	vec3 const p00 = top_left;
	vec3 const p10 = top_left + vec3{ 0, longueur_y, 0 };
	vec3 const p11 = top_left + vec3{ largeur_x, longueur_y, 0 };
	vec3 const p01 = top_left + vec3{ largeur_x, 0, 0 };

	mesh const cloth_mesh = mesh_primitive_grid(p00, p10, p11, p01, N_samples_edge_arg, N_samples_edge_arg);
	position = grid_2D<vec3>::from_buffer(cloth_mesh.position, N_samples_edge_arg, N_samples_edge_arg);
	normal = grid_2D<vec3>::from_buffer(cloth_mesh.normal, N_samples_edge_arg, N_samples_edge_arg);
	triangle_connectivity = cloth_mesh.connectivity;
}

void cloth_structure::initialize_drap(int N_samples_edge_arg, vec3 const& coin, vec3 const& vers_autre_fil, vec3 const& le_long_du_fil, float longueur_tissu)
{
	float const ecart_fils = norm(vers_autre_fil);
	float const largeur = norm(le_long_du_fil);
	assert_cgp(N_samples_edge_arg > 3, "N_samples_edge=" + str(N_samples_edge_arg) + " should be > 3");
	int const N = N_samples_edge_arg;

	size_ku = longueur_tissu;
	size_kv = largeur;

	position.clear();
	normal.clear();
	velocity.clear();
	force.clear();

	position.resize(N, N);
	normal.resize(N, N);
	velocity.resize(N, N);
	force.resize(N, N);

	mesh const cloth_mesh = mesh_primitive_grid(coin, coin + le_long_du_fil, coin + le_long_du_fil + vers_autre_fil, coin + vers_autre_fil, N, N);
	triangle_connectivity = cloth_mesh.connectivity;

	float rapport = longueur_tissu / ecart_fils - 1.0f;
	if (rapport < 0.0f)
		rapport = 0.0f;
	float const creux = 2.0f * ecart_fils / Pi * std::sqrt(rapport);

	for (int ku = 0; ku < N; ++ku) {
		float const s = ku / (N - 1.0f);
		for (int kv = 0; kv < N; ++kv) {
			float const u = kv / (N - 1.0f);
			position(ku, kv) = coin + s * vers_autre_fil + u * le_long_du_fil + vec3{ 0, 0, -creux * std::sin(Pi * s) };
		}
	}

	update_normal();
}

void cloth_structure::update_normal()
{
	normal_per_vertex(position.data, triangle_connectivity, normal.data);
}

int cloth_structure::N_samples() const
{
	return position.dimension.x;
}

void cloth_structure_drawable::initialize(int N_samples_edge)
{
	mesh const cloth_mesh = mesh_primitive_grid({ 0,0,0 }, {1,0,0 }, { 1,1,0 }, { 0,1,0 }, N_samples_edge, N_samples_edge);

	drawable.clear();
	drawable.initialize_data_on_gpu(cloth_mesh);
	drawable.material.phong.specular = 0.0f;
	opengl_check;
}

void cloth_structure_drawable::update(cloth_structure const& cloth)
{
	drawable.vbo_position.update(cloth.position.data);
	drawable.vbo_normal.update(cloth.normal.data);
}

void draw(cloth_structure_drawable const& cloth_drawable, environment_generic_structure const& environment)
{
	draw(cloth_drawable.drawable, environment);
}
