#pragma once
#include "chip8.h"
#include<AL/al.h>
#include<AL/alc.h>

ALuint SoundInit();
void soundterminate();
void timerdec(chip8* c8);

