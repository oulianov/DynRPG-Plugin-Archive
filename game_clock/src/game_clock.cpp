// Main Menu Game Playtime Clock w/Foreground & Background Image Support
// by PepsiOtaku
// Version 4.1

#define AUTO_DLLMAIN
#include <DynRPG/DynRPG.h>
#include <sstream> // For std::stringstream

std::map<std::string, std::string> configuration;
std::map<int, RPG::Image *> images;

unsigned long int beforeTimeTicks;
unsigned long int beforeTimeSecs;
unsigned long int afterTimeTicks;
unsigned long int afterTimeSecs;
unsigned long int sessionSecs;
unsigned long int playtimeSecs;
unsigned long int playtimeSecsMath;
unsigned short int playtimeHH;
unsigned char playtimeMM;
unsigned char playtimeSS;
unsigned char timeOffset;

// Used for the variable values pulled from the config file
unsigned short int confSessionStart;
unsigned short int confSessionCurrent;
unsigned short int confSessionSecs;
unsigned short int confPlaytimeSecs;
unsigned short int confPlaytimeHH;
unsigned short int confPlaytimeMM;
unsigned short int confPlaytimeSS;
unsigned short int confRestartTrigger;
//unsigned short int confSaveEnabled;
unsigned short int confForegroundVar;
unsigned short int confBackgroundVar;

// Used to store the menu screen value retrieved from the getMenuScreen() function
int menuScreenValue;

unsigned char frameTimer = 0;

// Used to detect which menu screen you're on (props to Cherry)
int getMenuScreen() {
    return (**reinterpret_cast<char ***>(0x4CDC60))[12];
}



bool onStartup (char *pluginName) {
    // Get configuration settings for key variables
    configuration = RPG::loadConfiguration(pluginName);
    confSessionStart = atoi(configuration["SessionStart"].c_str());
    confSessionCurrent = atoi(configuration["SessionCurrent"].c_str());
    confSessionSecs = atoi(configuration["SessionSecs"].c_str());
    confPlaytimeSecs = atoi(configuration["PlaytimeSecs"].c_str());
    confPlaytimeHH = atoi(configuration["PlaytimeHH"].c_str());
    confPlaytimeMM = atoi(configuration["PlaytimeMM"].c_str());
    confPlaytimeSS = atoi(configuration["PlaytimeSS"].c_str());
    confRestartTrigger = atoi(configuration["RestartTrigger"].c_str());
    //confSaveEnabled = atoi(configuration["SaveEnabled"].c_str());
    confForegroundVar = atoi(configuration["ForegroundVar"].c_str());
    confBackgroundVar = atoi(configuration["BackgroundVar"].c_str());
    return true;
}

// A "Session" is considered the amount of seconds between when a new game is started
//   or a game is loaded, to the next time the game is saved

void onLoadGame (int id, char* data, int length) {
    // When a game is loaded, restart the session's time counter and get the total playtime
    beforeTimeTicks = GetTickCount(); // GetTickCount() retrieves the cpu ticks (in milliseconds) it has been running for
    beforeTimeSecs = beforeTimeTicks/1000; // Converts milliseconds to seconds
    RPG::variables[confSessionStart] = beforeTimeSecs;
    playtimeSecs = RPG::variables[confPlaytimeSecs]; // Gets the total seconds this save file has been running (for use later)
}



void onNewGame () {
    // Initializes the session and total playtime for a new game
    beforeTimeTicks = GetTickCount();
    beforeTimeSecs = beforeTimeTicks/1000;
    RPG::variables[confSessionStart] = beforeTimeSecs;
    playtimeSecs = 0; // Since this is a new game, sets the total playtime to 0
}

// The following function resets the total playtime to a specific value (for debugging & misc uses)
bool onSetVariable (int id, int value) {
    if (id == confRestartTrigger){
        beforeTimeTicks = GetTickCount();
        beforeTimeSecs = beforeTimeTicks/1000;
        RPG::variables[confSessionStart] = beforeTimeSecs;
        playtimeSecs = value; // Sets the total playtime to the value of variable "RestartTrigger"
    }
    if (id == confForegroundVar){
        if(images[0]) RPG::Image::destroy(images[0]);
        if(images[1]) RPG::Image::destroy(images[1]);
    }
    if (id == confBackgroundVar){
        if(images[2]) RPG::Image::destroy(images[2]);
    }
	return true;
}



