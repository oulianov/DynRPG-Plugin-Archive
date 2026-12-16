#ifndef MAIN_H
#define MAIN_H

#include <DynRPG/DynRPG.h>
#include <algorithm>
#include <sstream>
#include <cstdlib>
#include <string>
#include <cstdio>
#include <ctime>

#include "particleEffect.h"
#include "stream.h"
#include "burst.h"

typedef std::map<std::string, ParticleEffect*> ptag_t;
typedef std::map<std::string, void (*)(const RPG::ParsedCommentParameter*)> fptr_t;

void destroy_all(const RPG::ParsedCommentParameter* arg);
void create_effect(const RPG::ParsedCommentParameter* arg);
void destroy_effect(const RPG::ParsedCommentParameter* arg);
void does_effect_exist(const RPG::ParsedCommentParameter* arg);

void burst(const RPG::ParsedCommentParameter* arg);
void start(const RPG::ParsedCommentParameter* arg);
void stop(const RPG::ParsedCommentParameter* arg);
void stopall(const RPG::ParsedCommentParameter* arg);

void set_simul(const RPG::ParsedCommentParameter* arg);
void set_amount(const RPG::ParsedCommentParameter* arg);
void set_timeout(const RPG::ParsedCommentParameter* arg);
void set_initial_color(const RPG::ParsedCommentParameter* arg);
void set_final_color(const RPG::ParsedCommentParameter* arg);
void set_growth(const RPG::ParsedCommentParameter* arg);
void set_position(const RPG::ParsedCommentParameter* arg);
void set_random_position(const RPG::ParsedCommentParameter* arg);
void set_random_radius(const RPG::ParsedCommentParameter* arg);
void set_radius(const RPG::ParsedCommentParameter* arg);
void set_texture(const RPG::ParsedCommentParameter* arg);
void set_acceleration_point(const RPG::ParsedCommentParameter* arg);
void set_gravity_direction(const RPG::ParsedCommentParameter* arg);
void set_velocity(const RPG::ParsedCommentParameter* arg);
void set_angle(const RPG::ParsedCommentParameter* arg);
void set_secondary_angle(const RPG::ParsedCommentParameter* arg);
void set_generating_function(const RPG::ParsedCommentParameter* arg);
void use_screen_relative(const RPG::ParsedCommentParameter* arg);
void unload_texture(const RPG::ParsedCommentParameter* arg);
void load_effect(const RPG::ParsedCommentParameter* arg);

#endif // MAIN_H
