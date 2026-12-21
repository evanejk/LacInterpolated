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

/* This file includes the cockpit rendering methods. */


#include <stdio.h>
#include "cockpit.h"
#include "gl.h"
#include "glland.h"
#include "main.h"
#include "mathtab.h"
#include "mission.h"
#include "pilots.h"

#define BIG_BLIP 3
#define BIG_DIAMONDBLIP 5
#define BIG_TRIANGLEBLIP 4
#define TRIANGLE_BLIP 1
#define SQUARE_BLIP   2

extern bool AirfieldRepairRateNormalForBlueTeam;
extern bool AirfieldRepairRateNormalForRedTeam;
extern bool AirfieldRepairsAcceleratedForBlueTeam;
extern bool AirfieldRepairsAcceleratedForRedTeam;
extern bool AirfieldRepairsStoppedForBlueTeam;
extern bool AirfieldRepairsStoppedForRedTeam;
extern bool AllBlueTeamAirfieldsAreHeavilyDamaged;
extern bool AllRedTeamAirfieldsAreHeavilyDamaged;
extern bool CapsLockActive;
extern bool ClimbAngleExceedsMaxSustainable;
extern bool GunCameraActive;
extern bool InPacketContainsMumbleBroadcast;
extern bool InPacketContainsMumbleNarrowcast;
extern bool MumbleBroadcastRequested;
extern bool MumbleCurrentMissionBlueSubChannelRequested;
extern bool MumbleCurrentMissionRedSubChannelRequested;
extern bool MumbleIsAccessible;
extern bool MumbleManagement;
extern bool MumbleTransmissionRequested;
extern bool MumbleTunedToCurrentMissionChannel;
extern bool MumbleTunedToMyBlueMissionAndSubchannel;
extern bool MumbleTunedToMyRedMissionAndSubchannel;
extern bool NewSystemMessageNeedsScrolling;
extern bool OnTheGround;
extern bool PeerPacketReceivedInThisMissionState;
extern bool StrategicEnemyBomberBeyondRadarDisplay;
extern bool SystemMessageFlag;
extern bool TargetSelectNotYetInitialized;
extern bool WindNoiseOn;

extern unsigned char MissionObjectAirfieldBlue1;
extern unsigned char MissionObjectAirfieldRed1;
extern unsigned char MissionObjectAirfieldBlue2;
extern unsigned char MissionObjectAirfieldRed2;
extern unsigned char MissionObjectAirfieldBlue3;
extern unsigned char MissionObjectAirfieldRed3;
extern unsigned char MissionObjectAirfieldBlue4;
extern unsigned char MissionObjectAirfieldRed4;
extern unsigned char MissionObjectBatteryBlue1;
extern unsigned char MissionObjectBatteryRed1;
extern unsigned char MissionObjectBatteryBlue2;
extern unsigned char MissionObjectBatteryRed2;
extern unsigned char MissionObjectBatteryBlue3;
extern unsigned char MissionObjectBatteryRed3;
extern unsigned char MissionObjectBatteryBlue4;
extern unsigned char MissionObjectBatteryRed4;
extern unsigned char MissionObjectBattleshipBlue1;
extern unsigned char MissionObjectBattleshipRed1;
extern unsigned char MissionObjectBattleshipBlue2;
extern unsigned char MissionObjectBattleshipRed2;
extern unsigned char MissionObjectBattleshipBlue3;
extern unsigned char MissionObjectBattleshipRed3;
extern unsigned char MissionObjectBattleshipBlue4;
extern unsigned char MissionObjectBattleshipRed4;
extern unsigned char MissionObjectBunkerBlue1;
extern unsigned char MissionObjectBunkerRed1;
extern unsigned char MissionObjectBunkerBlue2;
extern unsigned char MissionObjectBunkerRed2;
extern unsigned char MissionObjectBunkerBlue3;
extern unsigned char MissionObjectBunkerRed3;
extern unsigned char MissionObjectBunkerBlue4;
extern unsigned char MissionObjectBunkerRed4;
extern unsigned char MissionObjectCarrierBlue1;
extern unsigned char MissionObjectCarrierRed1;
extern unsigned char MissionObjectCarrierBlue2;
extern unsigned char MissionObjectCarrierRed2;
extern unsigned char MissionObjectCarrierBlue3;
extern unsigned char MissionObjectCarrierRed3;
extern unsigned char MissionObjectCarrierBlue4;
extern unsigned char MissionObjectCarrierRed4;
extern unsigned char MissionObjectDestroyerBlue1;
extern unsigned char MissionObjectDestroyerRed1;
extern unsigned char MissionObjectDestroyerBlue2;
extern unsigned char MissionObjectDestroyerRed2;
extern unsigned char MissionObjectDestroyerBlue3;
extern unsigned char MissionObjectDestroyerRed3;
extern unsigned char MissionObjectDestroyerBlue4;
extern unsigned char MissionObjectDestroyerRed4;
extern unsigned char MissionObjectHqBlue;
extern unsigned char MissionObjectHqRed;
extern unsigned char MissionObjectRadarBlue1;
extern unsigned char MissionObjectRadarRed1;
extern unsigned char MissionObjectRadarBlue2;
extern unsigned char MissionObjectRadarRed2;
extern unsigned char MissionObjectRadarBlue3;
extern unsigned char MissionObjectRadarRed3;
extern unsigned char MissionObjectRadarBlue4;
extern unsigned char MissionObjectRadarRed4;
extern unsigned char MissionObjectRadarHqBlue;
extern unsigned char MissionObjectRadarHqRed;

extern unsigned char MumbleChannelPresumed;
extern unsigned char MyNetworkId;
extern unsigned char NetworkOpponent;
extern unsigned char NewestInPacketId;
extern unsigned char NewestMumblePacketId;
extern unsigned char PreviousMorseSender;
extern unsigned char Realm;
extern unsigned char SelectedMissionTarget;
extern unsigned char ServerMessageRecipient;

extern char CurrentMissionNumber;


extern unsigned int DisplayedAirSpeed;

extern char CommsMacro01String1[64];
extern char CommsMacro02String1[64];
extern char CommsMacro03String1[64];
extern char CommsMacro04String1[64];
extern char CommsMacro05String1[64];
extern char CommsMacro06String1[64];
extern char CommsMacro07String1[64];
extern char CommsMacro08String1[64];
extern char CommsMacro09String1[64];
extern char CommsMacro10String1[64];
extern char CommunityHandle [20];
extern char DebugBuf[];
extern char MorseRadioMessageBuffer [];
extern char NetworkPlayerMumbleChannel[];
extern char ServerMessageBuffer[];
extern char SystemMessageBuffer0 [64];
extern char SystemMessageBuffer1 [64];
extern char SystemMessageBuffer2 [64];
extern char SystemMessageBufferA [64];

extern char PlayerIdStrings[10][9];

extern int16_t PriorServerMessageChecksum;
extern int16_t ServerMessageChecksumBuffer;

extern Uint32 DeltaTime;

extern int HudOnOff;
extern int HudLadderBarsOnOff;
extern int IffOnOff;
extern int NetworkTransmitTimer;
extern int MissionMumbleTimer[32];
extern int MissionNumber;
extern int MissionPacketTimer[32];
extern int MorsePanelHighlightTimer;  //@ Timer set when Morse characters are sent or received.
extern int NetworkMode;
extern int PlayerEngineType;
extern int RadarOnOff;
extern int RadarZoom;
extern int ServerMessageTimer;
extern int SkewViewUp;
extern int StrategicWarningTimer;
extern int ThrottleReference;
extern int WindNoiseLevel;

extern long int MorsePanelActiveTimer;

extern unsigned int SystemMessageRepeatCounter;
extern unsigned int TapMenuTimer;

extern float DamageRatio;
extern float FratricideShameFactor;
extern float PanelInstrumentLeftEdge;
extern float PlayerAltitude;
extern float PlayerDamagePercent;
extern float PriorAltitude;
extern float ScreenFOVx;
extern float SeaLevel;
extern float TargetAltitude;
extern float TrueAirSpeed;
extern float YJitter;
extern CTexture CockpitDash;

Cockpit::Cockpit ()
    {
    flarewarning = 0;
    chaffwarning = 0;
    }

void Cockpit::cockpitvertex (float phi, float gamma) //@ HUD projection
   {
   //@
   //@  Stop rotating the cockpit when the aircraft rolls since the pilot's
   //@  eyes roll at the same rate.
   //@
   float fpt = -fplayer->theta + 180;
   float sinfpt = SIN(fpt), cosfpt = COS(fpt);
   float x = cosfpt * phi + sinfpt * gamma + 180; // x moves all ladder bars left/right onscreen
   float y = sinfpt * phi - cosfpt * gamma + 180; // y moves all ladder bars up/down onscreen
   glVertex3f (10*SIN(x),10*SIN(y),-10*COS(x)*COS(y));
   } //@ end Cockpit::cockpitvertex ()

void Cockpit::drawBlip(int shape, float x, float y, float z, unsigned char r, unsigned char g, unsigned char b)
    {
    float blipsize;
    float bigblipsize;
    float hugeblipsize;
    if (!(NetworkMode & 128))
       { //@ Normal video mode
       blipsize = 0.02;
       bigblipsize = 0.04;
       hugeblipsize = 0.10;
       }
    else
       {
       blipsize = 0.04;
       bigblipsize = 0.07;
       hugeblipsize = 0.11;
       }
    int alpha = 200;
    CColor color;
    glColor4ub (r, g, b, alpha);
    glBegin (GL_QUADS);
    switch (shape)
        {
        case BIG_BLIP:
            glVertex3f (x + bigblipsize, y + bigblipsize, z);
            glVertex3f (x + bigblipsize, y - bigblipsize, z);
            glVertex3f (x - bigblipsize, y - bigblipsize, z);
            glVertex3f (x - bigblipsize, y + bigblipsize, z);
            glVertex3f (x + bigblipsize, y + bigblipsize, z);
            break;
        case BIG_DIAMONDBLIP:
            glVertex3f (x, y + hugeblipsize, z);
            glVertex3f (x  -   hugeblipsize, y, z);
            glVertex3f (x, y - hugeblipsize, z);
            glVertex3f (x  +   hugeblipsize, y, z);
            glVertex3f (x, y + hugeblipsize, z);
            break;
        case BIG_TRIANGLEBLIP:
            glVertex3f (x, y + bigblipsize, z);
            glVertex3f (x +    bigblipsize, y - hugeblipsize, z);
            glVertex3f (x -    bigblipsize, y - hugeblipsize, z);
            glVertex3f (x, y + bigblipsize, z);
            break;
        case SQUARE_BLIP:
            glVertex3f (x + blipsize, y + blipsize, z);
            glVertex3f (x + blipsize, y - blipsize, z);
            glVertex3f (x - blipsize, y - blipsize, z);
            glVertex3f (x - blipsize, y + blipsize, z);
            glVertex3f (x + blipsize, y + blipsize, z);
            break;
        case TRIANGLE_BLIP:
            glVertex3f (x, y + blipsize, z);
            glVertex3f (x +    blipsize, y - blipsize, z);
            glVertex3f (x -    blipsize, y - blipsize, z);
            glVertex3f (x, y + blipsize, z);
        default:
            abort();
        }
    glEnd ();
    } //@ end Cockpit::drawBlip()

//
// Cockpit::drawChassis()
//
// This function draws the dark trapezoidal structure upon which all of the
// cockpit instruments are mounted.
//
void Cockpit::drawChassis ()
    {
    extern int SkewViewUp;
    extern float ScreenFOVx;
    float xl;
    float yl;
    float yf;
    float zf;

    //@ The following four variable settings determine chassis geometry:
    if (NetworkMode & 1024)
       { // Get here if configured for WW2-era cockpit (complex graphics)
       yf = -3.3 - (float)SkewViewUp / 2.5; //@ Chassis elevation up/down on screen. Was -5.0
       zf = -6.0 * ScreenFOVx;               //@ Distance forward/back from player's eyes. Was -8.0
       xl = 4.0; //@ Width of cockpit chassis image. Was 6.5
       }
    else
       { // Get here if configured for modern "glass cockpit" (simpler graphics)
       yf = -5.0 - (float)SkewViewUp / 2.5; //@ Chassis elevation. Was -6.65
       zf = -8.0 * ScreenFOVx;               //@ Chassis size
       xl = 6.5; //@ Width of cockpit chassis image
       }
    yl = 1.90;  //@ Height of cockpit chassis image. was 1.90
    //@
    //@ Simulate turbulence during high-g turns by jittering the value of yf.
    //@ This will cause the chassis to "bounce" up and down a bit:
    //@
    YJitter = 0;
    if (blackout > 30.0)
       {
       yf *= (1.0 + ((blackout - 30.0) / 5000.0));
       if (myrandom(100) < 20)
          {
          YJitter = ((float)(myrandom(100)) * 0.001);
          }
       yf -= YJitter;
       }
    glEnable (GL_ALPHA_TEST);
    // Draw Chassis outline on the HUD.
    // Set a dark grey color:
    glColor4ub (40, 40, 40, 128); //@ Red, Green, Blue, Intensity
       glBegin (GL_POLYGON);
       glTexCoord2d (0,0);
       //@
       //@ Begin a list of vertices defining the polygon shape of
       //@ our cockpit chassis:
       //@
       glVertex3f (-xl -4, yf - yl, zf);        //@ Vertex 1: Lower Left edge of screen
       glVertex3f (-xl -3.4, (yf - yl +1.7), zf); //@ Vertex 2:
       glVertex3f (-xl +1, yf + yl + 0.1, zf);        //@ Vertex 3: Upper left corner.
       glVertex3f (xl -1, yf + yl + 0.1, zf);         //@ Vertex 4: Upper right corner.
       glVertex3f (xl +3.4 , (yf - yl +1.7), zf); //@ Vertex 4:
       glVertex3f (xl +4 , yf - yl, zf);        //@ Vertex 5: Lower Right edge of screen
       glVertex3f (-xl -4, yf - yl, zf);        //@ Last Vertex duplicates first to close polygon
       glEnd (); //@ End the list of polygon vertices shaping our chassis

    //
    // Draw Morse Code Radio Panel. Set its color first.
    // Adjust green component dynamically with a timer, triggered by new text radio keystrokes.
    // We want it to be brightest immediately after each new text radio keystroke, fading out
    // after a few seconds. We also want it brighter overall if CapsLockActive:
    if (CapsLockActive)
       { //@ Get here if CapsLockActive. Brighten the green color component.
       glColor4ub (3, (70 + MorsePanelHighlightTimer/16), 4, 128); //@ Red, Green, Blue, Intensity
       }
    else
       { //@ Get here if CapsLockActive is false. Diminish the green color component.
       glColor4ub (43, (43 + MorsePanelHighlightTimer/16), 43, 128); //@ Red, Green, Blue, Intensity
       }
       //@ Now draw the upper of two overlapping polygons to make the shape interesting:
       if (camera == 0) //@ We only draw Morse Code Radio in forward view.
          {
          if (NetworkMode & 1024)
             { // Position Morse Code Radio for WW2 cockpit
             glBegin (GL_POLYGON);
             glTexCoord2d (0,0);
             glVertex3f ((-xl +8.0)*0.450,   (yf - yl -15.0)*0.2, zf);        //@ Vertex 1: Lower Left corner of shape
             glVertex3f ((-xl +8.5)*0.450,   (yf + yl -17.0)*0.2, zf);        //@ Vertex 3: Upper left corner. Was -21.4
             glVertex3f ( (xl +2.0)*0.450,   (yf + yl -17.0)*0.2, zf);        //@ Vertex 4: Upper right corner.
             glVertex3f ( (xl +2.5)*0.450,   (yf - yl -15.0)*0.2, zf);        //@ Vertex 5: Lower Right corner of shape
             glVertex3f ((-xl +8.5)*0.450,   (yf - yl -15.0)*0.2, zf);        //@ Last Vertex duplicates first to close polygon
             //@ Now draw the lower of two overlapping polygons to make the shape interesting:
             glVertex3f ((-xl +6.9)*0.450,   (yf - yl -16.5)*0.2, zf);        //@ Vertex 1: Lower Left corner of shape
             glVertex3f ((-xl +6.9)*0.450,   (yf + yl -18.0)*0.2, zf);        //@ Vertex 3: Upper left corner. Was -21.4
             glVertex3f ( (xl +3.5)*0.450,   (yf + yl -18.0)*0.2, zf);        //@ Vertex 4: Upper right corner.
             glVertex3f ( (xl +3.5)*0.450,   (yf - yl -16.5)*0.2, zf);        //@ Vertex 5: Lower Right corner of sjape
             glVertex3f ((-xl +6.9)*0.450,   (yf - yl -16.5)*0.2, zf);        //@ Last Vertex duplicates first to close polygon
             glEnd (); //@ End the list of polygon vertices shaping Morse Code Radio
             }
          else
             { // /Position Morse Code Radio for glass cockpit
             glBegin (GL_POLYGON);
             glTexCoord2d (0,0);
             glVertex3f ((-xl +12.3)*0.450,   (yf - yl -21.0)*0.2, zf);        //@ Vertex 1: Lower Left edge of shape
             glVertex3f ((-xl +12.8)*0.450,   (yf + yl -21.4)*0.2, zf);        //@ Vertex 3: Upper left corner.
             glVertex3f ( (xl +11.1)*0.200,   (yf + yl -21.4)*0.2, zf);        //@ Vertex 4: Upper right corner.
             glVertex3f ( (xl +12.3)*0.200,   (yf - yl -21.0)*0.2, zf);        //@ Vertex 5: Lower Right edge of shape
             glVertex3f ((-xl +10.3)*0.450,   (yf - yl -21.0)*0.2, zf);        //@ Last Vertex duplicates first to close polygon
             glVertex3f ((-xl +10.3)*0.450,   (yf - yl -22.0)*0.2, zf);        //@ Vertex 1: Lower Left edge of shape
             glVertex3f ((-xl +10.3)*0.450,   (yf + yl -23.0)*0.2, zf);        //@ Vertex 3: Upper left corner.
             glVertex3f ( (xl +11.0)*0.273,   (yf + yl -23.0)*0.2, zf);        //@ Vertex 4: Upper right corner.
             glVertex3f ( (xl +11.0)*0.273,   (yf - yl -22.0)*0.2, zf);        //@ Vertex 5: Lower Right edge of shape
             glVertex3f ((-xl +10.3)*0.450,   (yf - yl -22.0)*0.2, zf);        //@ Last Vertex duplicates first to close polygon
             glEnd (); //@ End the list of polygon vertices shaping Morse Code Radio
             }
          }
    } //@ End Cockpit::drawChassis();

