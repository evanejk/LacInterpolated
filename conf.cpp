/*
    LAC (Linux Air combat)
    Copyright 2015 by Robert J. Bosen. Major portions of
    this code were derived from "gl-117", by Thomas A. Drexl and
    other contributors, who are mentioned in the "Credits" menu.

    This file is part of LAC.

    LAC is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    LAC is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with LAC; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

/* This file contains all configuration parsing code. */

#ifndef IS_CONF_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "aiobject.h"
#include "conf.h"
#include "common.h"
#include "dirs.h"

// Global Variables:

// global bool variables:
bool mouse_reverse = false;
bool mouse_relative = false;

// global unsigned char variables:
unsigned char mouse_firecannon = MOUSE_BUTTON_LEFT, mouse_firemissile = MOUSE_BUTTON_RIGHT;
unsigned char mouse_selectmissile = MOUSE_BUTTON_MIDDLE;

// global int variables:
int antialiasing = 0;
int controls = CONTROLS_MOUSE;
int difficulty = 4;
int dithering = 0;
int dynamiclighting = 0;
int fullscreen = 0;
int mouse_autorudder = 30;
int physics = 1;
int NetworkMode = 1227; // 1227 is a good default value for compatibility with most LINUX distros/platforms.

int quality = 3; // For most platforms, default video quality to a modest 3.
int specialeffects = 1; // Allow visual special effects by default.
int volumemusic = 40; // Defaultmusic volume to a subtle 40 percent.
int volumesound = 60; // Default sound effects volume to clear 60 percent.
int width = 1280, height = 720, bpp = 32; // 1280x720 video is compatible with almost everybody nowadays.
int wantwidth = 1280, wantheight = 720, wantfullscreen = 0; // Fullscreen video defaults off for best compatibility.

/* New global Joystick Variables, used in Linux Air Combat */
#ifdef STEAMDECK
int joystick_DROPCHAFF=999;
int joystick_DROPFLARE=999;
int joystick_FIREPRIMARY =5;
int joystick_FIRESECONDARY=7;
int joystick_FlapsDN=0;
int joystick_FlapsUP=3;
int joystick_HudLadderBarsOnOff = 999;
int joystick_HudOnOff=999;
int joystick_IffOnOff = 999;
int joystick_LookBK=103;
int joystick_LookDN=999;
int joystick_LookFD=101;
int joystick_LookLT=102;
int joystick_LookRT=100;
int joystick_LookUP=4;
int joystick_MapScrollEast = 999;
int joystick_MapScrollNorth = 999;
int joystick_MapScrollSouth = 999;
int joystick_MapScrollWest = 999;
int joystick_MapViewOnOff = 999;
int joystick_MapZoomCycle = 999;
int joystick_MapZoomIn = 999;
int joystick_MapZoomOut = 999;
int joystick_RadarOnOff=999;
int joystick_RadarZoomCycle = 6;
int joystick_RadarZoomIn=999;
int joystick_RadarZoomOut=999;
int joystick_SpeedBrake=999;
int joystick_TargetCycle = 2;
int joystick_TargetNext=999;
int joystick_TargetPrev=999;
int joystick_TargetVocalize=10;
int joystick_ThrustTripleModifier = 9;
int joystick_ToggleExtIntView=999;
int joystick_TrimElevatorDn=999;
int joystick_TrimElevatorUp=999;
int joystick_TrimRudderLeft=999;
int joystick_TrimRudderRight=999;
int joystick_Undercarriage=999;
int joystick_ViewZoomCycler = 999;
int joystick_WEAPONSELECT=1;
int joystick_WEPorAfterburner=999;
int joystick_ZoomFovCycle = 999;
int joystick_ZoomFOVin=999;
int joystick_ZoomFOVout=999;

/* global Joystick Axis Variables: */
int joystick_aileron = 3;
int joystick_elevator = 4;
int joystick_rudder = 0;
int joystick_throttle = 1;
int joystick_view_x = 5;
int joystick_view_y = 6;
#else
int joystick_DROPCHAFF=35;
int joystick_DROPFLARE=36;
int joystick_FIREPRIMARY =0;
int joystick_FIRESECONDARY=1;
int joystick_FlapsDN=2;
int joystick_FlapsUP=4;
int joystick_HudLadderBarsOnOff = 26;
int joystick_HudOnOff=24;
int joystick_IffOnOff = 25;
int joystick_LookBK=15;
int joystick_LookDN=16;
int joystick_LookFD=17;
int joystick_LookLT=18;
int joystick_LookRT=19;
int joystick_LookUP=20;
int joystick_MapScrollEast = 30;
int joystick_MapScrollNorth = 32;
int joystick_MapScrollSouth = 33;
int joystick_MapScrollWest = 31;
int joystick_MapViewOnOff = 27;
int joystick_MapZoomCycle = 999;
int joystick_MapZoomIn = 28;
int joystick_MapZoomOut = 29;
int joystick_MumblePtt = 999;
int joystick_RadarOnOff=23;
int joystick_RadarZoomCycle = 999;
int joystick_RadarZoomIn=21;
int joystick_RadarZoomOut=22;
int joystick_SpeedBrake=3;
int joystick_TargetCycle = 999;
int joystick_TargetNext=103;
int joystick_TargetPrev=101;
int joystick_TargetVocalize=10;
int joystick_ThrustTripleModifier = 999;
int joystick_ToggleExtIntView=11;
int joystick_TrimElevatorDn=6;
int joystick_TrimElevatorUp=9;
int joystick_TrimRudderLeft=8;
int joystick_TrimRudderRight=7;
int joystick_Undercarriage=12;
int joystick_ViewZoomCycler = 999;
int joystick_WEAPONSELECT=34;
int joystick_WEPorAfterburner=5;
int joystick_ZoomFovCycle = 999;
int joystick_ZoomFOVin=100;
int joystick_ZoomFOVout=102;

/* global Joystick Axis Variables: */
// Defaults to Logitech Extreme 3d Pro joystick:
int joystick_aileron = 0;
int joystick_elevator = 1;
int joystick_rudder = 2;
int joystick_throttle = 3;
int joystick_view_x = 4;
int joystick_view_y = 5;
#endif


// global unsigned int variables:
unsigned int key_AutoPilot = 275;     // Defaults to Keyboard "Break" key
unsigned int key_CommsMacro01 = 49;      // Defaults to Keyboard "1"
unsigned int key_CommsMacro02 = 50;      // Defaults to Keyboard "2"
unsigned int key_CommsMacro03 = 51;      // Defaults to Keyboard "3"
unsigned int key_CommsMacro04 = 52;      // Defaults to Keyboard "4"
unsigned int key_CommsMacro05 = 53;      // Defaults to Keyboard "5"
unsigned int key_CommsMacro06 = 54;      // Defaults to Keyboard "6"
unsigned int key_CommsMacro07 = 55;      // Defaults to Keyboard "7"
unsigned int key_CommsMacro08 = 56;      // Defaults to Keyboard "8"
unsigned int key_CommsMacro09 = 57;      // Defaults to Keyboard "9"
unsigned int key_CommsMacro10 = 48;      // Defaults to Keyboard "0"
unsigned int key_CommsMacro11 = 538;     // Defaults to Keyboard "F1"
unsigned int key_CommsMacro12 = 539;     // Defaults to Keyboard "F2"
unsigned int key_CommsMacro13 = 540;     // Defaults to Keyboard "F3"
unsigned int key_CommsMacro14 = 541;     // Defaults to Keyboard "F4"
unsigned int key_CommsMacro15 = 542;     // Defaults to Keyboard "F5"
unsigned int key_CommsMacro16 = 543;     // Defaults to Keyboard "F6"
unsigned int key_MuteMorseBlueTeam = 544; // Defaults to Keyboard "F7"
unsigned int key_MuteMorseRedTeam = 545;  // Defaults to Keyboard "F8"
unsigned int key_UnMuteMorseAll = 546;   // Defaults to Keyboard "F9"
unsigned int key_CommsMacro17 = 547;     // Defaults to Keyboard "F10"
unsigned int key_CommsMacro18 = 548;     // Defaults to Keyboard "F11"
unsigned int key_CommsMacro19 = 81;      // Defaults to Keyboard "Q"
unsigned int key_CommsMacro20 = 549;     // Defaults to Keyboard "F12"
unsigned int key_DROPCHAFF = 61;          //
unsigned int key_FlapsDn = 68;            // d
unsigned int key_FlapsUp = 85;            // u
unsigned int key_GunCameraToggle = 67;    // c
unsigned int key_HudLadderBarsOnOff = 76; // .
unsigned int key_HudOnOff = 72;           // h
unsigned int key_IffOnOff = 73;           // i
unsigned int key_LookBK = 2;              // defaults to num2
unsigned int key_LookDN = 11;             // defaults to numSlash
unsigned int key_LookFD = 8;              // defaults to num8
unsigned int key_LookLT = 4;              // defaults to num4
unsigned int key_LookRT = 6;              // defaults to num6
unsigned int key_LookUP = 5;              // defaults to num5
unsigned int key_MapScrollEast = 531;     // Right Arrow
unsigned int key_MapScrollNorth = 530;    // Up Arrow
unsigned int key_MapScrollSouth = 529;    // Down Arrow
unsigned int key_MapScrollWest = 532;     // Left Arrow
unsigned int key_MapViewOnOff = 77;       // m
unsigned int key_MapZoomCycle = 90;       // defaults to "z"
unsigned int key_MapZoomIn = 533;         // Insert
unsigned int key_MumbleManagement = 65;   // defaults to "a"
unsigned int key_MapZoomOut = 127;        // Delete
unsigned int key_MumblePtt = 538;         // Should match PTT key used by optional "Mumble" companion voice app.
unsigned int key_MumbleWhisper = 539;     // Should match key used by optional "Mumble" companion voice app for "Broadcast Whisper".
unsigned int key_PRIMARY = 32;            // space
unsigned int key_RadarOnOff = 82;         // defaults to "r"
unsigned int key_RadarZoomCycle = 83;     // defaults to "s"
unsigned int key_RadarZoomIn  = 534;      // defaults to Home
unsigned int key_RadarZoomOut = 535;      // defaults to End
unsigned int key_SECONDARY = 563;         // defaults to right alt key
unsigned int key_SpeedBrake = 66;         // b
unsigned int key_TARGETCYCLE = 84;        // t
unsigned int key_TARGETNEXT = 78;         // n
unsigned int key_TARGETPREVIOUS = 80;     // p
unsigned int key_TARGETVOCALIZE = 86;     // v
unsigned int key_THROTTLEUP = 93;         // ]
unsigned int key_THROTTLEDOWN = 91;       // ]
unsigned int key_ThrustTripleModifier = 999;
unsigned int key_ToggleViewIntExt = 88;   // x
unsigned int key_TrimElevatorDn = 999;    //
unsigned int key_TrimElevatorUp = 999;    //
unsigned int key_TrimRudderLeft = 999;    //
unsigned int key_TrimRudderRight = 999;   //
unsigned int key_Undercarriage = 71;      // g
unsigned int key_ViewZoomCycler;
unsigned int key_WEAPONSELECT = 12;       // NUM *
unsigned int key_WepAfterburner = 69;     // e
unsigned int key_ZoomFovCycle = 70;       // defaults to "f"
unsigned int key_ZoomFovIn = 536;         // PgUp
unsigned int key_ZoomFovOut = 537;        // PgDn
unsigned int mouse_sensitivity = 100;

// global float variables:
float view = 170.0; // For most platforms, default view distance is 170. Works well on SteamDeck.

/* External Variables: */
// external bool variables:
extern bool CommandLineSetsCommunityHandle;
extern bool CommandLineSetsDefaultAircraft;
extern bool CommandLineSetsDefaultMission;
extern bool CommandLineSetsDynamicLighting;
extern bool CommandLineSetsFullScreen;
extern bool CommandLineSetsHeight;
extern bool CommandLineSetsNetworkMode;
extern bool CommandLineSetsQuality;
extern bool CommandLineSetsRealm;
extern bool CommandLineSetsSpecialEffects;
extern bool CommandLineSetsTeam;
extern bool CommandLineSetsView;
extern bool CommandLineSetsVolumeMusic;
extern bool CommandLineSetsVolumeSound;
extern bool CommandLineSetsWidth;
extern bool DefaultHeightMapFileIsMissing;
extern bool MenuHighlighting;

// external unsigned chars:
extern unsigned char DefaultAircraft;
extern unsigned char DefaultMission;
extern unsigned char DefaultSpawnPoint;
extern unsigned char MyNetworkId;
extern unsigned char Realm;
extern unsigned char ServerIpByte1of4;
extern unsigned char ServerIpByte2of4;
extern unsigned char ServerIpByte3of4;
extern unsigned char ServerIpByte4of4;

// external Single-dimensional char arrays:
extern char CommunityHandle[20];
extern char CommsMacro01String1[64];
extern char CommsMacro01String2[64];
extern char CommsMacro02String1[64];
extern char CommsMacro02String2[64];
extern char CommsMacro03String1[64];
extern char CommsMacro03String2[64];
extern char CommsMacro04String1[64];
extern char CommsMacro04String2[64];
extern char CommsMacro05String1[64];
extern char CommsMacro05String2[64];
extern char CommsMacro06String1[64];
extern char CommsMacro06String2[64];
extern char CommsMacro07String1[64];
extern char CommsMacro07String2[64];
extern char CommsMacro08String1[64];
extern char CommsMacro08String2[64];
extern char CommsMacro09String1[64];
extern char CommsMacro09String2[64];
extern char CommsMacro10String1[64];
extern char CommsMacro10String2[64];
extern char CommsMacro11String1[64];
extern char CommsMacro11String2[64];
extern char CommsMacro12String1[64];
extern char CommsMacro12String2[64];
extern char CommsMacro13String1[64];
extern char CommsMacro13String2[64];
extern char CommsMacro14String1[64];
extern char CommsMacro14String2[64];
extern char CommsMacro15String1[64];
extern char CommsMacro15String2[64];
extern char CommsMacro16String1[64];
extern char CommsMacro16String2[64];
extern char CommsMacro17String1[64];
extern char CommsMacro17String2[64];
extern char CommsMacro18String1[64];
extern char CommsMacro18String2[64];
extern char CommsMacro19String1[64];
extern char CommsMacro19String2[64];
extern char DebugBuf[];
extern char FileSystemDefaultHeightMapFilePath [];
extern char NetworkPassword [32]; //@ Defined in main.cpp
extern char PreferredBrowser[64];
extern char RemoteDnsIpAddress[];
extern char RemoteDnsIpAddressHost[32];
extern char RemoteDnsIpAddressSecondLevelDomain[32];
extern char RemoteDnsIpAddressTopLevelDomain[32];

// external Two-dimensional char arrays:
extern char PlayerIdStrings[10][9];

//external integers:
extern int MyInPortNumber; // Network API default value 51100 (Unsigned).
extern int NetworkTransmitTimerInterval;
extern int PeerInPortNumber; // Network API default value 51100 (Unsigned).


/* Function Prototypes: */

extern void ConvertStringToUpperCase(char *Pointer);
extern void SetNetworkTransmitTimerIntervalByRealm();
void StringToUpperCase(char *StringPointer);


/* Functions and Methods: */

ConfigFile::ConfigFile () {}

