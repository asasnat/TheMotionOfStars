#pragma once
struct ShipControls;
struct FighterControls;

extern struct ShipControls ship_controls;
extern struct FighterControls fighter_controls;

typedef enum GameState {
    GAMESTATE_SPACE,
    GAMESTATE_SHOOTER,
    GAMESTATE_SPACE_DEAD,
    GAMESTATE_SHOOTER_DEAD
} GameState;

#define MAX_LIVES 4

extern GameState gamestate;
extern int battling_horde;
extern int lives;

struct SDL_Window;
struct SDL_Renderer;

extern struct SDL_Window* window;
extern struct SDL_Renderer* renderer;

void AlienShoot(float x, float y);