void Cockpit::drawCounter ()
    {
    CColor blue (0, 100, 255);
    CColor red (255, 0, 0);
    CColor grey (160, 160, 160);
    CColor yellow (255, 255, 0);
    CColor yellow1 (200, 200, 0);
    CColor yellow2 (170, 170, 0);
    CColor purple (255, 000, 255);
    CColor white (255,255,255);
    CColor green (0, 255, 0);
    CColor black (0, 0, 0);
    extern float ScreenFOVx;
    extern float SeaLevel;
    int i;
    char buf [STDSIZE];
    float xf = 2.8F, yf = -1.0F, zf = -4.0F * ScreenFOVx;
    bool flarewarn = false, chaffwarn = false;
    static int16_t ServerMessageChecksum = 0;
    ServerMessageTimer += dt;
    char *ServerMessagePointer = &ServerMessageBuffer[0];
    //@
    //@ Check to see if the server has recently sent us any new data in the
    //@ ServerMessageBuffer[] array:
    //@
    if (ServerMessageTimer < 20000)
       { //@ Get here if GetNetworkApiPacket() or any other process has recently reset the ServerMessageTimer with new data in ServerMessageBuffer[]
       if (ServerMessageBuffer[0])
          { //@ Get here if SystemMessageBuffer[] hasn't been erased by timer expiration. We need to display it.
          if (MyNetworkId%2)
             { //@ Get here if player is on the RedTeam
             if (ServerMessageRecipient == 13 || ServerMessageRecipient == MyNetworkId || ServerMessageRecipient == 0 || ServerMessageRecipient == 12)
                { //@ Message addressed player directly, or everybody, or RedTeam
                //@
                //@ Calculate a simple checksum of the ServerMessage just received:
                //@
                while (*ServerMessagePointer != 0)
                   { //@ Loop thru every character in ServerMessageBuffer until we find its end marker
                   ServerMessageChecksum += *ServerMessagePointer;
                   ServerMessagePointer++;
                   }
                if (PriorServerMessageChecksum != ServerMessageChecksum)
                   { //@ Get here if this ServerMessage is different from the prior one.
                   //@ Display this ServerMessage until ServerMessageTimer expires
                   font1->drawTextCentered (xf*1.0 -3.0, (yf)*-16, zf * 0.70, ServerMessageBuffer, &black);
                   }
                ServerMessageChecksumBuffer = ServerMessageChecksum; //@ Preserve current checksum for later comparison
                ServerMessageChecksum = 0; //@ Make new calculations start over as appropriate.
                }
             } //@ End RedTeam handler for SystemMessage display
          else
             { //@ Get here if player is on the BlueTeam
             if (ServerMessageRecipient == 13 || ServerMessageRecipient == MyNetworkId || ServerMessageRecipient == 0 || ServerMessageRecipient == 11)
                { //@ Message addressed player directly, or everybody, or BlueTeam
                //@
                //@ Calculate a simple checksum of the ServerMessage just received:
                //@
                while (*ServerMessagePointer != 0)
                   { //@ Loop thru every character in ServerMessageBuffer until we find its end marker
                   ServerMessageChecksum += *ServerMessagePointer;
                   ServerMessagePointer++;
                   }
                if (PriorServerMessageChecksum != ServerMessageChecksum)
                   { //@ Get here if this ServerMessage is different from the prior one.
                   //@ Display this ServerMessage until ServerMessageTimer expires
                   font1->drawTextCentered (xf*1.0 -3.0, (yf)*-16, zf * 0.70, ServerMessageBuffer, &black);
                   }
                ServerMessageChecksumBuffer = ServerMessageChecksum; //@ Preserve current checksum for later comparison
                ServerMessageChecksum = 0; //@ Make new calculations start over as appropriate.
                }
             } //@ End BlueTeam handler for SystemMessage display
          } //@ End logic displaying SystemMessage text every pass until timer expires
       else
          {
          //display ((char *)"Cockpit::drawCounter() Nothing in ServerMessageBuffer[0].", LOG_MOST);
          }
       }
    else
       { //@ Get here after the ServerMessageTimer expires
       ServerMessageBuffer[0] = 0; //@ Erase the ServerMessage.
       PriorServerMessageChecksum =  ServerMessageChecksumBuffer; //@ Save checksum to help us determine when the next one is different.
       }

    //@
    //@ Check to see if the Morse Code Radio has been active recently. If so, update
    //@ the value of the MorsePanelActiveTimer toward its 5-minute expiration, which
    //@ is used to prompt new players (with CommunityHandles commencing with "NEW")
    //@ with guidance to press "CAPS LOCK" in order to respond via Morse Code Radio:
    //@
    if (MorsePanelActiveTimer > 0)
       {
       MorsePanelActiveTimer-= DeltaTime;
       }

    //@
    //@ Now, if the MorsePanelHighlightTimer is set higher than 40,
    //@ Diminish it slowly, which will slowly dim the Morse Panel.
    //@ In order to do this very slowly but without much impact on
    //@ performance and without underflowing the integer arithmetic
    //@ when dealing with the very small timing intervals that result
    //@ from today's fast processors, we have to get tricky with this
    //@ timer management: We will first subract a small fraction of
    //@ DeltaTime, and then we will add a slightly smaller fraction
    //@ of DeltaTime back in, as follows:
    //@
    MorsePanelHighlightTimer -= DeltaTime/8;
    if (MorsePanelHighlightTimer < 40)
       { //@ Get here if our timer has dimmed our MorsePanel too much
       MorsePanelHighlightTimer = 40; //@ We like that MorsePanel at least this bright.
       }
    for (i = 0; i < maxmissile; i ++)
        {
        if (missile [i]->active)
            {
            if (missile [i]->target == fplayer)
                {
                if (missile [i]->id <= BOMB01)
                    {
                    flarewarn = true;
                    }
                else
                    {
                    chaffwarn = true;
                    }
                }
            }
        }
    if (flarewarn && game == GAME_PLAY)
        {
        if (flarewarning <= 0)
            {
            flarewarning = 10 * timestep;
            sound->play (SOUND_BEEP2, false); //@ Should change this to new sound for flare warning.
            }
        flarewarning -= dt;
        }
    if (chaffwarn && game == GAME_PLAY)
        {
        if (chaffwarning <= 0)
            {
            chaffwarning = 10 * timestep;
            sound->play (SOUND_BEEP1, false); //@ Should change this to new sound for chaff warning.
            }
        chaffwarning -= dt;
        }
    //@
    //@ Display status of GunCamera:
    //@
    //@
    if (GunCameraActive)
       {
       sprintf (buf, "C");
       font1->drawTextCentered (xf*10, (yf-1.00)*10, zf, buf, &yellow);
       }
    else
       {
       sprintf (buf, "C");
       font1->drawTextCentered (xf*10, (yf-1.00)*10, zf, buf, &grey);
       }
    //@
    //@ Display status of Flaps, fplayer->SpeedBrakes, WEP, and Undercarriage
    //@ on the HUD.
    if (fplayer->FlapsLevel)
       { //@ Get here if flaps are active. Display with negative number.
       sprintf (buf, "FLAPS: -%d", fplayer->FlapsLevel);
       }
    else
       { //@ Get here if flaps are inactive. Display positive number:
       sprintf (buf, "FLAPS:  0");
       }
    font1->drawTextCentered (xf*10.1, (yf-1.80)*10, zf, buf, &white);
    sprintf (buf, "SPEED BRAKE: %d", fplayer->SpeedBrake);
    font1->drawTextCentered (xf*10.83, (yf-1.5)*10.6, zf, buf, &white);
    if (MumbleIsAccessible)
       {
       sprintf (buf, "MUMBLE PANEL");
       font1->drawTextCentered (xf*5.5, (yf-1.5)*9.0, zf, buf, &white);
       }
    else
       {
#ifndef STEAMDECK
       // if NOT on SteamDeck, alert pilot that Mumble is not installed
       sprintf (buf, "MUMBLE NOT INSTALLED");
       font1->drawTextCentered (xf*5.9, (yf-1.5)*9.0, zf, buf, &grey);
#else
       // if on SteamDeck, we don't know if Mumble is installed or not
       sprintf (buf, "    MUMBLE PANEL    "); // Grey "MUMBLE PANEL" indicator
       font1->drawTextCentered (xf*5.9, (yf-1.5)*9.0, zf, buf, &grey);
#endif
       }
    switch (MumbleChannelPresumed)
       {
       case 1:
           { //@ Channel M1-All
           strncpy (buf, CommsMacro01String1, 64 );
           MumbleTunedToMyBlueMissionAndSubchannel = false;
           MumbleTunedToMyRedMissionAndSubchannel = false;
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE01)
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &purple);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              }
           break;
           }
       case 2:
           { //@ Channel M1-Blue
           strncpy (buf, CommsMacro02String1, 64 );
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE01 && (MyNetworkId %2 == 0))
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &blue);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyBlueMissionAndSubchannel = true;
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              }
           break;
           }
       case 3:
           { //@ Channel M1-Red
           strncpy (buf, CommsMacro03String1, 64 );
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE01 && MyNetworkId%2)
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &red);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyRedMissionAndSubchannel = true;
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              }
           break;
           }
       case 4:
           { //@ Channel M2-All
           strncpy (buf, CommsMacro04String1, 64 );
           MumbleTunedToMyBlueMissionAndSubchannel = false;
           MumbleTunedToMyRedMissionAndSubchannel = false;
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE02)
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &purple);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              }
           break;
           }
       case 5:
           { //@ Channel M2-Blue
           strncpy (buf, CommsMacro05String1, 64 );
           if ((CurrentMissionNumber == MISSION_NETWORKBATTLE02) && (MyNetworkId %2 == 0))
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &blue);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyBlueMissionAndSubchannel = true;
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              }
           break;
           }
       case 6:
           { //@ Channel M2-Red
           strncpy (buf, CommsMacro06String1, 64 );
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE02 && MyNetworkId%2)
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &red);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyRedMissionAndSubchannel = true;
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              }
           break;
           }
       case 7:
           { //@ Channel M3-All
           strncpy (buf, CommsMacro07String1, 64 );
           MumbleTunedToMyBlueMissionAndSubchannel = false;
           MumbleTunedToMyRedMissionAndSubchannel = false;
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE03)
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &purple);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              }
           break;
           }
       case 8:
           { //@ Channel M3-Blue
           strncpy (buf, CommsMacro08String1, 64 );
           if ((CurrentMissionNumber == MISSION_NETWORKBATTLE03) && (MyNetworkId %2 == 0))
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &blue);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyBlueMissionAndSubchannel = true;
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              }
           break;
           }
       case 9:
           { //@ Channel M3-Red
           strncpy (buf, CommsMacro09String1, 64 );
           if (CurrentMissionNumber == MISSION_NETWORKBATTLE03 && MyNetworkId%2)
              {
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &red);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyRedMissionAndSubchannel = true;
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              }
           break;
           }
       case 10:
           { //@ Channel Root
           MumbleTunedToMyBlueMissionAndSubchannel = false;
           MumbleTunedToMyRedMissionAndSubchannel = false;
           strncpy (buf, CommsMacro10String1, 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       case 32:
           { //@ HEAD TO HEAD
           MumbleTunedToMyBlueMissionAndSubchannel = false;
           MumbleTunedToMyRedMissionAndSubchannel = false;
           strncpy (buf, "X/H2H CHANNEL", 64 );
           font1->drawText (xf*3.7, (yf-22.5), zf, buf, &purple);
           break;
           }
       case 90:
           { //@ Get here if LAC's relationship with Mumble is unknown
           strncpy (buf, "MUMBLE UNRESPONSIVE", 64 );
           font1->drawText (xf*3.0, (yf-22.5), zf, buf, &grey);
           // strncpy (buf, "PLEASE INSTALL MUMBLE.", 64 );
           // font1->drawText (xf*3.1, (yf-23.5), zf, buf, &grey);
           break;
           }
       case 91:
           { //@ Get here if Mumble is not installed.
           strncpy (buf, "PLEASE INSTALL MUMBLE", 64 );
           font1->drawText (xf*3.0, (yf-22.5), zf, buf, &grey);
           // strncpy (buf, "PLEASE INSTALL MUMBLE.", 64 );
           // font1->drawText (xf*3.1, (yf-23.5), zf, buf, &grey);
           break;
           }
       case 92:
           { //@ Get here in special circumstances involving Mumble
           strncpy (buf, "MUMBLE INACCESSIBLE.", 64 );
           font1->drawText (xf*3.1, (yf-22.5), zf, buf, &grey);
           break;
           }
       case 93:
           { //@ Get here if LAC is not authorized to manage Mumble
           // Update Mumble Panel with "MUMBLE NOT MANAGED"
           strncpy (buf, "MUMBLE NOT MANAGED.", 64 );
           font1->drawText (xf*3.1, (yf-22.5), zf, buf, &grey);
           if (OnTheGround || fplayer->FuelLevel > 94 || fplayer->FuelLevel < 6)
              {
              // Get here if Mumble is installed but LAC is not configured to
              // manage it, and if full fuel tanks indicate we are at or near
              // the beginning of a typical mission. This is a good time to
              // display guidance for new players about manually connecting
              // mumble. This messages goes across the top of cockpit:
              strncpy (buf, "WE SEE THAT YOU HAVE INSTALLED MUMBLE, BUT LAC IS NOT", 64 );
              font1->drawText ((xf*3.1 - 65), (yf+33.0), zf, buf, &white);
              strncpy (buf, "MANAGING IT. YOU MUST MANUALLY CONNECT MUMBLE WITH OUR", 64 );
              font1->drawText ((xf*3.1 - 23.5), (yf+33.0), zf, buf, &white);
              strncpy (buf, "SERVER AT LINUXAIRCOMBAT.COM", 64 );
              font1->drawText ((xf*3.1 + 20), (yf+33.0), zf, buf, &white);
              }
           break;
           }
       case 94:
           { //@ Get here for special cases
           strncpy (buf, "MISSIONCAST", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       case 95:
           { //@ Get here for special cases
           strncpy (buf, "TEAMCAST", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       case 96:
           { //@ Get here for special cases
           strncpy (buf, "EXPERIMENTAL", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &white);
           break;
           }
       case 97:
           { //@ Get here when a promoted player activates the "Secret Channel" command
           strncpy (buf, "SECRET", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       case 98:
           { //@ Get here when operator issues channel change requests too rapidly
           strncpy (buf, "UNCHANGED", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       case 99:
           { //@ Get here if the operator has customized the Comms Macro in use so we don't know what he wants.
           strncpy (buf, "UNKNOWN", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       case 100:
           { //@ Get here for TeamCast channel of all regular missions beyond 3:
           if (MyNetworkId%2)
              { //@ RedTeam
              if (CurrentMissionNumber >= 23)
                 {
                 sprintf (buf, "REALM%.2dM%dRED", Realm, (CurrentMissionNumber - 20));
                 }
              else
                 {
                 sprintf (buf, "REALM%.2dM%dRED", Realm, (CurrentMissionNumber - 19));
                 }
             if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &red);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyRedMissionAndSubchannel = true;
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToCurrentMissionChannel = false;
              }
           else
              { //@ BlueTeam
              if (CurrentMissionNumber >= 23)
                 {
                 sprintf (buf, "REALM%.2dM%dBLUE", Realm, (CurrentMissionNumber - 20));
                 }
              else
                 {
                 sprintf (buf, "REALM%.2dM%dBLUE", Realm, (CurrentMissionNumber - 19));
                 }
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &blue);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyBlueMissionAndSubchannel = true;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              MumbleTunedToCurrentMissionChannel = false;
              }
           break;
           }
       case 101:
           { //@ Get here for MissionCast channel of all regular missions beyond 3:
           if (CurrentMissionNumber >= 23)
              {
              sprintf (buf, "REALM%.2dM%d", Realm, (CurrentMissionNumber - 20));
              }
           else
              {
              sprintf (buf, "REALM%.2dM%d", Realm, (CurrentMissionNumber - 19));
              }
           if (MumbleIsAccessible)
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &purple);
              }
           else
              {
              font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
              }
           MumbleTunedToMyBlueMissionAndSubchannel = false;
           MumbleTunedToMyRedMissionAndSubchannel = false;
           MumbleTunedToCurrentMissionChannel = true;
           break;
           }
       case 102:
           { //@ Get here for Opposition channel of all regular missions beyond 3:
           if (MyNetworkId%2)
              { //@ RedTeam
              if (CurrentMissionNumber >= 23)
                 {
                 sprintf (buf, "REALM%.2dM%dBLUE", Realm, (CurrentMissionNumber - 20));
                 }
              else
                 {
                 sprintf (buf, "REALM%.2dM%dBLUE", Realm, (CurrentMissionNumber - 19));
                 }
             if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyRedMissionAndSubchannel = false;
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToCurrentMissionChannel = false;
              }
           else
              { //@ BlueTeam
              if (CurrentMissionNumber >= 23)
                 {
                 sprintf (buf, "REALM%.2dM%dRED", Realm, (CurrentMissionNumber - 20));
                 }
              else
                 {
                 sprintf (buf, "REALM%.2dM%dRED", Realm, (CurrentMissionNumber - 19));
                 }
              if (MumbleIsAccessible)
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              else
                 {
                 font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
                 }
              MumbleTunedToMyBlueMissionAndSubchannel = false;
              MumbleTunedToMyRedMissionAndSubchannel = false;
              MumbleTunedToCurrentMissionChannel = false;
              }
           break;
           }
       default:
           { //@ Get here when something has gone wrong with our channel change attempt.
           strncpy (buf, "UNDEFINED COMM ERROR", 64 );
           font1->drawText (xf*3.75, (yf-1.5)*9.5, zf, buf, &grey);
           break;
           }
       } //@ end switch (MumbleChannelPresumed)
    PlayerDamagePercent = 100 * (1-(fplayer->Durability / fplayer->maxDurability));
    sprintf (buf, "DAMAGE:   %3.0f", PlayerDamagePercent);
    if (fplayer->Durability == fplayer->maxDurability)
       {
       font1->drawTextCentered (xf*10.58, (yf-1.35)*10.66, zf, buf, &white);
       }
    else
       {
       font1->drawTextCentered (xf*10.58, (yf-1.35)*10.66, zf, buf, &grey);
       }
    if (NewSystemMessageNeedsScrolling)
       { //@ Get here once each time it's appropriate to scroll SystemMessageBuffers
       if (strcmp (SystemMessageBufferA, SystemMessageBuffer0))
          {  //@ Get here only if Info in SystemBufferA has changed.
          SystemMessageRepeatCounter = 1;
          strncpy (SystemMessageBuffer2, SystemMessageBuffer1, 64);
          strncpy (SystemMessageBuffer1, SystemMessageBuffer0, 64);
          strncpy (SystemMessageBuffer0, SystemMessageBufferA, 64);
          }
       else
          {  //@ Get here each time we are asked to repeat the same exact message.
          SystemMessageRepeatCounter++;
          }
       NewSystemMessageNeedsScrolling = false;
       }
    //@ Display SystemMessageRepeatCounter on cockpit, adjacent last line of SystemMessage Panel:
    sprintf (DebugBuf, "%d", SystemMessageRepeatCounter);
    font1->drawText (PanelInstrumentLeftEdge -9, (yf-2.3)*10, zf, DebugBuf, &yellow);
    //@ Display SystemMessageBuffer0 and SystemMessageBuffer1 in two adjacent lines of text on cockpit panel
    font1->drawText (-47.0F, (yf-2.1)*10, zf, SystemMessageBuffer2, &yellow2);
    font1->drawText (-47.0F, (yf-2.2)*10, zf, SystemMessageBuffer1, &yellow1);
    font1->drawText (-47.0F, (yf-2.3)*10, zf, SystemMessageBuffer0, &yellow);
    //@ Display Morse Radio Text on cockpit panel
    sprintf (DebugBuf, "%d", PreviousMorseSender);
    if (PreviousMorseSender %2)
       { //@ Get here if PreviousMorseSender was on RedTeam
       font1->drawText (12.2F, (yf-1.1)*10, zf * 0.80, DebugBuf, &red);
       }
    else
       { //@ Get here if PreviousMorseSender was on BlueTeam
       font1->drawText (12.2F, (yf-1.1)*10, zf * 0.80, DebugBuf, &blue);
       }
    font1->drawText (16.0F, (yf-3.7)*10, zf * 1.7, MorseRadioMessageBuffer, &yellow);
    sprintf (buf, "FUEL:   %4.0f", fplayer->FuelLevel);
    if (fplayer->FuelLevel > 20)
       { //@ Get here if FuelLevel is higher than 20%
       font1->drawTextCentered (xf*10.32, (yf-1.2)*10.7, zf, buf, &white); //@ White "FUEL" text.
       }
    else
       { //@ Get here if FuelLevel is lower than 20%
       font1->drawTextCentered (xf*10.32, (yf-1.2)*10.7, zf, buf, &grey); //@ grey "FUEL" text
       }
    if (1)
       { //@ Get here for all missions using normal terrains not needing special altitude adjustment
       PlayerAltitude = (25.0 * (fplayer->tl->y + SeaLevel )) - 17.0;
       if (MissionNumber == 2)
          { //@ Tutorial Mission 2 requires altitude adjustment
          PlayerAltitude += 350; // Raise player's altitude display by 350 feet for this mission only.
          }
       if (CurrentMissionNumber == MISSION_NETWORKBATTLE05)
          { //@ MissionNetworkBattle05's flattish terrain requires an additional adjustment.
          PlayerAltitude -= 3000;
          }
       if (NetworkMode & 1024)
          { // Get here if LAC is configured for WW2 Cockpit (Complex graphics)
          // Display least significant 4 digits of player altitude at the top of the altimeter:
          unsigned int PlayerAltInt = (int)PlayerAltitude; // An integer representation is handy.
          sprintf (buf, "%04d", PlayerAltInt%10000); // Make sure it's the least significant 4 digits.
          font1->drawText (-10.22, (yf-0.77)*10, zf, buf, &grey);
          }
       else
          { // Get here if LAC is configured for modern glass cockpit (simpler graphics)
          sprintf (buf, "ALTITUDE: %5.0f", PlayerAltitude);
          font1->drawTextCentered (-29.0, (yf-1.56)*10, zf, buf, &white);
          }
       }
    else
       { //@ Get here for special altitude adjustment needed for MISSION_TUTORIAL2
       if (NetworkMode & 1024)
          { // WW2 Cockpit(complex graphics)
          sprintf (buf, "%05.0f", (25.0 * (fplayer->tl->y - SeaLevel*1.3 )) - 17.0);
          font1->drawText (-10.22, (yf-0.1)*10, zf, buf, &grey);
          }
       else
          { // Glass cockpit (simpler graphics)
          sprintf (buf, "ALTITUDE: %5.0f", (25.0 * (fplayer->tl->y - SeaLevel*1.3 )) - 17.0);
          font1->drawTextCentered (-29.0, (yf-1.56)*10, zf, buf, &white);
          }
       }
    DisplayedAirSpeed = (int) (fplayer->InertiallyDampenedPlayerSpeed / timestep * 35000.0F);
    if (!(NetworkMode & 1024))
        { // Configured for glass cockpit (simpler graphics)
        if (!OnTheGround)
          { //@ Get here if player aircraft is airborne. Use InertiallyDampenedPlayerSpeed
          float DegreesToRadiansFactor = 0.01745333;
          float AltitudeRatio = 1.0 + (0.5 * (fplayer->tl->y / MAXALTITUDE));
          int IAS = DisplayedAirSpeed / AltitudeRatio;
          float FloatGS = (float)DisplayedAirSpeed;
          FloatGS *= fabs(cos((fplayer->gamma)*DegreesToRadiansFactor));
          int GS = (int)FloatGS;
          sprintf (buf, "SPEED   TAS: %3d  IAS: %3d  GS: %3d", DisplayedAirSpeed, IAS, GS);
          }
       else
          { //@ Get here if player aircraft has landed. Use TrueAirSpeed.
          if (TrueAirSpeed < 500)
             {
             sprintf (buf, "SPEED:       %3.0f", TrueAirSpeed);
             }
          }
       font1->drawText (PanelInstrumentLeftEdge, (yf-1.45)*10, zf, buf, &white);
        }
    sprintf (buf, "AMMO %4d", fplayer->ammo);
    if (fplayer->ammo > 200)
       { //@ Get here if more than 200 rounds of ammo are available
       font1->drawText (25.0,  (yf-1.20)*10, zf, buf, &white); //@ White "AMMO" text
       }
    else
       { //@ Get here if ammo level falls below 200 rounds
       font1->drawText (25.0,  (yf-1.20)*10, zf, buf, &grey); //@ Grey "AMMO" text
       }
    //@ Draw Airfield Status Indicator if We still have support of our HQ airfield in online missions:
    if (
        (FratricideShameFactor < 40000) &&
            (
            CurrentMissionNumber == MISSION_HEADTOHEAD00    ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE01 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE02 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE03 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE04 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE05 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE06 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE07 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE08 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE09 ||
            CurrentMissionNumber == MISSION_NETWORKBATTLE10
            )
       )
       { //@ Get here during the last 500 ms of each second during online, multi-user missions.
       if (MyNetworkId%2)
          { //@ Get here if we are a member of RedTeam
          sprintf (buf, "HQ STATUS: %5.0f ", (ThreeDObjects[MissionObjectHqRed]->Durability / ThreeDObjects[MissionObjectHqRed]->maxDurability) * 100.0 );
          if (ThreeDObjects[MissionObjectHqRed]->Durability >= ThreeDObjects[MissionObjectHqRed]->maxDurability)
             { //@ Get here if our airfield is undamaged
             font1->drawTextCentered (15.0,  (yf-0.80)*18, zf*1.00, buf, &red);
             }
          else
             { //@ Get here if our airfield is damaged
             font1->drawTextCentered (15.0,  (yf-0.80)*18, zf*1.00, buf, &red);
             if (AirfieldRepairRateNormalForRedTeam)
                {
                sprintf (buf, "1X");
                font1->drawTextCentered (23.5,  (yf-0.80)*18, zf*1.00, buf, &red);
                }
             else if (AirfieldRepairsAcceleratedForRedTeam)
                {
                sprintf (buf, "5X");
                font1->drawTextCentered (23.5,  (yf-0.80)*18, zf*1.00, buf, &red);
                }
             else if (AirfieldRepairsStoppedForRedTeam)
                {
                sprintf (buf, "0X");
                font1->drawTextCentered (23.5,  (yf-0.80)*18, zf*1.00, buf, &red);
                }
             }
          if ((SelectedMissionTarget%2 == MyNetworkId%2) && (SelectedMissionTarget > 10))
             { // Get here if targetting an ally. Report status of selected target
             sprintf (
                     buf,
                     "TARGET %d STATUS: %5.0f ",
                     SelectedMissionTarget,
                     (ThreeDObjects[SelectedMissionTarget]->Durability / ThreeDObjects[SelectedMissionTarget]->maxDurability)
                     * 100.0
                     );
             font1->drawTextCentered (15, (yf-0.80)*17, zf*1.00, buf, &red);
             }
          }
       else
          { //@ Get here if we are a member of BlueTeam
          sprintf (buf, "HQ STATUS: %5.0f ", (ThreeDObjects[MissionObjectHqBlue]->Durability / ThreeDObjects[MissionObjectHqBlue]->maxDurability) * 100.0 );
          if (ThreeDObjects[MissionObjectHqBlue]->Durability >= ThreeDObjects[MissionObjectHqBlue]->maxDurability)
             { //@ Get here if our airfield is undamaged
             font1->drawTextCentered (15.0,  (yf-0.80)*18, zf*1.00, buf, &blue);
             }
          else
             { //@ Get here if our airfield is damaged
             font1->drawTextCentered (15.0,  (yf-0.80)*18, zf*1.00, buf, &blue);
             if (AirfieldRepairRateNormalForBlueTeam)
                {
                sprintf (buf, "1X");
                font1->drawTextCentered (23.5,  (yf-0.80)*18, zf*1.00, buf, &blue);
                }
             if (AirfieldRepairsAcceleratedForBlueTeam)
                {
                sprintf (buf, "5X");
                font1->drawTextCentered (23.5,  (yf-0.80)*18, zf*1.00, buf, &blue);
                }
             if (AirfieldRepairsStoppedForBlueTeam)
                {
                sprintf (buf, "0X");
                font1->drawTextCentered (23.5,  (yf-0.80)*18, zf*1.00, buf, &blue);
                }
             }
          if ((SelectedMissionTarget%2 == MyNetworkId%2) && (SelectedMissionTarget > 10))
             { // Get here if targetting an ally. Report status of selected target
             sprintf (
                     buf,
                     "TARGET %d STATUS: %5.0f ",
                     SelectedMissionTarget,
                     (ThreeDObjects[SelectedMissionTarget]->Durability / ThreeDObjects[SelectedMissionTarget]->maxDurability)
                     * 100.0
                     );
             font1->drawTextCentered (15, (yf-0.80)*17, zf*1.00, buf, &blue);
             }
          }
       }
    //@
    //@ Draw Router Panel
    //@
    MissionPacketTimer[NewestInPacketId] -= DeltaTime; //@ Age the timer associated with the newest InPacket ID.
    if (MissionPacketTimer[NewestInPacketId] < 0)
       { //@ Do not allow negative timestamps. Reset to 0.
       MissionPacketTimer[NewestInPacketId] = 0;
       }
    sprintf (buf, "   ROUTER PANEL");
    font1->drawTextCentered (19.0,  (yf-0.80)*10, zf*1.00, buf, &white);
    sprintf (buf, "     1  2 3 4 5  6 7 8 9 10");
    font1->drawTextCentered (18.75,  (yf-0.90)*10, zf*1.00, buf, &yellow);
    sprintf (buf, "P");
    font1->drawTextCentered (12,  (yf-1.00)*10, zf*1.00, buf, &yellow);
    sprintf (buf, "V");
    font1->drawTextCentered (12,  (yf-1.10)*10, zf*1.00, buf, &yellow);
    //@ Draw Dynamic blinkysights of the Router Panel
    switch (NewestInPacketId)
       {
          case 0:
             { //@ Get here if NO InPacket has been received yet.
             break;
             }
          case 1:
             {  //@ Get here if Newest InPacket came from Network player #1
             if (MissionPacketTimer[1] > 0)
                {
                sprintf (buf, "01");
                font1->drawTextCentered (13.4,  (yf-1.00)*10, zf*1.00, buf, &red);
                }
             if (MissionMumbleTimer[1] > 0)
                {
                font1->drawTextCentered (13.4,  (yf-1.10)*10, zf*1.00, buf, &red);
                }
             break;
             }
          case 2:
             {  //@ Get here if Newest InPacket came from Network player #2
             if (MissionPacketTimer[2] > 0)
                {
                sprintf (buf, "02");
                font1->drawTextCentered (14.8,  (yf-1.00)*10, zf*1.00, buf, &blue);
                }
             if (MissionMumbleTimer[2] > 0)
                {
                font1->drawTextCentered (14.8,  (yf-1.10)*10, zf*1.00, buf, &blue);
                }
             break;
             }
          case 3:
             {  //@ Get here if Newest InPacket came from Network player #3
             if (MissionPacketTimer[3] > 0)
                {
                sprintf (buf, "03");
                font1->drawTextCentered (16.2,  (yf-1.00)*10, zf*1.00, buf, &red);
                }
             if (MissionMumbleTimer[3] > 0)
                {
                font1->drawTextCentered (16.2,  (yf-1.10)*10, zf*1.00, buf, &red);
                }
             break;
             }
          case 4:
             {  //@ Get here if Newest InPacket came from Network player #4
             if (MissionPacketTimer[4] > 0)
                {
                sprintf (buf, "04");
                font1->drawTextCentered (17.6,  (yf-1.00)*10, zf*1.00, buf, &blue);
                }
             if (MissionMumbleTimer[4] > 0)
                {
                font1->drawTextCentered (17.6,  (yf-1.10)*10, zf*1.00, buf, &blue);
                }
             break;
             }
          case 5:
             {  //@ Get here if Newest InPacket came from Network player #5
             if (MissionPacketTimer[5] > 0)
                {
                sprintf (buf, "05");
                font1->drawTextCentered (19.0,  (yf-1.00)*10, zf*1.00, buf, &red);
                }
             if (MissionMumbleTimer[5] > 0)
                {
                font1->drawTextCentered (19.0,  (yf-1.10)*10, zf*1.00, buf, &red);
                }
             break;
             }
          case 6:
             {  //@ Get here if Newest InPacket came from Network player #6
             if (MissionPacketTimer[6] > 0)
                {
                sprintf (buf, "06");
                font1->drawTextCentered (20.4,  (yf-1.00)*10, zf*1.00, buf, &blue);
                }
             if (MissionMumbleTimer[6] > 0)
                {
                font1->drawTextCentered (20.4,  (yf-1.10)*10, zf*1.00, buf, &blue);
                }
             break;
             }
          case 7:
             {  //@ Get here if Newest InPacket came from Network player #7
             if (MissionPacketTimer[7] > 0)
                {
                sprintf (buf, "07");
                font1->drawTextCentered (21.9,  (yf-1.00)*10, zf*1.00, buf, &red);
                }
             if (MissionMumbleTimer[7] > 0)
                {
                font1->drawTextCentered (21.9,  (yf-1.10)*10, zf*1.00, buf, &red);
                }
             break;
             }
          case 8:
             {  //@ Get here if Newest InPacket came from Network player #8
             if (MissionPacketTimer[8] > 0)
                {
                sprintf (buf, "08");
                font1->drawTextCentered (23.3,  (yf-1.00)*10, zf*1.00, buf, &blue);
                }
             if (MissionMumbleTimer[8] > 0)
                {
                font1->drawTextCentered (23.3,  (yf-1.10)*10, zf*1.00, buf, &blue);
                }
             break;
             }
          case 9:
             {  //@ Get here if Newest InPacket came from Network player #9
             if (MissionPacketTimer[9] > 0)
                {
                sprintf (buf, "09");
                font1->drawTextCentered (24.7,  (yf-1.00)*10, zf*1.00, buf, &red);
                }
             if (MissionMumbleTimer[9] > 0)
                {
                font1->drawTextCentered (24.7,  (yf-1.10)*10, zf*1.00, buf, &red);
                }
             break;
             }
          case 10:
             {  //@ Get here if Newest InPacket came from Network player #10
             if (MissionPacketTimer[10] > 0)
                {
                sprintf (buf, "10");
                font1->drawTextCentered (26.1,  (yf-1.00)*10, zf*1.00, buf, &blue);
                }
             if (MissionMumbleTimer[10] > 0)
                {
                font1->drawTextCentered (26.1,  (yf-1.10)*10, zf*1.00, buf, &blue);
                }
             break;
             }
          default:
             { //@ Get here if an InPacket is received with invalid UdpObjMissionId for this mission.
             // display ((char *)"Cockpit::drawCounter() Telemetry panel received invalid InPacket.UdpObjMissionId.", LOG_MOST);
             break;
             }
       } //@ end switch (NewestInPacketId). This completes InPacket indicators on Telemetry Console.
    //@ Draw Mumble Voice indicator line of Telemetry Console
    MissionMumbleTimer[NewestMumblePacketId] -= DeltaTime; //@ Age the timer associated with the newest Mumble InPacket flag.
    if (MissionMumbleTimer[NewestMumblePacketId] < 0)
       { //@ Do not allow negative timestamps. Reset to 0.
       MissionMumbleTimer[NewestMumblePacketId] = 0;
       }
    if (NewestMumblePacketId == MyNetworkId)
       { //@ Get here if we are transmitting VOIP packets
       if (MumbleIsAccessible && MumbleManagement)
          { //@ Get here if LAC is permitted to manage Mumble
          sprintf (buf, "TRANSMITTING"); // Default MumblePanel label
          }
       else
          { //@ Get here if LAC is NOT permitted to manage Mumble
          sprintf (buf, " "); // Default MumblePanel label
          }
       if (MumbleTransmissionRequested)
          {
          if (MumbleTunedToMyBlueMissionAndSubchannel)
             {
             if (MumbleIsAccessible)
                {
                sprintf (buf, "TEAMCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &blue);
                }
             else
                {
                sprintf (buf, "CANNOT TEAMCAST");
                font1->drawText (10.0,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          else if (MumbleTunedToMyRedMissionAndSubchannel)
             {
             if (MumbleIsAccessible)
                {
                sprintf (buf, "TEAMCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &red);
                }
             else
                {
                sprintf (buf, "CANNOT TEAMCAST");
                font1->drawText (10.0,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          else if (MumbleTunedToCurrentMissionChannel)
             {
             if (MumbleIsAccessible)
                {
                sprintf (buf, "NARROWCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &white);
                }
             else
                {
                sprintf (buf, "CANNOT NARROWCAST");
                font1->drawText (9.5,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          else
             {
             font1->drawText (10.5,  (yf-1.10)*12.0, zf*1.00, buf, &grey);
             }
          }
       else if (MumbleBroadcastRequested && MumbleManagement)
          {
          if (MumbleTunedToMyBlueMissionAndSubchannel)
             {
             if (MumbleIsAccessible)
                {
                sprintf (buf, "MISSIONCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &purple);
                }
             else
                {
                sprintf (buf, "CANNOT MISSIONCAST");
                font1->drawText (9.7,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          else if (MumbleTunedToMyRedMissionAndSubchannel)
             {
             if (MumbleIsAccessible)
                {
                sprintf (buf, "MISSIONCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &purple);
                }
             else
                {
                sprintf (buf, "CANNOT MISSIONCAST");
                font1->drawText (9.7,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          else if (
             MumbleTunedToCurrentMissionChannel &&
                (
                CurrentMissionNumber == MISSION_NETWORKBATTLE01 ||
                CurrentMissionNumber == MISSION_NETWORKBATTLE02 ||
                CurrentMissionNumber == MISSION_NETWORKBATTLE03
                )
             )
             { //@ Get here only if player uses PTT2 on Missoncast channel of Mission 1, 2, or 3.
             if (MumbleIsAccessible)
                {
                sprintf (buf, "REALMCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &white);
                }
             else
                {
                sprintf (buf, "CANNOT REALMCAST");
                font1->drawText (9.5,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          else
             {
             if (MumbleIsAccessible && MumbleManagement)
                {
                sprintf (buf, "BROADCASTING");
                font1->drawText (10.5,  (yf-1.06)*12.0, zf*1.00, buf, &white);
                }
             else
                {
                sprintf (buf, " ");
                font1->drawText (9.0,  (yf-1.06)*12.0, zf*1.00, buf, &grey);
                }
             }
          }
       }
    else if (NewestMumblePacketId !=0)
       { //@ Get here if we are receiving VOIP packets
       if (MumbleIsAccessible)
          {
          sprintf (buf, "RECEIVING");
          }
       else
          {
          sprintf (buf, "MISSED VOICE MSG.");
          sprintf (SystemMessageBufferA, "PLAYER %s IS TRYING TO SPEAK WITH YOU.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
          NewSystemMessageNeedsScrolling = true;
          }
       if (NetworkPlayerMumbleChannel[NewestMumblePacketId] == MUMBLEROOTCHANNEL)
          {
          if (NewestMumblePacketId & 1)
             { //@ Get here if NewestPackId came in from RedTeam
             font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &red);
             }
          else
             { //@ Get here if NewestPacketId came in from BlueTeam
             font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &blue);
             }
          }
       else if (NetworkPlayerMumbleChannel[NewestMumblePacketId] == MUMBLECURRENTMISSIONCHANNEL)
          {
          font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &green);
          }
       else if (NetworkPlayerMumbleChannel[NewestMumblePacketId] == MUMBLECURRENTMISSIONBLUESUBCHANNEL)
          { //@ Get here if it's likely that the sender is a member of BlueTeam
          if (MyNetworkId%2)
             { //@ Get here if the pilot is a member of RedTeam
             if (InPacketContainsMumbleBroadcast)
                {
                font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &purple);
                }
             }
          else
             { //@ Get here if the pilot is a member of BlueTeam
             font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &blue);
             }
          }
       else if (NetworkPlayerMumbleChannel[NewestMumblePacketId] == MUMBLECURRENTMISSIONREDSUBCHANNEL)
          { //@ Get here if it's likely that the sender is a member of RedTeam
          if (MyNetworkId%2)
             { //@ Get here if the pilot is a member of RedTeam
             font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &red);
             }
          else
             { //@ Get here if the pilot is a member of BlueTeam
             if (InPacketContainsMumbleBroadcast)
                {
                font1->drawText (10.5,  (yf-1.05)*12.0, zf*1.00, buf, &purple);
                }
             }
          }
       }
    if(RadarOnOff && IffOnOff && RadarZoom != 8)
      { //@ Get here only after a target has been selected. Display target altitude on RADAR.
      TargetAltitude = 25.0 * (ThreeDObjects[SelectedMissionTarget]->tl->y + SeaLevel );
      if (CurrentMissionNumber == MISSION_NETWORKBATTLE05)
         { //@ MissionNetworkBattle05's flattish terrain requires an additional adjustment.
         TargetAltitude -= 3000;
         }
      if (CurrentMissionNumber == MISSION_TUTORIAL2)
         { //@ MissionNetworkBattle02's flat terrain requires an additional adjustment.
         TargetAltitude += 7700;
         }
      sprintf (buf, "TAR ALT:  %5.0f", TargetAltitude);
      if(SelectedMissionTarget%2)
         { //@ Get here if selected target is on RedTeam
         font1->drawText (PanelInstrumentLeftEdge, (yf-1.8)*10, zf, buf, &red);
         }
      else
         { //@ Get here if selected target is on BlueTeam
         font1->drawText (PanelInstrumentLeftEdge, (yf-1.8)*10, zf, buf, &blue);
         }
      }
      if (NetworkMode & 1024)
         { // Cockpit configured for WW2 instruments (complex graphics)
         PanelInstrumentLeftEdge = -41.0F;
         }
      else
         { // Configured for modern glass cockpit (simpler instruments)
         PanelInstrumentLeftEdge = -34.0F;
         }
      sprintf (buf, "COMMUNITYHANDLE:");
      font1->drawText (PanelInstrumentLeftEdge, (yf-1.1)*10, zf, buf, &white);
      sprintf (buf, "%.8s", CommunityHandle);
      if (MyNetworkId%2)
         {
         font1->drawText (PanelInstrumentLeftEdge + 14, (yf-1.10)*10, zf, buf, &red);
         }
      else
         {
         font1->drawText (PanelInstrumentLeftEdge + 14, (yf-1.10)*10, zf, buf, &blue);
         }
        if (MyNetworkId%2)
           { //@ Get here if I'm on the RedTeam
           sprintf (buf, "MY NETWORK ID = ");
           font1->drawText (PanelInstrumentLeftEdge, (yf-1.22)*10, zf, buf, &red);
           sprintf (buf, "%d", MyNetworkId);
           font1->drawText (PanelInstrumentLeftEdge + 12, (yf-1.22)*10, zf, buf, &red);
           }
        else
           { //@ Get here if I'm on the BlueTeam
           sprintf (buf, "MY NETWORK ID = ");
           font1->drawText (PanelInstrumentLeftEdge, (yf-1.22)*10, zf, buf, &blue);
           sprintf (buf, "%d", MyNetworkId);
           font1->drawText (-29.0F, (yf-1.22)*10, zf, buf, &blue);
           }
        if ( (IffOnOff) && (ThreeDObjects[SelectedMissionTarget]->Sentient < 3) && (RadarZoom !=8) )
           { //@ Get here if SelectedMissionTarget is a bot.
           switch (SelectedMissionTarget %2)
               {
               case 0:
                   { //@ Get here if SelectedMissionTarget is an EVEN number. BlueTeam.
                   if (SelectedMissionTarget == MissionObjectHqBlue)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (HQ BLUE)", MissionObjectHqBlue);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarBlue1)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR BLUE1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarBlue2)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR BLUE2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarBlue3)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR BLUE3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarBlue4)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR BLUE4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarHqBlue)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR HQBLUE)", SelectedMissionTarget);
                      }
                   else
                      {
                      sprintf (DebugBuf, "TARGET ID= BLUE %d", SelectedMissionTarget); //@ Display numeric designator
                      }
                   font1->drawText (PanelInstrumentLeftEdge, (yf-1.9)*10, zf, DebugBuf, &blue);
                   break;
                   }
               case 1:
                   { //@ Get here if SelectedMissionTarget is an ODD number. RedTeam.
                   if (SelectedMissionTarget == MissionObjectHqRed)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (HQ RED)", MissionObjectHqRed);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectAirfieldRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (AIRFIELD RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBatteryRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTERY RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBattleshipRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BATTLESHIP RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectDestroyerRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (DESTROYER RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectBunkerRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (BUNKER RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectCarrierRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (CARRIER RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarRed1)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR RED1)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarRed2)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR RED2)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarRed3)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR RED3)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarRed4)
                      { //@ Get here if the player has targeted RedTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR RED4)", SelectedMissionTarget);
                      }
                   else if (SelectedMissionTarget == MissionObjectRadarHqRed)
                      { //@ Get here if the player has targeted BlueTeam HQ base
                      sprintf (DebugBuf, "TARGET ID= %d (RADAR HQRED)", SelectedMissionTarget);
                      }
                   else
                      {
                      sprintf (DebugBuf, "TARGET ID= RED %d", SelectedMissionTarget); //@ Display numeric designator
                      }
                   font1->drawText (PanelInstrumentLeftEdge, (yf-1.9)*10, zf, DebugBuf, &red);
                   break;
                   }
               default:
                   {
                   break;
                   }
               }
            }
        else
           { //@ Get here if SelectedMissionTarget is a Sentient.
            if (IffOnOff && (RadarZoom != 8))
              {
              switch (SelectedMissionTarget %2)
                 {
                 case 0:
                    { //@ Get here if SelectedMissionTarget is an EVEN number. BlueTeam.
                    if (NetworkMode & 1)
                       { // Client Server mode. Server should have populated PlayerIdStrings array....
                       sprintf (buf, "TARGET ID= %s", PlayerIdStrings[(SelectedMissionTarget - 1)]);
                       font1->drawText (PanelInstrumentLeftEdge, (yf-1.9)*10, zf, buf, &blue);
                       }
                    else
                       { // PeerToPeer mode. No Server. Don't use PlayerIdStrings array.
                       sprintf (buf, "TARGET ID= (NET) %d", SelectedMissionTarget); //@ Display numeric designator
                       font1->drawText (PanelInstrumentLeftEdge, (yf-1.9)*10, zf, buf, &blue);
                       }
                    break;
                    }
                 case 1:
                    { //@ Get here if SelectedMissionTarget is an ODD number. RedTeam.
                    if (NetworkMode & 1)
                       { // Client Server mode. Server should have populated PlayerIdStrings array....
                       sprintf (buf, "TARGET ID= %s", PlayerIdStrings[(SelectedMissionTarget - 1)]);
                       font1->drawText (PanelInstrumentLeftEdge, (yf-1.9)*10, zf, buf, &red);
                       }
                    else
                       { // PeerToPeer mode. No Server. Don't use PlayerIdStrings array.
                       sprintf (buf, "TARGET ID= (NET) %d", SelectedMissionTarget); //@ Display numeric designator
                       font1->drawText (PanelInstrumentLeftEdge, (yf-1.9)*10, zf, buf, &red);
                       }
                    break;
                    }
                 default:
                    {
                    break;
                    }
                 }
              }
           }
    if (mission->id == MISSION_HEADTOHEAD00)
        {
        sprintf (buf, "VICTORIES: %d ", ThreeDObjects [1]->fighterkills);
        font1->drawText (PanelInstrumentLeftEdge, (yf-1.6)*10, zf, buf, &yellow);
        sprintf (buf, "DATA FLOW: %d", PeerPacketReceivedInThisMissionState);
        font1->drawText (PanelInstrumentLeftEdge, (yf-1.7)*10, zf, buf, &yellow);
        }
    else
        {
        sprintf (buf, "VICTORIES:");
        font1->drawText (PanelInstrumentLeftEdge, (yf-1.34)*10, zf, buf, &yellow);
        sprintf (buf, "%d", ThreeDObjects [0]->fighterkills);
        font1->drawText (PanelInstrumentLeftEdge + 8, (yf-1.34)*10, zf, buf, &yellow);
        }
    if (fplayer->UndercarriageLevel)
        {
        if (fplayer->id != FIGHTER_ME163)
           {
           sprintf (buf, "UNDERCARRIAGE");
           }
        else
           {
           sprintf (buf, "LANDING SKID");
           }
        font1->drawText (xf*9.0, (yf-1.95)*10, zf, buf, &white);
        }
    //@ This is a good place to cue up appropriate engine sounds
    if (fplayer->id > LASTJETFIGHTER)
       {
        PlayerEngineType=0; //@ Cue prop engine sounds
       }
    else
       {
       PlayerEngineType = 1; // Cue jet engine sounds
       }
    if (fplayer->id == FIGHTER_ME163)
       { //@ We'll make rocket planes sound like jets too...
       PlayerEngineType = 1;
       }
    } //@ end Cockpit::drawCounter ()

void Cockpit::drawCross ()
    {
    glDisable (GL_LIGHTING);
    gl->enableAlphaBlending ();
    glEnable (GL_ALPHA_TEST);
    glAlphaFunc (GL_GEQUAL, 0.1);
    if (ClimbAngleExceedsMaxSustainable)
        { //@ Get here if our climb angle is too steep to sustain
        setColor  (128);
        }
    else
        {
        setColor (254);
        }
    gl->enableTextures (texcross->textureID);
    float xf = 0.1, yf = 0.1, zf = 2.0;
    glBegin (GL_QUADS);
    glTexCoord2d (0, 0);
    glVertex3f (-xf, -yf, -zf);
    glTexCoord2d (0, 1);
    glVertex3f (-xf, yf, -zf);
    glTexCoord2d (1, 1);
    glVertex3f (xf, yf, -zf);
    glTexCoord2d (1, 0);
    glVertex3f (xf, -yf, -zf);
    glEnd ();
    glDisable (GL_ALPHA_TEST);
    glDisable (GL_TEXTURE_2D);
    gl->disableAlphaBlending ();
    //@  glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    } //@ end drawCross()

//
// Draw a horizontally scrolling digital direction indicator across
// the top of our HUD. Also draw ladder bars.
void Cockpit::drawHeading ()
    {
    extern float ScreenFOVx;
    CColor color;
    int i = 0;
    int alpha = 175;
    setColor (&color, alpha);
    glDisable (GL_LIGHTING);
    glLineWidth (LINEWIDTH(2.0F));
    glDisable (GL_DEPTH_TEST);
    float xf;
    float yf = 17.5;
    float zf = -2.5 * ScreenFOVx;
    float g = 0.5;
    for (i = 0; i < 360; i += 5)
        {
        float p = (float) i - fplayer->phi;
        p=p-37;
        if (p < -180)
            {
            p += 360;
            }
        if (p > 180)
            {
            p -= 360;
            }
        if (p >= -40 && p <= 40)
            {
            if ((i - mission->heading) % 90 == 0)
                {
                g = 0.6;
                }
            else if (!(i % 10))
                {
                g = 0.3;
                }
            else
                {
                g = 0.1;
                }
            xf = p / 6.0;
            gl->enableAlphaBlending ();
            setColor (alpha);
            glBegin (GL_LINES);
            glVertex3f (xf * 0.1, (yf - g) * 0.1, zf);
            glVertex3f (xf * 0.1, yf * 0.1, zf);
            glEnd ();

            if (i == mission->heading + 180 || i == mission->heading - 180)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"000", &color);
                   }
                font1->drawText (xf - 0.5, yf - 0.0, zf, (char *)"N", &color);
                }
            else if (i == mission->heading - 135)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"315", &color);
                   }
                }
            else if (i == mission->heading + 270 || i == mission->heading - 90)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"270", &color);
                   }
                font1->drawText (xf - 0.5, yf - 0.0, zf, (char *)"W", &color);
                }
            else if (i == mission->heading - 45)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"225", &color);
                   }
                }
            else if (i == mission->heading)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"180", &color);
                   }
                font1->drawText (xf - 0.5, yf - 0.0, zf, (char *)"S", &color);
                }
            else if (i == mission->heading + 45)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"135", &color);
                   }
                }
            else if (i == mission->heading + 90 || i == mission->heading - 270)
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"090", &color);
                   }
                font1->drawText (xf - 0.5, yf - 0.0, zf, (char *)"E", &color);
                }
            else if (i == mission->heading + 135 )
                {
                if (quality > 3)
                   {
                   font1->drawText (xf - 1.0, yf - 2.0, zf, (char *)"045", &color);
                   }
                }
            }
        }
    gl->disableAlphaBlending ();
    glLineWidth (LINEWIDTH(2.0F));
    if (HudOnOff && HudLadderBarsOnOff && (!(NetworkMode & 1024)))
        { // Draw ladder bars when configured for glass cockpit (simpler graphics)
        gl->enableAlphaBlending ();
        float dgamma = fplayer->gamma - (int) fplayer->gamma;
        float innerx = 5, outerx = 10;
        int step = 15;
        glLineWidth (LINEWIDTH(1.2F));
        glBegin (GL_LINES);
        float tmp = fplayer->gamma - 179.5;
        //
        // Draw center ladder rung:
        //
        cockpitvertex (-innerx,tmp);
        cockpitvertex (-20,tmp);
        cockpitvertex (innerx,tmp);
        cockpitvertex (20,tmp);
        //
        // Draw remaining ladder rungs:
        for (i = -175 + step; i < 200; i += step)
            {
            float tmp=int(-i+fplayer->gamma+538)%360-180;
            tmp += dgamma;
            cockpitvertex (-innerx,tmp+1);
            cockpitvertex (-innerx,tmp);
            cockpitvertex (innerx,tmp+1);
            cockpitvertex (innerx,tmp);
            cockpitvertex (-outerx,tmp);
            cockpitvertex (-innerx,tmp);
            cockpitvertex (innerx,tmp);
            cockpitvertex (outerx,tmp);
            }
          glEnd ();
          }
    gl->disableAlphaBlending ();
    glLineWidth (LINEWIDTH(2.0F));
    } // end Cockpit::drawHeading ()

void Cockpit::drawAltimeter()
    {
    if (!(NetworkMode & 1024))
       {
       return;
       }
    //
    // Draw a round circle on the cockpit chassis to represent an altimeter:
    //
    CColor grey (160, 160, 160);
    float VerticalPosition = -2.5 - (float)SkewViewUp / 2.5; // Vertical offset of Altimeter
    VerticalPosition-=YJitter;
    float zf = -7.0 * ScreenFOVx;
    float HorizontalPosition = -1.5; // Horizontal offset of Altimeter
    gl->enableAlphaBlending ();
    glEnable (GL_ALPHA_TEST);
    glAlphaFunc (GL_GEQUAL, 0.1);
    glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    setColor (150);
    float InstrumentWidth, InstrumentHeight;
    //@ Draw blank Altimeter display
    gl->enableTextures (texradar2->textureID);
    InstrumentWidth = 0.90; //@ Width of Altimeter Display
    InstrumentHeight = 0.90; //@ Height of Altimeter Display
    glBegin (GL_QUADS);
    glColor4ub (100, 100, 100, 255); //@ Grey.
    glTexCoord2d (0, 0);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glTexCoord2d (0, 1);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 1);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 0);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glEnd ();
    glDisable (GL_ALPHA_TEST);
    glDisable (GL_TEXTURE_2D);
    // Label this instrument:
    font1->drawText (-11.6, -19.4, zf * 0.7, (char *)"ALT");
    // Calibrate the instrument cirumference with digits "0" through "9":
    font1->drawText ( -8.0, -14.5, zf * 0.7, (char *)"1");
    font1->drawText ( -6.1, -16.7, zf * 0.7, (char *)"2");
    font1->drawText ( -6.1, -20.0, zf * 0.7, (char *)"3");
    font1->drawText ( -8.0, -22.2, zf * 0.7, (char *)"4");
    font1->drawText (-11.0, -23.0, zf * 0.7, (char *)"5");
    font1->drawText (-13.9, -22.2, zf * 0.7, (char *)"6");
    font1->drawText (-15.7, -20.0, zf * 0.7, (char *)"7");
    font1->drawText (-15.7, -16.7, zf * 0.7, (char *)"8");
    font1->drawText (-13.9, -14.5, zf * 0.7, (char *)"9");
    font1->drawText (-11.0, -13.3, zf * 0.7, (char *)"0");

    // Draw Altimeter needle
    //
    // The Altimeter needle always originates at the exact center of the instrument.
    // We will call this the needle's "origin". The corresponding XY coordinates can
    // always be hard-coded as:
    float AltimeterXcenterpoint = -1.5;
    float AltimeterYcenterpoint = -2.52;
    // The length of the needle is fixed at 0.72 units. We will store that in a named
    // floating-point number like this:
    float AltimeterNeedleLength = 0.60;
    // Accordingly, the far end of the Altimeter needle is always exactly that far from
    // the origin. At Sea Level, that needle should point straight up. Accordingly,
    // That "12 Oclock" endpoint XY location can always be hard-coded as:
    // We want the altimeter to rotate 360 degrees every time our altitude increases
    // by 10,000 feet above sea level. This is expressed as the following ratio:
    float DegreesPerFoot = 360.0 / 10000.0;
    // Next we calculate the altimeter pointer rotation according to our
    // altitude in feet, modulus 10,000. We do that as follows;
    float AltitudePointerRotation = PlayerAltitude * DegreesPerFoot;
    // We always need to keep track of the possibility that our altimeter
    // needle may rotate past 360 degrees and how many times it may do so.
    // We will count those overflow conditions with THIS integer variable:
    unsigned char TenThousandFeetCounter;
    TenThousandFeetCounter = 0; // Always reset it to zero
    while (AltitudePointerRotation > 360.0)
       { // Get here if altitude exceeds 10,000 feet
       AltitudePointerRotation -= 360; // Never allow values beyond 360
       TenThousandFeetCounter++; // But count up the multiples of 360 that get reset
       }
    //
    // Next we draw the pointer needle at "AltitudePointerRotation" angle:
    //
    float AltitudePointerRotationRadians = AltitudePointerRotation / 57.29565;
    float AltitudePointerXendPoint;
    float AltitudePointerYendPoint;
    AltitudePointerXendPoint = (AltimeterNeedleLength * (sin(AltitudePointerRotationRadians))) + AltimeterXcenterpoint;
    AltitudePointerYendPoint = (AltimeterNeedleLength * (cos(AltitudePointerRotationRadians))) + AltimeterYcenterpoint;


    glBegin(GL_LINES);
    glVertex3f(AltimeterXcenterpoint, AltimeterYcenterpoint, zf);
    glVertex3f(AltitudePointerXendPoint, AltitudePointerYendPoint, zf);
    glEnd();
    //
    // At this point we know the angular rotation of the altimeter needle in
    // degrees between 0 and 360, and we also know how many times it would have
    // cycled all the way around the circular face of the instrument if the
    // altitude is beyond 10,000 feet. Now it's time to display the value
    // of "TenThousandFeetCounter":
    //
    sprintf (DebugBuf, "%02d", TenThousandFeetCounter);
    font1->drawText (-11.1, -20.5, zf * 0.7, DebugBuf, &grey);
    }

void Cockpit::drawTurnBankometer()
    {
    if (!(NetworkMode & 1024))
       {
       return;
       }
    //
    // Draw a round circle on the cockpit chassis to represent an airspeed indicator:
    //
    float VerticalPosition = -2.2 - (float)SkewViewUp / 2.5; // Vertical offset of TurnBankometer
    VerticalPosition-=YJitter;
    float zf = -7.0 * ScreenFOVx;
    float HorizontalPosition = 0.0; // Horizontal offset of TurnBankometer
    gl->enableAlphaBlending ();
    glEnable (GL_ALPHA_TEST);
    glAlphaFunc (GL_GEQUAL, 0.1);
    glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    setColor (150);
    float InstrumentWidth, InstrumentHeight;
    //@ Draw blank TurnBankometer display
    gl->enableTextures (texradar2->textureID);
    InstrumentWidth = 0.65; //@ Width of TurnBankometer Display
    InstrumentHeight = 0.65; //@ Height of TurnBankometer Display
    glBegin (GL_QUADS);
    glColor4ub (100, 100, 100, 255); //@ Grey.
    glTexCoord2d (0, 0);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glTexCoord2d (0, 1);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 1);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 0);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glEnd ();
    // Label this instrument:
    font1->drawText (-1.2, -19.4, zf * 0.7, (char *)"TBI");

    float HorizonBarLength = 0.80;
    float HorizonBarXCenterPoint = 0.0;
    float HorizonBarXStartPoint = HorizonBarXCenterPoint - (HorizonBarLength/2.0);
    float HorizonBarXEndPoint =   HorizonBarXCenterPoint + (HorizonBarLength/2.0);
    float HorizonBarYCenterPoint = VerticalPosition;
    // Calculate The effect of fplayer->gamma on HorizonBar;
    float HorizonBarYStartPoint = HorizonBarYCenterPoint + (HorizonBarLength * (sin(fplayer->gamma / 57.29565)));
    float HorizonBarYEndPoint =   HorizonBarYCenterPoint + (HorizonBarLength * (sin(fplayer->gamma / 57.29565)));
    // Next calculate the effect of fplayer->theta on HorizonBar;
    HorizonBarXStartPoint = HorizonBarXCenterPoint -   (HorizonBarLength/2.0 * (sin((fplayer->theta + 90.0) / 57.29565)));
    HorizonBarXEndPoint   = HorizonBarXCenterPoint +   (HorizonBarLength/2.0 * (sin((fplayer->theta + 90.0) / 57.29565)));
    HorizonBarYStartPoint += (HorizonBarXCenterPoint - (HorizonBarLength/2.0 * (cos((fplayer->theta + 90.0) / 57.29565))));
    HorizonBarYEndPoint   += (HorizonBarXCenterPoint + (HorizonBarLength/2.0 * (cos((fplayer->theta + 90.0) / 57.29565))));


    //
    // Now prevent any edge of the HorizonBar from climbing above or descending below the upper/lower edge
    // of the instrument. First we handle HorizonBarYStartPoint boundaries:
    //
    if (HorizonBarYStartPoint > HorizonBarYCenterPoint + HorizonBarLength/2.0)
       {
       HorizonBarYStartPoint =  HorizonBarYCenterPoint + HorizonBarLength/2.0;
       }
    else if (HorizonBarYStartPoint < HorizonBarYCenterPoint - HorizonBarLength/2.0)
       {
       HorizonBarYStartPoint = HorizonBarYCenterPoint - HorizonBarLength/2.0;
       }
    // Next we handle HorizonBarYEndPoint boundaries:
    //
    if (HorizonBarYEndPoint > HorizonBarYCenterPoint + HorizonBarLength/2.0)
       {
       HorizonBarYEndPoint =  HorizonBarYCenterPoint + HorizonBarLength/2.0;
       }
    else if (HorizonBarYEndPoint < HorizonBarYCenterPoint - HorizonBarLength/2.0)
       {
       HorizonBarYEndPoint = HorizonBarYCenterPoint - HorizonBarLength/2.0;
       }

    //
    // Now Draw a SkyPointer Bar from the HorizonBarCenterPoint pointing straight up,
    // and rolling with fplayer->theta:
    //
    float SkyPointer1XStartPoint = HorizonBarXCenterPoint - 0.015;
    float SkyPointer1YStartPoint = HorizonBarYCenterPoint;
    float SkyPointer1XEndPoint   = SkyPointer1XStartPoint + ((HorizonBarLength/3.0) * sin((fplayer->theta) / 57.29565));
    float SkyPointer1YEndPoint   = SkyPointer1YStartPoint + ((HorizonBarLength/3.0) * cos((fplayer->theta) / 57.29565));
    float SkyPointer2XStartPoint = HorizonBarXCenterPoint + 0.015;
    float SkyPointer2YStartPoint = SkyPointer1YStartPoint;
    float SkyPointer2XEndPoint   = SkyPointer1XEndPoint;
    float SkyPointer2YEndPoint   = SkyPointer1YEndPoint;

    glBegin(GL_LINES);
    glVertex3f(HorizonBarXStartPoint, HorizonBarYStartPoint, zf);
    glVertex3f(HorizonBarXEndPoint,   HorizonBarYEndPoint,   zf);
    glVertex3f(SkyPointer1XStartPoint, SkyPointer1YStartPoint, zf);
    glVertex3f(SkyPointer1XEndPoint,   SkyPointer1YEndPoint,   zf);
    glVertex3f(SkyPointer2XStartPoint, SkyPointer2YStartPoint, zf);
    glVertex3f(SkyPointer2XEndPoint,   SkyPointer2YEndPoint,   zf);
    glEnd();
    }


