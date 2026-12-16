#define NOT_MAIN_MODULE

#include <xmmintrin.h>
#include <algorithm>
#include "burst.h"
#include <cstdlib>
#include <string>
#include <cmath>

Burst::Burst() : ParticleEffect(), simulCnt(0), simulMax(1)
{
    alloc_mem();
    init = &Burst::init_basic;
    draw_function = &Burst::draw_standard;
    update_color();
}

Burst::~Burst(){
    free_mem();
    free_rgb();
    RPG::Image::destroy(image);
}

void Burst::setGeneratingFunction(std::string type)
{
    std::transform( type.begin(), type.end(), type.begin(), ::tolower );
    if( !type.substr(0,8).compare("standard") ){ init = &Burst::init_basic; return; }
    if( !type.substr(0,6).compare("radial")){ init = &Burst::init_radial; return; }
}

void Burst::clear()
{
    simulCnt = 0;
}

void Burst::newBurst(int x0, int y0)
{
    if(simulCnt >= simulMax) resize();
    itr[simulCnt] = 0;
    (this->*init)(x0, y0, simulCnt * amount, (simulCnt + 1) * amount);
    simulCnt++;
}

void Burst::init_basic(int x0, int y0, int a, int b)
{
    for(int i = a; i < b; i++){
        x[i] = x0 + 2 * rand_x * (float)rand()/RAND_MAX - rand_x;
        y[i] = y0 + 2 * rand_y * (float)rand()/RAND_MAX - rand_y;
        s[i] = s0;

        float tmp_angle = (float)rand()/RAND_MAX * beta + alpha;
        float tmp_spd = spd + rand_spd * (float)rand()/RAND_MAX;
        int v = tmp_angle / 0.1963495408;
        tmp_angle = ( tmp_angle - v * 0.1963495408 ) / 0.1963495408;
        dx[i] = tmp_spd * ( sin_lut[(v+9)&31] * tmp_angle + sin_lut[(v+8)&31] * (1 - tmp_angle) );
        dy[i] = tmp_spd * ( sin_lut[(v+1)&31] * tmp_angle + sin_lut[(v+0)&31] * (1 - tmp_angle) );
    }
}

void Burst::init_radial(int x0, int y0, int a, int b)
{
    for(int i = a; i < b; i++){
        float tmp_rnd = rand_r * (float)rand()/RAND_MAX;
        float tmp_angle = (float)rand()/RAND_MAX * beta + alpha;
        float tmp_spd = spd + rand_spd * (float)rand()/RAND_MAX;
        int   v = tmp_angle / 0.1963495408;
        float p = ( tmp_angle - v * 0.1963495408 ) / 0.1963495408;

        x[i] = x0 + ( r0 + tmp_rnd ) * ( sin_lut[(v+9)&31] * p + sin_lut[(v+8)&31] * (1 - p ) );
        y[i] = y0 + ( r0 + tmp_rnd ) * ( sin_lut[(v+1)&31] * p + sin_lut[(v+0)&31] * (1 - p ) );
        s[i] = s0;

        v = ( tmp_angle + theta ) / 0.1963495408;
        p = ( tmp_angle + theta - v * 0.1963495408 ) / 0.1963495408;
        dx[i] = -tmp_spd * ( sin_lut[(v+9)&31] * p + sin_lut[(v+8)&31] * (1 - p ) );
        dy[i] = -tmp_spd * ( sin_lut[(v+1)&31] * p + sin_lut[(v+0)&31] * (1 - p ) );
    }
}

void Burst::draw()
{
    if(simulCnt <= 0) return;
    if(simulCnt > 1){
        for(int i = 0; i < simulCnt - 1; i++){
            if( itr[i] >= fade ){
                simulCnt--;
                for(int j = 0; j < amount; j++){
                     x[j + i*amount] =  x[j + simulCnt*amount];
                     y[j + i*amount] =  y[j + simulCnt*amount];
                     s[j + i*amount] =  s[j + simulCnt*amount];
                    dx[j + i*amount] = dx[j + simulCnt*amount];
                    dy[j + i*amount] = dy[j + simulCnt*amount];
                }
                itr[i] = itr[simulCnt];
            }
        }
        if( itr[simulCnt - 1] >= fade ) simulCnt--;
    } else if ( itr[0] >= fade) --simulCnt;

    int cam_x = ( isScreenRelative )? 0 : RPG::map->getCameraX();
    int cam_y = ( isScreenRelative )? 0 : RPG::map->getCameraY();
    (this->*draw_function)(cam_x, cam_y);
}

