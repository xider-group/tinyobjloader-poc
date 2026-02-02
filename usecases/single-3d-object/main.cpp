/*
** ETIB PROJECT, 2026
** tinyobjloader-poc
** File description:
** main
*/

#include "App.hpp"

int main(void)
{
	std::string cwd = std::filesystem::current_path();
	std::string usecaseName = cwd.substr(cwd.find_last_of("/\\") + 1);

	App app(usecaseName);

	try {
		app.run();
	} catch (const std::exception &e) {
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}