void Cockpit::drawSpeedometer()
    {
    if (!(NetworkMode & 1024))
       {
       return;
       }
    //
    // Draw a round circle on the cockpit chassis to represent an airspeed indicator:
    //
    CColor grey (160, 160, 160);
    CColor white (255,255,255);
    float VerticalPosition = -2.5 - (float)SkewViewUp / 2.5; // Vertical offset of Speedometer
    VerticalPosition-=YJitter;
    float zf = -7.0 * ScreenFOVx;
    float HorizontalPosition = -3.3; // Horizontal offset of Speedometer
    gl->enableAlphaBlending ();
    glEnable (GL_ALPHA_TEST);
    glAlphaFunc (GL_GEQUAL, 0.1);
    glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    setColor (150);
    float InstrumentWidth, InstrumentHeight;
    //@ Draw blank Speedometer display
    gl->enableTextures (texradar2->textureID);
    InstrumentWidth = 0.90; //@ Width of Speedometer Display
    InstrumentHeight = 0.90; //@ Height of Speedometer Display
    glBegin (GL_QUADS);
    glColor4ub (100, 100, 100, 255); //@ Grey.
    glTexCoord2d (0, 0);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glTexCoord2d (0, 1);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 1);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 0);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glEnd ();
    // Label this instrument:
    font1->drawText (-24.3, -16.0, zf * 0.7, (char *)"SPD");
    // Mark instrument centerpoint:
    font1->drawText (-23.4, -18.4, zf * 0.7, (char *)"*");
    //
    // Now label speed scale points for 100, 200, 300, 400, and 500 MPH:
    //
    font1->drawText (-23.4, -13.4, zf * 0.7, (char *)"0");
    font1->drawText (-19.7, -15.7, zf * 0.7, (char *)"1");
    font1->drawText (-19.7, -20.5, zf * 0.7, (char *)"2");
    font1->drawText (-23.4, -22.5, zf * 0.7, (char *)"3");
    font1->drawText (-27.5, -20.5, zf * 0.7, (char *)"4");
    font1->drawText (-27.5, -15.7, zf * 0.7, (char *)"5");
    //
    // Now define origin points and endpoints for Speedometer pointer.
    //
    float SpeedometerPointerLength = 0.50;
    float SpeedometerPointerXStart = -3.30;
    float SpeedometerPointerYStart = -2.50;
    float SpeedometerPointerXEnd   = -3.30;
    float SpeedometerPointerYEnd   = -1.75;
    float SpeedometerPointerAngle  = (fplayer->InertiallyDampenedPlayerSpeed) * 600.0; // Scale to degrees
    SpeedometerPointerAngle /= 57.29565; // Convert to Radians
    SpeedometerPointerXEnd = (SpeedometerPointerXStart + ((SpeedometerPointerLength) * (sin(SpeedometerPointerAngle))));
    SpeedometerPointerYEnd = (SpeedometerPointerYStart + ((SpeedometerPointerLength) * (cos(SpeedometerPointerAngle))));
    // Now draw the Speedometer needle:
    glBegin(GL_LINES);
    glVertex3f(SpeedometerPointerXStart, SpeedometerPointerYStart, zf);
    glVertex3f(SpeedometerPointerXEnd,   SpeedometerPointerYEnd,   zf);
    glEnd();
    // Now display IAS, TAS, and GS on instrument in digital counters:
    //
    DisplayedAirSpeed = (int) (fplayer->InertiallyDampenedPlayerSpeed / timestep * 35000.0F);
    float DegreesToRadiansFactor = 0.01745333;
    float AltitudeRatio = 1.0 + (0.5 * (fplayer->tl->y / MAXALTITUDE));
    int IAS = DisplayedAirSpeed / AltitudeRatio;
    float FloatGS = (float)DisplayedAirSpeed;
    FloatGS *= fabs(cos((fplayer->gamma)*DegreesToRadiansFactor));
    int GS = (int)FloatGS;
    if (NetworkMode & 1024)
       {
       if(!OnTheGround)
          {
          sprintf (DebugBuf, "IAS:%03d", IAS);
          font1->drawText (-25.0, -19.0, zf * 0.7, DebugBuf, &white);
          sprintf (DebugBuf, "TAS:%03d", DisplayedAirSpeed);
          font1->drawText (-25.5, -20.0, zf * 0.7, DebugBuf, &white);
          sprintf (DebugBuf, " GS:%03d", GS);
          font1->drawText (-25.1, -21.0, zf * 0.7, DebugBuf, &white);
          }
       else
          {
          sprintf (DebugBuf, "     GS:%03.0f",(GS*0.25));
          font1->drawText (-28.0, -13.5, zf * 0.7, DebugBuf, &white);
          }
       }
    }

