#include "window.h"

window::window(int width, int hight, const char* title) {
	glfwInit();
	glfwwindow = glfwCreateWindow(width, hight, "ARENA", NULL, NULL);
	if (!glfwwindow) {
		std::cout << "error";
		glfwTerminate();
	}
	glfwMakeContextCurrent(glfwwindow);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		glEnable(GL_DEPTH_TEST); // пока хз
	}
}
	bool window::shoudclose() {
		return glfwWindowShouldClose(glfwwindow);
}
	void window::clear(float r, float g, float b) {
		glClearColor(r, g, b, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // очистка цвета хз пока зачем
		glClear(GL_COLOR_BUFFER_BIT);
	}
	void window::update() {
		glfwSwapBuffers(glfwwindow);
		glfwPollEvents();

	}
	window::~window() {
		glfwDestroyWindow(glfwwindow);
		glfwTerminate();
	}