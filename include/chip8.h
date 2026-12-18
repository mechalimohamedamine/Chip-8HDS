#pragma once
#include<cstdint>
#include"GLFW/glfw3.h"
typedef struct Keys {
    bool pressed;
    int counter;
}keys;
typedef struct chip8 {
	uint8_t v[16];
	uint16_t IR;
	uint16_t pc;
	uint16_t stack[16];
	uint8_t sp; 
	uint8_t dt;
	uint8_t st;
	uint8_t RAM[4096];
	uint8_t framebuffer[64 * 32]; // the formula is pixel = y*64 + x
	Keys keys[16];
}chip8;




static const int KeysMap[16] = {
    GLFW_KEY_X, // 0 
    GLFW_KEY_1, // 1
    GLFW_KEY_2, // 2
    GLFW_KEY_3, // 3
    GLFW_KEY_Q, // 4
    GLFW_KEY_W, // 5
    GLFW_KEY_E, // 6
    GLFW_KEY_A, // 7
    GLFW_KEY_S, // 8
    GLFW_KEY_D, // 9
    GLFW_KEY_Z, // A
    GLFW_KEY_C, // B
    GLFW_KEY_4, // C
    GLFW_KEY_R, // D
    GLFW_KEY_F, // E
    GLFW_KEY_V  // F
};



void execute(chip8* c8, uint16_t opcode);
