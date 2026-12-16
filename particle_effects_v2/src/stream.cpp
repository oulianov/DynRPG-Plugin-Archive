#define NOT_MAIN_MODULE

#include <xmmintrin.h>
#include <algorithm>
#include "stream.h"
#include <cstdlib>
#include <string>
#include <cmath>

Stream::Stream() : ParticleEffect(), simulBeg(0), simulRun(0), simulCnt(0), simulMax(1)
{
    amount = 10;
    alloc_mem();
    init = &Stream::init_basic;
    draw_block = &Stream::draw_block_basic;
    update_color();
}

Stream::~Stream(){
    free_mem();
    free_rgb();
    RPG::Image::destroy(image);
}

void Stream::start(int x0, int y0, std::string tag)
{
    std::map<std::string, int>::iterator pfx_itr = pfx_tag.find(tag);
    if(pfx_itr != pfx_tag.end()) return;
    if(simulCnt >= simulMax) resize();
    uint8_t idx = pfx_ref[simulCnt];
    uint8_t tmp;

    tmp = pfx_ref[simulCnt];
    pfx_ref[simulCnt] = pfx_ref[simulRun];
    pfx_ref[simulRun] = tmp;

    tmp = pfx_ref[simulRun];
    pfx_ref[simulRun] = pfx_ref[simulBeg];
    pfx_ref[simulBeg] = tmp;

    std::pair<std::string, int> newItem(tag, idx);
    pfx_tag.insert(newItem);

    end_cnt[idx] = fade - 1;
    str_x[idx] = x0;
    str_y[idx] = y0;
    itr[idx] = 0;
    simulBeg++;
    simulRun++;
    simulCnt++;
}

void Stream::stop(std::string tag)
{
    std::map<std::string, int>::iterator pfx_itr = pfx_tag.find(tag);
    if(pfx_itr == pfx_tag.end()) return;
    uint8_t i, probe = pfx_itr->second;
    for(i = 0; i < simulCnt; i++) if(pfx_ref[i] == probe) break;
    simulRun--;
    uint8_t tmp = pfx_ref[i];
    pfx_ref[i] = pfx_ref[simulRun];
    pfx_ref[simulRun] = tmp;
    pfx_tag.erase(pfx_itr);
}

void Stream::stopAll()
{
    simulBeg = 0;
    simulRun = 0;
    pfx_tag.clear();
}

void Stream::clear()
{
    simulBeg = 0;
    simulRun = 0;
    simulCnt = 0;
    pfx_tag.clear();
}

void Stream::setGeneratingFunction(std::string type)
{
    std::transform( type.begin(), type.end(), type.begin(), ::tolower );
    if( !type.substr(0,8).compare("standard") ){ init = &Stream::init_basic; return; }
    if( !type.substr(0,6).compare("radial")){ init = &Stream::init_radial; return; }
}

