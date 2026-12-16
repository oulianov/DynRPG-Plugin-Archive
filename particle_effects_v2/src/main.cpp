/// ////////////////////////////////// ///
///                                    ///
///      Particle Effects Plugin       ///
///      Written by Kazesui            ///
///      Version 2.00                  ///
///                                    ///
/// ////////////////////////////////// ///

#define AUTO_DLLMAIN
#include "main.h"

ptag_t pfx_list;
fptr_t function_list;

void onInitFinished()
{
    srand(time(NULL));
    ParticleEffect::create_trig_lut();
    function_list["pfx_destroy_all"] = &destroy_all;
    function_list["pfx_create_effect"] = &create_effect;
    function_list["pfx_destroy_effect"] = &destroy_effect;
    function_list["pfx_does_effect_exist"] = &does_effect_exist;
    function_list["pfx_burst"] = &burst;
    function_list["pfx_start"] = &start;
    function_list["pfx_stop"] = &stop;
    function_list["pfx_stopall"] = &stopall;
    function_list["pfx_set_simul_effects"] = &set_simul;
    function_list["pfx_set_amount"] = &set_amount;
    function_list["pfx_set_timeout"] = &set_timeout;
    function_list["pfx_set_initial_color"] = &set_initial_color;
    function_list["pfx_set_final_color"] = &set_final_color;
    function_list["pfx_set_growth"] = &set_growth;
    function_list["pfx_set_position"] = &set_position;
    function_list["pfx_set_random_position"] = &set_random_position;
    function_list["pfx_set_random_radius"] = &set_random_radius;
    function_list["pfx_set_radius"] = &set_radius;
    function_list["pfx_set_texture"] = &set_texture;
    function_list["pfx_set_acceleration_point"] = &set_acceleration_point;
    function_list["pfx_set_gravity_direction"] = &set_gravity_direction;
    function_list["pfx_set_velocity"] = &set_velocity;
    function_list["pfx_set_angle"] = &set_angle;
    function_list["pfx_set_secondary_angle"] = &set_secondary_angle;
    function_list["pfx_set_generating_function"] = &set_generating_function;
    function_list["pfx_use_screen_relative"] = &use_screen_relative;
    function_list["pfx_unload_texture"] = &unload_texture;
    function_list["pfx_load_effect"] = &load_effect;
}

bool onComment( const char* text,
                const RPG::ParsedCommentData* 	parsedData,
                RPG::EventScriptLine* 	nextScriptLine,
                RPG::EventScriptData* 	scriptData,
                int 	eventId,
                int 	pageId,
                int 	lineId,
                int* 	nextLineId )
{
    std::string cmd = parsedData->command;
    fptr_t::iterator itr = function_list.find(cmd);
    if( itr != function_list.end() ){
        itr->second(parsedData->parameters);
        return false;
    } else {
        return true;
    }
}

void onFrame(RPG::Scene scene)
{
    if( scene == RPG::SCENE_MAP || scene == RPG::SCENE_BATTLE ){
        ptag_t::iterator itr = pfx_list.begin();
        while( itr != pfx_list.end() ){
            itr->second->draw();
            itr++;
        }
    }
}

void onInitTitleScreen()
{
    ptag_t::iterator itr = pfx_list.begin();
    while( itr != pfx_list.end() ){
        itr->second->clear();
        itr++;
    }
}

void create_effect(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    std::string type = arg[1].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr == pfx_list.end() ){
        std::transform( type.begin(), type.end(), type.begin(), ::tolower );
        if( !type.substr(0,5).compare("burst") ) pfx_list[tag] = new Burst();
        else if( !type.substr(0,6).compare("stream") ) pfx_list[tag] = new Stream();
    }
}

void destroy_effect(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        delete itr->second;
        pfx_list.erase(itr);
    }
}

void destroy_all(const RPG::ParsedCommentParameter* arg)
{
    ptag_t::iterator itr = pfx_list.begin();
    while( itr != pfx_list.end() ){
        delete itr->second;
        itr++;
    }
    pfx_list.clear();
}

void does_effect_exist(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        RPG::switches[arg[1].number] = true;
    } else {
        RPG::switches[arg[1].number] = false;
    }
}

void burst(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        ((Burst*)itr->second)->newBurst(arg[1].number, arg[2].number);
    }
}

void start(const RPG::ParsedCommentParameter* arg)
{
    std::string tag1 = arg[0].text;
    std::string tag2 = arg[1].text;
    ptag_t::iterator itr = pfx_list.find(tag1);
    if( itr != pfx_list.end() ){
        ((Stream*)itr->second)->start(arg[2].number, arg[3].number, tag2);
    }
}

void stop(const RPG::ParsedCommentParameter* arg)
{
    std::string tag1 = arg[0].text;
    std::string tag2 = arg[1].text;
    ptag_t::iterator itr = pfx_list.find(tag1);
    if( itr != pfx_list.end() ){
        ((Stream*)itr->second)->stop(tag2);
    }
}

void stopall(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        ((Stream*)itr->second)->stopAll();
    }
}

void set_simul(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setSimul(arg[1].number);
    }
}

void set_amount(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setAmount(arg[1].number);
    }
}

void set_timeout(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setTimeout(arg[1].number, arg[2].number);
    }
}

void set_initial_color(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setColor0(arg[1].number, arg[2].number, arg[3].number);
    }
}

void set_final_color(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setColor1(arg[1].number, arg[2].number, arg[3].number);
    }
}

void set_growth(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setGrowth(arg[1].number, arg[2].number);
    }
}

void set_position(const RPG::ParsedCommentParameter* arg)
{
    std::string tag1 = arg[0].text;
    std::string tag2 = arg[1].text;
    ptag_t::iterator itr = pfx_list.find(tag1);
    if( itr != pfx_list.end() ){
        ((Stream*)itr->second)->setPosition(tag2, arg[2].number, arg[3].number);
    }
}

void set_random_position(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setRandPos(arg[1].number, arg[2].number);
    }
}

void set_random_radius(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setRandRad(arg[1].number);
    }
}

void set_radius(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setRad(arg[1].number);
    }
}

void set_texture(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setTexture(arg[1].text);
    }
}

void set_acceleration_point(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setAccelerationPoint(arg[1].number, arg[2].number, arg[3].number);
    }
}

void set_gravity_direction(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setGravityDirection(arg[1].number, arg[2].number);
    }
}

void set_velocity(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setSpd(arg[1].number);
        itr->second->setRandSpd(arg[2].number);
    }
}

void set_angle(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setAngle(arg[1].number, arg[2].number);
    }
}

void set_secondary_angle(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setSecondaryAngle(arg[1].number);
    }
}

void set_generating_function(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->setGeneratingFunction(arg[1].text);
    }
}

void use_screen_relative(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        bool value = (arg[1].text[0] == 'T' || arg[1].text[0] == 't')? true : false;
        itr->second->useScreenRelative(value);
    }
}

void unload_texture(const RPG::ParsedCommentParameter* arg)
{
    std::string tag = arg[0].text;
    ptag_t::iterator itr = pfx_list.find(tag);
    if( itr != pfx_list.end() ){
        itr->second->unloadTexture();
    }
}

void load_effect(const RPG::ParsedCommentParameter* arg)
{
    //FILE* fp;
    //char attribute[80];
    //fp = fopen(arg[0].text, "r");
}