void Cockpit::drawClimbometer()
    {
    if (!(NetworkMode & 1024))
       {
       return;
       }
    //
    // Draw a round circle on the cockpit chassis to represent a rate of climb indicator:
    //
    CColor grey (160, 160, 160);
    float CurrentAltitude = fplayer->tl->y;
    float VerticalPosition = -2.5 - (float)SkewViewUp / 2.5; // Vertical offset of Climbometer
    VerticalPosition-=YJitter;
    float zf = -7.0 * ScreenFOVx;
    float HorizontalPosition = 1.5; // Horizontal offset of Climbometer
    gl->enableAlphaBlending ();
    glEnable (GL_ALPHA_TEST);
    glAlphaFunc (GL_GEQUAL, 0.1);
    glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    setColor (150);
    float InstrumentWidth, InstrumentHeight;
    //@ Draw blank Climbometer display
    gl->enableTextures (texradar2->textureID);
    InstrumentWidth = 0.90; //@ Width of Climbometer Display
    InstrumentHeight = 0.90; //@ Height of Climbometer Display
    glBegin (GL_QUADS);
    glColor4ub (100, 100, 100, 255); //@ Grey.
    glTexCoord2d (0, 0);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glTexCoord2d (0, 1);
    glVertex3f (-InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 1);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition + InstrumentHeight, zf);
    glTexCoord2d (1, 0);
    glVertex3f (InstrumentWidth+HorizontalPosition, VerticalPosition - InstrumentHeight, zf);
    glEnd ();
    // Label this instrument:
    font1->drawText (9.0, -23.0, zf * 0.7, (char *)"CLIMB");
    //
    // Now define coordinates of the Climbombeter needle line and Climbometer Reference line:
    //
    float ClimbometerXReferenceStart =  1.5;
    float ClimbometerYReferenceStart = -2.51;
    float ClimbometerXReferenceEnd   =  1.80;
    float ClimbometerYReferenceEnd   = -2.51;
    float AltitudeChange = CurrentAltitude - PriorAltitude;
    float ClimbAngle = (14000.0 * AltitudeChange) / 57.29565;
    ClimbAngle /= (float)dt;
    float NeedleAngle = ClimbAngle * 1.3; // Scale it for best appearance
    if (NeedleAngle > 1.5707)
       {
       NeedleAngle = 1.5707;
       }
    else if (NeedleAngle < -1.5707)
       {
       NeedleAngle = -1.5707;
       }
    float ClimbRateX = 0.75 * cos(NeedleAngle);
    float ClimbRateY = 0.75 * sin(NeedleAngle);
    float ClimbometerXStart = ClimbometerXReferenceStart;
    float ClimbometerYStart = ClimbometerYReferenceStart;
    float ClimbometerXEnd = ClimbometerXReferenceStart + ClimbRateX;
    float ClimbometerYEnd = ClimbometerYReferenceStart + ClimbRateY;
    // Now draw the reference line and the Climbometer needle:
    glBegin(GL_LINES);
    glVertex3f(ClimbometerXReferenceStart, ClimbometerYReferenceStart, zf);
    glVertex3f(ClimbometerXReferenceEnd,   ClimbometerYReferenceEnd,   zf);
    glVertex3f(ClimbometerXStart, ClimbometerYStart, zf);
    glVertex3f(ClimbometerXEnd,   ClimbometerYEnd,   zf);
    glEnd();
    PriorAltitude = fplayer->tl->y;
    //
    // Display a grey, digital representation of ClimbRate inside the instrument:
    //
    float ClimbRate = ClimbAngle * 7600.0;
    if ((fabs(ClimbRate)) < 10000)
       {
       sprintf (DebugBuf, "%04.0f", ClimbRate);
       font1->drawText (9.0, -13.0, zf * 0.7, DebugBuf, &grey);
       }

    //
    // Display calibration markers around the right edge of the instrument:
    //
    font1->drawText (12.0, -14.0, zf * 0.7, (char *)" 6");
    font1->drawText (13.0, -15.0, zf * 0.7, (char *)" 4");
    font1->drawText (14.0, -16.5, zf * 0.7, (char *)" 2");
    font1->drawText (14.5, -18.0, zf * 0.7, (char *)" 0");
    font1->drawText (14.0, -19.5, zf * 0.7, (char *)"-2");
    font1->drawText (13.0, -21.0, zf * 0.7, (char *)"-4");
    font1->drawText (12.0, -22.0, zf * 0.7, (char *)"-6");
    }




