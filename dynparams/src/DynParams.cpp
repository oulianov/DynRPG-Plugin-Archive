/*! \file DynParams.cpp

    \brief DynRPG parameter-overriding plugin

    \author Bernard J. Badger, AKA Aubrey the Bard

    DynParams is a plugin for the DynRPG project. The purpose of DynParams is
    to allow RPG Maker 2003 users to overwrite the parameters of event script
    commands in RPG Maker 2003. This allows variable values to be used for
    parameters in commands that ordinarily have their parameters set in stone,
    which in turn allows scripting to be more flexible, powerful, and
    data-driven.
*/

#include <DynRPG/DynRPG.h>
#include <assert.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include "Logger.h"

//! Maximum number of lines in a Message box
const unsigned int MESSAGE_LINES_MAX = 4;
const long clDefaultBuildIndex = 5;     //!< Default build index (5 is the starting index of subcommands in Move Event event commands)

//! Data for building and storing information about overriding parameters
struct OverrideData
{
    //! Integer parameters to use in next event command override
    std::map< unsigned int, int > intParam;
    std::string stringParam;        //!< String parameter to use in next event command override
    //! String parameters to use for each line of a Message command
    std::string messageLineStringParam[MESSAGE_LINES_MAX];
    //! String parameters to use for each Choice Case line of a Show Choices command
    std::map< unsigned int, std::string > choiceCaseStringParam;
    long lBuildIndex;               //!< Index for adding parameters to the list with ambiguous positioning
    bool bOverwriteParams;          //!< Flag to indicate whether the next event command should have its parameters overwritten
    bool bOverwriteString;          //!< Flag to indicate whether the string parameter should be overwritten (only takes effect if bOverwriteParams is also true)
    //! Flag to indicate whether to overwrite the string parameters of this and any following EVCMD_ADD_LINE_TO_MESSAGE script lines with the Message line string parameters (only takes effect if bOverwriteParams is also true)
    bool bOverwriteMessageLineString;
    //! Flag to indicate whether to overwrite the string parameters of this and any following EVCMD_CHOICE_CASE script lines with the Choice Case string parameters (only takes effect if bOverwriteParams is also true)
    bool bOverwriteChoiceCaseString;

    /** Default constructor */
    OverrideData()
    {
        intParam.clear();
        stringParam = "";
        for( unsigned int i = 0; i < MESSAGE_LINES_MAX; i++ )
        {
            messageLineStringParam[i] = "";
        }
        choiceCaseStringParam.clear();
        lBuildIndex = clDefaultBuildIndex;
        bOverwriteParams = false;
        bOverwriteString = false;
        bOverwriteMessageLineString = false;
        bOverwriteChoiceCaseString = false;
    }
};

// Plugin global variables

std::map<std::string, std::string> configuration;       //!< Configuration data from the DynRPG.ini file

bool bDebugLog = false;         //!< Flag to indicate whether to record debug information to a debug log file
bool bRecordParams;             //!< Flag to indicate whether to record parameters to the output file

//! Map of EventScriptData pointers to related OverrideData
std::map<RPG::EventScriptData *, OverrideData> eventScriptDataPtrToOverrideData;

std::ofstream ofParams;         //!< File output stream to record parameters



//! Sets the configuration variables according to DynRPG.ini
/*!
    This method sets the configuration variables of the plugin according to the data provided in
    DynRPG.ini.

    \param rConfiguration : (std::map<std::string, std::string>) Configuration data from DynRPG.ini
*/
void initializeConfigVariables( std::map<std::string, std::string> rConfiguration )
{
    // Get configuration data
    if( rConfiguration.count( "DebugLog" ) )
        bDebugLog = atoi( rConfiguration["DebugLog"].c_str() );
}

//! Called when the plugin was loaded
/*!
    onStartup() is called when the plugin is first loaded. In this plugin this method is used to
    initialize variables and load the configuration.

    \param pluginName : (char *) Name of the plugin
    \return (bool) false will prevent other plugins from receiving this notification, use true otherwise
*/
bool onStartup( char * pluginName )
{
    // Initialize variables
	configuration = RPG::loadConfiguration( pluginName );
	initializeConfigVariables( configuration );
    if( bDebugLog )
    {
        initDebugLogFile();
//        ofDebug = new std::ofstream();
//        ofDebug->open( "DynPlugins\\DynBattlerChangeDebug.txt" );
    }
	return true;
}

