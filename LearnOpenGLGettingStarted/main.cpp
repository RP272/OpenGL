#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "PerlinNoise.hpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
	std::cout << "Window resized!!! New width: " << width << " New height: " << height << std::endl;
}

void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}

int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(monitor);
	const int WIDTH = mode->width;
	const int HEIGHT = mode->height;
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "LearnOpenGL", monitor, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glViewport(0, 0, WIDTH, HEIGHT);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// Setup Perlin Noise color picking
	const siv::PerlinNoise::seed_type seed1 = 123456u;
	const siv::PerlinNoise::seed_type seed2 = 654321u;
	const siv::PerlinNoise::seed_type seed3 = 333333u;
	const siv::PerlinNoise perlinRed{ seed1 };
	const siv::PerlinNoise perlinGreen{ seed2 };
	const siv::PerlinNoise perlinBlue{ seed3 };
	unsigned long long a = ULLONG_MAX;
	float speed = 0.005;
	// Render loop. Every iteration of this loop produces single frame. 
	while (!glfwWindowShouldClose(window)) {
		//input
		processInput(window);

		// rendering commands here
		a += 1;
		float r = abs(perlinRed.noise1D(a * speed));
		float g = abs(perlinGreen.noise1D(a * speed));
		float b = abs(perlinBlue.noise1D(a * speed));
		//std::cout << r << " " << g << " " << b << std::endl;
		glClearColor(r, g, b, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// check and call events and swap the buffers
		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	glfwTerminate();
	return 0;
}