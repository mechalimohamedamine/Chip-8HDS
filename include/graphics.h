#pragma once
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include "chip8.h"

void KeyUpdate(chip8* c8);
void draw(uint8_t framebuffer[]);
GLFWwindow* drawinit(uint8_t framebuffer[]);
void drawterminat();


