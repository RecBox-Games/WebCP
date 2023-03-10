#include "../includes/controller.h"
#include <emscripten.h>

Context ctx;


void initPositions(void)
{
	ControllerButton *button;

	// for (int i = 0; i < 4; i++)
	// {
	// 	button = &((ControllerButton *)(&ctx))[i];
	// 	button->sprite._dst.w = ctx.display->win_w / 13;
	// 	button->sprite._dst.h = button->sprite._dst.w / 0.8;
	// }

	ctx.hexagon.dst->w = ctx.display->win_h / 6;
	ctx.hexagon.dst->h = ctx.hexagon.dst->w;
	ctx.hexagon.dst->x = ctx.display->win_w / 8;
	ctx.hexagon.dst->y = ctx.display->win_h / 4 + (ctx.hexagon.dst->h / 2);

	ctx.select.sprite.dst->w = ctx.display->win_w / 2;
	ctx.select.sprite.dst->h = ctx.select.sprite.dst->w / 1.4;
	ctx.select.sprite.dst->x = ctx.display->win_w - (ctx.display->win_w / 4) - (ctx.select.sprite.dst->w / 2);
	ctx.select.sprite.dst->y = ctx.display->win_h / 3 - (ctx.select.sprite.dst->h / 2);

	ctx.back.sprite.dst->w = ctx.display->win_w / 4;
	ctx.back.sprite.dst->h = ctx.back.sprite.dst->w / 1.2;
	ctx.back.sprite.dst->x =( ctx.display->win_w / 2) - (ctx.back.sprite.dst->w / 2);
	ctx.back.sprite.dst->y = ctx.display->win_h - (ctx.display->win_h / 5) - ctx.back.sprite.dst->h;


	ctx.left.sprite._dst.x = ctx.hexagon.dst->x - ctx.hexagon.dst->w  -  (ctx.hexagon.dst->w / 4);
	ctx.left.sprite._dst.y = ctx.hexagon.dst->y;
	ctx.left.sprite._dst.w = ctx.hexagon.dst->w;
	ctx.left.sprite._dst.h = ctx.hexagon.dst->w / 0.8;

	ctx.right.sprite._dst.x = ctx.hexagon.dst->x + ctx.hexagon.dst->w  +  (ctx.hexagon.dst->w / 3);
	ctx.right.sprite._dst.y = ctx.hexagon.dst->y;
	ctx.right.sprite._dst.w = ctx.hexagon.dst->w;
	ctx.right.sprite._dst.h = ctx.hexagon.dst->w / 0.8;


	ctx.up.sprite._dst.x = ctx.hexagon.dst->x + (ctx.hexagon.dst->w / 8);
	ctx.up.sprite._dst.y = ctx.hexagon.dst->y + ctx.hexagon.dst->w + (ctx.hexagon.dst->w / 4);
	ctx.up.sprite._dst.w = ctx.hexagon.dst->w;
	ctx.up.sprite._dst.h = ctx.hexagon.dst->w / 0.8;

	ctx.down.sprite._dst.x = ctx.hexagon.dst->x + (ctx.hexagon.dst->w / 8);
	ctx.down.sprite._dst.y = ctx.hexagon.dst->y - ctx.hexagon.dst->h - (ctx.hexagon.dst->h / 4);
	ctx.down.sprite._dst.w = ctx.hexagon.dst->w;
	ctx.down.sprite._dst.h = ctx.hexagon.dst->w / 0.8;

	 ctx.hexagon.dst->w *= 1.2;
	 ctx.hexagon.dst->h *= 1.2;
}

void init(void)
{
	double angle;
	SDL_Texture *tex;
	SDL_Surface *surf;
	ControllerButton *button;
	SDLX_Init("Client", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 768, 1366, 0);
	ctx.display = SDLX_DisplayGet();

	surf = IMG_Load("assets/arrow.png");
	tex = SDL_CreateTextureFromSurface(ctx.display->renderer, surf);
	SDL_FreeSurface(surf);

	angle = 0;
	for (int i = 0; i < 4; i++)
	{
		button = &((ControllerButton *)(&ctx))[i];
		SDLX_SpriteCreate(&button->sprite, 1, tex);
		SDLX_ButtonCreate(&button->button, &button->sprite._dst);
		button->sprite.src = NULL;
		button->sprite.angle = angle;
		angle += 90;
	}

	surf = IMG_Load("assets/hexagon.png");
	tex = SDL_CreateTextureFromSurface(ctx.display->renderer, surf);
	SDL_FreeSurface(surf);
	SDLX_SpriteCreate(&ctx.hexagon, 1, tex);
	ctx.hexagon.src = NULL;


	surf = IMG_Load("assets/confirm.png");
	tex = SDL_CreateTextureFromSurface(ctx.display->renderer, surf);
	SDL_FreeSurface(surf);
	SDLX_SpriteCreate(&ctx.select.sprite, 1, tex);
	SDLX_ButtonCreate(&ctx.select.button, ctx.select.sprite.dst);
	ctx.select.sprite.src = NULL;

	surf = IMG_Load("assets/back.png");
	tex = SDL_CreateTextureFromSurface(ctx.display->renderer, surf);
	SDL_FreeSurface(surf);
	SDLX_SpriteCreate(&ctx.back.sprite, 1, tex);
	SDLX_ButtonCreate(&ctx.back.button, ctx.back.sprite.dst);
	ctx.back.sprite.src = NULL;

}

void core(void)
{
	SDLX_RenderReset(ctx.display);
	SDLX_RenderQueueFlushAll();
	window_events(&ctx);
	SDLX_InputUpdate();
	SDLX_ButtonUpdate();

	if (ctx.left.button.triggered == SDLX_KEYUP)
		sendMessage("left");
	if (ctx.right.button.triggered == SDLX_KEYUP)
		sendMessage("right");
	if (ctx.up.button.triggered == SDLX_KEYUP)
		sendMessage("up");
	if (ctx.down.button.triggered == SDLX_KEYUP)
		sendMessage("down");
	if (ctx.back.button.triggered == SDLX_KEYUP)
		sendMessage("back");
	if (ctx.select.button.triggered == SDLX_KEYUP)
		sendMessage("select");

	SDLX_RenderQueuePush(&ctx.left.sprite);
	SDLX_RenderQueuePush(&ctx.right.sprite);
	SDLX_RenderQueuePush(&ctx.up.sprite);
	SDLX_RenderQueuePush(&ctx.down.sprite);
	SDLX_RenderQueuePush(&ctx.back.sprite);
	SDLX_RenderQueuePush(&ctx.select.sprite);
	SDLX_RenderQueuePush(&ctx.hexagon);
	SDLX_RenderAll(ctx.display);
	SDL_RenderPresent(ctx.display->renderer);
}

int main()
{
	init();
	initPositions();
	initConnection(&ctx);
	#ifdef __EMSCRIPTEN__
			emscripten_set_main_loop(core, 0, 1);
	#endif
	#ifndef __EMSCRIPTEN__
		while(1)
			core();
	#endif
}
