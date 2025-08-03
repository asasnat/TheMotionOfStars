#include "battleground.h"
#include "fighter.h"
#include "projectile.h"
#include "alien.h"
#include "main.h"
#include "gfx/explosion.h"
#include "sound.h"
#include <malloc.h>

Battleground* CreateBattleground()
{
    Battleground* battle = malloc(sizeof(Battleground));
    battle->fighter = CreateFighter();
    battle->pprojectile = NULL;
    battle->aprojectile = NULL;
    battle->army = CreateAlienArmy();
    battle->alien_count = MAX_ALIEN_ARMY_COUNT;

    return battle;
}

void Battleground_Update(Battleground* battle)
{
    if (battle->pprojectile) {
        PProjectile_Update(battle->pprojectile);
        if (battle->pprojectile->y < 0) {
            PlaySoundEffect(BOOM);
            StartExplosion(battle->pprojectile->x, 0, 30);
            DestroyPProjectile(battle->pprojectile);
            battle->pprojectile = NULL;
        }
    }

    if (battle->aprojectile) {
        AProjectile_Update(battle->aprojectile);
        if (battle->aprojectile->y > 600) {
            PlaySoundEffect(BOOM);
            StartExplosion(battle->aprojectile->x, 600, 30);
            DestroyAProjectile(battle->aprojectile);
            battle->aprojectile = NULL;
        }
    }

    if (battle->alien_count > 0) AlienArmy_Update(battle->army);

    if (Fighter_Update(battle->fighter) && !battle->pprojectile) {
        PlaySoundEffect(SHOOT);
        Battleground_PShoot(battle);
    }

    if (battle->pprojectile) for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
        Alien* a = battle->army->aliens[i];
        if (!a) continue;

        float proj_x = battle->pprojectile->x;
        float proj_y = battle->pprojectile->y;

        float alien_x1 = a->x - ALIEN_STEP;
        float alien_y1 = a->y - ALIEN_STEP;
        float alien_x2 = a->x + ALIEN_STEP;
        float alien_y2 = a->y + ALIEN_STEP;

        if (proj_x > alien_x1 && proj_x < alien_x2
            && proj_y > alien_y1 && proj_y < alien_y2) {
            // HIT
            PlaySoundEffect(battle->alien_count == 1 ? BOOMBOOM : BWAAP);
            StartExplosion(battle->pprojectile->x, battle->pprojectile->y, battle->alien_count == 1 ? 240 : 30);
            DestroyAlien(a);
            battle->army->aliens[i] = NULL;
            DestroyPProjectile(battle->pprojectile);
            battle->pprojectile = NULL;
            AlienArmy_UpdateExtremes(battle->army);
            if (battle->army->step_cooldown > ARMY_MIN_STEP_COOLDOWN) battle->army->step_cooldown -= ARMY_KILL_SPEEDUP;
            if (battle->army->step_cooldown < ARMY_MIN_STEP_COOLDOWN) battle->army->step_cooldown = ARMY_MIN_STEP_COOLDOWN;
            --battle->alien_count;
            break;
        }
    }

    if (battle->aprojectile) {
        Fighter* f = battle->fighter;

        float proj_x = battle->aprojectile->x;
        float proj_y = battle->aprojectile->y;

        float f_x1 = f->x - FIGHTER_SIZE / 2;
        float f_y1 = f->y - FIGHTER_SIZE / 2;
        float f_x2 = f->x + FIGHTER_SIZE / 2;
        float f_y2 = f->y + FIGHTER_SIZE / 2;

        if (proj_x > f_x1 && proj_x < f_x2
            && proj_y > f_y1 && proj_y < f_y2) {
            // HIT
            PlaySoundEffect(BOOMBOOM);
            gamestate = GAMESTATE_SHOOTER_DEAD;
            DestroyAProjectile(battle->aprojectile);
            battle->aprojectile = NULL;
            StartExplosion(battle->fighter->x, battle->fighter->y, 120);
        }
    }
}

void Battleground_PShoot(Battleground* battle)
{
    battle->pprojectile = CreatePProjectile(battle->fighter->x, battle->fighter->y);
}

void Battleground_AShoot(Battleground* battle, float x, float y)
{
    battle->aprojectile = CreateAProjectile(x, y);
}

void DestroyBattleground(Battleground* battle)
{
    DestroyAlienArmy(battle->army);
    DestroyFighter(battle->fighter);

    if (battle->aprojectile) DestroyAProjectile(battle->aprojectile);
    if (battle->pprojectile) DestroyPProjectile(battle->pprojectile);

    free(battle);
}