ConfigFile::ConfigFile (char *fname)
    {
    char buf2 [STDSIZE];
    bool commentmode = false;
    FILE *in;
    FILE * SourceHeightMap;
    FILE * DestHeightMap;
    size_t SourceCount;
    size_t DestCount;
    unsigned char FileReadBuffer[8192];
    length = 0;
    in = fopen (fname, "rb");

    if (in != NULL)
        {
        length = fread (buf, 1, 32000, in);
        fclose (in);
        }
    else
        {
        sprintf (buf2, "Could not load %s", fname);
        display (buf2, LOG_MOST);
        display ((char *)"\n\nERROR: REQUIRED CONFIGURATION FILE CANNOT BE FOUND. LAC CANNOT CONTINUE.\n", LOG_MOST);
        display ((char *)"   This usually happens the first time LAC is executed. LAC is now attempting to", LOG_MOST);
        display ((char *)"   generate that file for you. Please try LAC again to see if it works better...\n", LOG_MOST);
        display ((char *)"\n\nLAC IS TERMINATING.\n\n", LOG_MOST);
        buf [0] = 0;
        save_config ();
        save_configInterface ();
        //@
        //@ Now attempt to find DefaultHeightMap.LAC file and copy it into the user's ~home/.LAC folder.
        //@
        //@ Note that the DefaultHeightMap.LAC file can be hard to find. We will look for it in each
        //@ of several likely places:
        //@
        //@ First we will try to find it in the /usr/local/bin/LAC area of the filesystem:
        //@
        SourceHeightMap = fopen ("/usr/local/bin/LAC/LacSim/music/DefaultHeightMap.LAC", "rb");
        if (SourceHeightMap != NULL)
           { //@ Get here if we were able to find DefaultHeightMap.LAC file in /usr/local/bin/LAC area of filesystem
           display ((char *)"Succesfully located backup copy of DefaultHeightMap.LAC.", LOG_MOST);
           DefaultHeightMapFileIsMissing = false;
           DestHeightMap = fopen (FileSystemDefaultHeightMapFilePath, "wb");
           if (DestHeightMap != NULL)
              { //@ Get here if we were able to open an empty DefaultHeightMap.LAC file in the user's ~home/.LAC directory
              display ((char *)"Succesfully created blank new DefaultHeightMap.LAC.", LOG_MOST);
              display ((char *)"Try running LAC again now....", LOG_MOST);
              //@ Copy the sourceHeightMap file into the DestHeightMap file:
              do {
                 SourceCount = fread(FileReadBuffer, 1, sizeof FileReadBuffer, SourceHeightMap);
                 if (SourceCount)
                    { //@ Get here if anything was read into FileReadBuffer
                    //@ Copy everything we got from FileReadBuffer into DestHeightMap file
                    DestCount = fwrite(FileReadBuffer, 1, SourceCount, DestHeightMap);
                    }
                 else
                    {
                    DestCount = 0;
                    }
                 } while ((SourceCount > 0) && (SourceCount == DestCount));
              if (DestCount)
                 {
                 display ((char *)"Copied the DefaultHeightMap.LAC file.", LOG_MOST);
                 }
              }
           else
              { //@ Get here if we were unable to open an empty, destination DefaultHeightMap.LAC file in the user's .LAC folder
              display ((char *)"ConfigFile::ConfigFile(): TROUBLE. Unable to write to ~home/.LAC/DefaultHeightMap.LAC file.", LOG_MOST);
              }
           }
        else
           { //@ Get here if we were unable to read backup copy of DefaultHeightMap.LAC from /usr/local/bin/LAC/LacSim/Music directory
           DefaultHeightMapFileIsMissing = true;
           } //@ End logic trying to find DefaultHeightMap.LAC file in /usr/local/bin/LAC area of filesystem.

        if (DefaultHeightMapFileIsMissing)
           { //@ Get here if prior efforts to find DefaultHeightMap.LAC file have failed.
           //@ Try to find DefaultHeightMap.LAC file in current directory.
           SourceHeightMap = fopen ("DefaultHeightMap.LAC", "rb");
           if (SourceHeightMap != NULL)
              { //@ Get here if we were able to read DefaultHeightMap.LAC from current directlry without errors
              display ((char *)"Succesfully located DefaultHeightMap.LAC from current directory.", LOG_MOST);
              display ((char *)"   NOTE THAT LAC DOES NOT LIKE TO RUN FROM THE SAME FOLDER CONTAINING ITS SOURCE CODE.", LOG_MOST);
              display ((char *)"   The preferred installation and execution tactics can be found in our online documentation.", LOG_MOST);
              DefaultHeightMapFileIsMissing = false;
              DestHeightMap = fopen (FileSystemDefaultHeightMapFilePath, "wb");
              if (DestHeightMap != NULL)
                 { //@ Get here if we were able to open an empty DefaultHeightMap.LAC file in the user's ~home/.LAC directory
                 display ((char *)"Succesfully created blank new DefaultHeightMap.LAC.", LOG_MOST);
                 display ((char *)"Try running LAC again now....", LOG_MOST);
                 //@ Copy the sourceHeightMap file into the DestHeightMap file:
                 do {
                    SourceCount = fread(FileReadBuffer, 1, sizeof FileReadBuffer, SourceHeightMap);
                    if (SourceCount)
                       { //@ Get here if anything was read into FileReadBuffer
                       //@ Copy everything we got from FileReadBuffer into DestHeightMap file
                       DestCount = fwrite(FileReadBuffer, 1, SourceCount, DestHeightMap);
                       }
                    else
                       {
                       DestCount = 0;
                       }
                    } while ((SourceCount > 0) && (SourceCount == DestCount));
                 if (DestCount)
                    {
                    display ((char *)"Copied the DefaultHeightMap.LAC file.", LOG_MOST);
                    }
                 }
              else
                 { //@ Get here if we were unable to open an empty, destination DefaultHeightMap.LAC file in the user's .LAC folder
                 display ((char *)"ConfigFile::ConfigFile(): TROUBLE. Unable to write to ~home/.LAC/DefaultHeightMap.LAC file.", LOG_MOST);
                 }
              }
           else
              { //@ Get here if we were unable to read DefaultHeightMap.LAC from current directory
              DefaultHeightMapFileIsMissing = true;
              }
           } //@ End logic trying to find DefaultHeightMap.LAC file in current directory

        if (DefaultHeightMapFileIsMissing)
           { //@ Get here if all prior attempts to find DefaultHeightMap.LAC have failed
           //@ Try to find DefaultHeightMapFile two directories higher up in filesystem:
           SourceHeightMap = fopen ("../../DefaultHeightMap.LAC", "rb");
           if (SourceHeightMap != NULL)
              { //@ Get here if we were able to read DefaultHeightMap.LAC from two directories higher up in filesystem
              display ((char *)"Succesfully located DefaultHeightMap.LAC from two directories higher up in the filesystem.", LOG_MOST);
              DefaultHeightMapFileIsMissing = false;
              DestHeightMap = fopen (FileSystemDefaultHeightMapFilePath, "wb");
              if (DestHeightMap != NULL)
                 { //@ Get here if we were able to open an empty DefaultHeightMap.LAC file in the user's ~home/.LAC directory
                 display ((char *)"Succesfully created blank new DefaultHeightMap.LAC.", LOG_MOST);
                 display ((char *)"Try running LAC again now....", LOG_MOST);
                 //@ Copy the sourceHeightMap file into the DestHeightMap file:
                 do {
                    SourceCount = fread(FileReadBuffer, 1, sizeof FileReadBuffer, SourceHeightMap);
                    if (SourceCount)
                       { //@ Get here if anything was read into FileReadBuffer
                       //@ Copy everything we got from FileReadBuffer into DestHeightMap file
                       DestCount = fwrite(FileReadBuffer, 1, SourceCount, DestHeightMap);
                       }
                    else
                       {
                       DestCount = 0;
                       }
                    } while ((SourceCount > 0) && (SourceCount == DestCount));
                 if (DestCount)
                    {
                    display ((char *)"Copied the DefaultHeightMap.LAC file.", LOG_MOST);
                    }
                 }
              else
                 { //@ Get here if we were unable to open an empty, destination DefaultHeightMap.LAC file in the user's .LAC folder
                 display ((char *)"ConfigFile::ConfigFile(): TROUBLE. Unable to write to ~home/.LAC/DefaultHeightMap.LAC file.", LOG_MOST);
                 }
              }
           else
              { //@ Get here if we were unable to read DefaultHeightMap.LAC from current directory
              DefaultHeightMapFileIsMissing = true;
              }
           } //@ End logic attempting to find DefaultHeightMap.LAC file two levels higher in filesystem
        if (DefaultHeightMapFileIsMissing)
           {
           display ((char *)"Could not locate backup copy of DefaultHeightMap.LAC. LAC will run without that", LOG_MOST);
           display ((char *)"file, but terrain features will be randomly relocated and will not match expected layouts.", LOG_MOST);
           display ((char *)"Airfield locations and altitudes will look odd and out of place.", LOG_MOST);
           display ((char *)"", LOG_MOST);
           display ((char *)"THIS IS BEST FIXED BY RUNNING THE install.sh SCRIPT OR BY MANUALLY COPYING THE", LOG_MOST);
           display ((char *)"DefaultHeightMap.LAC FILE INTO YOUR NEW, HIDDEN, ~/home/.LAC FOLDER.", LOG_MOST);
           }
        }
    for (int i = 0; i < length; i ++)
        {
        if (buf [i] == '#')
            {
            commentmode = true;
            }

        if (buf [i] == '\n')
            {
            commentmode = false;
            }

        if (commentmode)
            {
            buf [i] = ' ';
            }
        else
            {
            buf [i] = tolower (buf [i]);
            }
        }
    } //@ end Configfile::ConfigFile()

char *ConfigFile::skipwhite (char *str)
    {
    while (*str == ' ' || *str == '\t')
        {
        str ++;
        }

    return str;
    } //@ end *ConfigFile::skipwhite()

char *ConfigFile::skipnum (char *str)
    {
    while (*str >= '0' && *str <= '9')
        {
        str ++;
        }

    return str;
    } //@ end *ConfigFile::skipnum()

//@
//@ ConfigFile::skipalphanum()
//@
//@ Advance the input pointer "*str" to
//@ point at the next sequential character
//@ that is NOT between ASCII "0" and "z" and
//@ which is also NOT a dash ('-') character.
//@ Note the special provision for the '-'
//@ character, and that other, similar special
//@ provisions might be useful in the future
//@ so that other special characters like
//@ '.' would not be skipped either.
//@
char *ConfigFile::skipalphanum (char *str)
    {
    while ((*str >= '0' && *str <= 'z') || (*str == '-'))
        {
        str ++;
        }
    return str;
    } //@ end *ConfigFile::skipalphanum()


//@
//@ ConfigFile::getString()
//@
//@ This member function will search the contents of
//@ the character string array named "buf" to see if it
//@ contains a text string matching the string pointed to
//@ by "str", which is the second of two required input
//@ parameters.
//@
//@ The comparison is case-insensitive.
//@
//@ Note that this function is normally used after
//@ "buf" is retrieved from the LacConfig.txt
//@ configuration file.
//@
//@ If a match is found, then the LacConfig.txt file
//@ syntax requires that another word, containing a
//@ configurable variable value, ought to follow some
//@ whitespace within "buf". Accordingly, the textual
//@ value of that variable is retrieved from "buf" and
//@ stored at the location pointed to by the first
//@ input parameter, referenced within the function as
//@ "dest".
char *ConfigFile::getString (char *dest, char *str)
    {
    //@ Local variables:
    char *strf, *stre;
    char cmpstr [256];
    int i;

    if (strlen (str) >= 256)
        { //@ Get here if the target string is too long.
        return NULL;
        }
    //@ Now make a handy copy of the target string in "compstr":
    strncpy (cmpstr, str, 256);
    if (buf [0] == 0)
        { //@ Get here if we have no text to search.
        return NULL;
        }
    //@ Convert every character in compstr to lower case
    for (i = 0; i < (int) strlen (cmpstr); i ++)
        {
        cmpstr [i] = tolower (cmpstr [i]);
        }
    //@ Search for a match with "compstr" within buf:
    strf = strstr (buf, cmpstr);
    if (strf == NULL)
        { //@ Get here if no match is found.
        return NULL;
        }
    //@
    //@ Get here if a match has been found.
    //@
    //@ strf now points at the beginning of the matching substring.
    //@ Now we need to skip forward beyond any whitespace or
    //@ special characters within "buf" until we find the next
    //@ alphanumeric string, which represents data that we
    //@ want to get.
    strf += strlen (cmpstr); //@ Point strf at the end of the matching substring.
    //@ Advance strf to point at the next printable character within buf.
    strf = skipwhite (strf);

    if (*strf == 0)
        {  //@ Get here if we've progressed to the end of buf.
        return NULL;
        }
    //@ Get here if we haven't progressed to the end of buf.
    strf ++; //@ Advance to or toward the next word in buf
    if (*strf == 0)
        { //@ Get here if we've confirmed that we're really done.
        return NULL;
        }
    //@ Get here if there may still be more words in buf
    strf = skipwhite (strf); //@ skip spaces in buf
    if (*strf == 0)
        { //@ Get here if we run into a null character while seeking the next word.
        return NULL;
        }
    //@
    //@ Get here if we've found a non-white character in buf after
    //@ the search match. This should be the text we're really after.
    //@ Now update "stre" so that it will point at the next character
    //@ in "buf" that is NOT a digit or a letter.
    stre = skipalphanum (strf); //@ Skip forward to to next nonalphanumeric character
    //@
    //@ Get here when strf points at the beginning of a string of
    //@ text representing a desired configuration value and stre points
    //@ at the end of that string.
    if (stre - strf >= 256)
        { //@ Get here if the next nonalphanumeric character is far removed
        return NULL; //@ In this case, we're done.
        }
    if (*strf == 0)
        { //@ Get here if the vale is blank
        return NULL; //@ In this case, we're done
        }
    //@
    //@ Get here when *strf points at the first valid alphanumeric character
    //@ in "buf" after the matching target text. This should be the name of a
    //@ configuration variable that we want to preserve in the string
    //@ addressed by the "*dest" input parameter.
    //@
    //@ Build "dest" string with a copy of the matching alphanumeric text:
    for (i = 0; i < (int) (stre - strf); i ++)
        {
        dest [i] = *(strf+i);
        }
    dest [i] = 0; //@ Null terminate "dest" string.
    return dest;
    } //@ end *Configfile::getstring()

int ConfigFile::getValue (char *str)
    {
    char res [256];
    getString (res, str);

    if (res == NULL)
        {
        return -1;
        }

    return atoi (res);
    } //@ end ConfigFile::getValue()

int ConfigFile::openOutput (char *fname)
    {
    out = fopen (fname, "wb");

    if (out == NULL)
        {
        return 0;
        }
    return 1;
    } //@ end ConfigFile::openOutput()

int ConfigFile::write (char *str1, int n)
    {
    char str [256];

    if (strlen (str1) + 8 > 256)
        { // Never allow str1 to get too long to fit.
        return 0;
        }
    // Compiler warning about excessive length of str1 is harmless here.
    sprintf (str, "%s = %d\n", str1, n);
    fwrite (str, 1, strlen (str), out);
    return 1;
    } //@ end ConfigFile::write(char *str1, int n)

int ConfigFile::write (char *str1, char c)
    {
    char str [256];

    if (c <= 32 || c >= 97)
        {
        write (str1, (int) c);
        return 1;
        }
    if (strlen (str1) + 8 > 256)
        {
        return 0;
        }
    sprintf (str, "%s = %c\n", str1, c);
    fwrite (str, 1, strlen (str), out);
    return 1;
    }  //@ end ConfigFile::write (char *str1, char c)

void ConfigFile::writeText (char *str)
    {
    fwrite (str, 1, strlen (str), out);
    fwrite ("\n", 1, 1, out);
    } //@ end ConfigFile::writeText ()

void ConfigFile::close ()
    {
    fclose (out);
    } //@ end ConfigFile::close()