void onFrame (RPG::Scene scene) {

    afterTimeTicks = GetTickCount();
    afterTimeSecs = afterTimeTicks/1000; //converts milliseconds to seconds
    RPG::variables[confSessionCurrent] = afterTimeSecs;
    sessionSecs = afterTimeSecs - RPG::variables[confSessionStart];
    RPG::variables[confSessionSecs] = sessionSecs; // Session seconds

    playtimeSecsMath = playtimeSecs + sessionSecs; // adds the session to the total playtime that was initialized
    RPG::variables[confPlaytimeSecs] = playtimeSecsMath; // Total playtime seconds

    playtimeHH = playtimeSecsMath/3600; // Calculate hours
    RPG::variables[confPlaytimeHH] = playtimeHH; // Store hours

    playtimeSecsMath = playtimeSecsMath%3600; // Get the remainder from hours
    playtimeMM = playtimeSecsMath/60; // Calculate minutes
    RPG::variables[confPlaytimeMM] = playtimeMM; // Store minutes

    playtimeSS = playtimeSecsMath%60; // Get the remainder from minutes & calculate seconds
    RPG::variables[confPlaytimeSS] = playtimeSS; // Store seconds

        // The following displays the time in the menu screen
    if (scene == RPG::SCENE_MENU){
        menuScreenValue = getMenuScreen();
        if (menuScreenValue == 0) { // "0" is the main menu, which is the menu we want to display the time in
            if (frameTimer != 0) frameTimer++;
            if (frameTimer > 11 || frameTimer == 0) {
                frameTimer = 1;
                std::stringstream timeTextShow;
                std::stringstream leadingCharMM;
                std::stringstream leadingCharSS;
                if (RPG::variables[confPlaytimeHH] < 10) {timeOffset = 38;}
                else if (RPG::variables[confPlaytimeHH] < 100) {timeOffset = 32;}
                else if (RPG::variables[confPlaytimeHH] < 1000) {timeOffset = 26;}
                else if (RPG::variables[confPlaytimeHH] < 10000) {timeOffset = 20;} // who would play an rpg maker game this long
                else {timeOffset = 14;} // seriously... but since playtimeHH is a short int, this should support 5 digits
                if (RPG::variables[confPlaytimeMM] < 10) {leadingCharMM << "0";} // add a leading zero if the minutes is single digit
                else {leadingCharMM << "";}
                if (RPG::variables[confPlaytimeSS] < 10) {leadingCharSS << "0";} // add a leading zero if the seconds is single digit
                else {leadingCharSS << "";}
                // Arrange the time's string, skipping over the ":" characters since those will be a different color on another string
                timeTextShow << RPG::variables[confPlaytimeHH] << " " << leadingCharMM.str() << RPG::variables[confPlaytimeMM] << " " << leadingCharSS.str() << RPG::variables[confPlaytimeSS];
                // Draw the foreground image (window graphic below the clock)
                if (!images[0]) {
                    std::stringstream strForegroundImage;
                    // checks for ForegroundImage1, ForegroundImage2, ForegroundImage3, etc.
                    // otherwise uses "ForegroundImage"
                    if (RPG::variables[confForegroundVar] > 0){
                        strForegroundImage << "ForegroundImage" << RPG::variables[confForegroundVar];
                    } else {strForegroundImage << "ForegroundImage";}
                    images[0] = RPG::Image::create();
                    images[0]->useMaskColor = true;
                    // The following commented code was written for Everlasting Journey
                    // It uses an alternate ForegroundImage if "Party" is grayed out
                    // (To use an alternate icon in that menu option)
                    //if (RPG::switches[confSaveEnabled] == true) {
                        images[0]->loadFromFile(configuration[strForegroundImage.str()], false);
                    //} else {
                    //    images[0]->loadFromFile(configuration["ForegroundImageSaveDisabled"], false);
                    //}
                }
                // Initialize & draw the clock
                if (!images[1]) {
                    images[1] = RPG::Image::create(88,208);
                    images[1]->useMaskColor = true;
                    images[1]->setSystemPalette();
                }
                images[1]->clear();
                images[1]->drawText(timeOffset, 184, timeTextShow.str(), 0); // draw the time
                images[1]->drawText(8, 168, configuration["TimeTextDisplay"], 1); //draw the label text
                images[1]->drawText(26, 184, "   :  :  ", 1); // draw the ":" characters
            }
            if (images[0]) RPG::screen->canvas->draw(0, 0, images[0]);
            if (images[1]) RPG::screen->canvas->draw(0, 0, images[1]);
        }
    }
}

bool onSystemBackgroundDrawn(RECT* rect) {
    // draw the background image
    unsigned short int height = 0;
    unsigned short int width = 0;
    if (!images[2]) {
        std::stringstream strBackgroundImage;
        // checks for BackgroundImage1, BackgroundImage2, BackgroundImage3, etc.
        // otherwise uses "BackgroundImage"
        if (RPG::variables[confBackgroundVar] > 0){
            strBackgroundImage << "BackgroundImage" << RPG::variables[confBackgroundVar];
        } else {strBackgroundImage << "BackgroundImage";}
        images[2] = RPG::Image::create();
        images[2]->loadFromFile(configuration[strBackgroundImage.str()], false);
    }
    width = rect->right - rect->left;
    height = rect->bottom - rect->top;
    // if on the save/load menu, draws specific parts of the background
    RPG::screen->canvas->draw(rect->left, rect->top, images[2], rect->left, rect->top, width, height);
    return true;
}

void onExit() {
    // Unloads the images when the game exits
    if(images[0]) RPG::Image::destroy(images[0]);
    if(images[1]) RPG::Image::destroy(images[1]);
    if(images[2]) RPG::Image::destroy(images[2]);
}
