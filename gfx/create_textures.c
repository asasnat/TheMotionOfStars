#include "create_textures.h"
#include "earth2.h"

SDL_Texture* ship_texture;
SDL_Texture* ship_burn_texture;
SDL_Texture* alien_texture;
SDL_Texture* alien_step_texture;
SDL_Texture* station_texture;
SDL_Texture* earth_texture;
SDL_Texture* life_texture;

void CreateTextures(SDL_Renderer* renderer)
{
    ship_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 64, 64);
    ship_burn_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 64, 64);
    alien_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 32, 32);
    alien_step_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 32, 32);
    station_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 32, 32);
    life_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 8, 8);
    SDL_SetTextureScaleMode(ship_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(alien_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(station_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(ship_burn_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(alien_step_texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(life_texture, SDL_SCALEMODE_NEAREST);

    
    SDL_SetRenderTarget(renderer, ship_texture);

    // draw spaceship
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    {
        SDL_FRect rect = {
            .x = 8,
            .y = 36,
            .w = 48,
            .h = 12
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_FRect rect = {
            .x = 24,
            .y = 15,
            .w = 16,
            .h = 40
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_FRect rect = {
            .x = 0,
            .y = 38,
            .w = 64,
            .h = 12
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_FRect rect1 = {
            .x = 0,
            .y = 24,
            .w = 2,
            .h = 24
        };

        SDL_FRect rect2 = {
            .x = 62,
            .y = 24,
            .w = 2,
            .h = 24
        };

        SDL_RenderFillRect(renderer, &rect1);
        SDL_RenderFillRect(renderer, &rect2);
    }

    {
        SDL_FRect rect = {
            .x = 27,
            .y = 8,
            .w = 10,
            .h = 8
        };

        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_FRect rect = {
            .x = 26,
            .y = 18,
            .w = 12,
            .h = 8
        };

        SDL_RenderFillRect(renderer, &rect);
    }

    SDL_SetRenderTarget(renderer, ship_burn_texture);

    // draw spaceship with flame
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);

    {
        SDL_FRect rect = {
            .x = 8,
            .y = 36,
            .w = 48,
            .h = 12
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_FRect rect = {
            .x = 24,
            .y = 15,
            .w = 16,
            .h = 40
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_FRect rect = {
            .x = 0,
            .y = 38,
            .w = 64,
            .h = 12
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_FRect rect1 = {
            .x = 0,
            .y = 24,
            .w = 2,
            .h = 24
        };

        SDL_FRect rect2 = {
            .x = 62,
            .y = 24,
            .w = 2,
            .h = 24
        };

        SDL_RenderFillRect(renderer, &rect1);
        SDL_RenderFillRect(renderer, &rect2);
    }

    {
        SDL_FRect rect = {
            .x = 27,
            .y = 8,
            .w = 10,
            .h = 8
        };

        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_FRect rect = {
            .x = 26,
            .y = 18,
            .w = 12,
            .h = 8
        };

        SDL_RenderFillRect(renderer, &rect);
    }

    {
        SDL_SetRenderDrawColor(renderer, 255, 191, 0, 255);
        SDL_FRect rect = {
            .x = 26,
            .y = 58,
            .w = 12,
            .h = 6
        };

        SDL_RenderFillRect(renderer, &rect);
    }

    SDL_SetRenderTarget(renderer, alien_texture);

    // draw alien
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 127, 0, 255);

    {
        SDL_FRect body = {
            .x = 4,
            .y = 10,
            .w = 24,
            .h = 16
        };
        SDL_RenderFillRect(renderer, &body);
    }

    {
        SDL_FRect ear1 = {
            .x = 6,
            .y = 4,
            .w = 6,
            .h = 6
        };
        SDL_FRect ear2 = {
            .x = 20,
            .y = 4,
            .w = 6,
            .h = 6
        };
        SDL_RenderFillRect(renderer, &ear1);
        SDL_RenderFillRect(renderer, &ear2);
    }

    {
        SDL_RenderLine(renderer, 6, 26, 6, 32);
        SDL_RenderLine(renderer, 24, 26, 24, 32);
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    {
        SDL_FRect eye1 = {
            .x = 8,
            .y = 14,
            .w = 4,
            .h = 4
        };
        SDL_FRect eye2 = {
            .x = 20,
            .y = 14,
            .w = 4,
            .h = 4
        };
        SDL_RenderFillRect(renderer, &eye1);
        SDL_RenderFillRect(renderer, &eye2);
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    {
        SDL_FRect pupil1 = {
            .x = 10,
            .y = 16,
            .w = 2,
            .h = 2
        };
        SDL_FRect pupil2 = {
            .x = 22,
            .y = 16,
            .w = 2,
            .h = 2
        };
        SDL_RenderFillRect(renderer, &pupil1);
        SDL_RenderFillRect(renderer, &pupil2);
    }

    SDL_SetRenderTarget(renderer, alien_step_texture);

    // draw alien step
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 127, 0, 255);

    {
        SDL_FRect body = {
            .x = 4,
            .y = 10,
            .w = 24,
            .h = 16
        };
        SDL_RenderFillRect(renderer, &body);
    }

    {
        SDL_FRect ear1 = {
            .x = 6,
            .y = 4,
            .w = 6,
            .h = 6
        };
        SDL_FRect ear2 = {
            .x = 20,
            .y = 4,
            .w = 6,
            .h = 6
        };
        SDL_RenderFillRect(renderer, &ear1);
        SDL_RenderFillRect(renderer, &ear2);
    }

    {
        SDL_RenderLine(renderer, 6, 26, 0, 26);
        SDL_RenderLine(renderer, 24, 26, 31, 26);
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    {
        SDL_FRect eye1 = {
            .x = 8,
            .y = 14,
            .w = 4,
            .h = 4
        };
        SDL_FRect eye2 = {
            .x = 20,
            .y = 14,
            .w = 4,
            .h = 4
        };
        SDL_RenderFillRect(renderer, &eye1);
        SDL_RenderFillRect(renderer, &eye2);
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    {
        SDL_FRect pupil1 = {
            .x = 8,
            .y = 16,
            .w = 2,
            .h = 2
        };
        SDL_FRect pupil2 = {
            .x = 20,
            .y = 16,
            .w = 2,
            .h = 2
        };
        SDL_RenderFillRect(renderer, &pupil1);
        SDL_RenderFillRect(renderer, &pupil2);
    }

    SDL_SetRenderTarget(renderer, station_texture);

    // draw space station
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);

    {
        SDL_FRect solar1 = {
            .x = 0,
            .y = 0,
            .w = 4,
            .h = 32
        };

        SDL_FRect solar2 = {
            .x = 28,
            .y = 0,
            .w = 4,
            .h = 32
        };

        SDL_RenderFillRect(renderer, &solar1);
        SDL_RenderFillRect(renderer, &solar2);
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    {
        SDL_FRect truss = {
            .x = 0,
            .y = 14,
            .w = 32,
            .h = 4
        };

        SDL_FRect module = {
            .x = 12,
            .y = 12,
            .w = 8,
            .h = 8
        };

        SDL_RenderFillRect(renderer, &truss);
        SDL_RenderFillRect(renderer, &module);
    }

    SDL_SetRenderTarget(renderer, life_texture);

    // draw life
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 127, 127, 127, 255);

    {
        SDL_FRect body = {
            .x = 3,
            .y = 0,
            .w = 2,
            .h = 6
        };
        SDL_RenderFillRect(renderer, &body);

        SDL_FRect wing = {
            .x = 0,
            .y = 3,
            .w = 8,
            .h = 2
        };
        SDL_RenderFillRect(renderer, &wing);

        SDL_RenderPoint(renderer, 0, 2);
        SDL_RenderPoint(renderer, 7, 2);
    }

    SDL_SetRenderTarget(renderer, NULL);

    SDL_Surface* earth_surface = SDL_CreateSurfaceFrom(128, 128, SDL_PIXELFORMAT_RGB565, (void*)earth_image.pixel_data, 128 * 2);
    earth_texture = SDL_CreateTextureFromSurface(renderer, earth_surface);
    SDL_DestroySurface(earth_surface);
    SDL_SetTextureScaleMode(earth_texture, SDL_SCALEMODE_NEAREST);
    //free(earth_img_data);
}