void save_config ()
    {
    char buf [STDSIZE];
    ConfigFile *cf = new ConfigFile ();
    char *confname = dirs->getSaves ((char *)"LacConfig.txt");
    sprintf (buf, "Saving %s ", confname);
    display (buf, LOG_MOST);
    int ret1 = cf->openOutput (confname);

    if (ret1 == 0)
        {
        display ((char *)"Could not save configuration", LOG_ERROR);
        fflush (stderr);
        return;
        }
    cf->writeText ((char *)"# This is the configuration file for LINUX AIR COMBAT.\n\n");
    cf->writeText ((char *)"# This file should be named LacConfig.txt and it should be stored");
    cf->writeText ((char *)"# in a hidden folder named .LAC beneath your home folder.\n");
    cf->writeText ((char *)"# For example, if your LINUX username is fred and your home");
    cf->writeText ((char *)"# folder is at /home/fred, then this file should be found at:\n");
    cf->writeText ((char *)"# /home/fred/.LAC/LacConfig.txt\n");
    cf->writeText ((char *)"# This file contains two different kinds of text. Firstly, notice");
    cf->writeText ((char *)"# that many lines (like this one) commence with a pound sign. Any");
    cf->writeText ((char *)"# line that commences with a pound sign is ignored by LINUX AIR COMBAT.");
    cf->writeText ((char *)"# All lines of that type are known as Comment Lines.\n");
    cf->writeText ((char *)"# Comment lines are displayed for your convenience in understanding the");
    cf->writeText ((char *)"# purpose of the OTHER lines, which do NOT commence with a pound sign.\n");
    cf->writeText ((char *)"# Secondly, other lines all contain configuration details such as the name");
    cf->writeText ((char *)"# of a configurable item, followed on the same line or on the next line");
    cf->writeText ((char *)"# with an associated number or text value (usually separated by an = sign)");
    cf->writeText ((char *)"# that LINUX AIR COMBAT needs to know about in order to function well on");
    cf->writeText ((char *)"# your computer, using your display and your controls, in your network.\n");
    cf->writeText ((char *)"# All lines of that type are known as Configuration Lines.\n");
    cf->writeText ((char *)"# First we will specify the resolution of the LAC display window in two");
    cf->writeText ((char *)"# Configuration Lines below. The first of these two lines will specify the");
    cf->writeText ((char *)"# width of LAC's display in pixels. The second of these two lines will specify");
    cf->writeText ((char *)"# the height of LAC's display in pixels. If you have already tried running");
    cf->writeText ((char *)"# LINUX AIR COMBAT at least once, then it has already tried to fill in those");
    cf->writeText ((char *)"# lines for you with its best guess, but you can use any simple text editor");
    cf->writeText ((char *)"# to change the values, and sometimes you can make things look a lot better");
    cf->writeText ((char *)"# by specifying values that exactly match the maximum display resolution of");
    cf->writeText ((char *)"# your own display harware, because sometimes the automated guessing isn't");
    cf->writeText ((char *)"# perfect, especially if you have a high resolution display. Here are some");
    cf->writeText ((char *)"# very popular video monitor width x height values for fullscreen mode:");
    cf->writeText ((char *)"#  640x480, 800x600, 1024x768, 1152x864, 1280x768, 1280x960, 1280x1024, 1920x1080\n");
    cf->writeText ((char *)"# Accordingly, just below this block of Comment Lines you will find two");
    cf->writeText ((char *)"# lines that DON'T commence with pound signs, and that you can use to configure");
    cf->writeText ((char *)"# LINUX AIR COMBAT for optimal use of your display. For example, if you have a");
    cf->writeText ((char *)"# modern, powerful, gaming-class computer with a High Definition display");
    cf->writeText ((char *)"# and native resolution that's 1920 pixels wide and 1080 pixels high, then");
    cf->writeText ((char *)"# LINUX AIR COMBAT will look its very best if those lines look like this,");
    cf->writeText ((char *)"# (without the # sign):");
    cf->writeText ((char *)"# width = 1920");
    cf->writeText ((char *)"# height = 1080\n");
    cf->write     ((char *)" width", wantwidth);
    cf->write     ((char *)" height", wantheight);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Now we specify color depth, designated bpp or bits per pixel. Possible values");
    cf->writeText ((char *)"# are 8, 16, 24, or 32. If you are unsure, choose 32:\n");
    cf->write     ((char *)" bpp", bpp);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# LINUX AIR COMBAT can run in full-screen mode or in a rectangular window that won't");
    cf->writeText ((char *)"# completely fill your display. Many people prefer full-screen mode, but sometimes");
    cf->writeText ((char *)"# this may be incompatible with other work you need to do or it may not perform");
    cf->writeText ((char *)"# well on your hardware. Furthermore, if you are using the recommended MUMBLE voice");
    cf->writeText ((char *)"# communication system to speak with other LAC players, you will find some advantages");
    cf->writeText ((char *)"# to configuring a display window that is slightly smaller than full-screen. You can");
    cf->writeText ((char *)"# configure LINUX AIR COMBAT for full-screen mode by setting the following value to");
    cf->writeText ((char *)"# 1. If you set it to 0 you will get a window sized as specified by the width and");
    cf->writeText ((char *)"# height configuration from above, which (in that case) should always be less than");
    cf->writeText ((char *)"# your full-screen resolution. Configure either 0 or 1 here:\n");
    cf->write     ((char *)" fullscreen", wantfullscreen);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# LINUX AIR COMBAT can be configured to run at any of 6 different levels of video");
    cf->writeText ((char *)"# detail, ranging from 0 for the simplest graphics up to 5 for the most complex.");
    cf->writeText ((char *)"# A modern, powerful gaming computer with hardware-accelerated graphics may");
    cf->writeText ((char *)"# be able to deliver smooth performance at level 5, but a very old, less powerful one");
    cf->writeText ((char *)"# might best be configured for Level 0 in order to achieve smooth, stable flight.");
    cf->writeText ((char *)"# Furthermore, we have found that 32-bit LINUX systems tend to need less RAM and to");
    cf->writeText ((char *)"# provide more stable graphics libraries than 64-bit LINUX systems at this time.");
    cf->writeText ((char *)"# Accordingly, when using higher levels of visual detail on a 64-bit LINUX system,");
    cf->writeText ((char *)"# you may see odd visual anomalies (especially on systems with little RAM) that");
    cf->writeText ((char *)"# do not trouble users of 32-bit LINUX systems. If this happens to you, consider");
    cf->writeText ((char *)"# setting the following value at a low level (0, 1, or 2) so your system will begin");
    cf->writeText ((char *)"# each session without those display anomalies. We have found that (on most 64-bit");
    cf->writeText ((char *)"# systems) once a mission has started in this way, the graphic detail can then be");
    cf->writeText ((char *)"# increased (using the in-game setup menus while in the missions) without triggering");
    cf->writeText ((char *)"# these anomalies.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Choose a number between 0 and 5:");
    cf->writeText ((char *)"");
    cf->write     ((char *)" quality", quality);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# The next five Configuration Lines can help you further optimize the visual quality");
    cf->writeText ((char *)"# of LINUX AIR COMBAT on your hardware. Experimenting with these may be worthwhile:");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Fog distance miles (lower values may help slower computers perform better): 20 to 200 (default=130)");
    cf->write     ((char *)" view", (int) view);
    cf->writeText ((char *)"# Dithering: 0=off, 1=on (may help make displayed graphics look better)");
    cf->write     ((char *)" dithering", dithering);
    cf->writeText ((char *)"# Antialiasing: 0=off, 1=on (may help displayed text look better)");
    cf->write     ((char *)" antialiasing", antialiasing);
    cf->writeText ((char *)"# Special effects: 0=off, 1=on (may help water surfaces, reflections, etc. look better,");
    cf->writeText ((char *)"# and may help avoid visual anomalies in 64-bit LINUX systems.)");
    cf->write     ((char *)" specialeffects", specialeffects);
    cf->writeText ((char *)"# Dynamic lighting: 0=off, 1=on (may help explosions look better)");
    cf->write     ((char *)" dynamiclighting", dynamiclighting);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Adjust the next two Configuration Lines according to your preference for the volume level of sound effects");
    cf->writeText ((char *)"# and music/narration within missions. (100 = full volume, 0 = silent.)");
    cf->writeText ((char *)"");
    cf->write     ((char *)" sound", (int) volumesound);
    cf->write     ((char *)" music", (int) volumemusic);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# If you have a joystick, you will want to use it as your primary control when flying aircraft within");
    cf->writeText ((char *)"# LINUX AIR COMBAT. To do that, you will enter 2 on the next Configuration Line. However, if you");
    cf->writeText ((char *)"# don't have a joystick you can try using a mouse pointer instead, by entering 1 below:");
    cf->writeText ((char *)"");
    cf->write     ((char *)" controls", controls);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Difficulty level (Realism): 2, 3, or 4. Higher numbers = greater realism.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" difficulty", difficulty);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Brightness: -50..50 per cent (default=0)");
    cf->writeText ((char *)"");
    cf->write     ((char *)" brightness", brightness);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Simulator Precision: 1 = SIMULATOR. No other levels are now supported.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" physics", physics);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# MenuHighlighting.");
    cf->writeText ((char *)"# Some display adapters cause LAC's menus to suffer very clumsy delays unless");
    cf->writeText ((char *)"# menu button highlighting is disabled. By default, LAC disables menu highlighting");
    cf->writeText ((char *)"# to help those people out. You can ENABLE prettier menu button highlighting by");
    cf->writeText ((char *)"# changing the following line from 0 to 1.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" MenuHighlighting", (int) MenuHighlighting);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# If you are going to use LINUX AIR COMBAT on a network, you must configure the IP address");
    cf->writeText ((char *)"# of a Linux Air Combat Server or of one other computer also using LINUX AIR COMBAT. To do");
    cf->writeText ((char *)"# this using a numeric IP address like 192.34.59.172, you must enter four numbers into the");
    cf->writeText ((char *)"# next four Configuration Lines. For Example, if you want your computer to connect with");
    cf->writeText ((char *)"# another local LAC user for 2-player Head to Head activities or to another LAC server that");
    cf->writeText ((char *)"# is on your local LAN using IP address 192.168.1.2, you would enter 192 on the first of the");
    cf->writeText ((char *)"# next four lines, after ServerIpByte1of4 =.  Then you would enter 168 on the second of ");
    cf->writeText ((char *)"# those lines, 1 on the third line, and 2 at the end of the fourth line, after it says");
    cf->writeText ((char *)"# ServerIpByte4of4.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" ServerIpByte1of4", ServerIpByte1of4 );
    cf->write     ((char *)" ServerIpByte2of4", ServerIpByte2of4 );
    cf->write     ((char *)" ServerIpByte3of4", ServerIpByte3of4 );
    cf->write     ((char *)" ServerIpByte4of4", ServerIpByte4of4 );
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# You can use the four lines above to specify any numeric IP4 address, referencing any");
    cf->writeText ((char *)"# computer on the worldwide Internet. Since 2020, LAC's server has normally been hosted at IP");
    cf->writeText ((char *)"# address 192.34.59.172, so you could use those values. However, because that numeric IP");
    cf->writeText ((char *)"# addresses may change someday, you may need to change it sometime in the future.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Note that the monthly cost of hosting the LAC Server at LinuxAirCombat.com is paid by");
    cf->writeText ((char *)"# the good people at AskMisterWizard.com and is derived from advertising revenue resulting");
    cf->writeText ((char *)"# from traffic to their web site. If they ever decide to cease this funding, the LAC server");
    cf->writeText ((char *)"# may disappear. In that case, you will always be able to enter the numeric IP address of");
    cf->writeText ((char *)"# some other player above and enjoy LAC's two-player Head-To-Head mode with him or her.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Of course, because LAC's source code is published, it is also possible that somebody else");
    cf->writeText ((char *)"# may start hosting a LAC server through some other IP address. In that case, you could use");
    cf->writeText ((char *)"# that LAC server by entering its numeric IP address into the four configuration lines");
    cf->writeText ((char *)"# above.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Because we no longer support DNS references to a server, you should enter void in each of");
    cf->writeText ((char *)"# the following three fields:");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# First of 3 sections of network peer DNS name (LEAVE SET TO void) :");
    cf->writeText ((char *)" RemoteDnsIpAddressHost");
    cf->writeText ((char *)"void");
    cf->writeText ((char *)"# Second of 3 sections of network peer DNS name (LEAVE SET TO void) :");
    cf->writeText ((char *)" RemoteDnsIpAddressSecondLevelDomain");
    cf->writeText ((char *)"void");
    cf->writeText ((char *)"# Third of 3 sections of network peer DNS name (LEAVE SET TO void) :");
    cf->writeText ((char *)" RemoteDnsIpAddressTopLevelDomain");
    cf->writeText ((char *)"void");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# If you are going to use LINUX AIR COMBAT on a network, you must also configure it for");
    cf->writeText ((char *)"# an available UDP Port (both for sending to a corresponding UDP port on the addressed");
    cf->writeText ((char *)"# remote peer computer and for listening for incoming UDP messages on your own computer).");
    cf->writeText ((char *)"# As a general rule, you can just leave this at the default value of 51100 in both of");
    cf->writeText ((char *)"# the following Configuration Lines:");
    cf->writeText ((char *)"");
    cf->write     ((char *)" PeerInPortNumber", PeerInPortNumber);
    cf->write     ((char *)" MyInPortNumber", MyInPortNumber);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# The following field is used to assert your preferred, default identity in Multiplayer");
    cf->writeText ((char *)"# missions. Within each mission, every player must have a unique number. LAC will try to");
    cf->writeText ((char *)"# use the number you specify here, but if somebody else is already using that number in a");
    cf->writeText ((char *)"# network mission, LAC will choose a different number for you, so the number you choose");
    cf->writeText ((char *)"# doesn't matter very much unless you arrange private missions with closed membership.");
    cf->writeText ((char *)"# Generally, we recommend starting with this value at 0 and letting LAC choose a new");
    cf->writeText ((char *)"# value for you, renegotiating among other players when necessary. Note that today's");
    cf->writeText ((char *)"# missions all demand a value between 1 and 10. Odd numbers put you on the RED team.");
    cf->writeText ((char *)"# Even numbers put you on the BLUE team.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" MyNetworkId", MyNetworkId);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# All network players wishing to see one another within any online mission are now");
    cf->writeText ((char *)"# required to configure the same NetworkPassword in the Configuration Line below.");
    cf->writeText ((char *)"# If all other network configuration details are properly set up but you cannot see");
    cf->writeText ((char *)"# your network opponent or opponents, you might want to review this setting to confirm");
    cf->writeText ((char *)"# that it matches precisely for all players:");
    cf->writeText ((char *)"");
    cf->writeText ((char *)" NetworkPassword");
    cf->writeText (&NetworkPassword[0]);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Network transmit timer interval in milliseconds (between 80 and 300).");
    cf->writeText ((char *)"# Adjust this as necessary for the smoothest flight on your network. If all computers");
    cf->writeText ((char *)"# are on the same high-speed LAN then values of 80 to 100 work well.  Across the");
    cf->writeText ((char *)"# worldwide Internet, values between 100 and 200 may be better. All players who");
    cf->writeText ((char *)"# wish to interact with one another within the same Realm and mission should use");
    cf->writeText ((char *)"# identical values for NetworkTransmitTimerInterval. The default value is 100.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" NetworkTransmitTimerInterval", NetworkTransmitTimerInterval );
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# NetworkMode. (Although LAC's documentation consistently refers to this variable");
    cf->writeText ((char *)"# by that name for historic reasons, perhaps it would be better described as");
    cf->writeText ((char *)"# CompatibilityMode). LAC uses the NetworkMode variable to customize several diverse");
    cf->writeText ((char *)"# aspects of its operation. You can edit the numeric value of NetworkMode to");
    cf->writeText ((char *)"# force LAC into different behavior according to your environment. This is a");
    cf->writeText ((char *)"# 16-bit unsigned variable, but we don't use all of the bits.  Each of the bits that");
    cf->writeText ((char *)"# we use enables or disables a distinct option, using the well-known BIT CODING");
    cf->writeText ((char *)"# technique.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Among the configurable options affected by the numeric value of Networkmode,");
    cf->writeText ((char *)"# the first is selection between two distinct types of network connection modes.");
    cf->writeText ((char *)"# The simplest of these is known as PeerToPeer mode. In PeerToPeer mode, pairs");
    cf->writeText ((char *)"# of players connect with one another directly, with no need for a network server.");
    cf->writeText ((char *)"# PeerToPeer mode is limited to two-player missions.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# The other mode is known as ClientServer mode. In ClientServer mode, all players");
    cf->writeText ((char *)"# must connect with a remote LAC Server, and several players can participate in");
    cf->writeText ((char *)"# any multiplayer mission. The number of players in each mission is limited only");
    cf->writeText ((char *)"# by the design of the mission itself and the quality of the network connections");
    cf->writeText ((char *)"# in use. We use the least significant bit of NetworkMode to make this determination.");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 1 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# We use the second least significant bit of NetworkMode to tell LAC how to handle");
    cf->writeText ((char *)"# Mumble commands. Old versions of Mumble (prior to V1.3.0), which cannot handle");
    cf->writeText ((char *)"# newer Mumble commands, are indicated by setting that bit to 0. If you are using");
    cf->writeText ((char *)"# Mumble V1.3.0 or later like most people nowadays, set that bit to 1.");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 2 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to command LAC to avoid all automated use of");
    cf->writeText ((char *)"# Mumble. This will help anybody who cannot have Mumble on their LAC computer, or");
    cf->writeText ((char *)"# if LAC's attempts to manage Mumble misbehave on their LAC computer. (They can");
    cf->writeText ((char *)"# always control Mumble outside of LAC, or they can use a copy of Mumble on their");
    cf->writeText ((char *)"# smartphone or some other computer.) Sometimes we refer to that bit as the 4 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to command LAC to avoid all automated use of");
    cf->writeText ((char *)"# The VLC media player. This will help anybody who cannot use VLC for some reason.");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 8 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to command LAC to avoid all automated use of");
    cf->writeText ((char *)"# The espeak text-to-speech utility. This will help anybody who cannot use espeak.");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 16 bit. When this bit is set, LAC generates");
    cf->writeText ((char *)"# audio messages from its own set of prerecorded audio snippets instead of invoking");
    cf->writeText ((char *)"# espeak. The default leaves this bit set, so espeak is not needed. However, LAC's");
    cf->writeText ((char *)"# missions benefit from extra messages if espeak is installed and if this bit is");
    cf->writeText ((char *)"# NOT set.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to command LAC to switch its handling of analog");
    cf->writeText ((char *)"# throttle controls. Set this bit to 0 if you are using a joystick with a conventional");
    cf->writeText ((char *)"# throttle handle that remains in whatever throttle position you choose. On the other");
    cf->writeText ((char *)"# hand, if your throttle handle is spring-loaded and returns to its center position");
    cf->writeText ((char *)"# when you release it, set this bit to 1.");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 32 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to configure LAC for alternate interpretation of");
    cf->writeText ((char *)"# the keyboard layout. Set this bit to 0 if you are using a keyboard with a conventional");
    cf->writeText ((char *)"# layout. Conversely, if your keyboard lacks the standard rectangular cluster of six");
    cf->writeText ((char *)"# Zoom keys (Insert/Delete, Home/End, and PageUp/PageDown), set this bit to 1. In that");
    cf->writeText ((char *)"# case, extra keys on your numeric keypad can be used for view and radar zoom instead.");
    cf->writeText ((char *)"# When this option is active, the extra keys and functions are hard-coded. They are:");
    cf->writeText ((char *)"# FOV Zoom In:            NumDel");
    cf->writeText ((char *)"# FOV Zoom Out:           NumIns");
    cf->writeText ((char *)"# RADAR Zoom In:          Num+");
    cf->writeText ((char *)"# RADAR Zoom Out:         Num-");
    cf->writeText ((char *)"# Query Forward Observer: NumEnter");
    cf->writeText ((char *)"# Map Zoom Cycle:         z");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 64 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to configure LAC use on computers with small");
    cf->writeText ((char *)"# displays where it may be difficult to see details. In those situations, LAC can be");
    cf->writeText ((char *)"# configured to use more vivid colors and larger icons for use on the RADAR display,");
    cf->writeText ((char *)"# when it draws the targeting reticle, and in other situations where higher contrast");
    cf->writeText ((char *)"# or a brighter image might be helpful. Set this bit if you need improved visibility");
    cf->writeText ((char *)"# due to poor eyesight, small display, poor room lighting, etc. Sometimes we refer to");
    cf->writeText ((char *)"# that bit as the 128 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to configure LAC to supress some special-purpose");
    cf->writeText ((char *)"# protection over segmentation errors. Experience has shown that a few LINUX distro/");
    cf->writeText ((char *)"# hardware architecture combinations need this extra protection (SteamDeck users will");
    cf->writeText ((char *)"# probably need this). Other systems may be better behaved without it. Set this bit if");
    cf->writeText ((char *)"# you want to supress this extra protection. Most people do NOT need it.");
    cf->writeText ((char *)"# Sometimes we refer to that bit as the 256 bit.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to configure LAC to supress the frame-rate");
    cf->writeText ((char *)"# limiter that is needed by very fast computers. When this limiter is active, LAC's");
    cf->writeText ((char *)"# frame rate is automatically limited to approximately 60 FPS. Very fast computers");
    cf->writeText ((char *)"# really NEED this limiting to prevent wierd results as a consequence of timer");
    cf->writeText ((char *)"# overflows. Other users may enjoy smoother flight and higher frame rates if they");
    cf->writeText ((char *)"# disable this frame-rate limiter. It is normally active. Sometimes we refer to this");
    cf->writeText ((char *)"# bit as the 512 bit. Set this bit to supress the frame rate limiter. (Note that ");
    cf->writeText ((char *)"# there may be other hardware factors that limit your frame rate to 60FPS anyway.)");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# We set the next bit of NetworkMode to configure LAC to control the visual");
    cf->writeText ((char *)"# representation of the cockpit instruments. We sometimes refer to that bit as the");
    cf->writeText ((char *)"# 1024 bit. When it is set, cockpit instruments are drawn in greater detail, with");
    cf->writeText ((char *)"# a circular base and moving pointers as one might expect when looking into the");
    cf->writeText ((char *)"# cockpit of a WW2 aircraft. This, of course, will diminish the maximum framerate");
    cf->writeText ((char *)"# that can be expected from older or inexpensive computers. When that bit is NOT set,");
    cf->writeText ((char *)"# cockpit instruments are rendered as text-based, digital instruments like those");
    cf->writeText ((char *)"# that are seen in a more modern aircraft. (This can result in improved framerates.)");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Accordingly, set NetworkMode as follows:");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# Start your calculation of NetworkMode with a value of 0.");
    cf->writeText ((char *)"# If you are using ClientServer mode instead of Peer-to-Peer mode, add 1.");
    cf->writeText ((char *)"# To inform LAC that you are using a newer version of Mumble, add 2.");
    cf->writeText ((char *)"# To command LAC to completely ignore any use of Mumble, add 4.");
    cf->writeText ((char *)"# To command LAC to completely ignore any use of the VLC media player, add 8.");
    cf->writeText ((char *)"# To command LAC to create audio messages without the espeak text-to-speech app, add 16.");
    cf->writeText ((char *)"# To inform LAC that your analog joystick has spring-loaded return-to-center, add 32.");
    cf->writeText ((char *)"# To configure an alternative keyboard using additional numeric keypad buttons, add 64.");
    cf->writeText ((char *)"# To configure for enhanced display handling (bigger, brighter icons, etc., add 128.");
    cf->writeText ((char *)"# To configure for supression of extra/optional segmentation fault protection, add 256.");
    cf->writeText ((char *)"# To configure for supression of the frame-rate limiter, add 512.");
    cf->writeText ((char *)"# To render more detailed cockpit instruments like a real WW2 aircraft, add 1024.");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# Most beginners with modern analog joysticks and who want to activate all of LAC's");
    cf->writeText ((char *)"# important options  and detailed cockpit instruments will just want to set NetworkMode");
    cf->writeText ((char *)"# to our default value of 1107.");
    cf->writeText ((char *)"");
    cf->write     ((char *)" NetworkMode", NetworkMode);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# Realm. As Linux Air Combat becomes more popular, users within the community will");
    cf->writeText ((char *)"# be able to divide into different Realms. In the future, this will help LAC");
    cf->writeText ((char *)"# servers to manage network traffic by ensuring that players participating in a");
    cf->writeText ((char *)"# different Realm won't be clogging your Internet connection with their packets.");
    cf->writeText ((char *)"# For now, everybody should just leave Realm set to 0 so we can all interact with");
    cf->writeText ((char *)"# each other.");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"");
    cf->write     ((char *)" Realm", Realm);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# CommunityHandle. This is your online name among the LAC community. When other");
    cf->writeText ((char *)"# online players use their RADAR target select commands to keep track of you,");
    cf->writeText ((char *)"# they will see the name you issue to yourself here. Choose a name that will");
    cf->writeText ((char *)"# represent you. It will also help you claim your guncamera film files from");
    cf->writeText ((char *)"# the LAC Server. The name you enter here will also be used as your Mumble");
    cf->writeText ((char *)"# Username, where the LAC community will also see it. You can enter up to 15");
    cf->writeText ((char *)"# characters, but only the first 8 characters are ever seen by others. Use the");
    cf->writeText ((char *)"# remaining characters to ensure that the entire name is unique just to you.");
    cf->writeText ((char *)"# Your CommunityHandle must be a single word (no blank spaces). Users have");
    cf->writeText ((char *)"# sometimes found it handy to use a single dash character to connect distinct");
    cf->writeText ((char *)"# words they want to have in their CommunityHandle.");
    cf->writeText ((char *)"");
    cf->writeText ((char *)" CommunityHandle");
    cf->writeText (&CommunityHandle[0]);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# DefaultAircraft. All missions will place the player in this aircraft by default.");
    cf->writeText ((char *)"# Choose your preferred aircraft by entering the three-digit number from the");
    cf->writeText ((char *)"# following list.");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# Acceptable values at this time are:");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# Whimsical      jet   Hawk:            201");
    cf->writeText ((char *)"# Fiat           G55   Centauro:        202");
    cf->writeText ((char *)"# Messerschmidt  ME109 Bf109            203");
    cf->writeText ((char *)"# Curtis         P40   Warhawk          204");
    cf->writeText ((char *)"# Hawker               Hurricane        205");
    cf->writeText ((char *)"# Nakajima       KI43  Oscar            206");
    cf->writeText ((char *)"# Supermarine:         Spitfire         207");
    cf->writeText ((char *)"# Polykarpov     I-16  Horsefly:        208");
    cf->writeText ((char *)"# Junkers        JU87  Stuka:           209");
    cf->writeText ((char *)"# Mitsubishi     A6M2   Zero:           210");
    cf->writeText ((char *)"# Chance Vought  F4U   Corsair:         211");
    cf->writeText ((char *)"# Grumman        F6F   Hellcat:         212");
    cf->writeText ((char *)"# Lockheed       P38   Lightning:       213");
    cf->writeText ((char *)"# Republic       P47   Thunderbolt:     214");
    cf->writeText ((char *)"# North American P51   Mustang:         215");
    cf->writeText ((char *)"# Boeing         B17   Flying Fortress: 216");
    cf->writeText ((char *)"# Focke-Wulf     FW190 Butcherbird:     217");
    cf->writeText ((char *)"# Yakolev              YAK9:            218");
    cf->writeText ((char *)"# Nakajima       N1K1  Shiden:          219");
    cf->writeText ((char *)"# Consolidated   B24   Liberator:       220");
    cf->writeText ((char *)"# Bell           P39   Airacobra:       221");
    cf->writeText ((char *)"# Mitsubishi     G4M   Betty:           222");
    cf->writeText ((char *)"# North American B25   Mitchell:        223");
    cf->writeText ((char *)"# Martin         B26   Marauder:        224");
    cf->writeText ((char *)"# Grumman        F4F   Wildcat:         225");
    cf->writeText ((char *)"# Lavochkin      LA5   Fantail:         226");
    cf->writeText ((char *)"# Lavochkin      LA7   Fin:             227");
    cf->writeText ((char *)"# Ilyushin       IL2   Sturmovik:       228");
    cf->writeText ((char *)"# Machi          C.202 Folgore:         229");
    cf->writeText ((char *)"# Avro                 Lancaster:       230");
    cf->writeText ((char *)"# De Haviland    DH.98 MosquitoB:       231");
    cf->writeText ((char *)"# Hawker               Typhoon:         232");
    cf->writeText ((char *)"# Yakovlev             Yak1:            233");
    cf->writeText ((char *)"# Boeing         B29   Superfortress:   234");
    cf->writeText ((char *)"# Dewoitine            D.320:           235");
    cf->writeText ((char *)"# Curtiss        SB2C  Helldiver:       236");
    cf->writeText ((char *)"# Grumman        TBF   Avenger:         237");
    cf->writeText ((char *)"# Messerschmidt  ME163 Komet:           238");
    cf->writeText ((char *)"# Hawker               Tempest:         239");
    cf->writeText ((char *)"# Aichi          D3A   Val:             240");
    cf->writeText ((char *)"# Nakajima       B5N   Kate:            241");
    cf->writeText ((char *)"# Douglas        SBD5  Dauntless:       242");
    cf->writeText ((char *)"# Messerschmidt  ME110 Zerstorer:       243");
    cf->writeText ((char *)"# Dornier        DO17:                  244");
    cf->writeText ((char *)"# Heinkel        HE111:                 245");
    cf->writeText ((char *)"# Junkers        JU88:                  246");
    cf->writeText ((char *)"# Nakajima       KI84  Hayate:          247");
    cf->writeText ((char *)"# Kawasaki       KI61  Hien:            248");
    cf->writeText ((char *)"# Generic        Fighter Generic01:     249");
    cf->writeText ((char *)"# Mitsubishi     A6M5  Zero:            250");
    cf->writeText ((char *)"# Supermarine    MK5   Spitfire:        251");
    cf->writeText ((char *)"# North American P51B  Mustang:         252");
    cf->writeText ((char *)"# Republic       P47B  Thunderbolt:     253");
    cf->writeText ((char *)"# Messerschmidt  ME109F:                254");
    cf->writeText ((char *)"# Lockheed       P38F  Lightning:       255");
    cf->writeText ((char *)"");
    cf->write     ((char *)" DefaultAircraft", DefaultAircraft);
    cf->writeText ((char *)"");
    cf->writeText ((char *)"");
    cf->writeText ((char *)"# The following 19 items define text labels to be displayed on your cockpit console");
    cf->writeText ((char *)"# when you press any of the 19 keyboard keys defined in your LacControls.txt file");
    cf->writeText ((char *)"# named key_CommsMacro01 through key_CommsMacro19. By default, their values are set up");
    cf->writeText ((char *)"# to integrate the recommended, free, open-source VOIP application named Mumble into");
    cf->writeText ((char *)"# LAC. Each of these is an upper-case text label that is associated with a keyboard");
    cf->writeText ((char *)"# key, and which is displayed on your cockpit when you press the corresponding key.");
    cf->writeText ((char *)"# Think of these labels as little reminders to tell you exactly what you intend for");
    cf->writeText ((char *)"# some external, co-resident program (not LAC) to accomplish whenever you use the");
    cf->writeText ((char *)"# corresponding keyboard key. You can edit the corresponding entries in your");
    cf->writeText ((char *)"# LacControls.txt file and create a corresponding set of Mumble shortcuts so that when");
    cf->writeText ((char *)"# your Mumble application is connected with our Mumble server at LacServer2.LinuxAirCombat.com, it");
    cf->writeText ((char *)"# will instantly perform the communication function described in each of the following");
    cf->writeText ((char *)"# 19 phrases. That way, whenever you use those keys with Mumble, LAC can confirm what");
    cf->writeText ((char *)"# Mumble will do by displaying the corresponding phrase on your cockpit panel. (Until");
    cf->writeText ((char *)"# you install and configure Mumble as described, it will be cumbersome to communicate with");
    cf->writeText ((char *)"# other LAC users and these 19 items will be of no use to you.)");
    cf->writeText ((char *)"# Because of the way LAC uses these text labels to predict the way your copy of Mumble");
    cf->writeText ((char *)"# will respond when you press the corresponding keyboard keys, you probably don't want");
    cf->writeText ((char *)"# to change any of these items. If you leave them alone, LAC knows that (at least in");
    cf->writeText ((char *)"# the future) you intend to use them with our Mumble server for easy voice comms, and");
    cf->writeText ((char *)"# LAC enables some extra cockpit display functions in that case. If you change any of");
    cf->writeText ((char *)"# these labels, LAC will skip some of that extra functionality, but you could use the");
    cf->writeText ((char *)"# corresponding key with some other external program like TeamSpeak, Ventrillo, etc.");
    cf->writeText ((char *)"# with diminished cockpit integration.");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# When editing these 19 items, avoid whitespace and avoid punctuation. Separate distinct");
    cf->writeText ((char *)"# words with dashes.");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)" CommsMacro01");
    cf->writeText (&CommsMacro01String1[0]);
    cf->writeText ((char *)" CommsMacro02");
    cf->writeText (&CommsMacro02String1[0]);
    cf->writeText ((char *)" CommsMacro03");
    cf->writeText (&CommsMacro03String1[0]);
    cf->writeText ((char *)" CommsMacro04");
    cf->writeText (&CommsMacro04String1[0]);
    cf->writeText ((char *)" CommsMacro05");
    cf->writeText (&CommsMacro05String1[0]);
    cf->writeText ((char *)" CommsMacro06");
    cf->writeText (&CommsMacro06String1[0]);
    cf->writeText ((char *)" CommsMacro07");
    cf->writeText (&CommsMacro07String1[0]);
    cf->writeText ((char *)" CommsMacro08");
    cf->writeText (&CommsMacro08String1[0]);
    cf->writeText ((char *)" CommsMacro09");
    cf->writeText (&CommsMacro09String1[0]);
    cf->writeText ((char *)" CommsMacro10");
    cf->writeText (&CommsMacro10String1[0]);
    cf->writeText ((char *)" CommsMacro11");
    cf->writeText (&CommsMacro11String1[0]);
    cf->writeText ((char *)" CommsMacro12");
    cf->writeText (&CommsMacro12String1[0]);
    cf->writeText ((char *)" CommsMacro13");
    cf->writeText (&CommsMacro13String1[0]);
    cf->writeText ((char *)" CommsMacro14");
    cf->writeText (&CommsMacro14String1[0]);
    cf->writeText ((char *)" CommsMacro15");
    cf->writeText (&CommsMacro15String1[0]);
    cf->writeText ((char *)" CommsMacro16");
    cf->writeText (&CommsMacro16String1[0]);
    cf->writeText ((char *)" CommsMacro17");
    cf->writeText (&CommsMacro17String1[0]);
    cf->writeText ((char *)" CommsMacro18");
    cf->writeText (&CommsMacro18String1[0]);
    cf->writeText ((char *)" CommsMacro19");
    cf->writeText (&CommsMacro19String1[0]);
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# The following 10 items can record and manage the visible CommunityHandle strings most");
    cf->writeText ((char *)"# recently used by online players. LAC automatically manages these items, so you won't");
    cf->writeText ((char *)"# ever need to edit them:");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# Each of these 10 items must consist of a single, upper-case word, with no more than");
    cf->writeText ((char *)"# 8 characters.");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString01");
    cf->writeText (&PlayerIdStrings[0][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString02");
    cf->writeText (&PlayerIdStrings[1][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString03");
    cf->writeText (&PlayerIdStrings[2][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString04");
    cf->writeText (&PlayerIdStrings[3][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString05");
    cf->writeText (&PlayerIdStrings[4][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString06");
    cf->writeText (&PlayerIdStrings[5][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString07");
    cf->writeText (&PlayerIdStrings[6][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString08");
    cf->writeText (&PlayerIdStrings[7][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString09");
    cf->writeText (&PlayerIdStrings[8][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)" PlayerIdString10");
    cf->writeText (&PlayerIdStrings[9][0]);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# From time to time LAC will try to activate your web browser and show");
    cf->writeText ((char *)"# you training materials or related video clips. LAC can use either");
    cf->writeText ((char *)"# firefox or chromium for this. By default, LAC uses firefox, but");
    cf->writeText ((char *)"# you can change to chromium by editing the PreferredWebBrowser label");
    cf->writeText ((char *)"# below. Raspberry Pi users with the popular Raspbian operating system");
    cf->writeText ((char *)"# should change this to chromium-browser.");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# Preferred web browser?");
    cf->writeText ((char *)"");
    cf->writeText ((char *)" PreferredWebBrowser");
    cf->writeText ((char *) PreferredBrowser);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# By entering a non-zero value on the next line, you can force LAC to ");
    cf->writeText ((char *)"# start the mission of your choice immediately after startup, bypassing");
    cf->writeText ((char *)"# all of LAC's menus.");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# Use the following small integer values to designate the corresponding");
    cf->writeText ((char *)"# default mission:");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# Tutorial 1 (Getting Started with the Basics)    8");
    cf->writeText ((char *)"# Tutorial 2 (Ground Attack Basics)              12");
    cf->writeText ((char *)"# Tutorial 3 (Fighter Tactics)                   10");
    cf->writeText ((char *)"# Tutorial 4 (Free Flight with no opposition)    31");
    cf->writeText ((char *)"# Network H2H: (Two Players only)                32");
    cf->writeText ((char *)"# Network Battle 01                              20");
    cf->writeText ((char *)"# Network Battle 02                              21");
    cf->writeText ((char *)"# Network Battle 03                              23");
    cf->writeText ((char *)"# Hyrum's Mission                                24");
    cf->writeText ((char *)"# Blake's Mission                                25");
    cf->writeText ((char *)"# Peabody's Mission                              26");
    cf->writeText ((char *)"# Net Mission 07                                 27");
    cf->writeText ((char *)"# Net Mission 08                                 28");
    cf->writeText ((char *)"# Net Mission 09                                 29");
    cf->writeText ((char *)"# Net Mission 10                                 30");
    cf->writeText ((char *)"# None (Disable DefaultMission logic, use menus)  0");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# For example, to play Network Battle 03, you must enter 23.");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# (If you leave the value at 0, no default mission is designated and LAC's");
    cf->writeText ((char *)"# menus are NOT bypassed, so you can use menus to choose a mission.)");
    cf->writeText ((char *)"#");
    cf->write     ((char *)" DefaultMission", DefaultMission);
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# On the next line, you can force LAC to spawn your aircraft at the SpawnPoint");
    cf->writeText ((char *)"# of your choosing within the default mission designated above.");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# Use the following small integer values to designate the corresponding");
    cf->writeText ((char *)"# Spawn Point:");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# Near the enemy airfield       1");
    cf->writeText ((char *)"# Farther out                   2");
    cf->writeText ((char *)"# Even Farther Out              3");
    cf->writeText ((char *)"#");
    cf->writeText ((char *)"# (If you leave the value at 0, no default mission is designated and LAC's");
    cf->writeText ((char *)"# menus are NOT bypassed, so you can use menus to choose a spawn point.)");
    cf->writeText ((char *)"#");
    cf->write     ((char *)" DefaultSpawnPoint", DefaultSpawnPoint);
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# This file will self-generate if it is missing, and it is meant to give sensible  ");
    cf->writeText ((char *)"# startup settings.");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# To get back to default settings, just delete this file.");
    cf->writeText ((char *)"# ");
    cf->writeText ((char *)"# Online help is available at AskMisterWizard.com");
    cf->close ();
    delete cf;
    } //@ end save_config ()



int load_config ()
    {
    char buf [STDSIZE];
    char ret [256];
    char *str;
    char *confname = dirs->getSaves ((char *)"LacConfig.txt");
    sprintf (buf, "Loading %s ", confname);
    display (buf, LOG_MOST);
    ConfigFile *cf = new ConfigFile (confname);
    if (cf->buf [0] == 0)   // no file found
        {
        delete cf;
        return 0;
        }

    if (!CommandLineSetsWidth)
       {
       str = cf->getString (ret, (char *)"width");
       if (str == NULL)
           {
           width = 800;
           }
       else
           {
           width = atoi (str);
           }
       if (width < 640)
           {
           width = 640;
           }
       else if (width > 1920)
           {
           width = 1920;
           }
       wantwidth = width;
       }
    else
       {
       CommandLineSetsWidth = false;
       }


    if (!CommandLineSetsHeight)
       {
       str = cf->getString (ret, (char *)"height");
       if (str == NULL)
           {
           height = 600;
           }
       else
           {
           height = atoi (str);
           }
       if (height < 480)
           {
           height = 480;
           }
       else if (height > 1200)
           {
           height = 1200;
           }
       wantheight = height;
       }
    else
       {
       CommandLineSetsHeight = false;
       }

    str = cf->getString (ret, (char *)"bpp");
    if (str == NULL)
        {
        bpp = 32;
        }
    else
        {
        bpp = atoi (str);
        }
    if (bpp != 8 && bpp != 16 && bpp != 24 && bpp != 32)
        {
        bpp = 32;
        }

    if (!CommandLineSetsFullScreen)
       {
       str = cf->getString (ret, (char *)"fullscreen");
       if (str == NULL)
           {
           fullscreen = 1;
           }
       else
           {
           fullscreen = atoi (str);
           }
       if (fullscreen)
           {
           fullscreen = 1;
           }
       wantfullscreen = fullscreen;
       }
    else
       {
       CommandLineSetsFullScreen = false;
       }

    if (!CommandLineSetsQuality)
       {
       str = cf->getString (ret, (char *)"quality");
       if (str == NULL)
           {
           quality = 3; // For Steam Deck default quality is 3.
           }
       else
           {
           quality = atoi (str);
           }
       if (quality < 0)
           {
           quality = 0;
           }
       else if (quality > 5)
           {
           quality = 5;
           }
       }
    else
       {
       CommandLineSetsQuality = false;
       }

    if (!CommandLineSetsView)
       {
       str = cf->getString (ret, (char *)"view");
       if (str == NULL)
           {
           view = 170; // For Steam Deck, default view is 170.
           }
       else
           {
           view = atoi (str);
           }
       if (view < VIEW_MIN)
           {
           view = VIEW_MIN;
           }
       else if (view > VIEW_MAX)
           {
           view = VIEW_MAX;
           }
       }
    else
       {
       CommandLineSetsView = false;
       }


    str = cf->getString (ret, (char *)"dithering");
    dithering = (str == NULL) ? 1 : atoi (str);
    if (dithering)
        {
        dithering = 1;
        }
    str = cf->getString (ret, (char *)"antialiasing");
    antialiasing = (str == NULL) ? 1 : atoi (str);
    if (antialiasing)
        {
        antialiasing = 1;
        }
    if (!CommandLineSetsSpecialEffects)
       {
       str = cf->getString (ret, (char *)"specialeffects");
       specialeffects = (str == NULL) ? 1 : atoi (str);
       if (specialeffects)
           {
           specialeffects = 1;
           }
       }
    else
       {
       CommandLineSetsSpecialEffects = false;
       }

    if (!CommandLineSetsDynamicLighting)
       {
       str = cf->getString (ret, (char *)"dynamiclighting");
       dynamiclighting = (str == NULL) ? 1 : atoi (str);
       if (dynamiclighting)
           {
           dynamiclighting = 1;
           }
       }
    else
       {
       CommandLineSetsDynamicLighting = false;
       }

    if (!CommandLineSetsVolumeSound)
       {
       str = cf->getString (ret, (char *)"sound");
       if (str == NULL)
           {
           volumesound = 100;
           }
       else
           {
           volumesound = atoi (str);
           }
       if (volumesound < 0)
           {
           volumesound = 0;
           }
       else if (volumesound > 100)
           {
           volumesound = 100;
           }
       }
    else
       {
       CommandLineSetsVolumeSound = false;
       }

    if(!CommandLineSetsVolumeMusic)
       {
       str = cf->getString (ret, (char *)"music");
       if (str == NULL)
           {
           volumemusic = 100;
           }
       else
           {
           volumemusic = atoi (str);
           }
       if (volumemusic < 0)
           {
           volumemusic = 0;
           }
       else if (volumemusic > 100)
           {
           volumemusic = 100;
           }
       }
    else
       {
       CommandLineSetsVolumeMusic = false;
       }

    str = cf->getString (ret, (char *)"controls");
    if (str == NULL)
        {
        controls = CONTROLS_MOUSE;
        }
    else
        {
        controls = atoi (str);
        }
    if (controls < 0)
        {
        controls = 0;
        }
    else if (controls > 2)
        {
        controls = 0;
        }
    str = cf->getString (ret, (char *)"difficulty");
    if (str == NULL)
        {
        difficulty = 4;
        }
    else
        {
        difficulty = atoi (str);
        }
    if (difficulty < 1)
        {
        difficulty = 4;
        }
    else if (difficulty > 4)
        {
        difficulty = 4;
        }
    str = cf->getString (ret, (char *)"brightness");
    if (str == NULL)
        {
        brightness = 0;
        }
    else
        {
        brightness = atoi (str);
        }
    if (brightness < -50)
        {
        brightness = -50;
        }
    else if (brightness > 50)
        {
        brightness = 50;
        }
    str = cf->getString (ret, (char *)"physics");
    if (str == NULL)
        {
        physics = 1;
        }
    else
        { //@ The only valid value for "physics" is now 1.
        physics = 1;
        }
    //
    // Read and store the value of "MenuHighlighting" from the LacConfig.txt file:
    //
    str = cf->getString (ret, (char *)"MenuHighlighting");
    MenuHighlighting = (str == NULL) ? false : atoi (str) > 0;
    str = cf->getString (ret, (char *)"ServerIpByte1of4");
    if (str == NULL)
        {
        ServerIpByte1of4 = 0;
        }
    else
        {
        ServerIpByte1of4 = atoi (str);
        }
    str = cf->getString (ret, (char *)"ServerIpByte2of4");
    if (str == NULL)
        {
        ServerIpByte2of4 = 0;
        }
    else
        {
        ServerIpByte2of4 = atoi (str);
        }
    str = cf->getString (ret, (char *)"ServerIpByte3of4");
    if (str == NULL)
        {
        ServerIpByte3of4 = 0;
        }
    else
        {
        ServerIpByte3of4 = atoi (str);
        }
    str = cf->getString (ret, (char *)"ServerIpByte4of4");
    if (str == NULL)
        {
        ServerIpByte4of4 = 0;
        }
    else
        {
        ServerIpByte4of4 = atoi (str);
        }
    str = cf->getString (ret, (char *)"RemoteDnsIpAddressHost");
    if (str == NULL)
        { //@ Get here if "RemoteDnsIpAddress" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find RemoteDnsIpAddressHost in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&RemoteDnsIpAddressHost[0], "void", 31);
        }
    else
        {
        display ((char *)"load_config() Found RemoteDnsIpAddressHost in LacConfig.txt. str=", LOG_MOST);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&RemoteDnsIpAddressHost[0], str, 31); //@ Use the configured RemoteDnsIpAddress
        }
    str = cf->getString (ret, (char *)"RemoteDnsIpAddressSecondLevelDomain");
    if (str == NULL)
        { //@ Get here if "RemoteDnsIpAddress" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find RemoteDnsIpAddressSecondLevelDomain in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&RemoteDnsIpAddressSecondLevelDomain[0], "void", 31);
        }
    else
        {
        display ((char *)"load_config() Found RemoteDnsIpAddressSecondLevelDomain in LacConfig.txt. str=", LOG_MOST);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&RemoteDnsIpAddressSecondLevelDomain[0], str, 31); //@ Use the configured RemoteDnsIpAddress
        }
    str = cf->getString (ret, (char *)"RemoteDnsIpAddressTopLevelDomain");
    if (str == NULL)
        { //@ Get here if "RemoteDnsIpAddress" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find RemoteDnsIpAddressTopLevelDomain in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&RemoteDnsIpAddressTopLevelDomain[0], "void", 31); //@ Default to "void".
        }
    else
        { // Get here if we found SOME value in the "RemoteDnsIpAddressTopLevelDomain" field.
        display ((char *)"load_config() Found RemoteDnsIpAddressTopLevelDomain in LacConfig.txt. str=", LOG_MOST);
        sprintf (DebugBuf, "%s", str);
        if ((strcmp (RemoteDnsIpAddressTopLevelDomain, "void")) != 0)
           { //@ Get here if what we found is not equal to "void"
           display ((char *)"load_config() RemoteDnsIpAddressTopLevelDomain is NOT void.", LOG_MOST);
           }
        }
    //@
    //@ Now append all 3 parts of the Dns name into the RemoteDnsIpAddress string:
    sprintf (RemoteDnsIpAddress, "%s.%s.%s", RemoteDnsIpAddressHost, RemoteDnsIpAddressSecondLevelDomain, RemoteDnsIpAddressTopLevelDomain);
    str = cf->getString (ret, (char *)"PeerInPortNumber");
    if (str == NULL)
        {
        PeerInPortNumber = 0;
        }
    else
        {
        PeerInPortNumber = atoi (str);
        }
    str = cf->getString (ret, (char *)"MyInPortNumber");
    if (str == NULL)
        { //@ Get here if LacConfig.txt file doesn't specify MyInPortNumber
        MyInPortNumber = 51100; //@ Defaults to 51100.
        }
    else
        { //@ Get here if LacConfig.txt file specifies a value for MyInPortNumber.
        MyInPortNumber = atoi (str);
        }
    str = cf->getString (ret, (char *)"NetworkTransmitTimerInterval");
    if (str == NULL)
        { //@ Get here if the LacConfig.txt file doesn't specify NetworkTransmitTimerInterval.
        NetworkTransmitTimerInterval = 100; //@ Defaults to 100ms.
        }
    else
        { //@ Get here if LacConfig.txt file specifies a value for NetworkTransmitInterval.
        NetworkTransmitTimerInterval = atoi (str);
        if (NetworkTransmitTimerInterval < 80)
           { //@ Get here if user tries to send OutPackets too frequently.
           NetworkTransmitTimerInterval = 80;  //@ Enforce at least 80 ms. between OutPackets.
           }
        else if (NetworkTransmitTimerInterval > 200)
           { //@ Get here if user tries to send OutPackts too infrequently.
           NetworkTransmitTimerInterval = 200; //@ Enforce OutPackets at least once every 4 seconds.
           }
        }
   // Read MyNetworkId from config file unless it has already been set thru command line:
   if (!CommandLineSetsTeam)
       {
       str = cf->getString (ret, (char *)"MyNetworkId");
       if (str == NULL)
           {
           MyNetworkId = 1;
           }
       else
           {
           MyNetworkId = atoi (str);
           }
       }
    else
       {
       CommandLineSetsTeam = false;
       }
    str = cf->getString (ret, (char *)"NetworkPassword");
    if (str == NULL)
        { //@ Get here if we cannot find "NetworkPassword" in LacConfig.txt
        display ((char *)"load_config() Could NOT find NetworkPassword within LacConfig.txt file.", LOG_MOST);
        strncpy(&NetworkPassword[0], "password", 32); // Default to "password"
        }
    else
        { //@ Get here if we find "NetworkPassword" in LacConfig.txt
        display ((char *)"load_config() Found NetworkPassword within LacConfig.txt file.", LOG_MOST);
        strncpy (&NetworkPassword[0], str, 31); //@ Use the configured password
        }
    display ((char *)"ServerIpByte1of4=", LOG_MOST);
    sprintf (DebugBuf, "%d", ServerIpByte1of4);
    display (DebugBuf, LOG_MOST);
    display ((char *)"ServerIpByte2of4=", LOG_MOST);
    sprintf (DebugBuf, "%d", ServerIpByte2of4);
    display (DebugBuf, LOG_MOST);
    display ((char *)"ServerIpByte3of4=", LOG_MOST);
    sprintf (DebugBuf, "%d", ServerIpByte3of4);
    display (DebugBuf, LOG_MOST);
    display ((char *)"ServerIpByte4of4=", LOG_MOST);
    sprintf (DebugBuf, "%d", ServerIpByte4of4);
    display (DebugBuf, LOG_MOST);
    display ((char *)"RemoteDnsIpAddress=", LOG_MOST);
    sprintf (DebugBuf, "%s", RemoteDnsIpAddress);
    display (DebugBuf, LOG_MOST);
    display ((char *)"PeerInPortNumber =", LOG_MOST);
    sprintf (DebugBuf, "%d", PeerInPortNumber);
    display (DebugBuf, LOG_MOST);
    display ((char *)"MyInPortNumber (only when in PeerToPeer mode) =", LOG_MOST);
    sprintf (DebugBuf, "%d", MyInPortNumber);
    display (DebugBuf, LOG_MOST);
    display ((char *)"MyNetworkId=", LOG_MOST);
    sprintf (DebugBuf, "%d", MyNetworkId);
    display (DebugBuf, LOG_MOST);
    display ((char *)"NetworkPassword=", LOG_MOST);
    sprintf (DebugBuf, "%s", NetworkPassword);
    display (DebugBuf, LOG_MOST);
    if (!CommandLineSetsNetworkMode)
       {
       str = cf->getString (ret, (char *)"NetworkMode");
       if (str == NULL)
           { //@ Get here if we cannot find "NetworkMode" in LacConfig.txt
           display ((char *)(char *)"load_config() Could NOT find NetworkMode within LacConfig.txt file.", LOG_MOST);
           NetworkMode = 211; // For Steam Deck, default is best set to 183.
           }
       else
           {
           NetworkMode = atoi (str);
           display ((char *)"NetworkMode=", LOG_MOST);
           sprintf (DebugBuf, "%d", NetworkMode);
           display (DebugBuf, LOG_MOST);
           if (NetworkMode > 2048)
              { //@ Get here if the value of NetworkMode is not within the expected range
              display ((char *)"load_config(): The configured value of NetworkMode is outside the expected range.", LOG_MOST);
              display ((char *)"This probably means your attempt to configure use of Mumble or PeerToPeer mode", LOG_MOST);
              display ((char *)"or ClientServer mode needs more thought....", LOG_MOST);
              }
           }
       }
    else
       {
       CommandLineSetsNetworkMode = false;
       }
    if (!CommandLineSetsRealm)
       { // Read Realm from LacConfig.txt file
       str = cf->getString (ret, (char *)"Realm");
       if (str == NULL)
           { //@ Get here if we cannot find "Realm" in LacConfig.txt
           display ((char *)"load_config() Could NOT find Realm within LacConfig.txt file.", LOG_MOST);
           Realm = 1; // Default to 1.
           }
       else
           {
           Realm = atoi (str);
           display ((char *)"Realm=", LOG_MOST);
           sprintf (DebugBuf, "%d", Realm);
           display (DebugBuf, LOG_MOST);
           }
       }
    else
       { // Get here if Realm was already set from the command line.
       CommandLineSetsRealm = false; // Don't read from command line next time.
       }
    SetNetworkTransmitTimerIntervalByRealm(); //@ Adjust TransmitTimerInterval for any special Realm settings.
    display ((char *)"NetworkTransmitTimerInterval=", LOG_MOST);
    sprintf (DebugBuf, "%d", NetworkTransmitTimerInterval);
    display (DebugBuf, LOG_MOST);
    if (!CommandLineSetsCommunityHandle)
       {
       str = cf->getString (ret, (char *)"CommunityHandle");
       if (str == NULL)
           { //@ Get here if we cannot find "CommunityHandle" in LacConfig.txt
           display ((char *)"load_config() Could NOT find CommunityHandle within LacConfig.txt file.", LOG_MOST);
           strncpy(&CommunityHandle[0], (char *)"00000000000000", 16); // Default to "00000000000000"
           }
       else
           { //@ Get here if we find "CommunityHandle" in LacConfig.txt
           display ((char *)"load_config() Found CommunityHandle within LacConfig.txt file.", LOG_MOST);
           strncpy (&CommunityHandle[0], str, 16);
           ConvertStringToUpperCase(CommunityHandle);
           }
       CommandLineSetsCommunityHandle = false; // Ensure CommunityHandle is read from LacConfig.txt file next time
       }
    //
    // Read DefaultAircraft unless it has already been set from the command line:
    //
    if (!CommandLineSetsDefaultAircraft)
       { // Get here if operator has NOT designated a new DefaultAircraft from the command line.
       str = cf->getString (ret, (char *)"DefaultAircraft");
       if (str == NULL)
           { //@ Get here if we cannot find "DefaultAircraft" in LacConfig.txt
           display ((char *)"load_config() Could NOT find DefaultAircraft within LacConfig.txt file.", LOG_MOST);
           DefaultAircraft = FIGHTER_P38L; // Default to P38L.
           }
       else
           {
           DefaultAircraft = atoi (str);
           display ((char *)"DefaultAircraft=", LOG_MOST);
           sprintf (DebugBuf, "%d", DefaultAircraft);
           display (DebugBuf, LOG_MOST);
           }
       }
    else
       {
       CommandLineSetsDefaultAircraft = false;
       }
    str = cf->getString (ret, (char *)"CommsMacro01");
    if (str == NULL)
        { //@ Get here if "CommsMacro01" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro01 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro01String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE01 CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro01 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro01String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro02");
    if (str == NULL)
        { //@ Get here if "CommsMacro02" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro02 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro02String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE01 BLUE CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro02 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro02String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro03");
    if (str == NULL)
        { //@ Get here if "CommsMacro03" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro03 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro03String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE01 RED CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro03 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro03String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro04");
    if (str == NULL)
        { //@ Get here if "CommsMacro04" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro04 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro04String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE02 CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro04 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro04String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro05");
    if (str == NULL)
        { //@ Get here if "CommsMacro05" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro05 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro05String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE02 BLUE CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro05 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro05String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro06");
    if (str == NULL)
        { //@ Get here if "CommsMacro06" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro06 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro06String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE02 RED CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro06 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro06String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro07");
    if (str == NULL)
        { //@ Get here if "CommsMacro07" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro07 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro07String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE03 CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro07 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro07String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro08");
    if (str == NULL)
        { //@ Get here if "CommsMacro08" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro08 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro08String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE03 BLUE CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro08 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro08String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro09");
    if (str == NULL)
        { //@ Get here if "CommsMacro09" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro09 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro09String1[0], "SWITCHED MUMBLE RADIO TO MISSIONNETWORKBATTLE03 RED CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro09 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro09String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro10");
    if (str == NULL)
        { //@ Get here if "CommsMacro10" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro10 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro10String1[0], "SWITCHED MUMBLE RADIO TO ROOT CHANNEL.", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro10 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro10String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro11");
    if (str == NULL)
        { //@ Get here if "CommsMacro11" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro11 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro11String1[0], "MUMBLE-MACRO-11", 63);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro11 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro11String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro12");
    if (str == NULL)
        { //@ Get here if "CommsMacro12" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro12 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro12String1[0], "MUMBLE-MACRO-12", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro12 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro12String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro13");
    if (str == NULL)
        { //@ Get here if "CommsMacro13" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro13 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro13String1[0], "MUMBLE-MACRO-13", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro13 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro13String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro14");
    if (str == NULL)
        { //@ Get here if "CommsMacro14" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro14 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro14String1[0], "MUMBLE-MACRO-14", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro14 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro14String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro15");
    if (str == NULL)
        { //@ Get here if "CommsMacro15" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro15 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro15String1[0], "MUMBLE-MACRO-15", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro15 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro15String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro16");
    if (str == NULL)
        { //@ Get here if "CommsMacro16" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro16 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro16String1[0], "MUMBLE-MACRO-16", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro16 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro16String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro17");
    if (str == NULL)
        { //@ Get here if "CommsMacro17" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro17 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro17String1[0], "MUMBLE-MACRO-17", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro17 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro17String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro18");
    if (str == NULL)
        { //@ Get here if "CommsMacro18" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro18 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro18String1[0], "MUMBLE-MACRO-18", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro18 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro18String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"CommsMacro19");
    if (str == NULL)
        { //@ Get here if "CommsMacro19" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find CommsMacro19 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&CommsMacro19String1[0], "MUMBLE-MACRO-19", 64);
        }
    else
        {
        display ((char *)"load_config() Found CommsMacro19 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&CommsMacro19String1[0], str, 63); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString01");
    if (str == NULL)
        { //@ Get here if "PlayerIdString01" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString01 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[0][0], "PLAYER01", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString01 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[0][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString02");
    if (str == NULL)
        { //@ Get here if "PlayerIdString02" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString02 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[1][0], "PLAYER02", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString02 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[1][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString03");
    if (str == NULL)
        { //@ Get here if "PlayerIdString03" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString03 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[2][0], "PLAYER03", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString03 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[2][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString04");
    if (str == NULL)
        { //@ Get here if "PlayerIdString04" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString04 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[3][0], "PLAYER04", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString04 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[3][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)(char *)"PlayerIdString05");
    if (str == NULL)
        { //@ Get here if "PlayerIdString05" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString05 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[4][0], "PLAYER05", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString05 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[4][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString06");
    if (str == NULL)
        { //@ Get here if "PlayerIdString06" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString06 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[5][0], "PLAYER06", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString06 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[5][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString07");
    if (str == NULL)
        { //@ Get here if "PlayerIdString07" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString07 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[6][0], "PLAYER07", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString07 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[6][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString08");
    if (str == NULL)
        { //@ Get here if "PlayerIdString08" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString08 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[7][0], "PLAYER08", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString08 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[7][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString09");
    if (str == NULL)
        { //@ Get here if "PlayerIdString09" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString09 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[8][0], "PLAYER09", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString09 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[8][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }

    str = cf->getString (ret, (char *)"PlayerIdString10");
    if (str == NULL)
        { //@ Get here if "PlayerIdString10" cannot be found in LacConfig.txt
        display ((char *)"Load_config() Did NOT find PlayerIdString10 in LacConfig.txt. Loading default....", LOG_MOST);
        strncpy(&PlayerIdStrings[9][0], "PLAYER10", 9);
        }
    else
        {
        display ((char *)"load_config() Found PlayerIdString10 in LacConfig.txt. str=", LOG_MOST);
        StringToUpperCase(str);
        sprintf (DebugBuf, "%s", str);
        display (DebugBuf, LOG_MOST);
        strncpy (&PlayerIdStrings[9][0], str, 8); //@ Use the configured RemoteDnsIpAddress
        }
    str = cf->getString (ret, (char *)"PreferredWebBrowser");
    if (str == NULL)
        { //@ Get here if we cannot find "PreferredWebBrowser" in LacConfig.txt
        display ((char *)"load_config() Could NOT find PreferredWebBrowser within LacConfig.txt file.", LOG_MOST);
        // Load PreferredBrowser according to build platform:
#ifdef RASPBIAN
        strncpy(&PreferredBrowser[0], (char *)"chromium-browser", 17); // Default to "chromium-browser"
#else
        strncpy(&PreferredBrowser[0], (char *)"xdg-open", 9); // Default to operating system's default browser
#endif
        }
    else
        { //@ Get here if we find "PreferredWebBrowser" in LacConfig.txt
        display ((char *)"load_config() Found PreferredWebBrowser within LacConfig.txt file.", LOG_MOST);
        strncpy (&PreferredBrowser[0], str, 63);
        }
    //@
    //@ Process DefaultMission logic.
    //@
    //@ Normally we read DefaultMission from LacConfig.txt file. However, we could already
    //@ have received it from the operator through the command line. In that case, we DON'T
    //@ read it from the LacConfig.txt file.
    //@
    if (!CommandLineSetsDefaultMission)
       { //@ Get here unless we already have DefaultMission from command-line args.
       str = cf->getString (ret, (char *)"DefaultMission");
       if (str == NULL)
           {
           display ((char *) "load_config() could not find the value of DefaultMission in LacConfig.txt file. Defaulting to zero.", LOG_MOST);
           DefaultMission = 0;
           }
       else
           {
           DefaultMission = atoi (str);
           }
       sprintf (DebugBuf, "load_config() found DefaultMission in LacConfig.txt file. Value = %d.", DefaultMission);
       display (DebugBuf, LOG_MOST);
       }
    else
       {
       CommandLineSetsDefaultMission = false;
       }
    str = cf->getString (ret, (char *)"DefaultSpawnPoint");
    if (str == NULL)
        {
        display ((char *) "load_config() could not find the value of DefaultSpawnPoint in LacConfig.txt file. Defaulting to zero.", LOG_MOST);
        DefaultSpawnPoint = 0;
        }
    else
        {
        DefaultSpawnPoint = atoi (str);
        }
    sprintf (DebugBuf, "load_config() found DefaultSpawnPoint in LacConfig.txt file. Value = %d.", DefaultSpawnPoint);
    display (DebugBuf, LOG_MOST);
    delete cf;
    return 1;
    } //@ end load_config()

int load_saveconfig ()
    {
    char buf [STDSIZE];
    char ret [256];
    char *str;
    char *confname = dirs->getSaves ((char *)"saveconf");
    sprintf (buf, "Loading %s ", confname);
    display (buf, LOG_MOST);
    ConfigFile *cf = new ConfigFile (confname);

    if (cf->buf [0] == 0)   // no file found
        {
        delete cf;
        return 0;
        }
    str = cf->getString (ret, (char *)"savewidth");
    if (str == NULL)
        {
        width = 800;
        }
    else
        {
        width = atoi (str);
        }
    if (width < 100)
        {
        width = 100;
        }
    else if (width > 3000)
        {
        width = 1024;
        }
    str = cf->getString (ret, (char *)"saveheight");
    if (str == NULL)
        {
        height = 600;
        }
    else
        {
        height = atoi (str);
        }
    if (height < 100)
        {
        height = 100;
        }
    else if (height > 2000)
        {
        height = 768;
        }
    str = cf->getString (ret, (char *)"savebpp");
    if (str == NULL)
        {
        bpp = 32;
        }
    else
        {
        bpp = atoi (str);
        }
    if (bpp != 8 && bpp != 16 && bpp != 24 && bpp != 32)
        {
        bpp = 32;
        }
    str = cf->getString (ret, (char *)"savefullscreen");
    if (str == NULL)
        {
        fullscreen = 1;
        }
    else
        {
        fullscreen = atoi (str);
        }
    if (fullscreen)
        {
        fullscreen = 1;
        }
    delete cf;
    return 1;
    } //@ end load_saveconfig ()

void writeJoystick (ConfigFile *cf, char *str, int jn)
    {
    char buf [STDSIZE];
    sprintf (buf, "%s = %c%d", str, 'A' + (jn / 1000), jn % 1000);
    cf->writeText (buf);
    } //@ end writeJoystick()

void save_configInterface ()
    {
    char buf [STDSIZE];
    ConfigFile *cf = new ConfigFile ();
    char *confname = dirs->getSaves ((char *)"LacControls.txt");
    sprintf (buf, "Saving %s ", confname);
    display (buf, LOG_MOST);
    int ret1 = cf->openOutput (confname);

    if (ret1 == 0)
        {
        display ((char *)"Could not save interface configuration", LOG_ERROR);
        return;
        }
    cf->writeText ((char *)"# This is the Controls Setup file for LINUX AIR COMBAT.\n\n");
    cf->writeText ((char *)"# This file should be named LacControls.txt and it should be stored");
    cf->writeText ((char *)"# in a hidden folder named .LAC beneath your home folder.\n");
    cf->writeText ((char *)"# For example, if your LINUX username is fred and your home");
    cf->writeText ((char *)"# folder is at /home/fred, then this file should be found at:\n");
    cf->writeText ((char *)"# /home/fred/.LAC/LacControls.txt\n");
    cf->writeText ((char *)"# This file contains two different kinds of text. Firstly, notice");
    cf->writeText ((char *)"# that many lines (like this one) commence with a pound sign. Any");
    cf->writeText ((char *)"# line that commences with a pound sign is ignored by LINUX AIR COMBAT.");
    cf->writeText ((char *)"# All lines of that type are known as Comment Lines.\n");
    cf->writeText ((char *)"# Comment lines are displayed for your convenience in understanding the");
    cf->writeText ((char *)"# purpose of the OTHER lines, which do NOT commence with a pound sign.\n");
    cf->writeText ((char *)"# Secondly, other lines all contain information defining the behavior");
    cf->writeText ((char *)"# of your computer's input devices (such as your joystick, keyboard, and mouse)");
    cf->writeText ((char *)"# when controlling the available functions within LINUX AIR COMBAT.\n");
    cf->writeText ((char *)"# By editing this file, you can assign any keyboard key or any joystick");
    cf->writeText ((char *)"# button to any of 44 different digital flight functions. You can also");
    cf->writeText ((char *)"# assign any joystick axis to function as your aircraft's elevator, rudder,");
    cf->writeText ((char *)"# aileron, or throttle control. You can also assign three aircraft functions");
    cf->writeText ((char *)"# to handy buttons on your computer's mouse pointer, and you can influence");
    cf->writeText ((char *)"# the simulator's sensitivity to mouse movement when you use your mouse to");
    cf->writeText ((char *)"# control your aircraft instead of a joystick.\n");
    cf->writeText ((char *)"# Accordingly, this file is divided into three sections: one for");
    cf->writeText ((char *)"# keyboard mapping, one for mouse mapping, and one for joystick");
    cf->writeText ((char *)"# mapping.\n");
    cf->writeText ((char *)"# Notice that all of the configuration lines begin with a");
    cf->writeText ((char *)"# description of a computer or aircraft control, followed by");
    cf->writeText ((char *)"# an = sign and then a number. When you use your favorite,");
    cf->writeText ((char *)"# simple text editor to change those numbers, you can change ");
    cf->writeText ((char *)"# the effect of the corresponding control.\n");
    cf->writeText ((char *)"# In the beginning, you will need help in order to know the ");
    cf->writeText ((char *)"# appropriate values for numbers in this situation.\n");
    cf->writeText ((char *)"# This is best done by running LINUX AIR COMBAT in a small");
    cf->writeText ((char *)"# window, launched from a bash console, so that you can see ");
    cf->writeText ((char *)"# accompanying debug information. In that situation, every");
    cf->writeText ((char *)"# time you press a keyboard key or joystick button, the ");
    cf->writeText ((char *)"# associated numeric value is immediately displayed in a");
    cf->writeText ((char *)"# debug message that you will see among other messages ");
    cf->writeText ((char *)"# scrolling within your display according to long-established");
    cf->writeText ((char *)"# traditions. (Learn how to run LAC in a small window by");
    cf->writeText ((char *)"# consulting the LacConfig.txt file.)\n\n");
    cf->writeText ((char *)"# ---------------------------------------------------------------------");
    cf->writeText ((char *)"# Keyboard section");
    cf->writeText ((char *)"# ---------------------------------------------------------------------\n");
    cf->writeText ((char *)"# Use ASCII-Code values for alphabetic keyboard keys. Examples:");
    cf->writeText ((char *)"#  8=BACKSPACE, 13=ENTER, 32=SPACE, 65=A...90=Z (NOT case sensitive)");
    cf->write       ((char *)" key_PRIMARY",               (int) key_PRIMARY);
    cf->write       ((char *)" key_SECONDARY",             (int) key_SECONDARY);
    cf->write       ((char *)" key_THROTTLEUP",            (int) key_THROTTLEUP);
    cf->write       ((char *)" key_THROTTLEDOWN",          (int) key_THROTTLEDOWN);
    cf->write       ((char *)" key_WEAPONSELECT",          (int) key_WEAPONSELECT);
    cf->write       ((char *)" key_TARGETCYCLE",           (int) key_TARGETCYCLE);
    cf->write       ((char *)" key_TARGETNEXT",            (int) key_TARGETNEXT);
    cf->write       ((char *)" key_TARGETPREVIOUS",        (int) key_TARGETPREVIOUS);
    cf->write       ((char *)" key_TARGETVOCALIZE",        (int) key_TARGETVOCALIZE);
    cf->write       ((char *)" key_ZoomFovCycle",          (int) key_ZoomFovCycle);
    cf->write       ((char *)" key_ZoomFovIn",             (int) key_ZoomFovIn);
    cf->write       ((char *)" key_ZoomFovOut",            (int) key_ZoomFovOut);
    cf->write       ((char *)" key_ViewZoomCycler",        (int) key_ViewZoomCycler);
    cf->write       ((char *)" key_ToggleViewIntExt",      (int) key_ToggleViewIntExt);
    cf->write       ((char *)" key_FlapsUp",               (int) key_FlapsUp);
    cf->write       ((char *)" key_FlapsDn",               (int) key_FlapsDn);
    cf->write       ((char *)" key_WepAfterburner",        (int) key_WepAfterburner);
    cf->write       ((char *)" key_SpeedBrake",            (int) key_SpeedBrake);
    cf->write       ((char *)" key_Undercarriage",         (int) key_Undercarriage);
    cf->write       ((char *)" key_TrimRudderLeft",        (int) key_TrimRudderLeft);
    cf->write       ((char *)" key_TrimRudderRight",       (int) key_TrimRudderRight);
    cf->write       ((char *)" key_TrimElevatorUp",        (int) key_TrimElevatorUp);
    cf->write       ((char *)" key_TrimElevatorDn",        (int) key_TrimElevatorDn);
    cf->write       ((char *)" key_LookBK",                (int) key_LookBK);
    cf->write       ((char *)" key_LookDN",                (int) key_LookDN);
    cf->write       ((char *)" key_LookFD",                (int) key_LookFD);
    cf->write       ((char *)" key_LookLT",                (int) key_LookLT);
    cf->write       ((char *)" key_LookRT",                (int) key_LookRT);
    cf->write       ((char *)" key_LookUP",                (int) key_LookUP);
    cf->write       ((char *)" key_RadarZoomCycle",        (int) key_RadarZoomCycle);
    cf->write       ((char *)" key_RadarZoomIn",           (int) key_RadarZoomIn);
    cf->write       ((char *)" key_RadarZoomOut",          (int) key_RadarZoomOut);
    cf->write       ((char *)" key_RadarOnOff",            (int) key_RadarOnOff);
    cf->write       ((char *)" key_HudOnOff",              (int) key_HudOnOff);
    cf->write       ((char *)" key_IffOnOff",              (int) key_IffOnOff);
    cf->write       ((char *)" key_HudLadderBarsOnOff",    (int) key_HudLadderBarsOnOff);
    cf->write       ((char *)" key_MapViewOnOff",          (int) key_MapViewOnOff);
    cf->write       ((char *)" key_MapZoomCycle",          (int) key_MapZoomCycle);
    cf->write       ((char *)" key_MapZoomIn",             (int) key_MapZoomIn);
    cf->write       ((char *)" key_MapZoomOut",            (int) key_MapZoomOut);
    cf->write       ((char *)" key_MapScrollEast",         (int) key_MapScrollEast);
    cf->write       ((char *)" key_MapScrollWest",         (int) key_MapScrollWest);
    cf->write       ((char *)" key_MapScrollNorth",        (int) key_MapScrollNorth);
    cf->write       ((char *)" key_MapScrollSouth",        (int) key_MapScrollSouth);
    cf->write       ((char *)" key_MumbleManagement",      (int) key_MumbleManagement);
    cf->write       ((char *)" key_MumblePtt",             (int) key_MumblePtt);
    cf->write       ((char *)" key_MumbleWhisper",         (int) key_MumbleWhisper);
    cf->write       ((char *)" key_CommsMacro01",          (int) key_CommsMacro01);
    cf->write       ((char *)" key_CommsMacro02",          (int) key_CommsMacro02);
    cf->write       ((char *)" key_CommsMacro03",          (int) key_CommsMacro03);
    cf->write       ((char *)" key_CommsMacro04",          (int) key_CommsMacro04);
    cf->write       ((char *)" key_CommsMacro05",          (int) key_CommsMacro05);
    cf->write       ((char *)" key_CommsMacro06",          (int) key_CommsMacro06);
    cf->write       ((char *)" key_CommsMacro07",          (int) key_CommsMacro07);
    cf->write       ((char *)" key_CommsMacro08",          (int) key_CommsMacro08);
    cf->write       ((char *)" key_CommsMacro09",          (int) key_CommsMacro09);
    cf->write       ((char *)" key_CommsMacro10",          (int) key_CommsMacro10);
    cf->write       ((char *)" key_CommsMacro11",          (int) key_CommsMacro11);
    cf->write       ((char *)" key_CommsMacro12",          (int) key_CommsMacro12);
    cf->write       ((char *)" key_CommsMacro13",          (int) key_CommsMacro13);
    cf->write       ((char *)" key_CommsMacro14",          (int) key_CommsMacro14);
    cf->write       ((char *)" key_CommsMacro15",          (int) key_CommsMacro15);
    cf->write       ((char *)" key_CommsMacro16",          (int) key_CommsMacro16);
    cf->write       ((char *)" key_GunCameraToggle",       (int) key_GunCameraToggle);
    cf->write       ((char *)" key_ThrustTripleModifier",  (int) key_ThrustTripleModifier);
    cf->writeText   ((char *)"\n\n# ---------------------------------------------------------------------");
    cf->writeText   ((char *)"# Mouse section");
    cf->writeText   ((char *)"# ---------------------------------------------------------------------\n");
    cf->writeText   ((char *)"# Sensitivity: 70...200%, 70%=full screen area, 200%=max sensitivity");
    cf->write       ((char *)" mouse_sensitivity", (int) mouse_sensitivity);
    cf->writeText   ((char *)"# Reverse y-axis: 0 (no) or 1 (yes)");
    cf->write       ((char *)" mouse_reverse", (int) mouse_reverse);
    cf->writeText   ((char *)"# Relative coordinates: 0 (no) or 1 (yes)");
    cf->write       ((char *)" mouse_relative", (int) mouse_relative);
    cf->writeText   ((char *)"# Auto rudder on x-axis, dead area for rolls: 0...100");
    cf->write       ((char *)" mouse_autorudder", (int) mouse_autorudder);
    cf->writeText   ((char *)"\n# Buttons: 1=Left, 2=Middle, 3=Right");
    int mousebutton = 1;
    if (mouse_firecannon == MOUSE_BUTTON_MIDDLE)
        {
        mousebutton = 2;
        }
    else if (mouse_firecannon == MOUSE_BUTTON_RIGHT)
        {
        mousebutton = 3;
        }
    else
        {
        mousebutton = 1;
        }
    cf->write       ((char *)" mouse_firecannon", mousebutton);
    if (mouse_firemissile == MOUSE_BUTTON_MIDDLE)
        {
        mousebutton = 2;
        }
    else if (mouse_firemissile == MOUSE_BUTTON_RIGHT)
        {
        mousebutton = 3;
        }
    else
        {
        mousebutton = 1;
        }
    cf->write       ((char *)" mouse_firemissile", mousebutton);
    if (mouse_selectmissile == MOUSE_BUTTON_MIDDLE)
        {
        mousebutton = 2;
        }
    else if (mouse_selectmissile == MOUSE_BUTTON_RIGHT)
        {
        mousebutton = 3;
        }
    else
        {
        mousebutton = 1;
        }
    cf->write       ((char *)" mouse_selectmissile", mousebutton);
    cf->writeText   ((char *)"\n# ---------------------------------------------------------------------");
    cf->writeText   ((char *)"# Joystick section");
    cf->writeText   ((char *)"# ---------------------------------------------------------------------\n");
    cf->writeText   ((char *)"# The number of axes, buttons, and the coolie hat depends on your joystick!");
    cf->writeText   ((char *)"# Numbers start with A=first joystick, B=second joystick...J=10th joystick");
    cf->writeText   ((char *)"# followed by a number to identify axes, buttons, and coolie hat\n");
    cf->writeText   ((char *)"# Axis: 0...MAX-1 (maybe 0=aileron 1=elevator 3=throttle 2=rudder)");
    cf->writeText   ((char *)"\n# Buttons: 0...MAX-1, Coolie: 100=Right, 101=Up, 102=Left, 103=Down");
    writeJoystick   (cf, (char *)" joystick_aileron", joystick_aileron);
    writeJoystick   (cf, (char *)" joystick_elevator", joystick_elevator);
    writeJoystick   (cf, (char *)" joystick_throttle", joystick_throttle);
    writeJoystick   (cf, (char *)" joystick_rudder", joystick_rudder);
    writeJoystick   (cf, (char *)" joystick_view_x", joystick_view_x);
    writeJoystick   (cf, (char *)" joystick_view_y", joystick_view_y);
    writeJoystick   (cf, (char *)" joystick_FIREPRIMARY", joystick_FIREPRIMARY);
    writeJoystick   (cf, (char *)" joystick_FIRESECONDARY", joystick_FIRESECONDARY);
    writeJoystick   (cf, (char *)" joystick_DROPFLARE", joystick_DROPFLARE);
    writeJoystick   (cf, (char *)" joystick_DROPCHAFF", joystick_DROPCHAFF);
    writeJoystick   (cf, (char *)" joystick_WEAPONSELECT", joystick_WEAPONSELECT);
    writeJoystick   (cf, (char *)" joystick_ViewZoomCycler", joystick_ViewZoomCycler);
    writeJoystick   (cf, (char *)" joystick_ZoomFovCycle", joystick_ZoomFovCycle);
    writeJoystick   (cf, (char *)" joystick_ZoomFOVin", joystick_ZoomFOVin);
    writeJoystick   (cf, (char *)" joystick_ZoomFOVout", joystick_ZoomFOVout);
    writeJoystick   (cf, (char *)" joystick_TargetCycle", joystick_TargetCycle);
    writeJoystick   (cf, (char *)" joystick_TargetNext", joystick_TargetNext);
    writeJoystick   (cf, (char *)" joystick_TargetPrev", joystick_TargetPrev);
    writeJoystick   (cf, (char *)" joystick_ThrustTripleModifier", joystick_ThrustTripleModifier);
    writeJoystick   (cf, (char *)" joystick_ToggleExtIntView", joystick_ToggleExtIntView);
    writeJoystick   (cf, (char *)" joystick_FlapsUP", joystick_FlapsUP);
    writeJoystick   (cf, (char *)" joystick_FlapsDN", joystick_FlapsDN);
    writeJoystick   (cf, (char *)" joystick_WEPorAfterburner", joystick_WEPorAfterburner);
    writeJoystick   (cf, (char *)" joystick_SpeedBrake", joystick_SpeedBrake);
    writeJoystick   (cf, (char *)" joystick_Undercarriage", joystick_Undercarriage);
    writeJoystick   (cf, (char *)" joystick_TrimRudderLeft", joystick_TrimRudderLeft);
    writeJoystick   (cf, (char *)" joystick_TrimRudderRight", joystick_TrimRudderRight);
    writeJoystick   (cf, (char *)" joystick_TrimElevatorUp", joystick_TrimElevatorUp);
    writeJoystick   (cf, (char *)" joystick_TrimElevatorDn", joystick_TrimElevatorDn);
    writeJoystick   (cf, (char *)" joystick_LookBK", joystick_LookBK);
    writeJoystick   (cf, (char *)" joystick_LookDN", joystick_LookDN);
    writeJoystick   (cf, (char *)" joystick_LookFD", joystick_LookFD);
    writeJoystick   (cf, (char *)" joystick_LookLT", joystick_LookLT);
    writeJoystick   (cf, (char *)" joystick_LookRT", joystick_LookRT);
    writeJoystick   (cf, (char *)" joystick_LookUP", joystick_LookUP);
    writeJoystick   (cf, (char *)" joystick_RadarZoomCycle", joystick_RadarZoomCycle);
    writeJoystick   (cf, (char *)" joystick_RadarZoomIn", joystick_RadarZoomIn);
    writeJoystick   (cf, (char *)" joystick_RadarZoomOut", joystick_RadarZoomOut);
    writeJoystick   (cf, (char *)" joystick_RadarOnOff", joystick_RadarOnOff);
    writeJoystick   (cf, (char *)" joystick_HudOnOff", joystick_HudOnOff);
    writeJoystick   (cf, (char *)" joystick_IffOnOff", joystick_IffOnOff);
    writeJoystick   (cf, (char *)" joystick_HudLadderBarsOnOff", joystick_HudLadderBarsOnOff);
    writeJoystick   (cf, (char *)" joystick_MapViewOnOff", joystick_MapViewOnOff);
    writeJoystick   (cf, (char *)" joystick_MapZoomCycle", joystick_MapZoomCycle);
    writeJoystick   (cf, (char *)" joystick_MapZoomIn", joystick_MapZoomIn);
    writeJoystick   (cf, (char *)" joystick_MapZoomOut", joystick_MapZoomOut);
    writeJoystick   (cf, (char *)" joystick_MumblePtt", joystick_MumblePtt);
    writeJoystick   (cf, (char *)" joystick_MapScrollEast", joystick_MapScrollEast);
    writeJoystick   (cf, (char *)" joystick_MapScrollWest", joystick_MapScrollWest);
    writeJoystick   (cf, (char *)" joystick_MapScrollNorth", joystick_MapScrollNorth);
    writeJoystick   (cf, (char *)" joystick_MapScrollSouth", joystick_MapScrollSouth);
    writeJoystick   (cf, (char *)" joystick_TargetVocalize", joystick_TargetVocalize);
    cf->writeText   ((char *)"\n# This file is meant to give sensible custom interface settings");
    cf->writeText   ((char *)"\n# To get back to default settings, just delete this file!");
    cf->writeText   ((char *)"\n# Online help is available at AskMisterWizard.com");
    cf->close ();
    delete cf;
    } //@ end save_ConfigInterface()

//@
//@ getKey()
//@ This function expects two arguments:
//@
//@ 1 of 2: a pointer to a character to be examined,
//@ and
//@ 2 of 2: A "default" character value to be returned in case of error.
//@
//@ The character referenced by the pointer ought to contain an ASCII
//@ keyboard value. It is converted into an int and then tested
//@ to see if its range is normal for a keyboard command. If its
//@ value is within a reasonable range, then it is converted into an
//@ int and the function returns the integer value.
//@
//@ On the other hand, if the value is out of range, then something
//@ has gone wrong, and this function returns the "default"
//@ character value that it received on inptut.
//@
int getKey (char *str, int n)
    {
    int tmp; //@ Allocate space for a local int named "tmp"

    if (str == NULL)
        {
        return n;    //@ If the string is empty, return default passed into our input
        }
    tmp = atoi (str); //@ Convert the string to an integer in tmp.
    if (tmp == 0)
        {
        //@ Something unexpected was found.
        if (str [0] >= 33)
            {
            //@ Looks like the first character was a lower-case character.
            return toupper (str [0]); //@ Convert to upper case and return it.
            }
        return n; //@ If it wasn't a lower-case letter, just return the default passed into our input.
        }
    return tmp; //@ Otherwise, in all normal cases, we return the integer found in the string.
    } //@ end getKey()

int getJoystick (char *str, int n)
    {
    int tmp, jn = 0;

    if (str == NULL)
        {
        return n;
        }
    int str0 = toupper (str [0]) - (int) 'A';
    if (str0 >= -1 && str0 < 10)
        {
        jn = str0;
        }
    else
        {
        return n;
        }
    tmp = atoi (&str [1]);
    return jn * 1000 + tmp;
    } //@ end getJoystick

//@
//@ load_configInterface()
//@
//@ Open file "LacControls.txt" and search for strings within it that
//@ match the variable names hard_coded below (like "key_PRIMARY").
//@ When one of those strings is found, *str will point at it. Then,
//@ copy the character at *str into the associated, hard-coded
//@ variable (for example, "key_firecannon").
int load_configInterface ()
    {
    //@ Allocate some local buffer space and pointers
    char buf [STDSIZE];
    char ret [256];
    char *str;
    //@ Open the file
    char *confname = dirs->getSaves ((char *)"LacControls.txt");
    sprintf (buf, "Loading %s ", confname);
    display (buf, LOG_MOST);
    ConfigFile *cf = new ConfigFile (confname);
    //@ Search for "key_PRIMARY" within config file
    str = cf->getString (ret, (char *)"key_PRIMARY"); // Get number from file, for key invoking this command.
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CA. Searched for key_PRIMARY.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_PRIMARY = getKey (str, 32); // Defaults to 32 on error

    //@ Search for "key_SECONDARY" within the config file
    str = cf->getString (ret, (char *)"key_SECONDARY"); //@ Get number from file, for key invoking this command.
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CB. Searched for key_SECONDARY.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_SECONDARY = getKey (str, 13); // Defaults to 13 on error

    //@ Search for "key_THROTTLEDOWN" within the config file
    str = cf->getString (ret, (char *)"key_THROTTLEDOWN");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CC. Searched for key_THROTTLEDOWN.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_THROTTLEDOWN = getKey (str, 'C');

    //@ Search for "key_THROTTLEUP" within the config file
    str = cf->getString (ret, (char *)"key_THROTTLEUP");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CD. Searched for key_THROTTLEUP.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_THROTTLEUP = getKey (str, ']');

    //@ Search for "key_WEAPONSELECT" within the config file
    str = cf->getString (ret, (char *)"key_WEAPONSELECT");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CE. Searched for key_WEAPONSELECT.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_WEAPONSELECT = getKey (str, 'M');

    //@ Search for "key_TARGETCYCLE" within the config file
    str = cf->getString (ret, (char *)"key_TARGETCYCLE");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CF. Searched for key_TARGETCYCLE.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TARGETCYCLE = getKey (str, 'T');

    //@ Search for "key_TARGETNEXT" within the config file
    str = cf->getString (ret, (char *)"key_TARGETNEXT");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CF. Searched for key_TARGETNEXT.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TARGETNEXT = getKey (str, 'N');

    //@ Search for "key_TARGETPREVIOUS" within the config file
    str = cf->getString (ret, (char *)"key_TARGETPREVIOUS");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CG. Searched for key_TARGETPREVIOUS.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TARGETPREVIOUS = getKey (str, 'P');

    //@ Search for "key_TARGETVOCALIZE" within the config file
    str = cf->getString (ret, (char *)"key_TARGETVOCALIZE");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CG. Searched for key_TARGETVOCALIZE.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TARGETVOCALIZE = getKey (str, 'V');

    //@ Search for "key_ViewZoomCycler" within the config file
    str = cf->getString (ret, (char *)"key_ViewZoomCycler");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CH. Searched for key_ViewZoomCycler.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_ViewZoomCycler = getKey (str, 'F');

    //@ Search for "key_ZoomFovCycle" within the config file
    str = cf->getString (ret, (char *)"key_ZoomFovCycle");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CH. Searched for key_ZoomFovCycle.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_ZoomFovCycle = getKey (str, 'F');

    //@ Search for "key_ZoomFovIn" within the config file
    str = cf->getString (ret, (char *)"key_ZoomFovIn");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CH. Searched for key_ZoomFovIn.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_ZoomFovIn = getKey (str, '[');

    //@ Search for "key_ZoomFovOut" within the config file
    str = cf->getString (ret, (char *)"key_ZoomFovOut");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CI. Searched for key_ZoomFovOut.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_ZoomFovOut = getKey (str, ']');

    //@ Search for "key_ToggleViewIntExt" within the config file
    str = cf->getString (ret, (char *)"key_ToggleViewIntExt");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CJ. Searched for key_ToggleViewIntExt.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_ToggleViewIntExt = getKey (str, 'V');

    //@ Search for "key_FlapsUp" within the config file
    str = cf->getString (ret, (char *)"key_FlapsUp");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CK. Searched for key_FlapsUp.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_FlapsUp = getKey (str, 'W');

    //@ Search for "key_FlapsDn" within the config file
    str = cf->getString (ret, (char *)"key_FlapsDn");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CL. Searched for key_FlapsDn.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_FlapsDn = getKey (str, 'Q');

    //@ Search for "key_WepAfterburner" within the config file
    str = cf->getString (ret, (char *)"key_WepAfterburner");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CM. Searched for key_WepAfterburner.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_WepAfterburner = getKey (str, 'A');

    //@ Search for "key_SpeedBrake" within the config file
    str = cf->getString (ret, (char *)"key_SpeedBrake");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CN. Searched for key_SpeedBrake.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_SpeedBrake = getKey (str, 'B');

    //@ Search for "key_Undercarriage" within the config file
    str = cf->getString (ret, (char *)"key_Undercarriage");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CO. Searched for key_Undercarriage.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_Undercarriage = getKey (str, 'G');

    //@ Search for "key_TrimRudderLeft" within the config file
    str = cf->getString (ret, (char *)"key_TrimRudderLeft");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CP. Searched for key_TrimRudderLeft.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TrimRudderLeft = getKey (str, 'L');

    //@ Search for "key_TrimRudderRight" within the config file
    str = cf->getString (ret, (char *)"key_TrimRudderRight");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CQ. Searched for key_TrimRudderRight.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TrimRudderRight = getKey (str, 'R');

    //@ Search for "key_TrimElevatorUp" within the config file
    str = cf->getString (ret, (char *)"key_TrimElevatorUp");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CR. Searched for key_TrimElevatorUp.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TrimElevatorUp = getKey (str, 'U');

    //@ Search for "key_TrimElevatorDn" within the config file
    str = cf->getString (ret, (char *)"key_TrimElevatorDn");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_TrimElevatorDn.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_TrimElevatorDn = getKey (str, 'D');

    //@ Search for "key_LookBK" within the config file
    str = cf->getString (ret, (char *)"key_LookBK");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_LookBK.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_LookBK = getKey (str, '2');

    //@ Search for "key_LookDn" within the config file
    str = cf->getString (ret, (char *)"key_LookDn");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_LookDn.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_LookDN = getKey (str, '/');

    //@ Search for "key_LookFD" within the config file
    str = cf->getString (ret, (char *)"key_LookFD");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_LookFD.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_LookFD = getKey (str, '8');

    //@ Search for "key_LookLT" within the config file
    str = cf->getString (ret, (char *)"key_LookLT");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_LookLT.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_LookLT = getKey (str, '4');

    //@ Search for "key_LookRT" within the config file
    str = cf->getString (ret, (char *)"key_LookRT");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_LookRT.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_LookRT = getKey (str, '6');

    //@ Search for "key_LookUP" within the config file
    str = cf->getString (ret, (char *)"key_LookUP");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_LookUP.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_LookUP = getKey (str, '5');

    //@ Search for "key_RadarZoomCycle" within the config file
    str = cf->getString (ret, (char *)"key_RadarZoomCycle");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_RadarZoomCycle.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_RadarZoomCycle = getKey (str, 'Z');

    //@ Search for "key_RadarZoomIn" within the config file
    str = cf->getString (ret, (char *)"key_RadarZoomIn");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_RadarZoomIn.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_RadarZoomIn = getKey (str, 'D');

    //@ Search for "key_RadarZoomOut" within the config file
    str = cf->getString (ret, (char *)"key_RadarZoomOut");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_RadarZoomOut.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_RadarZoomOut = getKey (str, 'D');

    //@ Search for "key_RadarOnOff" within the config file
    str = cf->getString (ret, (char *)"key_RadarOnOff");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_RadarOnOff.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_RadarOnOff = getKey (str, 'r');

    //@ Search for "key_HudOnOff" within the config file
    str = cf->getString (ret, (char *)"key_HudOnOff");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_HudOnOff.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_HudOnOff = getKey (str, 'h');

    //@ Search for "key_IffOnOff" within the config file
    str = cf->getString (ret, (char *)"key_IffOnOff");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_IffOnOff.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_IffOnOff = getKey (str, 'i');

    //@ Search for "key_HudLadderBarsOnOff" within the config file
    str = cf->getString (ret, (char *)"key_HudLadderBarsOnOff");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_HudLadderBarsOnOff.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_HudLadderBarsOnOff = getKey (str, 'l');

    //@ Search for "key_MapViewOnOff" within the config file
    str = cf->getString (ret, (char *)"key_MapViewOnOff");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapViewOnOff.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapViewOnOff = getKey (str, 'm');

    //@ Search for "key_MapZoomCycle" within the config file
    str = cf->getString (ret, (char *)"key_MapZoomCycle");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapZoomCycle.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapZoomCycle = getKey (str, 'z');

    //@ Search for "key_MapZoomIn" within the config file
    str = cf->getString (ret, (char *)"key_MapZoomIn");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapZoomIn.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapZoomIn = getKey (str, 'h');

    //@ Search for "key_MapZoomOut" within the config file
    str = cf->getString (ret, (char *)"key_MapZoomOut");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapZoomOut.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapZoomOut = getKey (str, 'h');

    //@ Search for "key_MapScrollEast" within the config file
    str = cf->getString (ret, (char *)"key_MapScrollEast");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapScrollEast.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapScrollEast = getKey (str, 'h');

    //@ Search for "key_MapScrollWest" within the config file
    str = cf->getString (ret, (char *)"key_MapScrollWest");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapScrollWest.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapScrollWest = getKey (str, 'h');

    //@ Search for "key_MapScrollNorth" within the config file
    str = cf->getString (ret, (char *)"key_MapScrollNorth");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapScrollNorth.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapScrollNorth = getKey (str, 'h');

    //@ Search for "key_MapScrollSouth" within the config file
    str = cf->getString (ret, (char *)"key_MapScrollSouth");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MapScrollSouth.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MapScrollSouth = getKey (str, 'h');

    //@ Search for "key_MumbleManagement" within the config file
    str = cf->getString (ret, (char *)"key_MumbleManagement");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MumbleManagement.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MumbleManagement = getKey (str, 'h');

    //@ Search for "key_MumblePtt" within the config file
    str = cf->getString (ret, (char *)"key_MumblePtt");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MumblePtt.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MumblePtt = getKey (str, 'h');

    //@ Search for "key_MumbleWhisper" within the config file
    str = cf->getString (ret, (char *)"key_MumbleWhisper");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_MumbleWhisper.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_MumbleWhisper = getKey (str, 'h');

    str = cf->getString (ret, (char *)"key_CommsMacro01");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro01.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro01 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro02");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro02.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro02 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro03");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro03.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro03 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro04");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro04.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro04 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro05");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro05.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro05 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro06");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro06.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro06 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro07");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro07.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro07 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro08");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro08.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro08 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro09");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro09.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro09 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro10");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro10.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro10 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro11");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro11.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro11 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro12");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro12.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro12 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro13");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro13.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro13 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro14");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro14.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro14 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro15");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro15.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro15 = getKey (str, '1');

    str = cf->getString (ret, (char *)"key_CommsMacro16");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_CommsMacro16.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_CommsMacro16 = getKey (str, '1');

    //@ Search for "key_GunCameraToggle" within the config file
    str = cf->getString (ret, (char *)"key_GunCameraToggle");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CK. Searched for key_GunCameraToggle.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_GunCameraToggle = getKey (str, 'C');

    //@ Search for "key_ThrustTripleModifier" within the config file
    str = cf->getString (ret, (char *)"key_ThrustTripleModifier");
    //@ Display some debugging information
    display ((char *)"load_configInterface() 150804CS. Searched for key_ThrustTripleModifier.", LOG_MOST);
    sprintf (DebugBuf, "%s", str); //@ Interpret str as a string and copy into DebugBuf[].
    display (DebugBuf, LOG_MOST);  //@ display contents of DebugBuf[].
    key_ThrustTripleModifier = getKey (str, 'F');

    //@ Search for "mouse_sensitivity" within the config file
    str = cf->getString (ret, (char *)"mouse_sensitivity");
    if (str == NULL)
        {
        mouse_sensitivity = 100;
        }
    else
        {
        mouse_sensitivity = atoi (str);
        }
    if (mouse_sensitivity < 70)
        {
        mouse_sensitivity = 70;
        }
    else if (mouse_sensitivity > 600)
        {
        mouse_sensitivity = 600;
        }
    str = cf->getString (ret, (char *)"mouse_reverse");
    if (str == NULL)
        {
        mouse_reverse = false;
        }
    else
        {
        mouse_reverse = (atoi (str) != 0);
        }
    str = cf->getString (ret, (char *)"mouse_relative");
    if (str == NULL)
        {
        mouse_relative = false;
        }
    else
        {
        mouse_relative = (atoi (str) != 0);
        }
    str = cf->getString (ret, (char *)"mouse_autorudder");
    if (str == NULL)
        {
        mouse_autorudder = 30;
        }
    else
        {
        mouse_autorudder = atoi (str);
        }
    if (mouse_autorudder < 0)
        {
        mouse_autorudder = 0;
        }
    else if (mouse_autorudder > 100)
        {
        mouse_autorudder = 100;
        }
    int mousebutton = 1;
    str = cf->getString (ret, (char *)"mouse_firecannon");
    if (str == NULL)
        {
        mousebutton = 1;
        }
    else
        {
        mousebutton = atoi (str);
        }
    if (mousebutton == 2)
        {
        mouse_firecannon = MOUSE_BUTTON_MIDDLE;
        }
    else if (mousebutton == 3)
        {
        mouse_firecannon = MOUSE_BUTTON_RIGHT;
        }
    else
        {
        mouse_firecannon = MOUSE_BUTTON_LEFT;
        }
    str = cf->getString (ret, (char *)"mouse_firemissile");
    if (str == NULL)
        {
        mousebutton = 3;
        }
    else
        {
        mousebutton = atoi (str);
        }
    if (mousebutton == 2)
        {
        mouse_firemissile = MOUSE_BUTTON_MIDDLE;
        }
    else if (mousebutton == 3)
        {
        mouse_firemissile = MOUSE_BUTTON_RIGHT;
        }
    else
        {
        mouse_firemissile = MOUSE_BUTTON_LEFT;
        }
    str = cf->getString (ret, (char *)"mouse_selectmissile");
    if (str == NULL)
        {
        mousebutton = 2;
        }
    else
        {
        mousebutton = atoi (str);
        }
    if (mousebutton == 2)
        {
        mouse_selectmissile = MOUSE_BUTTON_MIDDLE;
        }
    else if (mousebutton == 3)
        {
        mouse_selectmissile = MOUSE_BUTTON_RIGHT;
        }
    else
        {
        mouse_selectmissile = MOUSE_BUTTON_LEFT;
        }
    //@
    //@ Joystick Axis Section
    str = cf->getString (ret, (char *)"joystick_aileron");
    joystick_aileron = getJoystick (str, 0);
    str = cf->getString (ret, (char *)"joystick_elevator");
    joystick_elevator = getJoystick (str, 1);
    str = cf->getString (ret, (char *)"joystick_throttle");
    joystick_throttle = getJoystick (str, 2);
    str = cf->getString (ret, (char *)"joystick_rudder");
    joystick_rudder = getJoystick (str, 3);
    str = cf->getString (ret, (char *)"joystick_view_x");
    joystick_view_x = getJoystick (str, 4);
    str = cf->getString (ret, (char *)"joystick_view_y");
    joystick_view_y = getJoystick (str, 5);
    //@
    //@ Joystick Button Section
    str = cf->getString (ret, (char *)"joystick_FIREPRIMARY");
    joystick_FIREPRIMARY = getJoystick (str, 0);
    str = cf->getString (ret, (char *)"joystick_FIRESECONDARY");
    joystick_FIRESECONDARY = getJoystick (str, 1);
    str = cf->getString (ret, (char *)"joystick_DROPFLARE");
    joystick_DROPFLARE = getJoystick (str, 7);
    str = cf->getString (ret, (char *)"joystick_DROPCHAFF");
    joystick_DROPCHAFF = getJoystick (str, 8);
    str = cf->getString (ret, (char *)"joystick_WEAPONSELECT");
    joystick_WEAPONSELECT = getJoystick (str, 10);

    str = cf->getString (ret, (char *)"joystick_ViewZoomCycler");
    joystick_ViewZoomCycler = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_ZoomFovCycle");
    joystick_ZoomFovCycle = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_ZoomFOVin");
    joystick_ZoomFOVin = getJoystick (str, 100);

    str = cf->getString (ret, (char *)"joystick_ZoomFOVout");
    joystick_ZoomFOVout = getJoystick (str, 102);

    str = cf->getString (ret, (char *)"joystick_TargetCycle");
    joystick_TargetCycle = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_TargetNext");
    joystick_TargetNext = getJoystick (str, 101);
    str = cf->getString (ret, (char *)"joystick_TargetPrev");
    joystick_TargetPrev = getJoystick (str, 104);
    str = cf->getString (ret, (char *)"joystick_ThrustTripleModifier");
    joystick_ThrustTripleModifier = getJoystick (str, 11);
    str = cf->getString (ret, (char *)"joystick_ToggleExtIntView");
    joystick_ToggleExtIntView = getJoystick (str, 11);
    str = cf->getString (ret, (char *)"joystick_FlapsUP");
    joystick_FlapsUP = getJoystick (str, 4);
    str = cf->getString (ret, (char *)"joystick_FlapsDN");
    joystick_FlapsDN = getJoystick (str, 2);
    str = cf->getString (ret, (char *)"joystick_WEPorAfterburner");
    joystick_WEPorAfterburner = getJoystick (str, 5);
    str = cf->getString (ret, (char *)"joystick_SpeedBrake");
    joystick_SpeedBrake = getJoystick (str, 3);
    str = cf->getString (ret, (char *)"joystick_Undercarriage");
    joystick_Undercarriage = getJoystick (str, 12);
    str = cf->getString (ret, (char *)"joystick_TrimRudderLeft");
    joystick_TrimRudderLeft = getJoystick (str, 13);
    str = cf->getString (ret, (char *)"joystick_TrimRudderRight");
    joystick_TrimRudderRight = getJoystick (str, 14);
    str = cf->getString (ret, (char *)"joystick_TrimElevatorUp");
    joystick_TrimElevatorUp = getJoystick (str, 9);
    str = cf->getString (ret, (char *)"joystick_TrimElevatorDn");
    joystick_TrimElevatorDn = getJoystick (str, 6);
    str = cf->getString (ret, (char *)"joystick_LookBK");
    joystick_LookBK = getJoystick (str, 15);
    str = cf->getString (ret, (char *)"joystick_LookDN");
    joystick_LookDN = getJoystick (str, 16);
    str = cf->getString (ret, (char *)"joystick_LookFD");
    joystick_LookFD = getJoystick (str, 17);
    str = cf->getString (ret, (char *)"joystick_LookLT");
    joystick_LookLT = getJoystick (str, 18);
    str = cf->getString (ret, (char *)"joystick_LookRT");
    joystick_LookRT = getJoystick (str, 19);
    str = cf->getString (ret, (char *)"joystick_LookUP");
    joystick_LookUP = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_RadarZoomCycle");
    joystick_RadarZoomCycle = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_RadarZoomIn");
    joystick_RadarZoomIn = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_RadarZoomOut");
    joystick_RadarZoomOut = getJoystick (str, 20);

    str = cf->getString (ret, (char *)"joystick_RadarOnOff");
    joystick_RadarOnOff = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_HudOnOff");
    joystick_HudOnOff = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_IffOnOff");
    joystick_IffOnOff = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_HudLadderBarsOnOff");
    joystick_HudLadderBarsOnOff = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapViewOnOff");
    joystick_MapViewOnOff = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapZoomCycle");
    joystick_MapZoomCycle = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapZoomIn");
    joystick_MapZoomIn = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapZoomOut");
    joystick_MapZoomOut = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MumblePtt");
    joystick_MumblePtt = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapScrollEast");
    joystick_MapScrollEast = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapScrollWest");
    joystick_MapScrollWest = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapScrollNorth");
    joystick_MapScrollNorth = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_MapScrollSouth");
    joystick_MapScrollSouth = getJoystick (str, 20);
    str = cf->getString (ret, (char *)"joystick_TargetVocalize");
    joystick_TargetVocalize = getJoystick (str, 103);
    if (cf->buf [0] == 0)   // no file found
        {
        delete cf;
        return 0;
        }
    delete cf;
    return 1;
    } //@ end load_configInterface ()


    void StringToUpperCase(char *StringPointer)
    {
    while(*StringPointer != '\0')
        {
        *StringPointer = toupper(*StringPointer);
        StringPointer++;
        }
    }


#endif
