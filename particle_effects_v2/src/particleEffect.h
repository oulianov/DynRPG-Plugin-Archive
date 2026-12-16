#ifndef PARTICLE_EFFECT_H
#define PARTICLE_EFFECT_H
#include <DynRPG/DynRPG.h>

class ParticleEffect
{
    public:
        ParticleEffect();
        virtual void draw(){}
        virtual void clear(){}
        virtual void setSimul(int newSimul){}
        virtual void setAmount(int newAmount);
        virtual void setAngle(float v1, float v2);
        virtual void setSecondaryAngle(float v);
        virtual void setTimeout(int fade, int delay);
        virtual void setRad(int new_rad);
        virtual void setSpd(float new_spd);
        virtual void setGrowth(float ini_size, float end_size);
        virtual void setRandRad(int new_rnd_rad);
        virtual void setRandSpd(float new_rnd_spd);
        virtual void setRandPos(int new_rnd_x, int new_rnd_y);
        virtual void setTexture(std::string filename);
        virtual void unloadTexture();
        virtual void useScreenRelative(bool enabled);
        virtual void setGeneratingFunction(std::string type){}
        virtual void setGravityDirection(float angle, float factor);
        virtual void setAccelerationPoint(float x, float y, float factor);
        virtual void setColor0(uint8_t r, uint8_t g, uint8_t b);
        virtual void setColor1(uint8_t r, uint8_t g, uint8_t b);
        static void create_trig_lut();
    protected:

        enum ColoringMode{
            LINEAR,
            LINEAR_TEXTURE
        };
        ColoringMode col_mode;
        bool isScreenRelative;

        int r0;
        int rand_r;
        int rand_x;
        int rand_y;

        float spd;
        float rand_spd;

        float s0;
        float s1;
        float ds;
        float da;

        float gx;
        float gy;

        float ax0;
        float ay0;
        float afc;

        uint8_t* r;
        uint8_t* g;
        uint8_t* b;
        RPG::Image* image;

        float beta;
        float alpha;
        float theta;
        uint8_t fade;
        uint8_t delay;
        uint16_t amount;
        uint32_t color0;
        uint32_t color1;

        void free_rgb();
        void alloc_rgb();
        void update_color();
        static float sin_lut[32];
};

#endif // PARTICLE_EFFECT_H
