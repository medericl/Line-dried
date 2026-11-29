#version 330 core

layout (location = 0) in vec3 vertex_position;
layout (location = 1) in vec3 vertex_normal;
layout (location = 3) in vec2 vertex_uv;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float height_offset;

out vec3 vNormal;
out vec2 vTexCoord;
out float vHeight;
out float vDist;
out vec3 vWorldPos;

void main()
{
	vec4 world = model * vec4(vertex_position, 1.0);
	gl_Position = projection * view * world;

	vec3 n = normalize(mat3(model) * vertex_normal);
	vNormal = vec3(n.x, n.z, n.y);

	vTexCoord = vertex_uv;
	vHeight = world.z - height_offset;
	vDist = length(world.xy);
	vWorldPos = world.xyz;
}
