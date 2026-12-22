#pragma once
#include <string>

// ---------------------------------------------------------------------------
// Global settings of the game
// ---------------------------------------------------------------------------

#define ASSET_PATH "assets\\"
#define WINDOW_WIDTH 1200
#define WINDOW_HIGHT 675
#define CANVAS_WIDTH 1000
#define CANVAS_HIGHT 562.5f

// All the pictures of the game (backgrounds, title, story) are 16:9, so the window and the
// canvas are 16:9 too (1200x675 and 1000x562.5). Then nothing looks stretched and the round
// things in the pictures (like the fountain) stay round.

// Number of story_slide_N.png images shown after the title screen
#define STORY_SLIDE_COUNT 5

// Number of run_slide_N.png images of the second story (from Victoria square to the AUEB building)
#define RUN_STORY_SLIDE_COUNT 6

// Number of office_slide_N.png images of the story in the office of professor GP (the dialogue
// before the questions)
#define OFFICE_STORY_SLIDE_COUNT 7

// Number of tunnel_slide_N.png images of the easter egg story (from Victoria station through the
// tunnels to the AUEB building)
#define TUNNEL_STORY_SLIDE_COUNT 8

// Number of early_office_slide_N.png images: the story in the office when the player took the
// tunnels and is on time (no questions)
#define EARLY_OFFICE_STORY_SLIDE_COUNT 4

// How many questions of the quiz the player has to answer correctly to pass
#define QUIZ_PASS_SCORE 2

// Player sprite is a square of PLAYER_SIZE x PLAYER_SIZE canvas units
#define PLAYER_SIZE 90.0f

// Size of the invisible square that collides with the obstacles (half of its side).
// It is much smaller than the sprite, so the player can walk close to the objects and the
// forbidden area around each obstacle is small. Bigger value = harder to pass between things.
#define PLAYER_COLLISION_HALF_SIZE 25.0f

// Where the player starts inside a location
#define PLAYER_START_X (CANVAS_WIDTH / 2.0f)
#define PLAYER_START_Y (CANVAS_HIGHT / 1.14f)

// The player appears this many milliseconds after the program started
#define PLAYER_SPAWN_DELAY_MS 1000.0f

// The player can interact with an object (e.g. a metro entrance) when it is
// at most this many canvas units away from the edge of the object's blocked zone
#define INTERACT_RANGE 60.0f

// Start in windowed fullscreen (borderless window that covers the whole screen)
#define START_FULLSCREEN true

// Scene changes fade to black and back: this is the duration of each half, in milliseconds
#define FADE_DURATION_MS 250.0f

// The coins the player has when the game starts
#define START_COINS 1

// How long a message ("The bottle has been washed!") stays on the screen, in milliseconds
#define MESSAGE_DURATION_MS 2800.0f

// The coins the kiosk pays for a clean bottle
#define CLEAN_BOTTLE_PRICE 1

// The coins a ticket of the metro costs
#define TICKET_PRICE 2

// The coins the player gives to the homeless man each time
#define BEGGAR_GIFT 1

// What the salesman of the kiosk says when the player has nothing to sell (and nothing he refuses)
#define KIOSK_GREETING "I buy empty glass bottles!"

// Number of slots of the inventory
#define INVENTORY_SLOTS 7

// The font of the texts of the game (in the assets folder)
#define UI_FONT "JetBrainsMono-Bold.ttf"

// Show a thin white outline of the area each obstacle forbids to the player (debug helper).
// false = the collision boxes are invisible.
#define DEBUG_DRAW_COLLISION_BOXES true

// The background pictures (omonia_bg.png, metro_bg.png) are 1280x720 pixels and are
// stretched over the whole canvas. Obstacles are measured in pixels of the picture,
// so they always fit the artwork, whatever the canvas size is.
#define BG_IMAGE_WIDTH 1280.0f
#define BG_IMAGE_HEIGHT 720.0f

inline float imageToCanvasX(float image_x) { return image_x * CANVAS_WIDTH / BG_IMAGE_WIDTH; }
inline float imageToCanvasY(float image_y) { return image_y * CANVAS_HIGHT / BG_IMAGE_HEIGHT; }

// Builds the path of an image inside the assets folder
inline std::string assetPath(const std::string& file_name)
{
	return std::string(ASSET_PATH) + file_name;
}