void Cockpit::drawRadar ()
    {
    int i;
    float SelectedRadarBlipX = 0.0;
    float SelectedRadarBlipY = 0.0;
    float SelectedRadarBlipZ = 0.0;
    float yf = -4.2 - (float)SkewViewUp / 2.5;
    yf -= YJitter;
    float zf = -7.0 * ScreenFOVx;
    gl->enableAlphaBlending ();
    glEnable (GL_ALPHA_TEST);
    glAlphaFunc (GL_GEQUAL, 0.1);
    glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    setColor (150);
    float xl, yl;
    //@ Draw blank RADAR display on the HUD
    gl->enableTextures (texradar2->textureID);
    xl = 1.55; //@ Width of RADAR Display
    yl = 1.33; //@ Height of RADAR Display
    glBegin (GL_QUADS);
    if (RadarOnOff)
       { //@ Get here if RADAR is ON
       if (StrategicEnemyBomberBeyondRadarDisplay)
          { //@ Get here if a hostile heavy bomber is present but beyond current RADAR display range
          glColor4ub (250, 250, 00, 140); //@ Bright Yellow. Alpha was 190.
          }
       else
          { //@ Get here if no hostile heavy bomber threatens beyond current RADAR display range
          glColor4ub (30, 250, 30, 140); //@ Bright Green
          }
       }
    else
       { //@ Get here if RADAR is off
       glColor4ub (30, 80, 30, 150); //@ Dull Green
       }
    glTexCoord2d (0, 0);
    glVertex3f (-xl, yf - yl, zf);
    glTexCoord2d (0, 1);
    glVertex3f (-xl, yf + yl, zf);
    glTexCoord2d (1, 1);
    glVertex3f (xl, yf + yl, zf);
    glTexCoord2d (1, 0);
    glVertex3f (xl, yf - yl, zf);
    glEnd ();
    glDisable (GL_ALPHA_TEST);
    glDisable (GL_TEXTURE_2D);
    glLineWidth (LINEWIDTH(1.0F));
    glBegin (GL_LINES);
    glVertex3f (0, yf - yl * 0.9, zf);
    glVertex3f (0, yf + yl * 0.9, zf);
    glVertex3f (-xl * 0.9, yf, zf);
    glVertex3f (xl * 0.9, yf, zf);
    glEnd ();
    if (!RadarOnOff)
        {
        return;
        }
    //@ Draw blips on the RADAR display corresponding with detected objects
    for (i = 0; i < maxfighter; i ++)
       { //@ Get here once for every possible object in the mission
        if (ThreeDObjects [i] != fplayer && ThreeDObjects [i]->active)
            { //@ Get here if this active blip does NOT represent our own aircraft
            //@ Determine radial angle to blip:
            int aw = fplayer->getAngle (ThreeDObjects [i]);
            if (aw < 0)
                { //@ Get here if calculated angle is out of range. Fix it.
                aw += 360;
                }
            if (aw > 360)
               { //@ Get here if aw is too high
               aw = aw%360; // Fix with modulus operator.
               }
            //@ Determine distance to blip:
            float d = fplayer->distanceXZ (ThreeDObjects [i]) / 2000.0 * (RadarZoom + 1); //@ was 2000.0
            if (isnan(d))
               {
               ThreeDObjects[i]->deactivate(); //@DebugRJB230901aa
               sprintf (DebugBuf, "Cockpit_drawRadar(): nan error. DebugRJB200901ab. i = %d ThreeDObjects[i]->tl->x = %f ThreeDObjects[i]->tl->z = %f", i, ThreeDObjects[i]->tl->x, ThreeDObjects[i]->tl->z);
               display (DebugBuf, LOG_MOST);
               }
            //@ Determine if distance is beyond our RADAR's repair state.
            //@ (If our HQ is damaged, RADAR range is diminished.)
            if (MyNetworkId%2)
               { //@ Get here if player is on the RedTeam
               if (AllRedTeamAirfieldsAreHeavilyDamaged)
                  { //@ Get here if player's RedTeam Hq is heavily damaged
                  d *= 1000; //@ It's as if this blip were 1000x farther away due to RADAR damage at our HQ
                  RadarZoom = 8; //@ Zoom set to 8 indicates HQ Radar is destroyed.
                  }
               else
                  { //@ Get here if player's RedTeam Hq is NOT heavily damaged
                  if (RadarZoom == 8)
                     { //@ Get here if we've just repaired our airfield enough to restore RADAR
                     RadarZoom = 2; //@ Restore to "typical" RADAR Range.
                     }
                  }
               }
            else
               { //@ Get here if player is on the BlueTeam
               if (AllBlueTeamAirfieldsAreHeavilyDamaged)
                  { //@ Get here if player's BlueTeam Hq is heavily damaged
                  d *= 1000; //@ It's as if this blip were 1000x farther away due to RADAR damage at our HQ
                  RadarZoom = 8; //@ Zoom set to 8 indicates HQ Radar is destroyed.
                  }
               else
                  { //@ Get here if player's BlueTeam Hq is NOT heavily damaged
                  if (RadarZoom == 8)
                     { //@ Get here if we've just repaired our airfield enough to restore RADAR
                     RadarZoom = 2; //@ Restore to "typical" RADAR Range.
                     }
                  }
               }
            if (RadarZoom == 7)
               { //@ Get here if RADAR is zoomed all the way in. Double separation from center:
               d = d*2.0;
               }
            if (RadarZoom == 1)
               { //@ Get here if RADAR is zoomed almost all the way out.
               d = d * 0.35;
               }
            if (RadarZoom == 0)
               { //@ Get here if RADAR is zoomed all the way Out. Cut separation from center down to 20%:
               d = d * 0.2;
               }
            //@ Calculate XZ position of blip:
            if (!(NetworkMode & 256))
               {
               // Get here if the user has enabled the optional "Segmentation Fault" protection.
               // Most systems do NOT need this extra protection, and even for those that do NOT
               // need it, it is generally harmless. However, disabling it may make for a slightly
               // higher framerate and may smooth some visual effects during certain, rare events.
               if (isnan(d))
                  { // Error! Get here if "d" is not a number. Replace it with a harmless floating-point number.
                  display ((char *)"Cockpit__drawRadar(): Discarding invalid value of d.", LOG_MOST);
                  // Extensive experience has revealed that on very rare occasions at this point, the
                  // value of "d" is somehow corrupted, or is otherwise "Not A Number".  In c++, this
                  // is known as "nan" and it causes a segmentation fault. In this case, we replace "d"
                  // with a genuine floating-point number of sufficient magnitude to avoid displaying
                  // the corresponding dot on the RADAR screen.
                  d = 7.0; // 7.0 is big enough to push this dot beyond RADAR edges.
                  // When d is corrupted, we often find "aw" may also be corrupted. Accordingly,
                  // we also replace that value with something harmless:
                  aw = 25; //@ Harmless value for aw
                  sprintf (DebugBuf, "Cockpit::drawRadar() DebugRJBCC08 Object#%d. d=%f. aw=%d. yf=%f.", i, d, aw, yf);
                  display (DebugBuf, LOG_MOST);
                  }
               }
            float px = -d * sine [aw];
            float py = yf + d * cosi [aw];
            if (((d < 1.18) || (px >= -0.95 && px <= 0.95 && py >= yf - 0.95 && py <= yf + 0.95)) && ThreeDObjects[i]->tl->y > (SeaLevel-30))
               { //@ Get here if blip is within RADAR range
               if (IffOnOff)
                  { //@ Get here if IFF is ON
                  //@
                  //@ Test to see if we are drawing the blip for a sentient player:
                  //@
                  if ((NetworkOpponent && PeerPacketReceivedInThisMissionState) || (ThreeDObjects[i]->Sentient > 1))
                     { //@ Get here if IFF is ON and we have a network Sentient
                     if (i == 1 || i == 3 || i == 5 || i == 7 || i ==9)
                        { //@ Get here for RedTeam blips
                        if (ThreeDObjects[i]->maxDurability > 2401)
                           { //@ Get here if this blip represents a strategic bomber
                           drawBlip(BIG_TRIANGLEBLIP, px, py, zf, 255, 000, 000); //@ Big, intense red triangle blip
                           }
                        else
                           { //@ Get here if this blip represents an aircraft that is NOT a strategic bomber
                           drawBlip(BIG_BLIP, px, py, zf, 255, 000, 000); //@ Big, intense red square blip
                           }
                        }
                     else
                        { //@ Get here for BlueTeam blips
                        if (ThreeDObjects[i]->maxDurability > 2401)
                           { //@ Get here if this blip represents a strategic bomber
                           drawBlip(BIG_TRIANGLEBLIP, px, py, zf, 000, 000, 255); //@ Big, intense blue triangle blip
                           }
                        else
                           { //@ Get here if this blip represents an aircraft that is NOT a strategic bomber
                           drawBlip(BIG_BLIP, px, py, zf, 000, 000, 255); //@ Big, intense blue square blip
                           }
                        }
                     }
                  else
                     { //@ Get here if IFF is ON and we are NOT drawing Sentients
                     if (i%2)
                        { //@ Get here if IFF is ON and nonsentient blip is on RedTeam
                        if (ThreeDObjects[i]->maxDurability == AIRFIELDMAXDURABILITY)
                           { // This is a RedTeam airfield
                           drawBlip(BIG_DIAMONDBLIP, px, py, zf, 255, 64, 64); //@ Bright Red
                           }
                        else
                           { // This is a Red Bot
                           drawBlip(SQUARE_BLIP, px, py, zf, 255, 000, 000); //@ Deep Red
                           }
                        }
                     else
                        { //@ Get here if IFF is ON and nonsentient blip is on BlueTeam
                        if (ThreeDObjects[i]->maxDurability == AIRFIELDMAXDURABILITY)
                           { // This is a BlueTeam airfield
                           drawBlip(BIG_DIAMONDBLIP, px, py, zf, 48, 48, 255); //@ Bright Blue
                           }
                        else
                           { // This is a Blue Bot
                           drawBlip(SQUARE_BLIP, px, py, zf, 000, 000, 255); //@ Deep Blue
                           }
                        }
                     }
                  } //@ end if (IffOnOff)
                else
                  { //@ Get here if IFF is OFF. All blips are grey.
                  if (ThreeDObjects[i]->maxDurability == AIRFIELDMAXDURABILITY)
                     {
                     drawBlip(BIG_DIAMONDBLIP, px, py, zf, 255, 255, 255); //@ White
                     }
                  else
                     {
                     drawBlip(SQUARE_BLIP, px, py, zf, 160, 160, 160); //@ Grey
                     }
                  }
                if ( i == SelectedMissionTarget)
                  { //@ Get here if we are drawing the currently selected target.
                  //@ Preserve enough info to mark location of selected target with a white dot later....
                  SelectedRadarBlipX = px;
                  SelectedRadarBlipY = py;
                  SelectedRadarBlipZ = zf;
                  } //@ Currently Selected target
                if (StrategicWarningTimer == 0)
                   { //@ Get here if we haven't been warned about strategic threats off-screen for awhile
                   StrategicEnemyBomberBeyondRadarDisplay = false; // Disable warning about off-screen strategic hostile bomber
                   }
                } //@ Within RADAR Range
             else
                { //@ Get here if current aircraft is beyond the range of our current RADAR display setting
                if (
                       (ThreeDObjects[i]->tl->y > (SeaLevel + 31)) &&
                          (
                             (ThreeDObjects[i]->id == BOMBER_B29) ||
                             (ThreeDObjects[i]->id == BOMBER_B17) ||
                             (ThreeDObjects[i]->id == BOMBER_B24) ||
                             (ThreeDObjects[i]->id == BOMBER_LANCASTER) ||
                             (ThreeDObjects[i]->id == BOMBER_HE111)
                          )
                   )
                   { //@ Get here if current aircraft is a strategic bomber a little above SeaLevel
                   if (i%2 != MyNetworkId%2)
                      { //@ Get here if current aircraft is hostile
                      StrategicEnemyBomberBeyondRadarDisplay = true; //@ Signal Yellow RADAR background
                      StrategicWarningTimer = 200; //@ Keep yellow RADAR warning active for 200ms or so
                      } //@ End logic for hostile aircraft
                   } //@ End of logic for heavy strategic bomber
                } //@ End of logic for aircraft beyond the range of our current RADAR display setting
             } //@ NOT our own aircraft
       } //@ for every possible aircraft in the mission
    for (i = 0; i < maxmissile; i ++)
        {
        if (missile [i]->target == fplayer && missile [i]->active)
            { //@ Get here when drawing the blip for a bot missile targeting the player
            int aw = fplayer->getAngle (missile [i]);
            if (aw < 0)
                {
                aw += 360;
                }
            float d = fplayer->distance (missile [i]) / 2000.0 * RadarZoom;
            if (RadarZoom == 7)
               { //@ Get here if RADAR is zoomed all the way in. This is a special case. Double separation from center:
               d = d*2.0;
               }
            if (RadarZoom == 1)
               { //@ Get here if RADAR is zoomed almost all the way out.
               d = d * 0.35;
               }
            if (RadarZoom == 0)
               { //@ Get here if RADAR is zoomed all the way out. This is a special case. Cut separation from center down to 20%:
               d = d * 0.2;
               }
            float px = -d * sine [aw];
            float py = yf + d * cosi [aw];
            if ((d < 1.2) || (px >= -1.2 && px <= 1.2 && py >= yf - 1.1 && py <= yf + 1.1))
                {
                drawBlip(TRIANGLE_BLIP, px, py, zf, 000, 000, 000); //@ Black
                }
            }
        }
    gl->disableAlphaBlending ();
    switch (RadarZoom)
        {
        case 0:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"500KM", 240);
            break;
        case 1:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"200KM", 240);
            break;
        case 2:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"050KM", 240);
            break;
        case 3:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"035KM", 240);
            break;
        case 4:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"025KM", 240);
            break;
        case 5:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"020KM", 240);
            break;
        case 6:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"016KM", 240);
            break;
        case 7:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"007KM", 240);
            break;
        case 8:
            font1->drawTextCentered (0.0, (yf-1.0)*7.2, zf * 0.7, (char *)"NO SIGNAL", 240);
            break;
        }
    if (!IffOnOff)
        {
        font1->drawTextCentered (0.3, (yf-0.85)*7.2, zf * 0.7, (char *)"NO IFF ", 240);
        }
    //@ Now, after all blips have been drawn, highlight just one of them
    //@ as our "Selected" target:
    if (IffOnOff && SelectedMissionTarget > 0 && SelectedMissionTarget < 30 && camera == 0)
        { //@ Get here if a valid mission target has been selected and we are looking straight ahead so we can see our RADAR display
        drawBlip(SQUARE_BLIP, SelectedRadarBlipX, SelectedRadarBlipY, SelectedRadarBlipZ, 255, 255, 255); //@ Over-ride all other considerations with White
        }
    } //@ end Cockpit::drawRadar ()


