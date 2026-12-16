#ifndef PFX_UTIL_H
#define PFX_UTIL_H

#include <DynRPG/DynRPG.h>

void linear_fade(RPG::Image* image, uint32_t color0, uint32_t color1, int fade, int delay);
void linear_fade_texture(uint32_t color0, uint32_t color1, int fade, int delay, uint8_t* dst_r, uint8_t* dst_g, uint8_t* dst_b);

#endif // PFX_UTIL_H
