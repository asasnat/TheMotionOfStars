#pragma once

typedef enum SoundEffect {
    BOOM,
    BOOMBOOM,
    BWAAP,
    REFUEL,
    SHOOT
} SoundEffect;

void InitSound();

void PlaySoundEffect(SoundEffect effect);

void DeinitSound();
