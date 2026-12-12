#include "graphics.h"
#include "game.h"
#include "config.h"++

void update(float ms)
{
	Game* game = reinterpret_cast<Game*>(graphics::getUserData());
	game->update(ms);
}

void draw()
{
	Game* game = reinterpret_cast<Game*>(graphics::getUserData());
	game->draw();
}

int main()
{
	Game mygame;

	// Create a 1200x675 window
	graphics::createWindow(WINDOW_WIDTH, WINDOW_HIGHT, "Omonoia Adventure");

	// Borderless fullscreen. SGG requires this call right after the window creation
	if (START_FULLSCREEN)
		graphics::setFullScreen(true);

	graphics::setUserData(&mygame);

	graphics::setDrawFunction(draw);
	graphics::setUpdateFunction(update);

	// Create a 1000x562.5 canvas and fit it in the window. The picture keeps its proportions
	// on any screen, and the empty space around it (if any) is black
	graphics::setCanvasSize(CANVAS_WIDTH, CANVAS_HIGHT);
	graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

	graphics::Brush window_background;
	window_background.fill_color[0] = 0.0f;
	window_background.fill_color[1] = 0.0f;
	window_background.fill_color[2] = 0.0f;
	graphics::setWindowBackground(window_background);

	mygame.init();

	// Start the loop of the window
	graphics::startMessageLoop();

	return 0;
}
