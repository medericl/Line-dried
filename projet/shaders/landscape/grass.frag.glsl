#version 330 core

in vec3 vNormal;
in vec2 vTexCoord;
in float vDist;
in vec2 vWorldXZ;

out vec4 FragColor;

uniform sampler2D image_texture;
uniform float grass_debut_fondu;
uniform float grass_fin_fondu;

const vec3 uSunDirection = vec3(-0.45, 0.80, 0.35);
const float uSunIntensity = 0.85;

float hash(vec2 p) {
	return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);
}

void main()
{
	float fadeStart = grass_debut_fondu;
	float fadeEnd   = grass_fin_fondu;
	float fadeFactor = smoothstep(fadeStart, fadeEnd, vDist);
	if (fadeFactor > hash(vWorldXZ * 7.3 + vec2(0.5)))
		discard;

	vec4 texColor = texture(image_texture, vec2(vTexCoord.x, 1.0 - vTexCoord.y));
	if (texColor.a < 0.65)
		discard;
	float t = vTexCoord.y;

	vec3 colorBase = vec3(0.08, 0.35, 0.04);
	vec3 colorTip  = vec3(0.42, 0.85, 0.18);

	vec3 grassColor = mix(colorBase, colorTip, t * t) * texColor.rgb * 2.0;

	float diffuse = clamp(max(dot(vec3(0.0, 1.0, 0.0), normalize(uSunDirection)), 0.0) * uSunIntensity, 0.0, 1.0);
	grassColor = grassColor * (0.55 + diffuse * 0.45);
	grassColor *= mix(vec3(1.0), vec3(1.04, 1.02, 0.94), diffuse);
	grassColor  = mix(grassColor, vec3(0.84, 0.96, 0.72), 0.13);
	grassColor  = grassColor / (grassColor + vec3(0.85));
	grassColor *= 1.34;

	FragColor = vec4(grassColor, 1.0);
}
