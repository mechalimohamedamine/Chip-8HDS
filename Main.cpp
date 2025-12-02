#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include <fstream>
#include<stack>
#include<cstdint>
#include<vector>
#include<AL/al.h>
#include<AL/alc.h>
#include"graphics.h"
#include"SandT.h"
#include "chip8.h"

int InstructionRate =1500;



void ChipInit(chip8* c8) {
	// loading the fonts into ram
	uint8_t fonts[80] = {
0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
0x20, 0x60, 0x20, 0x20, 0x70, // 1
0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
0x90, 0x90, 0xF0, 0x10, 0x10, // 4
0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
0xF0, 0x10, 0x20, 0x40, 0x40, // 7
0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
0xF0, 0x90, 0xF0, 0x90, 0x90, // A
0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
0xF0, 0x80, 0x80, 0x80, 0xF0, // C
0xE0, 0x90, 0x90, 0x90, 0xE0, // D
0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
0xF0, 0x80, 0xF0, 0x80, 0x80  // F}
	};
	memcpy(c8->RAM, fonts, sizeof(fonts));
	//  make the program pointer point to 0x200
	c8->pc = 0x200;
	c8->IR = 0x0;
	c8->st = 0;
	c8->dt = 0;
	c8->sp = 0;
	memset(c8->v, 0, sizeof(c8->v));
	memset(c8->framebuffer, 0, sizeof(c8->framebuffer));
	memset(c8->keys, 0, sizeof(c8->keys));
	memset(c8->stack, 0, sizeof(c8->stack));
	
}
int loadROM(chip8* c8, const char* ROMfile) {

	FILE* f = fopen(ROMfile, "rb");
	if (!f) { std::cout << "COULD NOT READ ROM FILE" << std::endl; return 0; }


	fseek(f, 0, SEEK_END);
	int ROMsize = ftell(f);
	if (ROMsize > (sizeof(c8->RAM) - 0x200)) { std::cout << "ROM TOO LARGE BITCH." << std::endl; return 0; }


	// clear RAM after 0x200
	memset(c8->RAM + 0x200, 0, sizeof(c8->RAM) - 0x200);


	rewind(f);
	fread(c8->RAM + 0x200, ROMsize, 1, f);


	fclose(f);

	return 1;

}
void FDEcycle(chip8* c8) {
	static double lasttime = glfwGetTime();
	double time = glfwGetTime();
	double deltatime = time - lasttime;

	// How many instructions should we execute this frame?
	int InstNumber = (int)(deltatime * InstructionRate);


	if (InstNumber > 0) {
		 lasttime += InstNumber / (float)InstructionRate; // advance clock by exact steps
	}

	while (InstNumber > 0) {
		uint16_t opcode = (c8->RAM[c8->pc] << 8) | c8->RAM[c8->pc + 1];
		execute(c8, opcode);
		c8->pc += 2;
	
		InstNumber--;
	}
}





int main(int count,char* args[]) {	
	chip8 c8;
	ChipInit(&c8);
	if (!loadROM(&c8, args[1])) return -1;
	GLFWwindow * window =drawinit(c8.framebuffer);
   ALuint source = 	SoundInit();
   timerdec(&c8);
   alSourcef(source, AL_PITCH, 1.50f);

	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		KeyUpdate(&c8);
	    FDEcycle(&c8);

		if (c8.st > 0) { alSourcePlay(source); }
		else alSourcePause(source);
	
		timerdec(&c8);
	
		draw(c8.framebuffer);
		
	}
	soundterminate();
	drawterminat();
	return 0;
}

