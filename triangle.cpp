#include "triangle.h"
#include "window.h"

triangle::triangle() {
	const char* FragmentShadeSource = "#version 330 core\n"
		"out vec4 FragColor;\n"
		"uniform vec4 ourColor;\n"
		"void main() {\n"
		"   FragColor = ourColor;\n" 
		"}\n\0";
	const char* MVP = "#version 330 core\n"
		"layout(location = 0) in vec3 aPos;\n"
		"uniform mat4 model;\n"
		"uniform mat4 view;\n"
		"uniform mat4 projection;\n"
		"void main() {\n"
		"gl_Position = projection * view * model * vec4(aPos,1.0);\n"
		"}\n\0";
	float vertices[] = {
		-0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f,

		 -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,
		  0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f, -0.5f,  0.5f,

		  -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f,
		  -0.5f, -0.5f, -0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,

		   0.5f,  0.5f,  0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f,
		   0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,


		   -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,
			0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f,

			-0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,
			 0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f
	};

	glGenVertexArrays(1, &VAO); // создаем инструкции для матрицы
	glGenBuffers(1, &VBO); // создаем буффер для инфы
	glBindVertexArray(VAO); // включение инструкции
	glBindBuffer(GL_ARRAY_BUFFER, VBO); // работаем с ВБО и вершинами
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // копируем матрицу в ВБО
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0); // 0 - коорды х у z,3 брать по 3 и создать 1 точку,юзаем флоаты,не делаем числа от только 0-1,прыжок каждые 3 буквы,данные начинаются с 0
	glEnableVertexAttribArray(0); // вкл то что настроили
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	
	unsigned int vertexshader = glCreateShader(GL_VERTEX_SHADER); // переменная для регестрации шейдера вершин
	glShaderSource(vertexshader,1, &MVP, NULL); // загружаем в вертексшейдер 1 текст с названием MVP по адресу и Нулл для удобства в тексте конст чар* мы вконце просто написали \0 что б закончить
	glCompileShader(vertexshader); // включаем шейдер
	unsigned int fragmentshader = glCreateShader(GL_FRAGMENT_SHADER); // то же только для цвета
	glShaderSource(fragmentshader, 1, &FragmentShadeSource, NULL);
	glCompileShader(fragmentshader);

	triangle::shaderprogram = glCreateProgram(); // соеденяем вместе
	glAttachShader(shaderprogram, vertexshader); // соеденяем вершины
	glAttachShader(shaderprogram, fragmentshader); // соеденяем цвет
	glLinkProgram(shaderprogram); // соединение цвета и вершин вместе
	colorLoc = glGetUniformLocation(shaderprogram, "ourColor"); // где наш цвет лежит

	glDeleteShader(vertexshader);
	glDeleteShader(fragmentshader); // удаляем так как все есть в шейдер програм
}
void triangle::draw() {


	//
	glUseProgram(shaderprogram); // Включаем шейдеры

	// 1. Создаем матрицы (Математика)
	glm::mat4 model = glm::mat4(1.0f); // создаем еденичную матрицу
	glm::mat4 model2 = glm::mat4(1.0f);
	model2 = glm::translate(model2, glm::vec3(0.0f, -1.0f, 0.0f)); // перенесение
	model2 = glm::scale(model2, glm::vec3(10.0f, 0.1f, 10.0f)); // размер
	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
	glm::vec3 playerPos = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 cameraPos = playerPos + glm::vec3(0.0f, 2.5f, 4.0f);
	glm::vec3 cameraTarget = playerPos;
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
	view = glm::lookAt(cameraPos, cameraTarget, up);
	model = glm::translate(model, playerPos);
	
	// 

	//

	// 2. ПЕРЕДАЕМ матрицы в шейдер (Связь C++ и GPU)
	int modelLoc = glGetUniformLocation(shaderprogram, "model");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	glUniform4f(colorLoc, 0.2f, 0.2f, 0.2f, 1.0f);
	int viewLoc = glGetUniformLocation(shaderprogram, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

	int projLoc = glGetUniformLocation(shaderprogram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
	//
	


	//
	

	glUseProgram(shaderprogram); // юз шейдеры
	glBindVertexArray(VAO); // юз инструкцию
	glDrawArrays(GL_TRIANGLES, 0, 36); // нарисовать треугольниик 0 - откуда начать 3 - кординаты для 3 точек

	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model2));
	glUniform4f(colorLoc, 0.3f, 0.3f, 0.3f, 1.0f);
	glDrawArrays(GL_TRIANGLES, 0, 36);

}
triangle::~triangle() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shaderprogram);
}
