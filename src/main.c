#include <stdio.h>
#include <math.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

int main(void)
{
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    printf("Hello new project\n");
    return 0;
}
