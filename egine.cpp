#include <glad\glad.h>
#include <GLFW\glfw3.h>
#include <iostream>
#include "window.h"
#include "triangle.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

int main() {
	window ARENA(800, 600, "ARENA");
	triangle firstTriangle;
	glEnable(GL_DEPTH_TEST);
	while (!ARENA.shoudclose()) {
		ARENA.clear(0.5, 0.5, 0.5);
		float speed = 0.05f;
		firstTriangle.draw();
		ARENA.update();
	}
	return 0;
}