/**********************************
* drawTargeter()
**********************************/
//@ This will draw a rectangle around targeted
//@ objects if HudOnOff, RadarOnOff, and IFFOnOff
//@ are all active. The color of the rectangle will be
//@ grey if IffOnOff is off. If IffOnOff is on,
//@ the color will be Blue if target party is
//@ friendly, orange or red if hostile.
//@
void Cockpit::drawTargeter ()
    {
    if (!HudOnOff)
        {
        return;
        }
    if (!RadarOnOff)
        {
        return;
        }
    if (!IffOnOff)
        {
        return;
        }
    if ((CurrentMissionNumber == MISSION_HEADTOHEAD00 || MISSION_NETWORKBATTLE02) || (CurrentMissionNumber == MISSION_NETWORKBATTLE06))
       { //@ This mission has terrain too low to be seen by RADAR. RADAR targeter needs special handling.
       if (ThreeDObjects[SelectedMissionTarget]->tl->y < (SeaLevel - 30.0))
           { //@ Get here if target is flying too low to be detected by RADAR.
           return; //@ In this case, do NOT draw target rectangle.
           }
       }
    //@
    //@ Determine the color we should use when we draw the target reticle. This is
    //@ determined by the type of mission we are flying (Online multiplayer or
    //@ offline), by the target's party affiliation compared with our own, and
    //@ by the even/odd aircraft number used to divide Sentients into "RED TEAM"
    //@ and "BLUE TEAM" groupings. Of course, if IFF is switched off, then we
    //@ always color the reticle grey regardless of these other factors.
    //@
    if (SelectedMissionTarget != 0)
        { //@ Get here if HUD is on, RADAR is on, and we have selected a target.
        float myphi = fplayer->phi;
        if (myphi < 0)
            {
            myphi += 360;
            }
        float ex1 = cosi [(int) myphi] * ThreeDObjects[SelectedMissionTarget]->zoom, ey1 = -sine [(int) myphi] * ThreeDObjects[SelectedMissionTarget]->zoom;
        float ex2 = -ex1, ey2 = -ey1;
        float ez = ThreeDObjects[SelectedMissionTarget]->zoom;
        gl->enableAlphaBlending ();
        bool full = false;
        //@
        //@ The following block of code is new with version Lac03p32. It changes the
        //@ color of the HUD's target rectangle to RED if the selected Sentient aircraft has
        //@ an odd-numbered missionID number, or to BLUE if the missionID number
        //@ is even.
        //@
        if (ThreeDObjects[SelectedMissionTarget]->Sentient > 3 && IffOnOff)
           { //@ Get here if target is Sentient and IFF is ON.
           if (SelectedMissionTarget%2)
              { //@ Get here if target is a member of Red Team
              glColor4ub (255, 000, 000, 255); //@ Intense Red
              full = true;
              }
           else
              { //@ Get here if target is a member of Blue Team
              glColor4ub (000, 000, 255, 255); //@ Intense Blue
              full = true;
              }
           }
        //@
        //@ The following block of code is new with version Lac03p53. It detects all
        //@ of the online, multiplayer missions and if BOTS are selected, it sets
        //@ corresponding color to translucent Red for "Red Team" or to translucent
        //@ blue for "Blue Team".
        //@
        if (1)
           {//@ Get here if this is a multiplayer network mission.
           if (ThreeDObjects[SelectedMissionTarget]->Sentient < 3)
              { //@ Get here if we've targetted a bot in a multiplayer network mission
              if (SelectedMissionTarget%2)
                 { //@ Get here if targetted bot is a member of RED TEAM
                 if (NetworkMode & 128)
                    { //@ Enhanced display brightness
                    glColor4ub (255, 000, 000, 180); //@ Bright Translucent Red
                    }
                 else
                    {
                    glColor4ub (255, 000, 000, 90); //@ Translucent Red
                    }
                 full = true;
                 }
              else
                 { //@ Get here if targetted bot is a member of BLUE TEAM
                 if (NetworkMode & 128)
                    {
                    glColor4ub (000, 000, 255, 180); //@ Bright Translucent Blue
                    }
                 else
                    {
                    glColor4ub (000, 000, 255, 90); //@ Translucent Blue
                    }
                 full = true;
                 }
              }
           }
        //@ Get here after preconfiguring the color to be used. Now draw target reticle in that color.
        if (!full)
            {
            float dx = (ex2 - ex1) / 4;
            float dy = (ey2 - ey1) / 4;
            float dz = ez / 2;
            glBegin (GL_LINE_STRIP);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y + ez - dz, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1 + dx, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1 + dy);
            glEnd ();
            glBegin (GL_LINE_STRIP);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2 - dx, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2 - dy);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2, ThreeDObjects[SelectedMissionTarget]->tl->y + ez - dz, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2);
            glEnd ();
            glBegin (GL_LINE_STRIP);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2, ThreeDObjects[SelectedMissionTarget]->tl->y - ez + dz, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2, ThreeDObjects[SelectedMissionTarget]->tl->y - ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2 - dx, ThreeDObjects[SelectedMissionTarget]->tl->y - ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2 - dy);
            glEnd ();
            glBegin (GL_LINE_STRIP);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1 + dx, ThreeDObjects[SelectedMissionTarget]->tl->y - ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1 + dy);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y - ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y - ez + dz, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glEnd ();
            }
        else
            {
            // Select narrow or wide line width based on the "128 bit" of NetworkMode:
            if (NetworkMode & 128)
               { // Enhanced display detail
               glLineWidth(8);
               }
            else
               { // Normal display detail
               glLineWidth(2);
               }
            glBegin (GL_LINE_STRIP);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex2, ThreeDObjects[SelectedMissionTarget]->tl->y - ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey2);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y - ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glVertex3f (ThreeDObjects[SelectedMissionTarget]->tl->x + ex1, ThreeDObjects[SelectedMissionTarget]->tl->y + ez, ThreeDObjects[SelectedMissionTarget]->tl->z + ey1);
            glEnd ();
            }
        gl->disableAlphaBlending ();
        } //@ end Get here if HUD is on, RADAR is on, and we have selected a target.
    } //@ end Cockpit::drawTargeter ()


