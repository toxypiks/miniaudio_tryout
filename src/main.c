#include <stdio.h>
#include <math.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#define DR_MP3_IMPLEMENTATION
#include "dr_mp3.h"

typedef struct Wave_Generator {
    ma_uint32 frame_count;
} Wave_Generator;


void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    Wave_Generator *gen = pDevice->pUserData;
    float (*output)[2] = pOutput; // pointer of two value array for stereo
    for (ma_uint32 i = 0; i < frameCount; ++i) {
        float t = (float)gen->frame_count/pDevice->sampleRate;
        float s = sinf(t*2*MA_PI*440);
        output[i][0] = s;
        gen->frame_count += 1;
    }

    printf("yay\n");
}

int main(void)
{
    drmp3 mp3;

    if (!drmp3_init_file(&mp3, "../Missy Elliott - Get Ur Freak On.mp3", NULL)) {
        printf("Could not open MP3!\n");
        return -1;
    }

    Wave_Generator *gen = {0};

    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format   = ma_format_f32;
    config.playback.channels = 2;
    config.sampleRate        = 48000;
    config.dataCallback      = data_callback;
    config.pUserData         = &gen;

    ma_device device;
    if(ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
        return -1;
    }
    ma_device_start(&device);

    while(true) {}

    ma_device_uninit(&device);
    drmp3_uninit(&mp3);
    printf("Hello new project\n");
    return 0;
}
