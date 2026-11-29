#include "cgp/cgp.hpp"

#include "application.hpp"

#include "scene.hpp"

int main(int argc, char* argv[])
{
	for (int i = 1; i < argc; ++i) {
		if (std::string(argv[i]) == "--debug")
			project::debug = true;
	}

	scene_structure scene;
	application_structure app;
	app.initialize(argv[0], &scene);

	app.start_loop();

	return 0;
}