//! Clear the accumulated overwrite parameters
/*!
    clearParams() is a function which deletes all of the overwrite parameters,
    both number parameters and string parameters. It is called after the
    plugin is used to overwrite the parameters of an event command, and it can
    also be called by a comment command.
*/
void clearParams( RPG::EventScriptData * scriptData )
{

    eventScriptDataPtrToOverrideData[scriptData].stringParam.clear();
    for( unsigned int i = 0; i < MESSAGE_LINES_MAX; i++ )
    {
        eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[i].clear();
    }
    eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam.clear();
    eventScriptDataPtrToOverrideData[scriptData].bOverwriteString = false;
    eventScriptDataPtrToOverrideData[scriptData].bOverwriteParams = false;
    eventScriptDataPtrToOverrideData[scriptData].bOverwriteMessageLineString = false;
    eventScriptDataPtrToOverrideData[scriptData].bOverwriteChoiceCaseString = false;
    eventScriptDataPtrToOverrideData[scriptData].lBuildIndex = clDefaultBuildIndex;
    eventScriptDataPtrToOverrideData[scriptData].intParam.clear();

}

//! List the accumulated overwrite parameters
/*!
    listParams() is a function which displays all of the overwrite parameters,
    both number parameters and string parameters, in a popup dialog window. It
    is called by the @dynparams_list_params comment command.
*/
void listParams( RPG::EventScriptData * scriptData )
{

    std::stringstream message;      // Message to display in the dialog window

    for( std::map< unsigned int, int >::iterator iter = eventScriptDataPtrToOverrideData[scriptData].intParam.begin(); iter != eventScriptDataPtrToOverrideData[scriptData].intParam.end(); ++iter )
    {
        message << "Integer parameter " << iter->first << ": " << iter->second << "\n";
    }
    message << "\nString parameter: \"" << eventScriptDataPtrToOverrideData[scriptData].stringParam << "\"\n\n";
    for( unsigned int i = 0; i < MESSAGE_LINES_MAX; i++ )
    {
        message << "Message line " << i + 1 << " parameter: \"" << eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[i] << "\"\n";
    }
    message << "\n";
    for( std::map< unsigned int, std::string >::iterator iter = eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam.begin(); iter != eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam.end(); ++iter )
    {
        message << "Choice case " << iter->first + 1 << " parameter: \"" << iter->second << "\"\n";
    }
    MessageBox(
                NULL, // We don't need a window handle
                message.str().c_str(), // Text
                "DynParams debug", // Title
                MB_OK // Flags
    );

}

//! Record the parameters of an event command
/*!
    recordParameters() writes the parameters of a DynRPG EventScriptLine to a
    text file. This is useful for analyzing the workings of a given command or
    quickly determining what the parameters are like for complicated cases,
    such as the ASCII code integer parameters used in a Move Event command when
    referencing a file name.

    \param scriptLine (RPG::EventScriptLine*) Pointer to the scriptLine for the event command being recorded
*/
static void recordParameters( RPG::EventScriptLine *scriptLine )
{

    static int i;       // Increment variable

    if( !ofParams.is_open() )
    {   // Output file stream has not been initialized

        ofParams.open( "DynPlugins\\DynParamsRecord.txt" );

    }
    ofParams << "EventCommand type: " << scriptLine->command << "\n";
    ofParams << "String parameter: \"" << scriptLine->stringParameter.s_str() << "\"\n";
    ofParams << "Number parameters:\n";
    for( i = 0; i < scriptLine->parameters.size; i++ )
    {

        ofParams << i + 1 << ": " << scriptLine->parameters.items[i] << "\n";

    }
    ofParams << "\n";

}

////! Initialize the plugin
///*!
//    onInitTitleScreen() is called when the game goes to the title screen. In
//    this plugin this is used to initialize things.
//*/
//void onInitTitleScreen()
//{
//
//    // Initialize variables
//    intParam.clear();
//    stringParam.clear();
//    for( unsigned int i = 0; i < MESSAGE_LINES_MAX; i++ )
//    {
//        messageLineStringParam[i].clear();
//    }
//    bRecordParams = false;
//    bOverwriteParams = false;
//    bOverwriteString = false;
//    bOverwriteMessageLineString = false;
//    lBuildIndex = clDefaultBuildIndex;
//
//}
//
//! Clean up after use
/*!
    onExit() is called when the game closes. In this plugin this is used to
    perform any needed cleanup.
*/
void onExit()
{

    // Close the parameter scan output file
    ofParams.close();

}

