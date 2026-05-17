#pragma once

#include <iostream>
#include <glad\glad.h>
#include <GLFW\glfw3.h>

class window {
public:
	GLFWwindow* glfwwindow;
	window(int width, int hight, const char* title);
	
	bool shoudclose();

	void clear(float r,float g, float b);

	void update();

	~window();
	
};
