#include "hypotf.h"

float SO_hypotf(float x, float y)
{
    float square_x = x * x, square_y = y * y;
    return SDL_sqrtf(square_x + square_y);
}
