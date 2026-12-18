#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include"chip8.h"
#include<GLFW/glfw3.h>
#include<AL/al.h>
#include<AL/alc.h>
#include "dr_wav.h"
#include <string>
#include<Windows.h>
#define tickspeed 1.0/60.0

ALCdevice* device;
ALCcontext* context;
ALuint buffer;
ALuint source;

void loadwave(const char* filename, ALenum* format, uint8_t** Donne, int* size, uint32_t* SampleR) {
	FILE* f = NULL;
	f = fopen(filename, "rb");
	if (f == NULL) {
		printf("ERROR AUDIO FILE COULD NOT BE LOADED"); return;
	}

	char ID[5];
	ID[4] = '\0';
	fseek(f, 12, SEEK_SET);
	fread(ID, 4, 1, f); 
	uint32_t chunksize = 0;

	

	short int channel;
	fseek(f, 6, SEEK_CUR);
	fread(&channel, sizeof(channel), 1, f);

	uint32_t samplerate;
	fread(&samplerate, sizeof(samplerate), 1, f);
	*SampleR = samplerate;

	short int BitDepth;
	fseek(f, 6, SEEK_CUR);
	fread(&BitDepth, sizeof(BitDepth), 1, f);

	fread(ID, 4, 1, f);

	chunksize = 0;
	while (strncmp(ID,"data",4) != 0) {
		fread(&chunksize, 4, 1, f);
		fseek(f, chunksize, SEEK_CUR);
		fread(ID, 4, 1, f);
	}

	int datasize;

	fread(&datasize, 4, 1, f);
	*size = datasize;


	uint8_t* data = (uint8_t*)malloc(datasize);
	fread(data, datasize, 1, f);
	*Donne = data;

	switch (channel) {
	case 1: // MONO 
		switch (BitDepth)
		{
		case 8:
			*format = AL_FORMAT_MONO8;
			break;
		case 16:
			*format = AL_FORMAT_MONO16;
			break;
		default:
			printf("ERROR NOT A VALID BIT RATE FOR SOME REASON");
			break;
		}
		  
		break;
	case 2: // STEROE
		switch (BitDepth)
		{
		case 8:
			*format = AL_FORMAT_STEREO8;
			break;
		case 16:
			*format = AL_FORMAT_STEREO16;
			break;
		default:
			printf("ERROR NOT A VALID BIT RATE FOR SOME REASON");
				break;
		}
		break;
	default:
		printf("ERROR NOT A VALID BIT RATE FOR SOME REASON");
		break;
	}
	fclose(f);
	return;
}

ALuint SoundInit() {

	device =	alcOpenDevice(nullptr);
	context =  alcCreateContext(device,NULL);

	alcMakeContextCurrent(context);

	
	alGenBuffers(1, &buffer);


	ALenum format;
	int size;
	uint32_t samplerate;
	uint8_t* data;

	loadwave("C:\\Users\\jules\\Downloads\\8-bit-logo-291104.wav", &format, &data, &size, &samplerate);

	alBufferData(buffer, format, data, size, samplerate);
	free(data);
    

	
	alGenSources(1, &source);
	alSourcei(source, AL_BUFFER, buffer);
	alSourcei(source, AL_LOOPING, AL_TRUE);
	
	return source;
}


void soundterminate() {
	alDeleteSources(1, &source);
	alDeleteBuffers(1, &buffer);
	alcDestroyContext(context);
	alcCloseDevice(device);
	return;
}

void timerdec(chip8* c8) {
	double time = glfwGetTime();
	static double lasttime = glfwGetTime();
	double deltatime = time - lasttime;
	while (deltatime >= tickspeed) {
		if (c8->st > 0) {
			c8->st--;
		}
		if (c8->dt > 0) {
			c8->dt--;
		}
		deltatime -= tickspeed;
		lasttime += tickspeed;
	}
	return;
}