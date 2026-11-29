#include "environment.hpp"

float project::gui_scale = 1.0f;
bool project::debug = false;
bool project::fps_limiting = true;
float project::fps_max=60.0f;
bool project::vsync=true;
float project::initial_window_size_width  = 0.5f;
float project::initial_window_size_height = 0.5f;

std::string project::path = "";

void environment_structure::send_opengl_uniform(opengl_shader_structure const& shader, bool expected) const
{
	opengl_uniform(shader, "projection", camera_projection, expected);
	opengl_uniform(shader, "view", camera_view, expected);
	opengl_uniform(shader, "light", light, false);

	uniform_generic.send_opengl_uniform(shader, expected);
}
