#ifndef BURST_H
#define BURST_H

#include <DynRPG/DynRPG.h>
#include "particleEffect.h"

class Burst : public ParticleEffect {
    public:
        Burst();
        ~Burst();
        void draw();
        void clear();
        void newBurst(int x, int y);

        void unloadTexture();
        void setSimul(int newSimul);
        void setAmount(int newAmount);
        void setTexture(std::string filename);
        void setGeneratingFunction(std::string type);

    private:

        uint8_t simulCnt;
        uint8_t simulMax;

        // SOA Style
        float* x;
        float* y;
        float* s;
        float* dx;
        float* dy;
        uint8_t* itr;

        void resize();
        void free_mem();
        void alloc_mem();

        void (Burst::*init)(int, int, int, int);
        void (Burst::*draw_function)(int, int);

        void init_basic(int x0, int y0, int a, int b);
        void init_radial(int x0, int y0, int a, int b);
        void draw_texture(int cam_x, int cam_y);
        void draw_standard(int cam_x, int cam_y);
};

#endif // BURST_H
