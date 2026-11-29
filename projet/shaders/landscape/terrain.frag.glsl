#version 330 core

in vec3 vNormal;
in vec2 vTexCoord;
in float vHeight;
in float vDist;
in vec3 vWorldPos;

out vec4 FragColor;

uniform vec3 camera_position;
uniform float zone_plancher;

const vec3 uSunDirection = vec3(-0.45, 0.80, 0.35);
const vec3 uSunColor = vec3(1.0, 0.92, 0.78);
const float uSunIntensity = 0.85;
const float uAmbientLight = 0.25;

float hash(vec2 p) {
	return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

float noise(vec2 p) {
	vec2 i = floor(p);
	vec2 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	return mix(
		mix(hash(i), hash(i + vec2(1,0)), f.x),
		mix(hash(i + vec2(0,1)), hash(i + vec2(1,1)), f.x),
		f.y
	);
}

vec3 terrainColor()
{
	float slope = 1.0 - vNormal.y;
	float n1 = noise(vTexCoord * 5.0);
	float n2 = noise(vTexCoord * 0.60);
	float n3 = noise(vTexCoord * 0.2);

	vec3 colorGrass1 = vec3(1.0, 0.5, 0.0);
	vec3 colorGrass2 = vec3(0.25, 0.58, 0.10);
	vec3 colorDirt1  = vec3(0.35, 0.28, 0.15);
	vec3 colorDirt2  = vec3(0.48, 0.38, 0.22);
	vec3 colorRock1  = vec3(0.42, 0.40, 0.38);
	vec3 colorRock2  = vec3(0.52, 0.48, 0.43);
	vec3 colorFog = vec3(0.18, 0.20, 0.25);

	vec3 grassColor = mix(colorGrass1, colorGrass2, 0.4 + n1 * 0.6);
	vec3 dirtColor  = mix(colorDirt1, colorDirt2, n2);
	vec3 rockColor  = mix(colorRock1, colorRock2, n1);

	vec3 color = grassColor;
	color = mix(color, dirtColor, smoothstep(0.0, 0.35, slope));
	color = mix(color, rockColor, smoothstep(0.25, 0.55, slope));
	color = mix(color, dirtColor, smoothstep(0.4, 0.9, vHeight));
	color = mix(color, colorFog, smoothstep(15.0, 70.0, vDist));

	color *= 0.88 + 0.24 * n3;

	vec3 colorGrassNear1 = mix(vec3(0.06, 0.28, 0.03), vec3(0.20, 0.50, 0.07), 0.4 + n1 * 0.6);
	vec3 colorGrassNear2 = vec3(0.42, 0.85, 0.18);
	vec3 colorGrassNear  = mix(colorGrassNear1, colorGrassNear2, 0.5);
	float nearBlend = 1.0 - smoothstep(8.0, 18.0, vDist);
	float flatness  = 1.0 - smoothstep(0.0, 0.3, slope);
	color = mix(color, colorGrassNear, nearBlend * flatness);

	return color;
}

void main()
{
	if (abs(vWorldPos.x) < zone_plancher && abs(vWorldPos.y) < zone_plancher)
		discard;

	vec3 baseColor = terrainColor();

	vec3 n = normalize(vNormal);
	float sunDiffuse = max(dot(n, normalize(uSunDirection)), 0.0);
	vec3 sunLight = uSunColor * sunDiffuse * uSunIntensity;
	vec3 litColor = baseColor * min(vec3(uAmbientLight) + sunLight, vec3(1.6));

	litColor = litColor / (litColor + vec3(0.85));
	litColor *= 1.4;

	float depth = length(vWorldPos - camera_position);
	float fogFactor = smoothstep(20.0, 65.0, depth);
	litColor = mix(litColor, vec3(0.62, 0.78, 0.95), fogFactor * 0.5);

	FragColor = vec4(litColor, 1.0);
}
