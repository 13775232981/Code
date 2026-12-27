#include "stdint.h"


#ifndef MODE_STATE_NOW
#define MODE_STATE_NOW

typedef enum
{
	MODE_LESS = 0,
	MODE_HAND = 1,
	MODE_COM = 2,
}ModeState;

extern volatile ModeState mode;
extern volatile uint16_t angle_hand;
extern volatile uint16_t angle_com;

#endif
