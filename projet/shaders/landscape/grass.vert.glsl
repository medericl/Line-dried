#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 3) in vec2 texCoord;
layout (location = 4) in vec4 aInstance;

uniform mat4 view;
uniform mat4 projection;
uniform float uTime;
uniform float height_offset;
uniform float grass_taille;
uniform float force_vent;
uniform vec2 direction_vent;
uniform float grass_debut_fondu;
uniform float grass_fin_fondu;

out vec3 vNormal;
out vec2 vTexCoord;
out float vDist;
out vec2 vWorldXZ;

float hash(vec2 p) {
	return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

float noise(vec2 p) {
	vec2 i = floor(p);
	vec2 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	return mix( mix(hash(i), hash(i + vec2(1,0)), f.x), mix(hash(i + vec2(0,1)), hash(i + vec2(1,1)), f.x), f.y);
}

void main()
{
	vec3 aInstancePos = aInstance.xyz;
	float aInstanceAngle = aInstance.w;

	float t = texCoord.y;

	float holeScale = noise(aInstancePos.xz * 0.9);
	float heightScale = (0.1 + hash(aInstancePos.xz) * 0.76);
	if (holeScale < 0.3)
		heightScale = (0.1 + hash(aInstancePos.xz) * 0.3);

	float distGrass  = length(aInstancePos.xz);
	float sizeReduce = 1.0 - smoothstep(grass_debut_fondu - 1.0, grass_fin_fondu - 1.0, distGrass);
	sizeReduce       = max(sizeReduce, 0.15);
	heightScale     *= sizeReduce;

	heightScale *= grass_taille;
	float widthScale = 1.0 + (grass_taille - 1.0) * 0.4;

	float c = cos(aInstanceAngle);
	float s = sin(aInstanceAngle);
	vec3 pos = vec3(
		(position.x * c - position.z * s) * widthScale,
		position.y * heightScale,
		(position.x * s + position.z * c) * widthScale
	);

	float tWind = max(0.0, t - 0.4) / 0.6;
	float wave1 = sin(uTime * 2.0 + aInstancePos.x * 1.5 + aInstancePos.z * 1.2);
	float wave2 = sin(uTime * 0.7 + aInstancePos.x * 2.3 + aInstancePos.z * 0.8);
	float wave = wave1 * 0.7 + wave2 * 0.3;
	float courbure = (0.9 * force_vent + wave * (0.5 + 0.5 * force_vent)) * 0.007 * grass_taille * tWind * tWind * tWind * tWind;
	pos.x += direction_vent.x * courbure;
	pos.z += direction_vent.y * courbure;

	pos += aInstancePos;

	vec3 world = vec3(pos.x, pos.z, pos.y + height_offset);
	gl_Position = projection * view * vec4(world, 1.0);

	vNormal = normalize(normal);
	vTexCoord = texCoord;
	vDist = length(aInstancePos.xz);
	vWorldXZ = aInstancePos.xz;
}
