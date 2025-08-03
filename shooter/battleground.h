#pragma once

struct Fighter;
struct FighterControls;
struct PlayerProjectile;
struct AlienProjectile;
struct AlienArmy;

typedef struct Battleground {
    struct PlayerProjectile* pprojectile;
    struct AlienProjectile* aprojectile;
    struct Fighter* fighter;
    struct AlienArmy* army;
    int alien_count;
} Battleground;

Battleground* CreateBattleground();
void Battleground_Update(Battleground* battle);
void Battleground_PShoot(Battleground* battle);
void Battleground_AShoot(Battleground* battle, float x, float y);
void DestroyBattleground(Battleground* battle);
