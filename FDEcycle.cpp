#include<iostream>
#include<stdlib.h>
#include<time.h>	
#include"graphics.h"
#include"chip8.h"




void execute(chip8* c8, uint16_t opcode) {

	switch (opcode & 0xF000)    // treating the leftmost nibble
	{


	case 0x1000:  // jmp to nnn
		c8->pc = (opcode & 0x0FFF) - 2; //So when increment PC it lands on nnn
		break;

	case 0x2000: // CALL
	{
		c8->sp++;
		c8->stack[c8->sp] = c8->pc + 2;
		int nnn = (opcode & 0x0fff);
		c8->pc = nnn - 2;
		break;
	}
	case 0x3000: //SE Vx, byte
	{
		int x = (opcode & 0x0f00) >> 8;
		int kk = (opcode & 0x00ff);
		if (c8->v[x] == kk) c8->pc += 2;
	}
	break;


	case 0x4000: //SNE Vx, byte
	{
		int x = (opcode & 0x0f00) >> 8;
		int kk = (opcode & 0x00ff);
		if (c8->v[x] != kk) c8->pc += 2;
		break;
	}
	case 0x5000: // SE Vx, Vy
	{
		int x = (opcode & 0x0F00) >> 8;
		int y = (opcode & 0x00f0) >> 4;
		if (c8->v[x] == c8->v[y]) c8->pc += 2;
		break;
	}

	case 0x8000:
		switch (opcode & 0x000f)
		{
		case 0x0000: // LD Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;

			c8->v[x] = c8->v[y];

			break;
		}
		case 0x0001: // OR Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;
			
			c8->v[x] = (c8->v[x] | c8->v[y]);

			break;
		}

		case 0x0002: //AND Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;

			c8->v[x] = (c8->v[x] & c8->v[y]);

			break;
		}
		
		case 0x0003: //XOR Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;

			c8->v[x] = (c8->v[x] ^ c8->v[y]);

			break;
		}
		
		case 0x0004: //ADD Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;
			uint8_t res = c8->v[x] + c8->v[y];
			uint8_t carry = 0;
			if (res < c8->v[x] || res < c8->v[y]) carry = 1;
			c8->v[x] = res;
			c8->v[0xf] = carry;
			break;
		}

		case 0x0005: // SUB Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;
			uint8_t res = c8->v[x] - c8->v[y];

			uint8_t carry = 0;
			if (c8->v[x] >= c8->v[y]) carry = 1;
		
			c8->v[x] = res,
		    c8->v[0xf] = carry;
			
			break;
		}

		case 0x0006: // SHR Vx {, Vy}
		{
			bool toggle = false;
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;

			if (toggle) {
				uint8_t carry = (c8->v[y] & 0x01);
				c8->v[x] = c8->v[y] >> 1;
				c8->v[0xf] = carry;
			}
			else {
				uint8_t carry = (c8->v[x] & 0x01);
				c8->v[x] >>= 1;
				c8->v[0xf] = carry; 
			}

			break;
		}


		case 0x0007: //SUBN Vx, Vy
		{
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;
			uint8_t NOcarry = 0 ;
			if (c8->v[y] >= c8->v[x]) NOcarry = 1;
			c8->v[x] = c8->v[y] - c8->v[x];
			c8->v[0xf] = NOcarry;

			break;
		}


		case 0x000E: // SHL Vx {, Vy}
		{
			bool toggle = false;
			int x = (opcode & 0x0f00) >> 8;
			int y = (opcode & 0x00f0) >> 4;

			if (toggle) {

				uint8_t carry = (c8->v[y] & 0x80) >> 7 ;
				c8->v[x] = c8->v[y] << 1;
				c8->v[0xf] = carry;
			}
			else {
				uint8_t carry = (c8->v[x] & 0x80) >> 7;
				c8->v[x] = c8->v[x] << 1;
				c8->v[0xf] = carry;
			}

			break;
		}
		   
		default:
			std::cout << "Not a valid opcode:" << opcode;
			printf("%x\n ", opcode);
			break;
		}
		break;
	case 0x9000: // SNE Vx, Vy
	{
		int x = (opcode & 0x0F00) >> 8;
		int y = (opcode & 0x00f0) >> 4;
		if (c8->v[x] != c8->v[y]) c8->pc += 2;
		break;
	}


	case 0x0000:
		switch (opcode)
		{
		case 0x00E0: // clear the screen
			for (int i = 0;i < 64 * 32;i++) { c8->framebuffer[i] = 0; }
			break;
		

		case 0x00EE: // RET
			c8->pc = c8->stack[c8->sp] - 2;
			c8->sp--;
			break;

		default:
			printf("%x\n ", opcode);
			std::cout << "Not a valid opcode:" << opcode;
			break;
		}
		break;


	case 0x6000: // LD Vx, byte
		c8->v[(opcode & 0x0f00) >> 8] = opcode & 0x00ff;
		break;


	case 0x7000: // ADD Vx, byte
		c8->v[(opcode & 0x0f00) >> 8] += opcode & 0x00ff;
		break;


	case 0xA000: // LD I, addr
		c8->IR = opcode & 0x0fff;
		break;

	case 0xB000: // JP V0, addr
		c8->pc = (opcode & 0x0fff) + c8->v[0] - 2;
		break;

	case 0xD000: // Draw vx,vy,N
	{
		uint8_t offsety = 0;
		uint8_t x = c8->v[(opcode & 0x0f00) >> 8];
		uint8_t y = c8->v[(opcode & 0x00f0) >> 4];
		

		uint8_t sprite = c8->RAM[c8->IR];
		uint8_t n = opcode & 0x000f;

		c8->v[0xf] = 0;

		int vf; 

		for (offsety = 0;offsety < n;offsety++) {

			sprite = c8->RAM[c8->IR + offsety];
			
			for (int i = 0;i < 8;i++) {

				int index = 64 * ( (y + offsety) % 32 ) + ( (x + i) % 64 );

				uint8_t spixel = ( sprite >> (7 - i) ) & 0x01;

				vf = c8->framebuffer[index];
				c8->framebuffer[index] ^= spixel;

				if ((vf == 1) && (c8->framebuffer[index] == 0)) { c8->v[0xf] = 1; }

			}
			
		}
		
	}
	break;
	
	case 0xc000: // RND Vx, byte
	{
		int x = (opcode & 0x0f00) >> 8; 
		uint8_t kk = (opcode & 0x00ff);

		static int initialized = 0;
		if (!initialized) {
			srand(time(NULL));
			initialized = 1;
		}
		
		uint8_t ran = (rand() % 255) + 1;
		c8->v[x] = (ran & kk);

		break;
	}

	case 0xE000:
		switch (opcode & 0x00FF)
		{
		case 0x009E: // SKP Vx
		{
			int x = (opcode & 0x0f00) >> 8;
			if (c8->keys[c8->v[x]].pressed) c8->pc += 2;
			break;
		}
		case 0x00A1: // SKNP Vx
		{ 
			int x = (opcode & 0x0f00) >> 8;
			if (!c8->keys[c8->v[x]].pressed) c8->pc += 2;
			break;
		}
		default:
			break;
		}
		break; 

	case 0xF000:
	{
		bool Increment = false;

		switch (opcode & 0x00FF)
		{



		case 0x001E: // ADD I, Vx
		{
			int x = (opcode & 0x0f00) >> 8;

			c8->IR += c8->v[x];
		}
		break;

		case 0x0029: // LD F, Vx
		{
			// FONTS ASSUMED LOADED AT ADDRESS 0x000;
			int digit = (opcode & 0x0f00) >> 8;
			c8->IR = c8->v[digit] * 5; // THE BITMAP FOR A FONT IS 5 BYTE LONG 
			break;
		}

		case 0x0033: // LD B, Vx
		{
			int x = (opcode & 0x0f00) >> 8;
			uint8_t value = c8->v[x];

			int digit = value % 10;
			value = value / 10; 

			c8->RAM[c8->IR +2] = digit; // ones

			digit = value % 10;
			value = value / 10;

			c8->RAM[c8->IR + 1] = digit;// tens

			c8->RAM[c8->IR] = value;// hundreds
 

		    break;
		}
		case 0x0055: //  LD [I], Vx
		{
			int RegNums = (opcode & 0x0f00) >> 8;
			for (int i = 0;i <= RegNums;i++) {
				c8->RAM[c8->IR + i] = c8->v[i];
			}
			if (Increment) c8->IR += RegNums + 1;
			break;
		}
		case 0x0065: // LD Vx, [I]
		{
			int RegNums = (opcode & 0x0f00) >> 8;
			for (int k = 0; k <= RegNums;k++) {
				c8->v[k] = c8->RAM[c8->IR + k];
			}
			if (Increment) c8->IR += RegNums + 1;
			break;
		}
		case 0x0007: //LD Vx, DT
		{
			int x = (opcode & 0x0f00) >> 8;
			c8->v[x] = c8->dt;
			break;
		}
		case 0x000A: // LD Vx, K
		{
			int x = (opcode & 0x0f00) >> 8;
			
			bool press = false;
				for (int i = 0;i < 16;i++) {
					if (c8->keys[i].pressed) { press = true; c8->v[x] = i; break; }
					
				}
				if (!press) { c8->pc -= 2; }
			break;
		}
		case 0x0015: //LD DT, Vx
		{
			int x = (opcode & 0x0F00) >> 8;
			c8->dt = c8->v[x];
			break;
		}
		case 0x0018: //LD ST, Vx
		{
			int x = (opcode & 0x0f00) >> 8;
			c8->st = c8->v[x];
			break;
		}
		default:
			std::cout << "Not a valid opcode:" << opcode;
			printf("%x\n ", opcode);
			break;
		}

	}
	break;
	default:
		std::cout << "Not a valid opcode:";
		printf("%x\n ", opcode);
		break;
	}


}