//! Respond to potential comment commands
/*!
    onComment() is called when the game runs across a comment line in its event
    scripting. Comment commands are how the user communicates with the plugin,
    so this function checks for comment commands and responds accordingly.

    \param text (const char*) The comment's content as simple text
    \param parsedData (const RPG::ParsedCommentData*) The already parsed data
    \param nextScriptLine (RPG::EventScriptLine*) The next event script line after the comment
    \param scriptData (RPG::EventScriptData*) Pointer to the RPG::EventScriptData object of the current event script
    \param eventId (int) The ID of the current event (negative for common events, zero for battle events)
    \param pageId (int) The ID of the current event page (zero for common and battle events - sorry, no battle event page ID yet)
    \param lineId (int) The zero-based line number
    \param nextLineId (int*) Pointer to the next executed line number (-1 for default)
    \return (bool) false will prevent other plugins from receiving this notification, use true otherwise
*/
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
    std::string commentText;
    char buffer [33];

    if( NULL == text )
    {   // Comment text is empty

        commentText = "";

    }
    else
    {   // Comment text is non-empty

        commentText = text;

    }
    // Check for and respond to plugin comment commands
    if( 0 == cmd.compare( "dynparams_append_string" ) )
    {   // Append text to the string parameter

        eventScriptDataPtrToOverrideData[scriptData].stringParam += commentText.substr( 25 );        // 25 is the index of the first character after "@dynparams_append_string " in the comment command
        eventScriptDataPtrToOverrideData[scriptData].bOverwriteString = true;

    }
    if( 0 == cmd.compare( "dynparams_append_number" ) )
    {   // Append a number to the string parameter

        eventScriptDataPtrToOverrideData[scriptData].stringParam += itoa( parsedData->parameters[0].number, buffer, 10 );
        eventScriptDataPtrToOverrideData[scriptData].bOverwriteString = true;

    }
    if( 0 == cmd.compare( "dynparams_message_line_append_string" ) )
    {   // Append text to a message line string parameter

        if( parsedData->parameters[0].number < 1 || parsedData->parameters[0].number > MESSAGE_LINES_MAX )
        {   // Out-of-bounds message line parameter
            std::stringstream message;
            message << "Error: the first parameter for comment command @dynparams_message_line_append_string must be an integer number from 1 to " << MESSAGE_LINES_MAX << "\n";
            message << "Given parameter: " << parsedData->parameters[0].number << "\n";
            message << "scriptData: " << scriptData << "\n";
            message << "eventId: " << eventId << "\n";
            message << "pageId: " << pageId << "\n";
            message << "lineId: " << lineId << "\n";
            MessageBox(
                        NULL, // We don't need a window handle
                        message.str().c_str(), // Text
                        "ERROR in plugin DynParams", // Title
                        MB_OK // Flags
            );
        }
        else
        {
            eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[(int) parsedData->parameters[0].number - 1] += parsedData->parameters[1].text;
            eventScriptDataPtrToOverrideData[scriptData].bOverwriteMessageLineString = true;
        }

    }
    if( 0 == cmd.compare( "dynparams_message_line_append_number" ) )
    {   // Append a number to a message line string parameter

        if( 1 > parsedData->parameters[0].number || MESSAGE_LINES_MAX < parsedData->parameters[0].number )
        {   // Out-of-bounds message line parameter
            std::stringstream message;
            message << "Error: the first parameter for comment command @dynparams_message_line_append_number must be an integer number from 1 to " << MESSAGE_LINES_MAX << "\n";
            message << "Given parameter: " << parsedData->parameters[0].number << "\n";
            message << "scriptData: " << scriptData << "\n";
            message << "eventId: " << eventId << "\n";
            message << "pageId: " << pageId << "\n";
            message << "lineId: " << lineId << "\n";
            MessageBox(
                        NULL, // We don't need a window handle
                        message.str().c_str(), // Text
                        "ERROR in plugin DynParams", // Title
                        MB_OK // Flags
            );
        }
        else
        {
            eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[(int) parsedData->parameters[0].number - 1] += itoa( parsedData->parameters[1].number, buffer, 10 );
            eventScriptDataPtrToOverrideData[scriptData].bOverwriteMessageLineString = true;
        }
    }
    if( 0 == cmd.compare( "dynparams_choice_case_append_string" ) )
    {   // Append text to a choice case string parameter

        if( parsedData->parameters[0].number < 1 )
        {   // Out-of-bounds choice case parameter
            std::stringstream message;
            message << "Error: the first parameter for comment command @dynparams_choice_case_append_string must be an integer number 1 or greater\n";
            message << "Given parameter: " << parsedData->parameters[0].number << "\n";
            message << "scriptData: " << scriptData << "\n";
            message << "eventId: " << eventId << "\n";
            message << "pageId: " << pageId << "\n";
            message << "lineId: " << lineId << "\n";
            MessageBox(
                        NULL, // We don't need a window handle
                        message.str().c_str(), // Text
                        "ERROR in plugin DynParams", // Title
                        MB_OK // Flags
            );
        }
        else
        {
            if( eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam.count( (unsigned int) parsedData->parameters[0].number - 1 ) == 0 )
            {   // Choice Case string parameter of the desired index does not exist yet

                eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam[(unsigned int) parsedData->parameters[0].number - 1] = parsedData->parameters[1].text;

            }
            else
            {   // Choice Case string parameter of the desired index already exists

                eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam[(unsigned int) parsedData->parameters[0].number - 1] += parsedData->parameters[1].text;

            }
            eventScriptDataPtrToOverrideData[scriptData].bOverwriteChoiceCaseString = true;
        }

    }
    if( 0 == cmd.compare( "dynparams_choice_case_append_number" ) )
    {   // Append a number to a choice case string parameter

        if( parsedData->parameters[0].number < 1 )
        {   // Out-of-bounds choice case parameter
            std::stringstream message;
            message << "Error: the first parameter for comment command @dynparams_choice_case_append_number must be an integer number 1 or greater\n";
            message << "Given parameter: " << parsedData->parameters[0].number << "\n";
            message << "scriptData: " << scriptData << "\n";
            message << "eventId: " << eventId << "\n";
            message << "pageId: " << pageId << "\n";
            message << "lineId: " << lineId << "\n";
            MessageBox(
                        NULL, // We don't need a window handle
                        message.str().c_str(), // Text
                        "ERROR in plugin DynParams", // Title
                        MB_OK // Flags
            );
        }
        else
        {
            if( eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam.count( (unsigned int) parsedData->parameters[0].number - 1 ) == 0 )
            {   // Choice Case string parameter of the desired index does not exist yet

                eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam[(unsigned int) parsedData->parameters[0].number - 1] = itoa( parsedData->parameters[1].number, buffer, 10 );

            }
            else
            {   // Choice Case string parameter of the desired index already exists

                eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam[(unsigned int) parsedData->parameters[0].number - 1] += itoa( parsedData->parameters[1].number, buffer, 10 );

            }
            eventScriptDataPtrToOverrideData[scriptData].bOverwriteChoiceCaseString = true;
        }
    }
    if( 0 == cmd.compare( "dynparams_add_param" ) )
    {   // Add a parameter data pair to the list

        if( 1 == parsedData->parametersCount )
        {   // Only one comment command parameter; add to overwrite parameter list using list builder index

            eventScriptDataPtrToOverrideData[scriptData].intParam[eventScriptDataPtrToOverrideData[scriptData].lBuildIndex] = parsedData->parameters[0].number;
            eventScriptDataPtrToOverrideData[scriptData].lBuildIndex++;

        }
        else
        {   // More than one comment command parameter; add to overwrite parameter list using given index

            eventScriptDataPtrToOverrideData[scriptData].intParam[parsedData->parameters[0].number] = parsedData->parameters[1].number;

        }
        return false;

    }
    if( 0 == cmd.compare( "dynparams_set_index" ) )
    {   // Set the starting index for adding successive parameters to the list

        eventScriptDataPtrToOverrideData[scriptData].lBuildIndex = parsedData->parameters[0].number;
        return false;

    }
    if( 0 == cmd.compare( "dynparams_clear_params" ) )
    {   // Clear the list of parameter data pairs and string parameters

        clearParams( scriptData );
        return false;

    }
    if( 0 == cmd.compare( "dynparams_list_params" ) )
    {   // Show a list of all parameters

        listParams( scriptData );
        return false;

    }
    if( 0 == cmd.compare( "dynparams_start_record" ) )
    {   // Start recording the parameters of event commands to the output file

        bRecordParams = true;
        return false;

    }
    if( 0 == cmd.compare( "dynparams_stop_record" ) )
    {   // Stop recording the parameters of event commands to the output file

        bRecordParams = false;
        return false;

    }
    if( 0 == cmd.compare( "dynparams_overwrite_next" ) )
    {   // Overwrite the parameters of the next event command according to plugin's parameter list

        if( bDebugLog )
        {
            LOG_OUTPUT("\nSetting overwrite next flag to true");
            LOG_OUTPUT("\tscriptData == " << scriptData);
            LOG_OUTPUT("\teventId == " << eventId);
            LOG_OUTPUT("\tpageId == " << pageId);
            LOG_OUTPUT("\tlineId == " << lineId);
            LOG_OUTPUT("\t*nextLineId == " << *nextLineId);
        }
        eventScriptDataPtrToOverrideData[scriptData].bOverwriteParams = true;
        return false;

    }
    // No comment commands for this plugin detected; pass notification on for other plugins
    return true;

}

