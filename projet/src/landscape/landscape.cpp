#include "landscape.hpp"

#include <cstdlib>
#include <cmath>

using namespace cgp;

static float perlin_fade(float t)
{
	return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

static float perlin_lerp(float a, float b, float t)
{
	return a + t * (b - a);
}

static float perlin_grad(int hash, float x, float z)
{
	switch (hash & 3) {
		case 0: return  x + z;
		case 1: return -x + z;
		case 2: return  x - z;
		case 3: return -x - z;
		default: return 0;
	}
}

static const int perm[512] = {
	151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,
	140,36,103,30,69,142,8,99,37,240,21,10,23,190,6,148,
	247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,
	57,177,33,88,237,149,56,87,174,20,125,136,171,168,68,175,
	74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,
	60,211,133,230,220,105,92,41,55,46,245,40,244,102,143,54,
	65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,169,
	200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,
	52,217,226,250,124,123,5,202,38,147,118,126,255,82,85,212,
	207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,
	119,248,152,2,44,154,163,70,221,153,101,155,167,43,172,9,
	129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,
	218,246,97,228,251,34,242,193,238,210,144,12,191,179,162,241,
	81,51,145,235,249,14,239,107,49,192,214,31,181,199,106,157,
	184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,
	222,114,67,29,24,72,243,141,128,195,78,66,215,61,156,180,
	151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,
	140,36,103,30,69,142,8,99,37,240,21,10,23,190,6,148,
	247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,
	57,177,33,88,237,149,56,87,174,20,125,136,171,168,68,175,
	74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,
	60,211,133,230,220,105,92,41,55,46,245,40,244,102,143,54,
	65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,169,
	200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,
	52,217,226,250,124,123,5,202,38,147,118,126,255,82,85,212,
	207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,
	119,248,152,2,44,154,163,70,221,153,101,155,167,43,172,9,
	129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,
	218,246,97,228,251,34,242,193,238,210,144,12,191,179,162,241,
	81,51,145,235,249,14,239,107,49,192,214,31,181,199,106,157,
	184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,
	222,114,67,29,24,72,243,141,128,195,78,66,215,61,156,180
};

static float perlinNoise(float x, float z)
{
	int xi = (int)std::floor(x) & 255;
	int zi = (int)std::floor(z) & 255;

	float xf = x - std::floor(x);
	float zf = z - std::floor(z);

	float u = perlin_fade(xf);
	float w = perlin_fade(zf);

	int aa = perm[perm[xi    ] + zi    ];
	int ab = perm[perm[xi    ] + zi + 1];
	int ba = perm[perm[xi + 1] + zi    ];
	int bb = perm[perm[xi + 1] + zi + 1];

	float x1 = perlin_lerp(perlin_grad(aa, xf,        zf),
						   perlin_grad(ba, xf - 1.0f, zf), u);
	float x2 = perlin_lerp(perlin_grad(ab, xf,        zf - 1.0f),
						   perlin_grad(bb, xf - 1.0f, zf - 1.0f), u);

	return perlin_lerp(x1, x2, w);
}

static float terrain_mix(float a, float b, float t)
{
	return a + t * (b - a);
}

static float terrain_smoothstep(float edge0, float edge1, float x)
{
	float t = std::fmax(0.0f, std::fmin(1.0f, (x - edge0) / (edge1 - edge0)));
	return t * t * (3.0f - 2.0f * t);
}

float terrainHeight(float px, float pz)
{
	float ridge = 1.0f - std::abs(perlinNoise(px * 0.1f, pz * 0.1f));
	ridge = ridge * ridge;

	float dist = std::sqrt(px * px + pz * pz);
	float mt = terrain_smoothstep(10.0f, 50.0f, dist);
	float flat = perlinNoise(px * 0.5f, pz * 0.5f) * 0.2f - 0.9f;

	float mountain = perlinNoise(px * 0.15f, pz * 0.15f) * 3.0f;
	return terrain_mix(flat, mountain * ridge, mt) - 0.3f;
}

static vec3 computeNormal(float x, float z, float step)
{
	float hL = terrainHeight(x - step, z);
	float hR = terrainHeight(x + step, z);
	float hD = terrainHeight(x, z - step);
	float hU = terrainHeight(x, z + step);
	float nx = hL - hR;
	float ny = 2.0f * step;
	float nz = hD - hU;
	float len = std::sqrt(nx * nx + ny * ny + nz * nz);
	return { nx / len, ny / len, nz / len };
}

static void push_vertex(mesh& m, float x, float z, float y, float step, float res, float i, float j, float height_offset)
{
	m.position.push_back({ x, z, y + height_offset });

	vec3 n = computeNormal(x, z, step);
	m.normal.push_back({ n.x, n.z, n.y });

	m.uv.push_back({ i / res, j / res });
}

static void push_triangles(mesh& m, float i, float j, float step, float resolution, float height_offset)
{
	float half = resolution * step / 2;
	float x0 = i * step - half;
	float z0 = j * step - half;
	float x1 = x0 + step;
	float z1 = z0 + step;

	float y00 = terrainHeight(x0, z0);
	float y01 = terrainHeight(x0, z1);
	float y10 = terrainHeight(x1, z0);
	float y11 = terrainHeight(x1, z1);

	push_vertex(m, x0, z0, y00, step, resolution, i, j, height_offset);
	push_vertex(m, x1, z1, y11, step, resolution, i, j, height_offset);
	push_vertex(m, x0, z1, y01, step, resolution, i, j, height_offset);

	push_vertex(m, x0, z0, y00, step, resolution, i, j, height_offset);
	push_vertex(m, x1, z0, y10, step, resolution, i, j, height_offset);
	push_vertex(m, x1, z1, y11, step, resolution, i, j, height_offset);
}

static mesh generateTerrain(int resolution, float size, float height_offset)
{
	mesh m;
	const float step = size / resolution;

	for (int i = 0; i < resolution; i += 1)
	{
		for (int j = 0; j < resolution; j += 1)
		{
			push_triangles(m, (float)i, (float)j, step, (float)resolution, height_offset);
		}
	}

	int nb_triangles = (int)m.position.size() / 3;
	for (int k = 0; k < nb_triangles; ++k)
		m.connectivity.push_back({ 3 * k, 3 * k + 1, 3 * k + 2 });

	m.fill_empty_field();
	return m;
}

static void addCard(mesh& m, float angle)
{
	const float w = 0.15f;
	const float h = 0.35f;

	const float dx = std::cos(angle) * w;
	const float dz = std::sin(angle) * w;
	const float nx = -std::sin(angle);
	const float nz = std::cos(angle);

	int k = (int)m.position.size();

	m.position.push_back({ -dx, 0, -dz });  m.normal.push_back({ nx, 0, nz });  m.uv.push_back({ 0, 0 });
	m.position.push_back({ +dx, 0, +dz });  m.normal.push_back({ nx, 0, nz });  m.uv.push_back({ 1, 0 });
	m.position.push_back({ +dx, h, +dz });  m.normal.push_back({ nx, 0, nz });  m.uv.push_back({ 1, 1 });

	m.position.push_back({ -dx, 0, -dz });  m.normal.push_back({ nx, 0, nz });  m.uv.push_back({ 0, 0 });
	m.position.push_back({ +dx, h, +dz });  m.normal.push_back({ nx, 0, nz });  m.uv.push_back({ 1, 1 });
	m.position.push_back({ -dx, h, -dz });  m.normal.push_back({ nx, 0, nz });  m.uv.push_back({ 0, 1 });

	m.connectivity.push_back({ k, k + 1, k + 2 });
	m.connectivity.push_back({ k + 3, k + 4, k + 5 });
}

static mesh generateGrassTemplate()
{
	mesh m;
	addCard(m, 0.0f);
	addCard(m, 3.14159265f / 3.0f);
	addCard(m, 2.0f * 3.14159265f / 3.0f);
	m.fill_empty_field();
	return m;
}

void landscape_structure::initialize()
{
	shader_terrain.load(project::path + "shaders/landscape/terrain.vert.glsl",
						project::path + "shaders/landscape/terrain.frag.glsl");
	shader_grass.load(project::path + "shaders/landscape/grass.vert.glsl",
					  project::path + "shaders/landscape/grass.frag.glsl");

	terrain.initialize_data_on_gpu(generateTerrain(terrain_resolution, terrain_size, height_offset), shader_terrain);

	grass.initialize_data_on_gpu(generateGrassTemplate(), shader_grass);
	grass.texture.load_and_initialize_texture_2d_on_gpu(project::path + "assets/grass.png");

	numarray<vec4> instances;
	instances.resize(grass_count);
	srand(42);
	for (int i = 0; i < grass_count; i++) {
		float spread = grass_spread;
		if ((float)rand() / RAND_MAX < grass_part_loin)
			spread = grass_spread_loin;

		float px = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * spread;
		float pz = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * spread;
		while (std::abs(px) < zone_sans_herbe && std::abs(pz) < zone_sans_herbe) {
			px = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * spread;
			pz = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * spread;
		}
		const float angle = (float)rand() / RAND_MAX * 6.2831853f;
		instances[i] = { px, terrainHeight(px, pz), pz, angle };
	}
	grass.initialize_supplementary_data_on_gpu(instances, 4, 1);
}

void landscape_structure::draw(environment_structure const& environment, vec3 const& camera_position, float time)
{
	uniform_generic_structure uniforms;
	uniforms.uniform_float["height_offset"] = height_offset;
	uniforms.uniform_float["uTime"] = time;
	uniforms.uniform_vec3["camera_position"] = camera_position;
	uniforms.uniform_float["zone_plancher"] = zone_plancher;
	uniforms.uniform_float["grass_taille"] = grass_taille;
	uniforms.uniform_float["force_vent"] = force_vent;
	uniforms.uniform_vec2["direction_vent"] = direction_vent;
	uniforms.uniform_float["grass_debut_fondu"] = grass_debut_fondu;
	uniforms.uniform_float["grass_fin_fondu"] = grass_fin_fondu;

	cgp::draw(terrain, environment, 1, false, uniforms);
	cgp::draw(grass, environment, grass_count, false, uniforms);
}
