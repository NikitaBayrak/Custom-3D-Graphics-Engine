#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


class triangle {
public:
	triangle();
	~triangle();
	int colorLoc;
	void draw();
private:
	unsigned int VBO,VAO,shaderprogram; // для видеокарты баферы
};