//! Respond to potential command overwrite cases
/*!
    onEventCommand() is called when the game runs an event command line. The
    essence of the DynParams plugin is to overwrite the parameters of a given
    command. This function checks whether the current command is of a type that
    can be overridden (anything besides an empty line, comment, or "end" line)
    and whether the user has indicated that this command should be overridden.
    If so, it overwrites the parameters of the command with the data stored
    due to preceding comment commands.

    \param scriptLine (RPG::EventScriptLine*) The event script line which is about to be executed
    \param scriptData (RPG::EventScriptData*) Pointer to the RPG::EventScriptData object of the current event script
    \param eventId (int) The ID of the current event (negative for common events, zero for battle events)
    \param pageId (int) The ID of the current event page (zero for common and battle events - sorry, no battle event page ID yet)
    \param lineId (int) The zero-based line number
    \param nextLineId (int*) Pointer to the next executed line number (-1 for default)
    \return (bool) false will prevent other plugins from receiving this notification, use true otherwise
*/
bool onEventCommand ( RPG::EventScriptLine *scriptLine,
                     RPG::EventScriptData *scriptData,
                     int eventId, int pageId,
                     int lineId, int *nextLineId )
{

    if( eventScriptDataPtrToOverrideData[scriptData].bOverwriteParams )
    {   // Overwrite parameters flag is on; check whether the event command is of a valid type for overwriting

        if( scriptLine->command != RPG::EVCMD_END_OF_EVENT &&
            scriptLine->command != RPG::EVCMD_EMPTY_LINE &&
            scriptLine->command != RPG::EVCMD_CHOICE_END &&
            scriptLine->command != RPG::EVCMD_BATTLE_END &&
            scriptLine->command != RPG::EVCMD_SHOP_END &&
            scriptLine->command != RPG::EVCMD_INN_END &&
            scriptLine->command != RPG::EVCMD_FORK_END &&
            scriptLine->command != RPG::EVCMD_END_LOOP &&
            scriptLine->command != RPG::EVCMD_FORK_IN_BATTLE_END )
        {   // Event command is valid for overwriting, proceed with overwrite

            if( bDebugLog )
            {
                LOG_OUTPUT("\nOverwriting event line");
                LOG_OUTPUT("\tscriptData == " << scriptData);
                LOG_OUTPUT("\teventId == " << eventId);
                LOG_OUTPUT("\tpageId == " << pageId);
                LOG_OUTPUT("\tlineId == " << lineId);
                LOG_OUTPUT("\t*nextLineId == " << *nextLineId);
            }
            if( eventScriptDataPtrToOverrideData[scriptData].bOverwriteString )
            {   // Overwrite string flag is on; overwrite string parameter

                if( bDebugLog ) LOG_OUTPUT("\n\tOverwriting main string parameter with: '" << eventScriptDataPtrToOverrideData[scriptData].stringParam << "'");
                scriptLine->stringParameter = eventScriptDataPtrToOverrideData[scriptData].stringParam;

            }
            if( eventScriptDataPtrToOverrideData[scriptData].bOverwriteMessageLineString )
            {   // Overwrite Message line string flag is on; overwrite the string parameters of this
                // and any following EVCMD_ADD_LINE_TO_MESSAGE script lines with the Message line
                // string parameters

                if( bDebugLog ) LOG_OUTPUT("\n\tOverwriting message line string parameters");
                scriptLine->stringParameter = eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[0];
                unsigned int lineOffset = 1;
                RPG::EventScriptLine* subScriptLine;
                subScriptLine = scriptData->line( lineId + lineOffset );
                while( subScriptLine->command == RPG::EVCMD_ADD_LINE_TO_MESSAGE && lineOffset < MESSAGE_LINES_MAX )
                {

                    if( bDebugLog ) LOG_OUTPUT("\t\tLine " << lineOffset << ": '" << eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[lineOffset] << "'");
                    subScriptLine->stringParameter = eventScriptDataPtrToOverrideData[scriptData].messageLineStringParam[lineOffset];
                    lineOffset++;
                    subScriptLine = scriptData->line( lineId + lineOffset );

                }

            }
            if( eventScriptDataPtrToOverrideData[scriptData].bOverwriteChoiceCaseString )
            {   // Overwrite Choice Case string flag is on; overwrite the string parameters of the
                // Choice Case script lines associated with the Show Choices script line with the
                // Choice Case string parameters

                if( bDebugLog ) LOG_OUTPUT("\n\tOverwriting choice case string parameters");
                // If a Show Message command is used immediately before a Show Choices command, the
                // game is supposed to show a message box containing both the message and the
                // choices (assuming they won't overflow the available lines). To allow for this,
                // check whether this script line is a Show Message command start, and if so, skip
                // ahead to the line after the Show Message command construct (could be multiple
                // lines) before checking for a Show Choices command construct.
                unsigned int lineOffset = 0;
                RPG::EventScriptLine* subScriptLine;
                subScriptLine = scriptData->line( lineId + lineOffset );
                // Note: the if and while here are both needed so that ONLY 1 Show Message command
                // is skipped past
                if( scriptLine->command == RPG::EVCMD_SHOW_MESSAGE )
                {   // Show Message command start encountered

                    lineOffset++;
                    subScriptLine = scriptData->line( lineId + lineOffset );
                    while( subScriptLine->command == RPG::EVCMD_ADD_LINE_TO_MESSAGE )
                    {

                        lineOffset++;
                        subScriptLine = scriptData->line( lineId + lineOffset );

                    }

                }
                // Verify that the current script line is a Show Choices command start
                if( subScriptLine->command == RPG::EVCMD_SHOW_CHOICE )
                {

                    unsigned int choiceNestingLevel = 0;        // How many levels deep into other nested Show Choices constructs we currently are
                    unsigned int choiceIndex = 0;               // Which Choice Case is currently being sought
                    lineOffset++;
                    subScriptLine = scriptData->line( lineId + lineOffset );
                    while( choiceNestingLevel > 0 || subScriptLine->command != RPG::EVCMD_CHOICE_END )
                    {

                        if( subScriptLine->command == RPG::EVCMD_SHOW_CHOICE )
                        {   // Nested Show Choices construct encountered

                            choiceNestingLevel++;

                        }
                        else if( subScriptLine->command == RPG::EVCMD_CHOICE_END )
                        {   // End of nested Show Choices construct encountered

                            choiceNestingLevel--;

                        }
                        else if( subScriptLine->command == RPG::EVCMD_CHOICE_CASE && choiceNestingLevel == 0 )
                        {   // Choice Case of the desired Show Choices construct encountered

                            if( eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam.count( choiceIndex ) > 0 )
                            {   // Current choice index has an entry in choiceCaseStringParam

                                if( bDebugLog ) LOG_OUTPUT("\t\tChoice case " << choiceIndex + 1 << ": '" << eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam[choiceIndex] << "'");
                                subScriptLine->stringParameter = eventScriptDataPtrToOverrideData[scriptData].choiceCaseStringParam[choiceIndex];

                            }
                            choiceIndex++;

                        }
                        lineOffset++;
                        subScriptLine = scriptData->line( lineId + lineOffset );

                    }

                }

            }
            if( 0 < eventScriptDataPtrToOverrideData[scriptData].intParam.size() )
            {
                if( bDebugLog ) LOG_OUTPUT("\n\tOverwriting number parameters");
            }
            for( std::map< unsigned int, int >::iterator iter = eventScriptDataPtrToOverrideData[scriptData].intParam.begin(); iter != eventScriptDataPtrToOverrideData[scriptData].intParam.end(); ++iter )
            {
                if( bDebugLog ) LOG_OUTPUT("\t\tNumber parameter " << iter->first << ": '" << iter->second << "'");
                scriptLine->parameters.items[iter->first - 1] = iter->second;
            }
            // Clear parameters and reset overwrite parameters flag
            clearParams( scriptData );
            eventScriptDataPtrToOverrideData[scriptData].bOverwriteParams = false;

            if( bDebugLog ) LOG_OUTPUT("\nOverwriting of event line completed");
        }

    }
    if( bRecordParams )
    {   // Record parameters flag is on; call function to record parameters

        recordParameters( scriptLine );

    }
    return true;

}
