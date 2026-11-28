#include <stdio.h>
#include <math.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#define DR_MP3_IMPLEMENTATION
#include "dr_mp3.h"

typedef struct Wave_Generator {
    ma_uint32 frame_count;
} Wave_Generator;


void data_callback_output(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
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

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    drmp3* mp3 = (drmp3*)pDevice->pUserData;
    float* output = (float*)pOutput;

    // decode mp3 into the output buffer
    drmp3_uint64 framesRead = drmp3_read_pcm_frames_f32(mp3, frameCount, output);

    if (framesRead < frameCount) {
        memset(output + framesRead * mp3->channels, 0, (frameCount - framesRead) * mp3->channels * sizeof(float));
    }

    (void)pInput;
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
    config.playback.channels = mp3.channels;
    config.sampleRate        = mp3.sampleRate;
    config.dataCallback      = data_callback;
    config.pUserData         = &mp3;

    ma_device device;
    if(ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
        drmp3_uninit(&mp3);
        return -1;
    }
    ma_device_start(&device);

    printf("Playing... Press Enter to quit.\n");
    getchar();

    ma_device_uninit(&device);
    drmp3_uninit(&mp3);

    return 0;
}
