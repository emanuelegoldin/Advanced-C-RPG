#ifndef AUDIOSERVICES_H
#define AUDIOSERVICES_H

#include "MusicService.h"
#include "SfxService.h"

struct AudioServices {
    MusicService& musicService;
    SfxService& sfxService;
};

#endif