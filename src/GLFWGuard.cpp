#include "GLFWGuard.h"
#include "GLFW\glfw3.h"
#include <stdexcept>

GLFWGuard::GLFWGuard() {
	if (!glfwInit()) {
		throw std::runtime_error("Failed to initialise GLFW");
	}
}

GLFWGuard::~GLFWGuard() {
	glfwTerminate() ;
}