void Cockpit::drawThrustBar()
    {
    extern float ScreenFOVx;
    char str [STDSIZE];
    CColor color;
    int alpha = 175;
    float yfv;
    unsigned int red = 128;
    unsigned int green = 128;
    unsigned int blue = 128;
    unsigned int transparency = 255;
    DamageRatio = fplayer->Durability / fplayer->maxDurability;
    if (DamageRatio < 0.6)
       {
       red = 255;
       green = 0;
       blue = 0;
       }
    glDisable (GL_LIGHTING);
    glLineWidth (LINEWIDTH(1.0F));
    glDisable (GL_DEPTH_TEST);
    gl->enableAlphaBlending ();
    glColor4ub (red, green, blue, transparency);
    if (fplayer->WEPLevel)
        {
        setColor (255);
        }
    float xf = -0.93F, xfl = 0.06F, yf=-2.0F, yfl = 0.7F, zf=-4.0F * ScreenFOVx; //@ was xf=-1.5F
    if (difficulty >3)
       { //@ Get here if configured for high realism.
       //@ Draw BOTH versions of thrustbar to help with development:
       if (1) // Production version
          { //@ Draw ThrottleReference thrustbar
          yfv = ((float)ThrottleReference / -65535.0 * 2.2F - 2.1F) /2.4;
          }
       else // Development and debugging
          { //@ Draw thrust-based thrusbar
          yfv = (fplayer->thrust / fplayer->maxthrust * 2.8F - 2.1F) /5.0;
          if (yfv > 0.400)
             { //@ Establish a vertical limit so thrustbar doesn't get too tall...
             yfv = 0.400;
             }
          //@ sprintf (DebugBuf, "drawThrustBar(): yfv = %f.", yfv);
          //@ display (DebugBuf, LOG_MOST);
          }
       }
    else
       { //@ Get here if configured for relaxed realism
       yfv = (fplayer->thrust / fplayer->maxthrust * 2.8F - 2.1F) /5.0;
       }
    if(yfv >  0.7F)
        {
        yfv =  0.7F;
        }
    if(yfv < -0.5F) //@ was -0.7F
        {
        yfv = -0.5F; //@ was -0.7F
        }
    if (fplayer->FuelLevel <= 0)
        {
        yfv = -0.7;
        }
    glBegin (GL_QUADS);
    glVertex3f (xf - xfl, yf - yfl, zf);  //@ fixed
    glVertex3f (xf + xfl, yf - yfl, zf);  //@ fixed
    glVertex3f (xf + xfl, yf + yfv, zf);  //@ var
    glVertex3f (xf - xfl, yf + yfv, zf);  //@ var
    glEnd ();
    setColor(alpha);
    sprintf (str, "THR");
    font1->drawText (xf*11.5F, (yf - 0.85F)*10.0F, zf, str, &color);
    glEnd();
    gl->disableAlphaBlending ();
    } //@ end Cockpit::drawThrustBar()


