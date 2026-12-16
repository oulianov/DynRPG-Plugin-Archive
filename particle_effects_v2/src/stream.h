#ifndef STREAM_H
#define STREAM_H

#include <DynRPG/DynRPG.h>
#include "particleEffect.h"

class Stream : public ParticleEffect
{
    public:
        Stream();
        ~Stream();
        void draw();
        void clear();
        void stopAll();
        void stop(std::string tag);
        void start(int x, int y, std::string tag);

        void unloadTexture();
        void setSimul(int newSimul);
        void setAmount(int newAmount);
        void setTimeout(int fade, int delay);
        void setTexture(std::string filename);
        void setGeneratingFunction(std::string type);
        void setPosition(std::string tag, int x, int y);

    private:
        // Drawing Counters
        uint8_t simulBeg;
        uint8_t simulRun;
        uint8_t simulCnt;
        uint8_t simulMax;

        // SOA Style
        float* x;
        float* y;
        float* s;
        float* dx;
        float* dy;
        uint8_t* itr;
        int16_t* str_x;
        int16_t* str_y;
        uint8_t* pfx_ref;
        uint8_t* end_cnt;

        // Stream tags ( for different stream of same type )
        std::map<std::string, int> pfx_tag;

        void resize();
        void sort_pfx();
        void free_mem();
        void alloc_mem();
        void stream_to_end(uint8_t idx);
        void start_to_stream(uint8_t idx);

        void (Stream::*init)(int, int, int);
        void (Stream::*draw_block)(int, uint8_t, uint8_t, uint8_t, int16_t, int16_t);

        void init_basic(int a, int b, int idx);
        void init_radial(int a, int b, int idx);
        void draw_block_basic(int ref, uint8_t n, uint8_t z, uint8_t c0, int16_t cam_x, int16_t cam_y);
        void draw_block_texture(int ref, uint8_t n, uint8_t z, uint8_t c0, int16_t cam_x, int16_t cam_y);
};

#endif // STREAM_H
