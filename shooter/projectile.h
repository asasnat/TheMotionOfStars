#pragma once

#define PROJECTILE_SPEED 15.f

typedef struct PlayerProjectile {
    float x, y;
} PlayerProjectile;

typedef struct AlienProjectile {
    float x, y;
} AlienProjectile;

PlayerProjectile* CreatePProjectile(float x, float y);
void PProjectile_Update(PlayerProjectile* pprojectile);
void DestroyPProjectile(PlayerProjectile* pprojectile);

AlienProjectile* CreateAProjectile(float x, float y);
void AProjectile_Update(AlienProjectile* aprojectile);
void DestroyAProjectile(AlienProjectile* aprojectile);