void Stream::init_basic(int a, int b, int idx)
{
    float x0 = str_x[idx];
    float y0 = str_y[idx];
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

void Stream::init_radial(int a, int b, int idx)
{
    float x0 = str_x[idx];
    float y0 = str_y[idx];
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

void Stream::draw_block_basic(int ref, uint8_t n, uint8_t z, uint8_t c0, int16_t cam_x, int16_t cam_y)
{
    float bright = RPG::screen->canvas->brightness / 100.0;
    for(uint8_t i = 0; i < n; i++){
        image->pixels[0] = i + c0;
        image->alpha = ( 255 - da * ( i + c0 ) ) * bright;
        int idx = ref + z * amount;
        float tx, ty, tsqr;
        for(int j = 0; j < amount; j++){
            x[idx] += dx[idx];
            y[idx] += dy[idx];
            tx = ax0 - x[idx];
            ty = ay0 - y[idx];
            tsqr = sqrtf( tx*tx + ty*ty + 0.001);
            dx[idx] += gx + afc * tx/tsqr;
            dy[idx] += gy + afc * ty/tsqr;
            s[idx] += ds;
            RPG::screen->canvas->drawStretched(x[idx]-cam_x-s[idx]/2,y[idx]-cam_y-s[idx]/2,s[idx],s[idx],image);
            idx++;
        }
        z = ( z + 1 ) % fade;
    }
}

void Stream::draw_block_texture(int ref, uint8_t n, uint8_t z, uint8_t c0, int16_t cam_x, int16_t cam_y)
{
    float w = image->width;
    float h = image->height;
    float bright = RPG::screen->canvas->brightness / 100.0;
    for(uint8_t i = 0; i < n; i++){
        image->colorControl1->red   = r[i + c0];
        image->colorControl1->blue  = b[i + c0];
        image->colorControl1->green = g[i + c0];
        image->alpha = ( 255 - da * ( i + c0 ) ) * bright;
        image->applyPalette();
        int idx = ref + z * amount;
        float tx, ty, tsqr;
        for(int j = 0; j < amount; j++){
            x[idx] += dx[idx];
            y[idx] += dy[idx];
            tx = ax0 - x[idx];
            ty = ay0 - y[idx];
            tsqr = sqrtf(tx*tx+ty*ty + 0.001);
            dx[idx] += gx + afc * tx/tsqr;
            dy[idx] += gy + afc * ty/tsqr;
            s[idx] += ds;
            RPG::screen->canvas->drawStretched(x[idx]-cam_x-s[idx]/2,y[idx]-cam_y-s[idx]/2,w*s[idx],h*s[idx],image);
            idx++;
        }
        z = ( z + 1 ) % fade;
    }
}

void Stream::setPosition(std::string tag, int x, int y)
{
    std::map<std::string, int>::iterator pfx_itr = pfx_tag.find(tag);
    if(pfx_itr == pfx_tag.end()) return;
    uint8_t i, probe = pfx_itr->second;
    for(i = 0; i < simulCnt; i++) if(pfx_ref[i] == probe) break;
    str_x[i] = x;
    str_y[i] = y;
}

void Stream::setTexture(std::string filename)
{
    alloc_rgb();
    std::string filepath = "Picture/";
    filepath += filename;
    image->loadFromFile(filepath);
    image->useMaskColor = true;
    draw_block = &Stream::draw_block_texture;
    col_mode = LINEAR_TEXTURE;
    update_color();
}

void Stream::unloadTexture()
{
    free_rgb();
    image->init(1,1);
    image->useMaskColor = false;
    draw_block = &Stream::draw_block_basic;
    col_mode = LINEAR;
    update_color();
}

void Stream::draw()
{
    if(simulCnt <= 0) return;
    int cam_x = (isScreenRelative)? 0 : RPG::map->getCameraX();
    int cam_y = (isScreenRelative)? 0 : RPG::map->getCameraY();
    int block_size = amount * fade;
    int i = 0;

    /// Starting
    for(; i < simulBeg; i++){
        uint8_t idx = pfx_ref[i];
        if( itr[idx] < fade ){
            uint8_t z = fade - itr[idx]++ - 1;
            (this->*init)(z * amount + idx * block_size, ( z + 1 ) * amount + idx * block_size, idx);
            (this->*draw_block)( idx * block_size, itr[idx], z, 0, cam_x, cam_y);
        }
        else start_to_stream(i--);
    }
    /// Streaming
    for(; i < simulRun; i++){
        uint8_t idx = pfx_ref[i];
        uint8_t z = fade - itr[idx] - 1;
        itr[idx] = ( itr[idx] + 1 ) % fade;
        (this->*init)(z * amount + idx * block_size, ( z + 1 ) * amount + idx * block_size, idx);
        (this->*draw_block)( idx * block_size, fade, z, 0, cam_x, cam_y);
    }
    /// Stopping
    for(; i < simulCnt; i++){
        uint8_t idx = pfx_ref[i];
        uint8_t z = ( fade - itr[idx] ) % fade;
        (this->*draw_block)( idx * block_size, end_cnt[idx]--, z, fade - end_cnt[idx],cam_x, cam_y);
        if( end_cnt[idx] <= 0)
            stream_to_end(i);
    }
}

void Stream::resize()
{
    float* tmp_x  = (float*)_mm_malloc( sizeof(float) * amount * fade * 2 * simulMax, 32 );
    float* tmp_y  = (float*)_mm_malloc( sizeof(float) * amount * fade * 2 * simulMax, 32 );
    float* tmp_s  = (float*)_mm_malloc( sizeof(float) * amount * fade * 2 * simulMax, 32 );
    float* tmp_dx = (float*)_mm_malloc( sizeof(float) * amount * fade * 2 * simulMax, 32 );
    float* tmp_dy = (float*)_mm_malloc( sizeof(float) * amount * fade * 2 * simulMax, 32 );
    uint8_t* tmp_itr = (uint8_t*)malloc( sizeof(uint8_t) * 2 * simulMax );
    int16_t* tmp_srx = (int16_t*)malloc( sizeof(int16_t) * 2 * simulMax );
    int16_t* tmp_sry = (int16_t*)malloc( sizeof(int16_t) * 2 * simulMax );
    uint8_t* tmp_ref = (uint8_t*)malloc( sizeof(uint8_t) * 2 * simulMax );
    uint8_t* tmp_cnt = (uint8_t*)malloc( sizeof(uint8_t) * 2 * simulMax );

    memcpy(  tmp_x,  x, sizeof(float) * simulMax * amount * fade );
    memcpy(  tmp_y,  y, sizeof(float) * simulMax * amount * fade );
    memcpy(  tmp_s,  s, sizeof(float) * simulMax * amount * fade );
    memcpy( tmp_dx, dx, sizeof(float) * simulMax * amount * fade );
    memcpy( tmp_dy, dy, sizeof(float) * simulMax * amount * fade );
    memcpy( tmp_itr,     itr, sizeof(uint8_t) * simulMax );
    memcpy( tmp_srx,   str_x, sizeof(int16_t) * simulMax );
    memcpy( tmp_sry,   str_y, sizeof(int16_t) * simulMax );
    memcpy( tmp_ref, pfx_ref, sizeof(uint8_t) * simulMax );
    memcpy( tmp_cnt, end_cnt, sizeof(uint8_t) * simulMax );
    for(int i = simulMax; i < 2*simulMax; i++){
        tmp_itr[i] = 0;
        tmp_srx[i] = -( s1 + 1);
        tmp_sry[i] = -( s1 + 1);
        tmp_cnt[i] = 0;
        tmp_ref[i] = i;
    }
    for(int i = simulMax * amount * fade; i < 2 * simulMax * amount * fade; i++){
        tmp_x[i] = 0;
        tmp_y[i] = 0;
        tmp_s[i] = 0;
        tmp_dx[i] = 0;
        tmp_dy[i] = 0;
    }
    free_mem();

    x = tmp_x;
    y = tmp_y;
    s = tmp_s;
    dx = tmp_dx;
    dy = tmp_dy;
    itr = tmp_itr;
    str_x = tmp_srx;
    str_y = tmp_sry;
    pfx_ref = tmp_ref;
    end_cnt = tmp_cnt;
    simulMax *= 2;
}

void Stream::setAmount(int newAmount)
{
    free_mem();
    amount = newAmount;
    alloc_mem();
}

void Stream::setSimul(int newSimul)
{
    free_mem();
    simulMax = newSimul;
    alloc_mem();
    simulBeg = 0;
    simulRun = 0;
    simulCnt = 0;
}

void Stream::setTimeout(int _fade, int _delay)
{
    free_mem();
    if( _fade > 255 ) _fade = 255;
    else if ( _fade < 0 ) _fade = 1;
    if( _delay >= _fade ) _delay = _fade - 1;
    else if( _delay < 0 ) _delay = 0;
    fade = _fade;
    delay = _delay;
    //da = 255 / ( fade - delay );
    da = 255 / _fade;
    ds = ( s1 - s0 ) / _fade;
    alloc_mem();
    if( r ){ free_rgb(); alloc_rgb(); }
    update_color();
}

void Stream::free_mem()
{
    _mm_free(x);
    _mm_free(y);
    _mm_free(s);
    _mm_free(dx);
    _mm_free(dy);
    free(itr);
    free(str_x);
    free(str_y);
    free(pfx_ref);
    free(end_cnt);
}

void Stream::alloc_mem()
{
    x   = (float*)_mm_malloc( sizeof(float) * amount * fade * simulMax, 32 );
    y   = (float*)_mm_malloc( sizeof(float) * amount * fade * simulMax, 32 );
    s   = (float*)_mm_malloc( sizeof(float) * amount * fade * simulMax, 32 );
    dx  = (float*)_mm_malloc( sizeof(float) * amount * fade * simulMax, 32 );
    dy  = (float*)_mm_malloc( sizeof(float) * amount * fade * simulMax, 32 );
    itr     = (uint8_t*)malloc( sizeof(uint8_t) * simulMax );
    str_x   = (int16_t*)malloc( sizeof(int16_t) * simulMax );
    str_y   = (int16_t*)malloc( sizeof(int16_t) * simulMax );
    pfx_ref = (uint8_t*)malloc( sizeof(uint8_t) * simulMax );
    end_cnt = (uint8_t*)malloc( sizeof(uint8_t) * simulMax );
    for(int i = 0; i < simulMax; i++){
        itr[i] = 0;
        str_x[i] = -( s1 + 1);
        str_y[i] = -( s1 + 1);
        pfx_ref[i] = i;
        end_cnt[i] = 0;
    }
    for(int i = 0; i < amount * fade * simulMax; i++){
        x[i] = 0;
        y[i] = 0;
        s[i] = 0;
        dx[i] = 0;
        dy[i] = 0;
    }
}

void Stream::start_to_stream(uint8_t idx)
{
    itr[pfx_ref[idx]] = 0;
    int tmp = pfx_ref[--simulBeg];
    pfx_ref[simulBeg] = pfx_ref[idx];
    pfx_ref[idx] = tmp;
    sort_pfx();
}

void Stream::stream_to_end(uint8_t idx)
{
    --simulCnt;
    uint8_t temp = pfx_ref[simulCnt];
    pfx_ref[simulCnt] = pfx_ref[idx];
    pfx_ref[idx] = temp;
}

void Stream::sort_pfx()
{
    /// General Idea: improve cache efficiency
    /// Not implemented yet
}
