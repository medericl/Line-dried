#pragma once

#include "cgp/cgp.hpp"

using namespace cgp;

struct environment_structure : environment_generic_structure
{
	vec3 background_color = {0.55f, 0.75f, 0.95f};

	mat4 camera_view;

	mat4 camera_projection;

	vec3 light = {1,1,1};

	uniform_generic_structure uniform_generic;

	void send_opengl_uniform(opengl_shader_structure const& shader, bool expected = default_expected_uniform) const override;
};

struct project {
	static std::string path;

	static float gui_scale;

	static bool debug;

	static bool fps_limiting;
	static float fps_max;
	static bool vsync;

	static float initial_window_size_width;
	static float initial_window_size_height;
};
