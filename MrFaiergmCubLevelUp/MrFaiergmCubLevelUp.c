
#include <SDL.h>
#include <SDL_image.h>
#include <direct.h>;


int main(int argc, char* argv[]) {
	_mkdir("assets");
	_mkdir("assets/Texture");

	SDL_Init(SDL_INIT_VIDEO);
	IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);

	SDL_Event event;

	SDL_Rect playerCollision = { 100,100,100,100 };
	SDL_Rect attackUfoCollision = { 800,50,100,200 };

	SDL_Rect playerVisual = { 0,0, 150,150 };
	SDL_Rect attackUfoVisual = { 0,0, 350,300 };

	SDL_Rect fonTextureCol = {0,0,800,600 };

	int isGameActuve = 1;
	float velocityY = 0;
	int velocityX = 0;
	int speed = 10;
	float gravity = 0.5f;
	int isOnFloor = 0;
	int gameState = 0;

	SDL_Window* window = SDL_CreateWindow(
		"MrFaiergmCubUp",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		800,
		600,
		SDL_WINDOW_SHOWN
	);

	SDL_Renderer* render = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	
	SDL_Texture* fonTexture = IMG_LoadTexture(render, "assets/Texture/fn.MrFaiergm");
	SDL_Texture* ufoCat = IMG_LoadTexture(render, "assets/Texture/CtUFO.mrfaiergm");
	SDL_Texture* attackUFO = IMG_LoadTexture(render, "assets/Texture/ufoAtk.MrFaiergm");

	while (isGameActuve == 1) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) {
				isGameActuve = 0;
			}
			if (event.type == SDL_KEYDOWN) {
				if (event.key.keysym.scancode == SDL_SCANCODE_SPACE) {
					if (event.key.repeat == 0) {
						velocityY = -10;
					}
				}

			}

		}
		if (SDL_HasIntersection(&playerCollision, &attackUfoCollision)) {

		}
		attackUfoCollision.x -= 5;
		if (attackUfoCollision.x < -150) {
			attackUfoCollision.x = 800;
		}
		playerCollision.y += velocityY;
		playerCollision.x += velocityX;
		velocityY += gravity;


		playerVisual.x = playerCollision.x - (playerVisual.w - playerCollision.w) / 2;
		playerVisual.y = playerCollision.y - (playerVisual.h - playerCollision.h) / 2;
		attackUfoVisual.x = attackUfoCollision.x - (attackUfoVisual.w - attackUfoCollision.w) / 2;
		attackUfoVisual.y = attackUfoCollision.y - (attackUfoVisual.h - attackUfoCollision.h) / 2;


		SDL_SetRenderDrawColor(render, 127, 127, 127, 255);

		SDL_RenderClear(render);

		if (gameState == 0) {
			SDL_RenderCopy(render, fonTexture, NULL, &fonTextureCol);

			SDL_RenderCopy(render, ufoCat, NULL, &playerVisual);

			SDL_RenderCopy(render, attackUFO, NULL, &attackUfoVisual);

			SDL_SetRenderDrawColor(render, 232, 232, 232, 255);
		}


		SDL_RenderPresent(render);
	}
	SDL_DestroyTexture(fonTexture);
	SDL_DestroyTexture(ufoCat);
	SDL_DestroyTexture(attackUFO);
	SDL_DestroyWindow(window);
	SDL_DestroyRenderer(render);
	SDL_Quit;
}