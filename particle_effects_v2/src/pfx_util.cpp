#define NOT_MAIN_MODULE
#include "pfx_util.h"

void linear_fade(RPG::Image* image, uint32_t color0, uint32_t color1, int fade, int delay)
{
    int palette[256] = {0};
    float b = ( color0 >> 16 ) & 0xff;
    float g = ( color0 >>  8 ) & 0xff;
    float r = ( color0 & 0xff );
    if(delay >= fade) delay = fade - 1;

    float dr, dg, db;
    {
        float end_b = ( color1 >> 16 ) & 0xff;
        float end_g = ( color1 >>  8 ) & 0xff;
        float end_r = ( color1 & 0xff );

        dr = ( end_r - r ) / ( fade - delay );
        dg = ( end_g - g ) / ( fade - delay );
        db = ( end_b - b ) / ( fade - delay );
    }

    int i = 0;
    for(; i < delay; ++i){
        palette[i] |= (int)r << 16;
        palette[i] |= (int)g <<  8;
        palette[i] |= (int)b;
    }
    for(; i < fade; ++i){
        palette[i] |= (int)r << 16;
        palette[i] |= (int)g <<  8;
        palette[i] |= (int)b;
        r += dr;
        g += dg;
        b += db;
    }

    image->setPalette(palette);
    image->applyPalette();
}

void linear_fade_texture(uint32_t color0, uint32_t color1, int fade, int delay, uint8_t* dst_r, uint8_t* dst_g, uint8_t* dst_b)
{
    float src_b = ( color0 >> 16 ) & 0xff;
    float src_g = ( color0 >>  8 ) & 0xff;
    float src_r = ( color0 & 0xff );
    if(delay >= fade) delay = fade - 1;

    float dr, dg, db;
    {
        float end_b = ( color1 >> 16 ) & 0xff;
        float end_g = ( color1 >>  8 ) & 0xff;
        float end_r = ( color1 & 0xff );

        dr = ( end_r - src_r ) / ( fade - delay );
        dg = ( end_g - src_g ) / ( fade - delay );
        db = ( end_b - src_b ) / ( fade - delay );
    }

    int i = 0;
    for(; i < delay; ++i){
        dst_r[i] = src_r;
        dst_g[i] = src_g;
        dst_b[i] = src_b;
    }
    for(; i < fade; ++i){
        dst_r[i] = src_r;
        dst_g[i] = src_g;
        dst_b[i] = src_b;
        src_r += dr;
        src_g += dg;
        src_b += db;
    }
}
