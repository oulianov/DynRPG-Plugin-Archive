#define NOT_MAIN_MODULE

#include <cmath>
#include "pfx_util.h"
#include "particleEffect.h"

float ParticleEffect::sin_lut[32];

ParticleEffect::ParticleEffect() : r0(50), rand_r(0), rand_x(0), rand_y(0), spd(0.5), rand_spd(0.5),
                                   s0(1), s1(1), ds(0), gx(0), gy(0), ax0(0), ay0(0), afc(0), beta(6.2832),
                                   alpha(0), theta(0), fade(30), delay(0), amount(50)
{
    r = NULL;
    g = NULL;
    b = NULL;
    da = 255 / fade;
    col_mode = LINEAR;
    color0 = 0x00ffffff;
    color1 = 0x00ffffff;
    isScreenRelative = false;
    image = RPG::Image::create(1,1);
}

void ParticleEffect::setTexture(std::string filename){
    std::string filepath = "Picture/";
    filepath += filename;
    image->loadFromFile(filepath);
    image->useMaskColor = true;
    linear_fade_texture(color0, color1, fade, delay, r, g, b);
}

void ParticleEffect::unloadTexture(){
    image->init(1,1);
    image->useMaskColor = false;
    linear_fade(image, color0, color1, fade, delay);
}

void ParticleEffect::setGravityDirection(float angle, float factor){
    angle *= 0.0174532925;
    gx = factor * cosf( angle ) / 600.0;
    gy = factor * sinf( angle ) / 600.0;
}

void ParticleEffect::setAccelerationPoint(float x, float y, float factor){
    afc = factor / 600.0;
    ax0 = x;
    ay0 = y;
}

void ParticleEffect::setGrowth(float ini_size, float end_size){
    s0 = ini_size;
    s1 = end_size;
    ds = ( s1 - s0 ) / fade;
}

void ParticleEffect::useScreenRelative(bool enabled){
    isScreenRelative = enabled;
}

void ParticleEffect::setAmount(int newAmount){
    amount = newAmount;
}

void ParticleEffect::setAngle(float v1, float v2){
    v1 *= 0.0174532925;
    v2 *= 0.0174532925;
    beta = ( v2 < 0 )? -v2 : v2;
    alpha = v1 - v2 / 2;
}

void ParticleEffect::setSecondaryAngle(float v){
    while( v >  360 ) v -= 360;
    while( v < -360 ) v += 360;
    theta = v * 0.0174532925;
}

void ParticleEffect::setSpd(float new_spd){
    spd = new_spd / 60.0;
}

void ParticleEffect::setRandSpd(float new_rnd_spd){
    rand_spd = new_rnd_spd / 60.0;
}

void ParticleEffect::setRad(int new_rad){
    r0 = new_rad;
}

void ParticleEffect::setRandPos(int new_rnd_x, int new_rnd_y){
    rand_x = ( new_rnd_x < 0 )? -new_rnd_x : new_rnd_x;
    rand_y = ( new_rnd_y < 0 )? -new_rnd_y : new_rnd_y;
}

void ParticleEffect::setRandRad(int new_rnd_rad){
    rand_r = ( new_rnd_rad < 0 )? -new_rnd_rad : new_rnd_rad;
}

void ParticleEffect::setTimeout(int fade, int delay){
    if( fade > 255 ) fade = 255;
    else if ( fade < 0 ) fade = 1;
    if( delay >= fade ) delay = fade - 1;
    else if( delay < 0 ) delay = 0;
    this->fade = fade;
    this->delay = delay;
    //da = 255 / ( fade - delay );
    da = 255 / fade;
    ds = ( s1 - s0 ) / fade;
    if( r ){ free_rgb(); alloc_rgb(); }
    update_color();
}

void ParticleEffect::setColor0(uint8_t r, uint8_t g, uint8_t b){
    color0 = ( r << 16 ) | ( g << 8 ) | b;
    update_color();
}

void ParticleEffect::setColor1(uint8_t r, uint8_t g, uint8_t b){
    color1 = ( r << 16 ) | ( g << 8 ) | b;
    update_color();
}

void ParticleEffect::update_color(){
    switch(col_mode){
        case LINEAR:
            linear_fade(image, color0, color1, fade, delay);
            break;
        case LINEAR_TEXTURE:
            linear_fade_texture(color0, color1, fade, delay, r, g, b);
            break;
    }
}

void ParticleEffect::free_rgb(){
    if( r ){
        free(r); r = NULL;
        free(g); g = NULL;
        free(b); b = NULL;
    }
}

void ParticleEffect::alloc_rgb(){
    if( !r ){
        r = (uint8_t*)malloc( sizeof(uint8_t) * fade );
        g = (uint8_t*)malloc( sizeof(uint8_t) * fade );
        b = (uint8_t*)malloc( sizeof(uint8_t) * fade );
    }
}

void ParticleEffect::create_trig_lut(){
    double dr = 3.141592653589793 / 16.0;
    for(int i = 0; i < 32; i++)
        sin_lut[i] = sin( dr * i );
}