void Burst::draw_standard(int cam_x, int cam_y)
{
    float bright = RPG::screen->canvas->brightness / 100.0;
    for(int i = 0; i < simulCnt; i++){
        image->pixels[0] = itr[i];
        image->alpha = ( 255 - da * itr[i] ) * bright;
        itr[i]++;
        float tx, ty, tsqr;
        for(int j = i * amount; j < ( i + 1 ) * amount; j++){
            x[j] += dx[j];
            y[j] += dy[j];
            tx = ax0 - x[j];
            ty = ay0 - y[j];
            tsqr = sqrtf(tx*tx+ty*ty + 0.001);
            dx[j] += gx + afc * tx/tsqr;
            dy[j] += gy + afc * ty/tsqr;
            s[j] += ds;
            RPG::screen->canvas->drawStretched(x[j]-cam_x-s[j]/2,y[j]-cam_y-s[j]/2,s[j],s[j],image);
        }
    }
}

void Burst::draw_texture(int cam_x, int cam_y)
{
    float w = image->width;
    float h = image->height;
    float bright = RPG::screen->canvas->brightness / 100.0;
    for(int i = 0; i < simulCnt; i++){
        uint8_t idx = itr[i];
        image->colorControl1->red   = r[idx];
        image->colorControl1->blue  = b[idx];
        image->colorControl1->green = g[idx];
        image->alpha = ( 255 - da * idx ) * bright;
        image->applyPalette();
        itr[i]++;
        float tx, ty, tsqr;
        for(int j = i * amount; j < ( i + 1 ) * amount; j++){
            x[j] += dx[j];
            y[j] += dy[j];
            tx = ax0 - x[j];
            ty = ay0 - y[j];
            tsqr = sqrtf(tx*tx+ty*ty + 0.001);
            dx[j] += gx + afc * tx/tsqr;
            dy[j] += gy + afc * ty/tsqr;
            s[j] += ds;
            RPG::screen->canvas->drawStretched(x[j]-cam_x-s[j]/2,y[j]-cam_y-s[j]/2,w*s[j],h*s[j],image);
        }
    }
}

void Burst::setTexture(std::string filename)
{
    alloc_rgb();
    std::string filepath = "Picture/";
    filepath += filename;
    image->useMaskColor = true;
    image->loadFromFile(filepath);
    draw_function = &Burst::draw_texture;
    col_mode = LINEAR_TEXTURE;
    update_color();
}

void Burst::unloadTexture()
{
    free_rgb();
    image->init(1,1);
    image->useMaskColor = false;
    draw_function = &Burst::draw_standard;
    col_mode = LINEAR;
    update_color();
}

void Burst::resize()
{
    float* tmp_x  = (float*)_mm_malloc( sizeof(float) * amount * 2 * simulMax, 32 );
    float* tmp_y  = (float*)_mm_malloc( sizeof(float) * amount * 2 * simulMax, 32 );
    float* tmp_s  = (float*)_mm_malloc( sizeof(float) * amount * 2 * simulMax, 32 );
    float* tmp_dx = (float*)_mm_malloc( sizeof(float) * amount * 2 * simulMax, 32 );
    float* tmp_dy = (float*)_mm_malloc( sizeof(float) * amount * 2 * simulMax, 32 );
    uint8_t* tmp_itr = (uint8_t*)malloc( sizeof(uint8_t) * 2 * simulMax );

    memcpy(  tmp_x,  x, sizeof(float) * simulMax * amount );
    memcpy(  tmp_y,  y, sizeof(float) * simulMax * amount );
    memcpy(  tmp_s,  s, sizeof(float) * simulMax * amount );
    memcpy( tmp_dx, dx, sizeof(float) * simulMax * amount );
    memcpy( tmp_dy, dy, sizeof(float) * simulMax * amount );
    memcpy( tmp_itr, itr, sizeof(uint8_t) * simulMax );
    free_mem();

    x = tmp_x;
    y = tmp_y;
    s = tmp_s;
    dx = tmp_dx;
    dy = tmp_dy;
    itr = tmp_itr;
    simulMax *= 2;
}

void Burst::setAmount(int newAmount)
{
    free_mem();
    amount = newAmount;
    alloc_mem();
}

void Burst::setSimul(int newSimul)
{
    free_mem();
    simulMax = newSimul;
    alloc_mem();
    simulCnt = 0;
}

void Burst::free_mem(){
    _mm_free(x);
    _mm_free(y);
    _mm_free(s);
    _mm_free(dx);
    _mm_free(dy);
    free(itr);
}

void Burst::alloc_mem(){
    x   = (float*)_mm_malloc( sizeof(float) * amount * simulMax, 32 );
    y   = (float*)_mm_malloc( sizeof(float) * amount * simulMax, 32 );
    dx  = (float*)_mm_malloc( sizeof(float) * amount * simulMax, 32 );
    dy  = (float*)_mm_malloc( sizeof(float) * amount * simulMax, 32 );
    s   = (float*)_mm_malloc( sizeof(float) * amount * simulMax, 32 );
    itr = (uint8_t*)malloc( sizeof(uint8_t) * simulMax );
}
