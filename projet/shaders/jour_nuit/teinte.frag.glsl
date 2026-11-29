#version 330 core

uniform vec3 couleur_lumiere;
out vec4 FragColor;

void main()
{
	FragColor = vec4(couleur_lumiere, 1.0);
}
