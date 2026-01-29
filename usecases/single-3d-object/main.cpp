/*
** ETIB PROJECT, 2026
** tinyobjloader-poc
** File description:
** main
*/

#include "App.hpp"

int main(void)
{
	App app;

	try {
		app.run();
	} catch (const std::exception &e) {
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}