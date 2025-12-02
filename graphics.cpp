#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include"chip8.h"

void framebuffersizecallback(GLFWwindow* window, int wid, int hy);
unsigned int vbo, vao, program, vshader, fshader, ebo;
GLFWwindow* window;
float vertices[] = {
	
   -1.0f, -1.0f,0.0f,  0.0f, 1.0f,  // bottom-left
	1.0f, -1.0f,0.0f,   1.0f, 1.0f,  // bottom-right
	1.0f,  1.0f,0.0f,   1.0f, 0.0f,  // top-right

	1.0f,  1.0f,0.0f,   1.0f, 0.0f,  // top-right
   -1.0f,  1.0f,0.0f,   0.0f, 0.0f,  // top-left
   -1.0f, -1.0f,0.0f,   0.0f, 1.0f   // bottom-left
};
GLFWwindow* drawinit(uint8_t framebuffer[]) {

	
	//Shaders
	const char* fragshader = "#version 330 core \n "

		"out vec4 fragcolor;\n"
		"uniform sampler2D text;\n"
		"in vec2 textcord;\n"
		"void main() { \n"
		"float r = texture(text,textcord).r;\n"
		"if( r > 0 ) {\n"
		"fragcolor = vec4(0.90f,0.50f,0.50f,1.0f);\n"
		"}\n"
		"else{fragcolor = vec4(0,0,0,1);}\n"
		"}\0";

	const char* vertexshader = "#version 330 core \n"

		"layout (location = 0) in vec3 pos; \n"
		"layout (location = 1) in vec2 atext;\n"
		"out vec2 textcord;\n"
		"void main () { \n"
		"textcord = atext;\n"
		"gl_Position =  vec4(pos,1.0); \n"

		"}\0";


	//Initalazing GlFW and the "workspace"
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Creating the window context and configuring it
	window = glfwCreateWindow(800, 600, "CHIP 8 ReZERO", NULL, NULL);
	glfwMakeContextCurrent(window);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	glfwSetFramebufferSizeCallback(window, framebuffersizecallback);
	glfwSwapInterval(1);
	glViewport(0, 0, 800, 600);



	//Texture objs
	unsigned int texture;
	glGenTextures(1, &texture);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, 64, 32, 0, GL_RED, GL_UNSIGNED_BYTE, framebuffer);

	//buffer objs
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	//shader setting
	program = glCreateProgram();
	vshader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vshader, 1, &vertexshader, NULL);
	glCompileShader(vshader);
	glAttachShader(program, vshader);
	fshader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fshader, 1, &fragshader, NULL);
	glCompileShader(fshader);
	glAttachShader(program, fshader);
	glLinkProgram(program);
	glUseProgram(program);

	glDeleteShader(fshader);
	glDeleteShader(vshader);



	glUniform1i(glGetUniformLocation(program, "text"), 0);
	//shader error check
	int success;
	char infoLog[512];
	glGetShaderiv(vshader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(vshader, 512, NULL, infoLog);
		std::cout << "Vertex Shader Error: " << infoLog << std::endl;
	}
	glGetShaderiv(fshader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(fshader, 512, NULL, infoLog);
		std::cout << "Fragment Shader Error: " << infoLog << std::endl;
	}
	return window;
}
 void draw(uint8_t framebuffer[]){
		glClearColor(0.20f, 0.20f, 0.20f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 64, 32, GL_RED, GL_UNSIGNED_BYTE, framebuffer);
		glDrawArrays(GL_TRIANGLES, 0, 6);
		glfwSwapBuffers(window);
		
}
void drawterminat(){
	glDeleteBuffers(1, &vbo);
	glDeleteVertexArrays(1, &vao);
	glDeleteProgram(program);

	glfwTerminate();
}





void framebuffersizecallback(GLFWwindow*, int wid, int hy)
{
	glViewport(0, 0, wid, hy);
}


void KeyUpdate(chip8* c8){
	for (int i = 0; i < 16;i++) {
		
		if (glfwGetKey(window, KeysMap[i]) == GLFW_PRESS) { c8->keys[i].pressed = 1;c8->keys[i].counter = 0; }
		else {
			if (c8->keys[i].counter == 0) { c8->keys[i].pressed = 0; }
			else c8->keys[i].counter--;
		}
	}
}