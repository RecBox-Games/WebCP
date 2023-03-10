#ifndef SPLENDOR_H
# define SPLENDOR_H

#include "SDLX/SDLX.h"

typedef struct ControllerButton
{
	// char message[MSG_LEN];
	SDLX_Button button;
	SDLX_Sprite sprite;
}			ControllerButton;

typedef struct Context
{
	ControllerButton right;
	ControllerButton up;
	ControllerButton left;
	ControllerButton down;
	ControllerButton back;
	ControllerButton select;
	SDLX_Sprite hexagon;
	SDLX_Display *display;
}	Context;

void window_events(Context *ctx);
void initConnection(Context *context);
void sendMessage(char *message);
void initPositions(void);
#endif
