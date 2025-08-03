#include "projectile.h"
#include <malloc.h>

PlayerProjectile* CreatePProjectile(float x, float y)
{
    PlayerProjectile* pprojectile = malloc(sizeof(PlayerProjectile));
    pprojectile->x = x;
    pprojectile->y = y;

    return pprojectile;
}

void PProjectile_Update(PlayerProjectile* pprojectile)
{
    pprojectile->y -= PROJECTILE_SPEED;
}

void DestroyPProjectile(PlayerProjectile* pprojectile)
{
    free(pprojectile);
}


AlienProjectile* CreateAProjectile(float x, float y)
{
    AlienProjectile* aprojectile = malloc(sizeof(AlienProjectile));
    aprojectile->x = x;
    aprojectile->y = y;

    return aprojectile;
}

void AProjectile_Update(AlienProjectile* aprojectile)
{
    aprojectile->y += PROJECTILE_SPEED;
}

void DestroyAProjectile(AlienProjectile* aprojectile)
{
    free(aprojectile);
}
