#include "sound.h"

#include "audio/boom.h"
#include "audio/boomboom.h"
#include "audio/bwaap.h"
#include "audio/refuel.h"
#include "audio/shoot.h"

#include <SDL3/SDL_audio.h>

SDL_AudioDeviceID device = 0;

SDL_AudioStream* sound_effect_stream = NULL;

bool sound_initialised = false;

void InitSound()
{
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (device == 0) return;
    
    SDL_AudioSpec spec = {
        .channels = 1,
        .format = SDL_AUDIO_S8,
        .freq = 44100
    };
    sound_effect_stream = SDL_CreateAudioStream(&spec, NULL);
    SDL_BindAudioStream(device, sound_effect_stream);

    sound_initialised = true;
}

void PlaySoundEffect(SoundEffect effect)
{
    if (!sound_initialised) return;

    SDL_ClearAudioStream(sound_effect_stream);

    switch (effect) {
    case BOOM:
        SDL_PutAudioStreamData(sound_effect_stream, boom_raw, boom_raw_len);
        break;

    case BOOMBOOM:
        SDL_PutAudioStreamData(sound_effect_stream, boomboom_raw, boomboom_raw_len);
        break;

    case BWAAP:
        SDL_PutAudioStreamData(sound_effect_stream, bwaap_raw, bwaap_raw_len);
        break;

    case REFUEL:
        SDL_PutAudioStreamData(sound_effect_stream, refuel_sound, refuel_sound_len);
        break;

    case SHOOT:
        SDL_PutAudioStreamData(sound_effect_stream, shoot_raw, shoot_raw_len);
        break;

    default:
    }
}

void DeinitSound()
{
    SDL_CloseAudioDevice(device);
    SDL_DestroyAudioStream(sound_effect_stream);
    sound_initialised = false;
}