void Cockpit::drawWeapon ()
    {
    extern float ScreenFOVx;
    char str [20];
    CColor color;
    CVector3 tl, n;
    CRotation r;
    if (!HudOnOff)
        {
        return;
        }
    if (fplayer->missiles [fplayer->missiletype] <= 0)
        {
        //@ Get here if selected missile rack is empty.
        return;
        }
    //@ Get here if selected missile rack is not empty.
    color.setColor (240, 240, 240);
    color.c [3] = 255;
    tl.x = 0.35;
    tl.y = -0.3;
    tl.z = -0.5;
    gl->disableAlphaBlending ();
    glEnable (GL_DEPTH_TEST);
    CModel *missile = NULL;
    if (fplayer->missiletype == 0)
        {
        missile = &model_bomb01;
        }
    else if (fplayer->missiletype == 1)
        {
        missile = &model_missile2;
        }
    else if (fplayer->missiletype == 2)
        {
        missile = &model_missile3;
        }
    else if (fplayer->missiletype == 3)
        {
        missile = &model_missile4;
        }
    else if (fplayer->missiletype == 4)
        {
        missile = &model_missile5;
        }
    else if (fplayer->missiletype == 5)
        {
        missile = &model_missile6;
        }
    else if (fplayer->missiletype == 6)
        {
        missile = &model_missile7;
        }
    else if (fplayer->missiletype == 7)
        {
        missile = &model_missile8;
        }
    float zf = -4.0F * ScreenFOVx;
    font1->drawText (25.2, -32.5, zf, missile->name, &color);
    sprintf (str, "N %d", fplayer->missiles [fplayer->missiletype]);
    font1->drawText (35.2, -32.5, zf, str);
    } //@ end Cockpit::drawWeapon ()






//@
//@
//@ Cockpit::setColor (int alpha)
//@
//@ This can set the color of HUD bars and RADAR circle to a unique
//@ value for each different aircraft. The different aircraft are
//@ referenced through "&model_figb" thru "&model_figBS" as defined
//@ in main.cpp.
//@
void Cockpit::setColor (int alpha)
    {
    if (fplayer->o == &model_fig)
        {
        glColor4ub (240, 240, 240, alpha);    //@ bright grey
        }
    else
        {
        glColor4ub (240, 240, 240, alpha);    //@ We always use grey.
        }
    } //@ end Cockpit::setColor (int alpha)

//@
//@
//@ Cockpit::setColor (CColor *color, int alpha)
//@
//@ This can set the color of HUD graphical, scrolling altitude
//@ ladder and the central target circle pattern to a unique
//@ value for each different aircraft. The different aircraft are
//@ referenced through "&model_figb" thru "&model_figBS" as defined
//@ in main.cpp.
//@
void Cockpit::setColor (CColor *color, int alpha)
    {
    if (fplayer->o == &model_fig)
        {
        color->setColor  (240, 240, 240, alpha);    //@ bright grey
        }
    else
        {
        color->setColor (240, 240, 240, alpha); //@ We always use grey.
        }
    } //@ end Cockpit::setColor (CColor *color, int alpha)




void render()
{
  glClear( GL_COLOR_BUFFER_BIT );

  glBegin(GL_LINES);
  for( double i = 0 ; i < 2*3.14159; i+=0.01 )
  {
    double value1 = cos(i) ;
    double value2 = sin(i) ;
    glColor3d( fabs(value1), fabs(value1)*fabs(value2), fabs(value2) );
    glVertex2d( .2*value1*value2,.4*value2 ) ;
    glVertex2d( value1, value2 ) ;
  }
  glEnd() ;

  glutSwapBuffers() ;
}
