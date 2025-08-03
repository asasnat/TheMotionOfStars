#pragma once
#include <stdbool.h>

#define MAX_EXPLOSION_PARTICLES 16

void StartExplosion(float x, float y, int duration);
void UpdateExplosion();
bool ExplosionOver();
void DrawExplosion();
