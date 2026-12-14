/*! \file Logger.h

    \brief Logger utilities

    \author Bernard J. Badger, AKA Aubrey the Bard

    Logger.h holds global functions and macros to handle logging information to a file, primarily
    for debugging purposes.
*/

#ifndef LOGGER_H
#define LOGGER_H

#include <time.h>

// Use this as a template for debug popups
//// DEBUG
//std::stringstream message;
//message << "var == " << var << "\n";
//MessageBox(
//            NULL, // We don't need a window handle
//            message.str().c_str(), // Text
//            "Debug", // Title
//            MB_OK // Flags
//);
//// /DEBUG

// Use this as a template for writing to the debug file
//if( bDebugLog ) { LOG_OUTPUT("Output"); }

std::ofstream * ofDebug;                        //!< File output stream pointer to record debug data

#define LOG_OUTPUT(rOutput) { *ofDebug << rOutput << "\n"; ofDebug->flush(); }

//! Initializes the debug log file
/*!
    initDebugLogFile initializes the debug log file and its supporting variables.
*/
void initDebugLogFile()
{
    time_t rawTime;
    struct tm * timeInfo;
    char buffer[80];
    time (&rawTime);
    timeInfo = localtime( &rawTime );
    strftime( buffer, 80, "DynPlugins\\DynParamsDebug%Y-%m-%d-%H_%M_%S.txt", timeInfo );
    ofDebug = new std::ofstream();
    ofDebug->open( buffer );
}

#endif // LOGGER_H
