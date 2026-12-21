/*
    LAC (Linux Air combat)e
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

/* This file includes all AI objects instancing models. */

#include "aiobject.h"
#include "glland.h"
#include "land.h"
#include "main.h"
#include "mathtab.h"
#include "mission.h"
#include "NetworkApi.h"
#include "InterpolationHelper.h"

//@ External Variables:
extern bool ClearSpeedHistoryArrayFlag;
extern bool GearUpDamageAlreadyInflicted;
extern bool LandedAtSafeSpeed;
extern bool LandingLogged;
extern bool OnTheGround;
extern bool MissileFired;
extern bool NetworkMissionIsActiveWithDataFlow;
extern bool NewSystemMessageNeedsScrolling;
extern bool PlayerCollidedWithAircraftCarrier;
extern bool RadarReflectorBlueHasBeenDestroyedAtLeastOnce;
extern bool RadarReflectorRedHasBeenDestroyedAtLeastOnce;
extern bool RecoveredFromStall;
extern bool TakeoffLogged;
extern bool TrimSpeedHistoryArrayFlag;
extern bool WindNoiseOn;

extern bool NetPeerNotAssertingEngineThrust[10];

extern char CurrentMissionNumber;

extern char DebugBuf[];
extern char SystemMessageBufferA[];

extern unsigned char MissionHeadToHead00State;

extern unsigned char AirfieldChosenForLanding;
extern unsigned char AirfieldRequested;
extern unsigned char BattleshipSunkAlertCountBlue;
extern unsigned char BattleshipSunkAlertCountRed;
extern unsigned char DefaultAircraft;
extern unsigned char GoodMenuBehavior;
extern unsigned char HighestRecentMyNetworkId;
extern unsigned char MissionObjectHqBlue;
extern unsigned char MissionObjectHqRed;
extern unsigned char MaxPlayersInCurrentMission;
extern unsigned char MissionHeadToHead00State;
extern unsigned char MissionCommander;
extern unsigned char MissionCommanderCandidate;
extern unsigned char MissionIdNegotiationCount;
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
extern unsigned char MissionObjectRadarBlue1;
extern unsigned char MissionObjectRadarRed1;
extern unsigned char MissionObjectRadarBlue2;
extern unsigned char MissionObjectRadarRed2;
extern unsigned char MissionObjectRadarBlue3;
extern unsigned char MissionObjectRadarRed3;
extern unsigned char MissionObjectRadarBlue4;
extern unsigned char MissionObjectRadarRed4;
extern unsigned char MissionOutPacketCount;
extern unsigned char MissionStateNetworkBattle;
extern unsigned char MyNetworkId;
extern unsigned char NetworkApiVersion;
extern unsigned char NetworkOpponent;
extern unsigned char NewestInPacketId;

extern unsigned char MyNetworkId;
extern unsigned char NetworkOpponent; //@ If this flag is set, don't calculate fancy maneuvers because our opponent is a human.
extern unsigned char RecentVictim;

extern unsigned int DisplayedAirSpeed;
extern unsigned int OnTheGroundTimer;

extern int AirfieldXMax;    //@ End of pavement
extern int AirfieldXMin;    //@ End of pavament
extern int AirfieldYMax;    //@ Edge of pavement
extern int AirfieldYMin;    //@ Edge of pavement
extern int IffOnOff;
extern int MissionEndingTimer;
extern int MissionEndingTimer2;
extern int MissionNumber;
extern int NetworkMode;
extern int OneSecondTimer;
extern int RadarOnOff;
extern int ThrottleReference;

extern Uint32 DeltaTime;
extern Uint32 LandingTimer;
extern Uint32 Me163LandingTimer;
extern Uint32 ViewResetTimer;

extern float BlackoutSensitivity;
extern float BombCompressibilitySpeed;
extern float CompressibilityRollFactor;
extern float ConfiguredViewDistance;
extern float RecentVictimAltitude;
extern float RecentVictimGamma;
extern float RecentVictimPhi;
extern float RecentVictimTheta;
extern float RecentVictimVelocity;
extern float RecentVictimXPosition;
extern float RecentVictimZPosition;
extern float RegulatedForceX;
extern float RegulatedForceY;
extern float RegulatedForceZ;
extern float SeaLevel;
extern float TrueAirSpeed;

extern LacUdpApiPacket InPacket;

extern FILE *OnlineScoreLogFile;


/*
*
* Function Prototypes:
*/

void CalculateTrueAirspeed();
void event_targetNext();
void RegulateGamma ();
void RegulateXYZForces(float forcex, float forcey, float forcez);
void TestAltitudeAirDensity();
void TestDiveSpeedStructuralLimit();
void TestForExcessGamma();
void TestForFlapEffects();
void TestForLoopBeyondVertical();
void TestForSpeedBrakeDrag();
void TestForUndercarriageEffects();
void TestForWindNoise();

extern void RearmRefuelRepair();
extern void UpdateOnlineScoreLogFileWithCrashes();
extern void UpdateOnlineScoreLogFileWithLandings();
extern void UpdateOnlineScoreLogFileWithTakeoffs();

// core AI method
void AIObj::aiAction (Uint32 dt, AIObj **f, AIObj **m, DynamicObj **c, DynamicObj **flare, DynamicObj **chaff)
    {
    int i;
    timer += dt;
    if (!active && !draw)   // not active, not drawn, then exit
        {
        return;
        }
    //@
    //@ Update "Time To Live" ("ttl") timers to govern the rate at which
    //@ the player can launch sequences of weapons:
    //@
    if (firecannonttl > 0)
        {
        firecannonttl -= dt;    // time to fire the next cannon
        }
    if (firemissilettl > 0)
        {
        firemissilettl -= dt;    // time to fire the next missile
        }
    if (fireflarettl > 0)
        {
        fireflarettl -= dt;    // time to fire the next flare
        }
    if (firechaffttl > 0)
        {
        firechaffttl -= dt;    // time to fire the next chaff
        }
    if (smokettl > 0)
        {
        smokettl -= dt;        // time to activate next smoke element
        }
    // move this object according to our physics model:
    move (dt);
    //@ if (this->MyMissionPlayerNumber == 2)
       //@ { //@ We get here frequently, whether packets are flowing or not.
       //@ display ((char *) "AI230329AA.", LOG_MOST);
       //@ }
    if (id >= STATIC_PASSIVE)   // no AI for static ground objects (buildings)
        { //@ Get here frequently, for every static object, like buildings.
        //@ display ((char *) "AI230329AB.", LOG_MOST);
        return; // Static ground objects have no need for AI treatment
        }
    //@
    //@ Special handling for rockets and bombs before the NetworkMissionIsActiveWithDataFlow shortcut:
    //@
    if (haveMissile())
       { //@ Get here frequently whenever we are lugging at least one rocket.
       if ((missiletype == BOMB01 - MISSILE1) || (missiletype == MISSILE_DF1 - MISSILE1))
          { //@ Get here if the current object is a rocket, bomb, or missile.
          ttf = 0; //@ Bombs and DumbFire missiles do not suffer targetting delay.
          }
       }
    // set smoke for objects in motion:
    if ((id >= MISSILE1 && id < MISSILE_MINE1) || (id >= FIGHTER1 && id <= FIGHTER_HAWK))
        { // Get here whenever a rocket is in flight.
        // display ((char *) "AI230405AD.", LOG_MOST); //@ We DO get here when missiles are in flight.
        float sz = COS(gamma) * COS(phi) * zoom * 1.1; // polar (spherical) coordinates
        float sy = -SIN(gamma) * zoom * 1.1;
        float sx = COS(gamma) * SIN(phi) * zoom * 1.1;
        // some smoke elements per discrete movement
        float fg = sqrt (forcex * forcex + forcey * forcey + forcez * forcez) * 1.5; //@ Was 13
        if (fg >= MAXSMOKEELEM)
            {
            fg = (float) MAXSMOKEELEM - 0.5;
            }
        for (i = 0; i < (int) fg; i ++)
            {
            float fac = (float) i / fg;
            smoke->setSmoke (tl->x - sx - forcex * fac, tl->y - sy - forcey * fac, tl->z - sz - forcez * fac, (int) phi, 39 - i);
            }
        smoke->move (dt, (int) fg + 1);
        }
    if (!active)   // not active, then exit
        {
        return;
        }
    if (explode > 0 || sink > 0)   // exploding or sinking, then exit
        {
        thrust = 0; //@ Exploding or sinking objects have no thrust.
        return;
        }
    if (NetworkMissionIsActiveWithDataFlow)
        { //@ No aircraft AI between InPackets. Helps minimize network jitter.
        if (this->MyMissionPlayerNumber == 2)
           { //@ We get here frequently in normal, online flight when InPackets are flowing
           //@ display ((char *) "AI230329AF.", LOG_MOST);
           }
        manoeverstate = 100; //@ Ensure no fancy manoevers elsewhere.
        //@ We get here frequently when packets are flowing.
        //@ display ((char *) "AI230405AB", LOG_MOST);
        return; //@ No further processing of anything between InPackets...
        }
    //@
    //@ Get here only if no InPackets are flowing. In those cases we can allow AI to
    //@ function with all the intelligence it can muster. Every aircraft that proceeds
    //@ beyond this point is a "bot".
    //@
    //@ if (this->MyMissionPlayerNumber == 2)
       //@ { //@ In normal flight, we only get here for Bot #2.
       //@ display ((char *) "AI230329AG.", LOG_MOST);
       //@ }
    // do expensive calculations only once
    float TerrainHeightBelowMe = l->getExactHeight (tl->x, tl->z);
    //@
    //@ AI generally has a "target". Analyze its location as an input to
    //@ future AI maneuovers and attempts to find and attack the target:
    //@
    if (target != NULL)
        { //@ In the FIGHTERS TRAINING mission, we get here each time we process Bot #2
        if (this->MyMissionPlayerNumber == 2)
           {
           // display ((char *) "AI230329AH.", LOG_MOST);
           }
        disttarget = distance (target);    // distance to target
        }
    else
        { //@ Get here if this bot has no target.
        disttarget = 1;
        if (this->MyMissionPlayerNumber == 2)
           {
           //@ When packets are NOT flowing, we get here a lot if bot #2 has no target.
           // display ((char *) "AI230329AI.", LOG_MOST);
           }
        }
    // We never get here if packets are flowing.
    if (id >= MISSILE1 && id <= MISSILE2)
        { //@ Get here only if the current object is a bot missile or rocket
        if (target == NULL)
            { //@ Get here if bot missile or rocket has no target.
            ttl = 0; // "time to live". Set to 0 to sink with gravity
            }
        else if (!target->active)
            { //@ Get here if bot missile or rocket has a target that is not active.
            ttl = 0;// "time to live". Set to 0 to sink with gravity
            }
        }
    if (target == NULL)
        { //@ Get here frequently for every bot without a target.
        if (this->MyMissionPlayerNumber == 2)
           { //@ In normal flight, we never get here if packets are flowing (of course).
           //@ When packets are NOT flowing, aircraft without a target get here frequently.
           // display ((char *) "AI230329AK.", LOG_MOST);
           }
        if (bomber)
            { //@ Get here if this is a bomber bot without a target
            targetNearestGroundEnemy (f);
            }
        else
            { //@ Get here if this bot is NOT a bomber.
            targetNearestEnemy (f);
            }
        }
    //@
    //@ If this is not an AI object, we are done:
    //@
    if (!ai)
        {
        return; // Not an AI object. We are done!
        }
    //@
    //@ Get here only if this is an AI object.
    //@
    if (id >= FIGHTER1 && id <= FIGHTER2 && manoeverstate!=100)   // for fighters do the following
        { //@ Get here if object is an aircraft
        //@
        //@ Display some AI-related run-time diagnostic information. This should be
        //@ helpful when debugging or improving AI. To avoid excessive reporting, we
        //@ will only display debug information about Player #1 within each mission,
        //@ which is identified via the "MyMisionPlayerNumber" attribute.
        //@
        //@
        //@ When interpreting the resulting run-time diagnostic information, it will
        //@ be helpful to remember the following geometric principles:
        //@
        //@ "gamma" is climb angle, where 180 = level flight, 90 = straight down, 270 = straight up.
        //@ "gamma never diminishes below 90 and it never exceeds 270. When looping thru vertical
        //@ and beyond, gamma increases up to 270 and then diminishes below 270.
        //@
        //@ "phi is compass heading".
        //@
        //@ "theta is roll angle, where "0" = wings level. Wings vertical = 90 or -90. Upside down = 180 or -180.
        //@ "theta can range anywhere from -180 to +180.
        //@
        //@ For any bot, "TerrainHeightBelowMe" yields the altitude of the terrain directly below.
        //@

        /* Comment out the following block of code when NOT debugging or optimizing bot AI:
        static char PriorManoeverState;
        */

        /*
        if (this->MyMissionPlayerNumber == 2)
           {
           sprintf (
                          DebugBuf,
                          "AIObj::aiAction MyPlayerNumber=%d. AircraftType=%d, manoeverstate= %d, gamma=%f, phi=%f, theta=%f, tl->y=%f, recrolleffect=%f, recelevatoreffect=%f, thrust=%f, realspeed=%f, recheight = %f, TerrainHeightBelowMe = %f, manoeverheight = %d.",
                          this->MyMissionPlayerNumber,
                          this->id,
                          manoeverstate,
                          gamma,
                          phi,
                          theta,
                          tl->y,
                          recrolleffect,
                          recelevatoreffect,
                          thrust,
                          realspeed,
                          recheight,
                          TerrainHeightBelowMe,
                          manoeverheight
                          );
                     display (DebugBuf, LOG_MOST);

                  /* This block of code is useful for debugging and for
                  *  further development, but it is commented out for
                  *  production versions to help frame rate.
                  *
                  if (manoeverstate != PriorManoeverState)
                     { //@ Get here ONCE each time manoeverstate changes
                     switch (manoeverstate)
                        {
                        case 0:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"0 \"", "r");
                           break;
                           }
                        case 1:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"1 \"", "r");
                           break;
                           }
                        case 2:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"2 \"", "r");
                           break;
                           }
                        case 3:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"3 \"", "r");
                           break;
                           }
                        case 4:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"4 \"", "r");
                           break;
                           }
                        case 5:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"5 \"", "r");
                           break;
                           }
                        case 6:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"6 \"", "r");
                           break;
                           }
                        case 7:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"7 \"", "r");
                           break;
                           }
                        case 8:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"8 \"", "r");
                           break;
                           }
                        case 9:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"9 \"", "r");
                           break;
                           }
                        case 10:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"10 \"", "r");
                           break;
                           }
                        case 11:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"11 \"", "r");
                           break;
                           }
                        case 12:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"12 \"", "r");
                           break;
                           }
                        case 13:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"13 \"", "r");
                           break;
                           }
                        case 14:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"14 \"", "r");
                           break;
                           }
                        case 15:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"15 \"", "r");
                           break;
                           }
                        case 16:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"16 \"", "r");
                           break;
                           }
                        case 17:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"17 \"", "r");
                           break;
                           }
                        case 18:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"18 \"", "r");
                           break;
                           }
                        case 19:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"19 \"", "r");
                           break;
                           }
                        case 20:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"20 \"", "r");
                           break;
                           }
                        case 21:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"21 \"", "r");
                           break;
                           }
                        case 100:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"100 \"", "r");
                           break;
                           }
                        default:
                           {
                           popen ("espeak -p 80 -a 120  -s 200 \"Undefined. \"", "r");
                           break;
                           }
                        } //@ end "switch (manoeverstate)"
                     }
                  PriorManoeverState = manoeverstate;
            }
            */
        } //@ end "Get here if object is an aircraft"
    //
    // Bot maneuvers are managed by the following sequence of "manoeverstate" logic:
    //
    if (tl->y > 200 && manoeverstate != 100)
       { //@ Get here if any bot has climbed beyond about 4700ft
       if (this->MyMissionPlayerNumber == 2)
          { //@ In normal flight, we never get here if packets are flowing.
          //@ When packets are NOT flowing, we only get here if bot #1 climbs above about 4700ft.
          //@display ((char *) "AI230329AW.", LOG_MOST);
          }
       manoeverstate = 11; //@ Start a descent.
       }
    if (active && draw)
        {


















        if (manoeverstate == 0)
           {
           //@
           //@ Descent until we get too low for safety, whereupon
           //@ we advance to state 1.
           //@
            if (fabs (theta) > 20)
                { //@ Get here if wings are not level
                recrolleffect = -0.5; //@ Keep rolling wings until the level
                }
            else
                { //@ Get here when wings are more-or-less level
                recrolleffect = 0.0; //@ keep wings level
                }
           recruddereffect = 0.7; //@ Try for spiral descent
           // Gradually adjust elevators toward -0.6:
           if (recelevatoreffect > -0.6)
              { // Get here if elevator pressure is higher than we want
              recelevatoreffect -= (0.25 /((float)dt)); //@ Diminish it a bit
              }
           else
              { // Get here if elevator pressure is NOT higher than we want
              recelevatoreffect += (0.25 /((float)dt)); //@ Increase it a bit
              }
           // Get here after adjusting elevators toward about -0.6.
           if (fabs (tl->y - TerrainHeightBelowMe) < 50)
               { //@ Get here if this object ever descends below about 1400ft.
               manoeverstate = 1;
               }
           }
        if (manoeverstate == 1)
            {
            //@
            //@ Get here if our altitude ever goes dangerously low.
            //@
            //@ Immelmann part 1: Level elevators, Roll until wings are level, then go to state 2.
            // Gradually bring elevator pressure to 0.1:
            if (recelevatoreffect > 0.1)
               { //@ If elevators set too high, diminish a bit:
               recelevatoreffect -= (0.25 /((float)dt));
               }
            else
               { //@ If elevators set too low, increase a bit:
               recelevatoreffect += (0.25 /((float)dt));
               }
            // Get here after adjusting elevators toward 0.1
            //@ If wings are not level, start rolling
            if (fabs (theta) > 10) //@ was 10
                {
                recrolleffect = -1;
                }
            else
                { //@ Stop rolling when wings are more-or-less level
                recrolleffect = 0;
                manoeverstate = 2; //@ After leveling nose and wings, continue Immelman with manoeverstate 2
                }
            }
        if (manoeverstate == 2) //@ Immelman Part 2: steep climb, no roll.
            {
            if (fabs (theta) <= 150)
                {
                //@ remain in this state until we loop thru vertical and begin inverted descent.
                //@ We don't change compass heading (phi) at all in this state.
                recrolleffect = 0; //@ We also keep our wings level, so theta stays at 0.
                // Gradually adjust elevator pressure to 1.0:
                if (recelevatoreffect < 1.0)
                   { // If elevatore pressure is less than we want
                   recelevatoreffect +=  (0.25 /((float)dt)); // Increase it a bit
                   }
                else
                   { // Otherwise, if it might be too much:
                   recelevatoreffect = 1.0; //@ Limit elevator pressure to 1.0.
                   }
                }
            else
                {
                manoeverstate = 3; //@ After starting our steep climb, continue Immelman with manoeverstate 3
                }
            }
        if (manoeverstate == 3) //@ Immelman Part 3: Crest our loop. No roll.
            {
            if (gamma > 190)
                { // Get here if still in a climb
                recrolleffect = 0;
                // Gradually adjust elevator pressure to 1.0:
                if (recelevatoreffect < 1.0)
                   { //@ Get here if elevatoreffect is not very strong
                   recelevatoreffect += (0.25 /((float)dt)); //@ Gradually increase recelevatoreffect
                   }
                if (recelevatoreffect > 1.0)
                   {
                   elevatoreffect = 1.0;
                   }
                // Get here after adjusting elevator pressure toward 1.0
                }
            else
                { //@ Get here if NO LONGER in a steep climb
                if (myrandom(100) < 50)
                   { //@ Sometimes branch back to state 4
                   manoeverstate = 4;
                   }
                else
                   { //@ Otherwise branch to state 10
                   if (fabs (tl->y - TerrainHeightBelowMe) > 50)
                      { //@ If we are high enough for safety
                      manoeverstate = 10;
                      }
                   else
                      { //@ If NOT high enough for safety, find a climbing state
                      manoeverstate = 1;
                      }
                   }
                }
            }
        if (manoeverstate == 4) //@ Immelman Part 4: Roll until wings stabilize level then level nose at top of loop. Fly straight and almost level.
            {
            // Gradually adjust elevator pressure to 0.1:
            if (recelevatoreffect > 0.1)
               { // Get here if elevator pressure is higher than we want
               recelevatoreffect -=  (0.25 /((float)dt)); // diminish it a bit.
               }
            else
               { // Get here if elevator might be lower than we want
               recelevatoreffect +=  (0.25 /((float)dt)); // increase it a bit.
               }
            // Roll wings level
            if (fabs (theta) > 20)
                { //@ Get here if NOT rolled level
                recrolleffect = 1; // Assert strong roll
                }
            else
                { //@ Get here after wings have rolled more-or-less level
                recrolleffect = 0; // Stop rolling.
                if (InertiallyDampenedPlayerSpeed < StallSpeed * 1.5)
                   { //@ Get here if NOT going fast enough for zoom climb
                   manoeverstate = 0; //@ Usually state 0 follows state 4
                   }
                else
                   { //@ Get here if going fast enough for zoom climb. Consider State 16
                   if (myrandom(100) > 70)
                      { //@ Get here 30% of the time.
                      manoeverstate = 16; //@ Sometimes a zoom climb is interesting.
                      }
                   else
                      { //@ Get here 70% of the time.
                      manoeverstate = 0;  //@ But usually we branch back to state 0 anyway.
                      }
                   }
                }
            }
        if (manoeverstate == 10)   // Shallow Dive. No roll.
            {
            //@ State 10 results in a shallow climb (without roll) until we stall out and
            //@ gamma reverses or drops dramatically. Then it goes to state 11.
            //@ Usually, however, before we ever stall out, other logic forces us
            //@ into some other state.
            //
            // First, level wings until more-or-less flat:
            if ((fabs)(theta) > 15)
               {
               recrolleffect = 1.0;
               }
            else
               {
               recrolleffect = 0;
               }
            // Get here after asserting a roll if our wings are not level yet.
            //
            // Now gradually adjust our elevator pressure to 0.5:
            if (recelevatoreffect < 0.5)
                { // Get here if elevator pressure is lower than we like
                recelevatoreffect += (0.25 /((float)dt)); // Increase it a bit
                }
            else
               { // Get here if elevator pressure might be higher than we like
               recelevatoreffect -= (0.25 /((float)dt)); // Decrease it a bit
               }
            // Get here after adjustting elevator pressure toward 0.5.
            if (gamma > 260  || gamma < 75)
                { //@ Get here whenever we can no longer sustain climb.
                manoeverstate = 11;
                }
            }
        if (manoeverstate == 11) //@ Make sure we are high enough before descending in manoeverstate 12...
            {
            if (fabs (tl->y) > 100)
               { //@ If we've climbed to a safe altitude, go to state 12.
               manoeverstate = 12;
               }
            else
               {
               //@ Otherwise, if we're not high enough, go back to state 1 for further climbing
               manoeverstate = 1;
               }
            }

        if (manoeverstate == 12) //@ Roll inverted and descend awhile...
            {
            //
            // To start this state off, roll inverted:
            //
            if (fabs (theta) < 170)
               { //@ Get here if NOT inverted yet
               //@ Gradually increase neg rolleffect to commence roll
               if (rolleffect > -1.0)
                  { // Get here if we need more neg aileron pressure rolling to our liking
                  rolleffect -= (0.25 /((float)dt)); //@ Gradually assert more neg aileron
                  }
               else
                  { // Get here if we might already have more neg aileron pressure than we like
                  rolleffect = -1.0; // Assert max neg aileron pressure. Keep rolling
                  }
               // Get here after adjusting aileron pressure toward 0.6
               }
            else
               { //@ Get here if we are nicely inverted
               rolleffect = 0; //@ Stop rolling
               }
            if (tl->y > 100)
               { //@ Get here if this aircraft is flying too high to be any fun....
               // Adjust our nose into a dive:
               if (gamma >150)
                  { //@ Get here while flying upside down,nose still aimed upward or if dive is not steep enough
                  //@
                  //@ While still flying inverted, gradually pull back on joystick
                  //@ to start a dive:
                  //@
                  if (recelevatoreffect < 1.0)
                     { //@ Get here if not yet pulling as hard as possible
                     recelevatoreffect += (0.25 /((float)dt)); //@ Pull a little harder...
                     }
                  else
                     { //@ Get here if already pulling VERY hard
                     recelevatoreffect = 1.0; //@ Hard, uniform pull while nose is high.
                     }
                  // Get here while nose is high after adjusting elevator pressure toward 1.0
                  }
               else
                  { // Get here while rolled upside down, altitude is too high, but nose has descended into a nice dive
                  //@ Diminish stick pressure to hold current dive angle:
                  if (recelevatoreffect > 0)
                     { //@ Get here if we haven't diminished elevator pull all the way yet
                     recelevatoreffect -= (0.25 /((float)dt)); // Diminish elevator pull a bit more
                     }
                  else
                     { //@ Get here if elevator pressure might be negative. Increase it into positive territory:
                     recelevatoreffect += (0.25 /((float)dt)); // Increase it a bit.
                     }
                  // Still flying upside down, up too high, nose downward, elevator pressure near zero,
                  }
               }
            else
               { //@ Still flying upside down and diving. Get here if we are NOT excessively high.
               if (gamma >150)
                  { //@ Get here if nose ever climbs upward approaching or in a climb
                  //@
                  //@ While still flying inverted, gradually push forward on joystick
                  //@ to start a dive. We want elevator pressure to drop down to -0.5:
                  //@
                  if (recelevatoreffect > -0.5)
                     { //@ Get here if not yet pulling reasonably
                     recelevatoreffect -= (0.25 /((float)dt)); // Diminish elevator pressure a little
                     }
                  else
                     { //@ Get here if we may already have diminished elevator pressure too for.
                     recelevatoreffect += (0.25 /((float)dt)); // Adjust elevator pressure up a bit
                     }
                  // Get here flying upside down while altitude is nice, with moderate diving pressure on elevators
                  }
               else
                  { // Get here flying upside down while altitude is too high but nose has descended into a nice dive
                  // Adjust elevator pressure to hold current dive angle:
                  if (recelevatoreffect > 0)
                     { //@ Get here if elevator pressure is higher than we like
                     recelevatoreffect -= (0.25 /((float)dt)); //@ Diminish elevator pull a bit more
                     }
                  else
                     { //@ Get here if elevator pressure might be lower than we like
                     recelevatoreffect += (0.25 /((float)dt)); //@ Keep elevator pressure completely relaxed to hold dive angle
                     }
                  }
                // Get here flying upside down while altitude is moderate.
               }
            if (fabs (tl->y - TerrainHeightBelowMe) < 80)
                { //@ Get here when our dive takes us dangerously low (about 1200ft)
                manoeverstate = 20;
                }
            } //@ end "if (manoeverstate == 12)"

        if (manoeverstate == 16)
           { //@ Get here with wings more-or-less level and speed at least 1.5xStallSpeed
           if (gamma > 240)
              { //@ Get here if we are sufficiently nose high
              // Release elevator pressure
              if (recelevatoreffect > 0)
                 { // Get here if elevator pressure is higher than we like
                 recelevatoreffect -=  (0.25 /((float)dt)); // Decrease it a bit
                 }
              else
                 { // Get here if elevator pressure is negative
                 recelevatoreffect += (0.25 /((float)dt)); // Increase it a bit
                 }
              // Get here after adjusting elevator pressure toward zero.
              recthrust = 0.4; //@ We need to dissipate speed to get out of this state.
              if (myrandom(1000) < 2)
                 { //@ Sometimes, at infrequent, random intervals, we abandon state 16 for state 12.
                 manoeverstate = 12;
                 }
              }
           else
              { //@ Get here if we are NOT sufficiently nose high
              if (fabs(theta) > 90)
                 { // Get here if our roll is generally upward
                 // Adjust elevatoreffect toward -1.
                 if (recelevatoreffect > -1.0)
                    {  // Get here if we have too much elevatoreffect
                    recelevatoreffect -= (0.25 /((float)dt)); // Diminish it a bit
                    }
                 else
                    { // Get here if elevatoreffect has gone too far negative
                    recelevatoreffect = -1.0; // Stabilize at -1.0;
                    }
                 }
              else
                 { //@ Get here if our roll is generally downward
                 // Adjust elevatoreffect toward 1.0
                 if (recelevatoreffect < 1.0)
                    {  // Get here if we have too little elevatoreffect
                    recelevatoreffect += (0.25 /((float)dt)); // Increase it a bit
                    }
                 else
                    { // Get here if elevatoreffect has gone too far positive
                    recelevatoreffect = 1.0; // Stabilize at 1.0;
                    }
                 }
              }
           if (InertiallyDampenedPlayerSpeed < StallSpeed * 1.7)
              { //@ Get here when our speed diminishes enough to make us a tempting target
              recrolleffect = 1.0; //@ Aileron Roll a bit just to keep it interesting
              if (gamma > 240)
                 { // Get here if we are in a steep climb
                 if (recelevatoreffect < 1.0)
                    {
                    recelevatoreffect += (0.25 /((float)dt)); //@ Gradually assert elevators to commence strong, climbing barrel roll
                    }
                 else
                    {
                    recelevatoreffect = 1.0; //@ Don't stress elevators beyond reason
                    }
                 }
              }
           if (InertiallyDampenedPlayerSpeed < StallSpeed * 1.4) //@ was 1.30
              { //@ Get here when our speed diminishes too much for good zoom climb
              recthrust = 1.0; //@ Restore full engine power as usual.
              manoeverstate = 12; //@ Descend awhile...
              }
           }

        if (manoeverstate == 20)
            { //@ Pull out of dive and roll until our roll levels out.
            if (recelevatoreffect < 1.0)
               {
               recelevatoreffect += (0.25 /((float)dt)); //@ Gradually assert a strong climb
               }
            else
               {
               recelevatoreffect = 1.0; //@ Don't request beyond reason
               }
            // Get here with elevator pull at or approaching 1.0
            recrolleffect = 1; //@ Begin a strong roll
            if (theta > 80 && theta < 90)
                { //@ Continue rolling until wings are more-or-less level
                manoeverstate = 21;
                }
            }
        if (manoeverstate == 21)
            { //@ Get here after dive pullout begins & wings are more-or-less level, still rolling
            //@ After wings roll to level, flatten climb and go to state 201.
            if (theta > -10 && theta < 10)
                { // Get here after wings roll more-or-less level.
                // Gradually diminish elevatoreffect toward 0.0
                if (recelevatoreffect > 0)
                   { // Get here if elevator effect is higher than we like
                   recelevatoreffect -= (0.25 /((float)dt)); //@ Gradually diminish elevator effect
                   }
                else
                   { // Get here if elevator effect is lower than we like
                   recelevatoreffect += (0.25 /((float)dt)); // Gradually increase elevator effect
                   }
                rectheta = 0.0; // Wings have rolled level. Stop rolling.
                NextManoeverStateDuration = 3000;
                manoeverstate = 201;
                }
            }

        if (manoeverstate == 100)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 204;
              NextManoeverStateDuration = 1000;
              }
           if (id >= FIGHTER1 && id <= FIGHTER2)
              { // Don't get here unless object is an aircraft
              rolleffect = AileronFromPriorInPacket;
              recrolleffect = rolleffect;
              elevatoreffect = ElevatorFromPriorInPacket;
              recelevatoreffect = elevatoreffect;
              ruddereffect = RudderFromPriorInPacket;
              recruddereffect = ruddereffect;
              thrust = ThrustFromPriorInPacket;
              recthrust = thrust;
              }
           }

        //
        // Come to straight and level flight
        //
        if (manoeverstate == 201)
           { //@ Roll wings level, pull nose level.
           if (NextManoeverStateDuration != 0)
              {
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           ManoeverStateTimer -= dt;
           // Roll Level:
           if ((fabs)(theta) >10)
              {
              // Get here if wings NOT rolled level.
              rolleffect = 1; // Keep rolling while wings not level
              }
           else
              {
              // Wings are rolled more-or-less level
              rolleffect = 0; // Stop rolling because wings are more-or-less level
              }
           // Begin a gentle climb:
           if (gamma > 190)
              { //@ Get here if climb is steeper than we would like.
              // Wings rolled level,
              // Climb is steeper than we like.
              if (recelevatoreffect >= -1.0)
                 {
                 // Wings rolled level,
                 // Climb is steeper than we like,
                 // and elevators are NOT working hard to diminish climb
                 recelevatoreffect -= (0.25 /((float)dt)); // Push elevator down a bit.
                 }
              else
                 {
                 // Wings level,
                 // Climb is steeper than we like,
                 // But elevators are working hard to diminish climb
                 recelevatoreffect = -1.0; // Push elevators to limit of descent.
                 }
              }//@ end "Get here if climb is steeper than we would like.
           else if (gamma < 180)
              { //@ Nose is lower than level.
              // Wings rolled level.
              // Nose is lower than level.
              if (recelevatoreffect < 1.0)
                 {
                 // Wings rolled level.
                 // Nose is lower than level.
                 // Elevators are NOT working hard to raise nose.
                 recelevatoreffect += (0.25 /((float)dt)); // Increase elevator pressure a bit (up)
                 }
              else
                 {
                 // Wings rolled level
                 // Nose is lower than level
                 // Elevators are working hard to raise our nose.
                 recelevatoreffect = 1.0; // Don't let elevator go too high.
                 }
              }
           if (ManoeverStateTimer < 0)
              { // This state expires according to "NextManoeverStateDuration".
              // By now we should be flying more-or-less straight and level.
              recrolleffect = 0; // Set ailerons neutral
              recelevatoreffect = 0; // Set elevators neutral
              rectheta = 0; // Recommend no roll.
              // Set up parameters for next manoeverstate according to current mission:
              switch (CurrentMissionNumber)
                 {
                 case MISSION_TUTORIAL:
                    {
                    ManoeverStateTargetAltitude = 90; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 11000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_TUTORIAL3:
                    {
                    ManoeverStateTargetAltitude = 95; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 12000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE01:
                    {
                    ManoeverStateTargetAltitude = 96; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 13000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE02:
                    {
                    ManoeverStateTargetAltitude = 97; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 14000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE03:
                    {
                    ManoeverStateTargetAltitude = 98; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 15000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE04:
                    {
                    ManoeverStateTargetAltitude = 99; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 16000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE05:
                    {
                    ManoeverStateTargetAltitude = 100; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 17000; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE06:
                    {
                    ManoeverStateTargetAltitude = 101; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 17100; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE07:
                    {
                    ManoeverStateTargetAltitude = 102; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 17200; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE08:
                    {
                    ManoeverStateTargetAltitude = 103; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 17300; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE09:
                    {
                    ManoeverStateTargetAltitude = 104; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 17400; // And reset the timer in preparation for next state.
                    }
                 case MISSION_NETWORKBATTLE10:
                    {
                    ManoeverStateTargetAltitude = 105; // Next state will try to climb to this tl->y altitude.
                    NextManoeverStateDuration = 17500; // And reset the timer in preparation for next state.
                    }
                 default:
                    {
                    display ((char *)"AIObj::aiAction() manoeverstate 201: Error: Cannot load parameters for invalid mission.", LOG_MOST);
                    ManoeverStateTargetAltitude = 95; // Next state will try to climb to tl->y = 95.
                    NextManoeverStateDuration = 12000; // And reset the timer in preparation for next state.
                    }
                 }
              manoeverstate = 202; // Proceedto next manoeverstate
              }
           }


        //
        // Try to adjust altitude to about the level of "ManoeverStateTargetAltitude". At conclusion
        // of this state, wings will be rolled level, but nose could be slightly high or
        // slightly low, as this state oscillates between climbing UP that level or
        // descending DOWN to that level. If this state times out before reaching the desired
        // altitude, it will terminate with wings rolled level but nose high, still climbing.
        // This is the usual termination result if this state 202 is invoked with a setting for
        // "NextManoeverStateDuration" set too low.
        if (manoeverstate == 202)
           {
           // Get here in straight and level flight.
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 203; // Try for straight and level flight
              NextManoeverStateDuration = 4000; // Allow 4 state 203 4 seconds
              }
           //
           // Climb at best angle (or descend if already higher) to tl->y of 70.
           //
           if (tl->y < ManoeverStateTargetAltitude)
              { // Get here if we need to climb to reach altitude goal.
              if (gamma < 220)
                 { //@ Get here if climb angle is not too steep
                 if (recelevatoreffect < 1.0)
                    { //@ Get here if our elevators aren't yet working hard to help us climb
                    // Wings level,
                    // Need to climb
                    // Climb angle is not too steep
                    // Elevators not yet pulling us up as hard as they can
                    recelevatoreffect += (0.25 /((float)dt)); // Pull elevators up a little more
                    }
                 else
                    { //@ Get here if up elevator is maxed out or beyond
                    // Wings level,
                    // Need to climb,
                    // Climb angle is not too steep
                    // Up elevator is maxed out or beyond
                    recelevatoreffect = 1.0; // Prevent overflow
                    }
                 }
              else
                 { //@ Get here if climb angle is getting too steep
                 if (recelevatoreffect > 0)
                    { // Get here if We have not yet fully relaxed our elevators to prevent excess climb angle
                    recelevatoreffect -= (0.25 /((float)dt)); // Diminish up elevators a bit
                    }
                 else
                    { // Get here if up elevators are minimized or a bit too low
                    recelevatoreffect = 0.0; // Assert neutral elevators
                    }
                 }
              }
           else
              { // Get here if we need to descend to reach altitude goal.
              if (gamma > 120)
                 { //@ Get here if descent angle is not too steep
                 if (recelevatoreffect > -1.0)
                    { //@ Get here if down elevators aren't yet working hard to help us descend
                    // Wings level,
                    // Need to descend,
                    // Descent angle is not too steep,
                    // Down elevator not yet working hard to help us descend
                    recelevatoreffect -= (0.25 /((float)dt)); // A tad more down elevator
                    }
                 else
                    { //@ Get here if down elevators are already maxed out or beynod
                    recelevatoreffect = -1.0;
                    }
                 }
              else
                 { //@ Get here if our descent angle is dangerously steep
                 if (recelevatoreffect < 1.0)
                    { //@ Get here if we need more up elevator
                    // Wingslevel
                    // Need to descend,
                    // Descent angle is dangerously steep,
                    // Up elevator is not yet working hard to diminish our descent
                    recelevatoreffect += (0.25 /((float)dt)); // A tad more up elevator
                    }
                 else
                    { //@ Get here up elevator is alread at max or higher
                    recelevatoreffect = 1.0; // Don't let it get too high.
                    }
                 }
              }
           }


        //
        // Restore straight and level flight and throttle up
        //
        if (manoeverstate == 203)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Spending too much time here. Set up for the next state:
              NextManoeverStateDuration = 4000;
              manoeverstate = 204; // Try to roll clockwise to 90 degrees
              }
           // Keep throttle up:
           recthrust = 1.0;
           // Roll Level:
           if ((fabs)(theta) >10)
              {
              // Get here if wings NOT rolled level.
              rolleffect = 1; // Keep rolling while wings not level
              }
           else
              {
              // Wings are rolled more-or-less level. Go tonext state.
              rolleffect = 0; // Stop rolling because wings are more-or-less level
              }
           // Bring and keep nose to straight-and-level. 192 degrees is a nice
           // climb-rate compromise because our wings might not be rolled
           // completely level, and the constant up/down adjustments cost climb
           // energy.
            if (gamma < 192)
                { // Get here if nose is not pointed slightly upward
                // Gradually adjust elevator pressure to 1.0:
                if (recelevatoreffect < 1.0)
                   { //@ Get here if elevatoreffect is not very strong
                   recelevatoreffect += (0.25 /((float)dt)); //@ Gradual up elevator
                   }
                if (recelevatoreffect > 1.0)
                   {
                   elevatoreffect = 1.0;
                   }
                // Get here after adjusting elevator pressure toward 1.0
                }
            else
                { //@ Get here if nose is pointed upward too much
                if (recelevatoreffect > -1.0)
                   { //@ Get here if elevatoreffect is trying to pull us upward
                   recelevatoreffect -= (0.25 /((float)dt)); //@ Gradual down elevator
                   }
                if (recelevatoreffect < -1.0)
                   {
                   elevatoreffect = -1.0;
                   }
                }
           }


        //
        // Get here flying straight and level. We have 4 seconds to roll our
        // wings CCW to 90 degrees in preparation for a flat left turn.
        //
        if (manoeverstate == 204)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Out of time. Set up for the next state:
              manoeverstate = 205;
              NextManoeverStateDuration = 12000;
              }
           if (theta < 90)
              { // Get here if we haven't rolled to 90 degrees yet
              recrolleffect += (0.25 /((float)dt)); // Increase CCW aileron roll force
              }
           else
              { // Get here after rolling CCW on our side
              recrolleffect = 0; // Stop rolling
              manoeverstate =205;
              NextManoeverStateDuration = 10000;
              }
           }

        //
        // Get here rolled on our left side. Now pull back on joystick
        // to assert up elevator pressure so we go into a flat turn for
        // a maximum of 10 seconds:
        //
        if (manoeverstate == 205)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 206;
              NextManoeverStateDuration = 3000;
              }
           if (recelevatoreffect < 0.8)
              {
              recelevatoreffect +=  (0.25 /((float)dt)); // Increase elevator pressure a bit
              }
           else
              {
              recelevatoreffect = 0.5; // Prevent too much elevator pressure.
              }
           if (myrandom(4096) > 4093)
              { // For the sake of variety, sometimes we branch back to state 201...
              ManoeverStateTargetAltitude = 85;
              NextManoeverStateDuration = 8000;
              manoeverstate = 201;
              }
           }

        //
        // Get here rolled on our side, just coming out of a flat turn.
        // Roll back into straight and level flight: We have 3 seconds.
        //
        if (manoeverstate == 206)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 207;
              NextManoeverStateDuration = 2000;
              }
           if ((fabs)(theta) > 5)
              { // Get here if we haven't completed rolling back flat yet
              recrolleffect -= (0.25 /((float)dt)); // Decrease elevator pressure a bit
              }
           else
              { // Get here after we've rolled back flat
              recrolleffect = 0;
              manoeverstate = 207;
              }
           }

        //
        // Continue straight and level. Accelerate. Exit pulling nose-high,
        // wings level
        //
        if (manoeverstate == 207)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              if (recelevatoreffect > 0.25)
                 {
                 // Timer has expired AND elevator is pulling us upward
                 // Go to next manoeverstate:
                 manoeverstate = 208; // Restart the bot state machine
                 }
              NextManoeverStateDuration = 3000;
              }
           // Keep throttle up:
           recthrust = 1.0;
           // Roll Level:
           if ((fabs)(theta) >10)
              {
              // Get here if wings NOT rolled level.
              rolleffect = 1; // Keep rolling while wings not level
              }
           else
              {
              // Wings are rolled more-or-less level.
              rolleffect = 0; // Stop rolling because wings are more-or-less level
              }
           // Bring and keep nose to straight-and-level. 192 degrees is a nice
           // climb-rate compromise because our wings might not be rolled
           // completely level, and the constant up/down adjustments cost climb
           // energy.
            if (gamma < 192)
                { // Get here if nose is not pointed slightly upward
                // Gradually adjust elevator pressure to 1.0:
                if (recelevatoreffect < 1.0)
                   { //@ Get here if elevatoreffect is not very strong
                   recelevatoreffect += (0.25 /((float)dt)); //@ Gradual up elevator
                   }
                if (recelevatoreffect > 1.0)
                   {
                   elevatoreffect = 1.0;
                   }
                // Get here after adjusting elevator pressure toward 1.0
                }
            else
                { //@ Get here if nose is pointed upward too much
                if (recelevatoreffect > -1.0)
                   { //@ Get here if elevatoreffect is trying to pull us upward
                   recelevatoreffect -= (0.25 /((float)dt)); //@ Gradual down elevator
                   }
                if (recelevatoreffect < -1.0)
                   {
                   elevatoreffect = -1.0;
                   }
                }
            }


        //
        // Roll Clockwise to -90 degrees in preparation for a hard
        // left turn:
        //
        if (manoeverstate == 208)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 209;
              NextManoeverStateDuration = 1000;
              }
           // Relax elevator pressure:
           recelevatoreffect = 0;
           if (theta > -90)
              { // Get here if we haven't rolled to -90 degrees yet
              recrolleffect -= (0.25 /((float)dt)); // Increase CW aileron roll force
              }
           else
              { // Get here after rolling CW on our side
              recrolleffect = 0; // Stop rolling
              manoeverstate =209;
              NextManoeverStateDuration = 11000;
              }
           }

        //
        // Get here rolled on right side (theta about -90 degrees).
        //
        // Pull back on joystick for up elevator pressure resulting
        // in a flat turn to the right:
        //
        if (manoeverstate == 209)
           //
           // Commence with the usual boilerplate:
           //
           {
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 210;
              NextManoeverStateDuration = 5000;
              }
           if (recelevatoreffect < 0.8)
              {
              recelevatoreffect +=  (0.25 /((float)dt)); // Increase elevator pressure a bit
              }
           else
              {
              recelevatoreffect = 0.5; // Prevent too much elevator pressure.
              }
           }

        //
        // Resume straight-and level flight
        //
        if (manoeverstate == 210)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 211;
              NextManoeverStateDuration = 1000;
              }
           // Keep throttle up:
           recthrust = 1.0;
           // Roll Level:
           if ((fabs)(theta) >10)
              {
              // Get here if wings NOT rolled level.
              rolleffect = 1; // Keep rolling while wings not level
              }
           else
              {
              // Wings are rolled more-or-less level.
              rolleffect = 0; // Stop rolling because wings are more-or-less level
              }
           // Bring and keep nose to straight-and-level. 192 degrees is a nice
           // climb-rate compromise because our wings might not be rolled
           // completely level, and the constant up/down adjustments cost climb
           // energy.
            if (gamma < 192)
                { // Get here if nose is not pointed slightly upward
                // Gradually adjust elevator pressure to 1.0:
                if (recelevatoreffect < 1.0)
                   { //@ Get here if elevatoreffect is not very strong
                   recelevatoreffect += (0.25 /((float)dt)); //@ Gradual up elevator
                   }
                if (recelevatoreffect > 1.0)
                   {
                   elevatoreffect = 1.0;
                   }
                // Get here after adjusting elevator pressure toward 1.0
                }
            else
                { //@ Get here if nose is pointed upward too much
                if (recelevatoreffect > -1.0)
                   { //@ Get here if elevatoreffect is trying to pull us upward
                   recelevatoreffect -= (0.25 /((float)dt)); //@ Gradual down elevator
                   }
                if (recelevatoreffect < -1.0)
                   {
                   elevatoreffect = -1.0;
                   }
                }
           }

        //
        // Check to see if we are dangerously low and if so, branch back to
        // manoeverstate "10": Otherwise continue with manoeverstate 212:
        //
        if (manoeverstate == 211)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 212;
              NextManoeverStateDuration = 1000;
              }
           // Check to see if we are below minimum safe altitude
           if (fabs (tl->y - TerrainHeightBelowMe) <75)
               { //@ Get here if this object ever descends lower than we like
               NextManoeverStateDuration = 9000;
               manoeverstate = 10; // Branch to state "10" which will stabilize and climb us...
               }
           }

        //
        // Do Nothing. (This manoeverstate handler has not yet been coded
        // beyond its standardized, skeletal form.)
        //
        if (manoeverstate == 212)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 213;
              NextManoeverStateDuration = 1000;
              }
           }

        //
        // Do Nothing. (This manoeverstate handler has not yet been coded
        // beyond its standardized, skeletal form.)
        //
        if (manoeverstate == 213)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 214;
              NextManoeverStateDuration = 1000;
              }
           }

        //
        // Do Nothing. (This manoeverstate handler has not yet been coded
        // beyond its standardized, skeletal form.)
        //
        if (manoeverstate == 214)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 215;
              NextManoeverStateDuration = 1000;
              }
           }

        //
        // Do Nothing. (This manoeverstate handler has not yet been coded
        // beyond its standardized, skeletal form.)
        //
        if (manoeverstate == 215)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 216;
              NextManoeverStateDuration = 1000;
              }
           }

        //
        // Do Nothing. (This manoeverstate handler has not yet been coded
        // beyond its standardized, skeletal form.)
        //
        if (manoeverstate == 216)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 217;
              NextManoeverStateDuration = 1000;
              }
           }

        //
        // Do Nothing. (This manoeverstate handler has not yet been coded
        // beyond its standardized, skeletal form.)
        //
        if (manoeverstate == 217)
           {
           //
           // Commence with the usual boilerplate:
           //
           if (NextManoeverStateDuration != 0)
              { // Initialize ManoeverStateTimer:
              ManoeverStateTimer = NextManoeverStateDuration;
              NextManoeverStateDuration = 0;
              }
           // Check for timer expiration
           ManoeverStateTimer -= dt;
           if (ManoeverStateTimer < 0)
              { // Set up for the next state:
              manoeverstate = 0;
              NextManoeverStateDuration = 1000;
              }
           }





















        //@
        //@ The following area of code adjusts rolleffect and elevatoreffect
        //@ whenever they deviate sufficiently from the recommended values
        //@ "recrolleffect" and "recelevatoreffect". This deviation from
        //@ recommended values is tested in every pass, but adjustments are
        //@ only made if the deviation exceeds the value of "nocorrection".
        //@
        //@if (this->MyMissionPlayerNumber == 2)
           //@{ //@ In normal flight, we never get here if packets are flowing.
           //@ When packets are NOT flowing, we get here frequently.
           //@ display ((char *) "AI230329AX.", LOG_MOST);
           //@}
        float pulljoystick = 0.01; //@ Determines zeal with which we assert corrections
        float nocorrection = 0.1; //@ We make corrections unless deviation exceeds this.
        if ( manoeverstate != 100)
           {
           if (recrolleffect > rolleffect + nocorrection)
             {
             //@ if (this->MyMissionPlayerNumber == 2)
                //@ { //@ In normal flight, we never get here if packets are flowing.
                //@ When packets are NOT flowing, we only get here once or twice
                //@ per minute, and only for very brief time periods (lasting a
                //@ maximum of 6 repeating cycles here).
                //@ It looks like this increases rolleffect until it catches up
                //@ to recrolleffect.
                //@ display ((char *) "AI230329BA.", LOG_MOST);
                //@ }
             rolleffect += pulljoystick * timestep;
             }
           else if (recrolleffect < rolleffect - nocorrection)
             {
             //@ if (this->MyMissionPlayerNumber == 2)
                //@ { //@ In normal flight, we never get here if packets are flowing.
                //@ When packets are NOT flowing, we only get here once or twice
                //@ per minute, and only for very brief time periods (lasting a
                //@ maximum of 6 repeating cycles here).
                //@ It looks like this decreases rolleffect until it approximates
                //@ recrolleffect.
                //@ display ((char *) "AI230329BB.", LOG_MOST);
                //@ }
             rolleffect -= pulljoystick * timestep;
             }
           if (recelevatoreffect > elevatoreffect + nocorrection)
               {
               //@ if (this->MyMissionPlayerNumber == 2)
                  //@ { //@ In normal flight, we never get here if packets are flowing.
                  //@ When packets are NOT flowing, we only get here once or twice
                  //@ per minute, and only for very brief time periods (lasting a
                  //@ maximum of 6 repeating cycles here).
                  //@ It looks like this increases elevatoreffect until it approximates
                  //@ recelevatoreffect.
                  //@ display ((char *) "AI230329BC.", LOG_MOST);
                  //@ }
               elevatoreffect += pulljoystick * timestep;
               }
           else if (recelevatoreffect < elevatoreffect - nocorrection)
               {
               //@ if (this->MyMissionPlayerNumber == 2)
                  //@ { //@ In normal flight, we never get here if packets are flowing.
                  //@ When packets are NOT flowing, we only get here once or twice
                  //@ per minute, and only for very brief time periods (lasting a
                  //@ maximum of 6 repeating cycles here).
                  //@ It looks like this decreases elevatoreffect until it approximates
                  //@ recelevatoreffect.
                  //@ display ((char *) "AI230329BD.", LOG_MOST);
                  //@ }
               elevatoreffect -= pulljoystick * timestep;
               }
           } //@ end "if ( manoeverstate != 100)".
        } //@ end "if (active && draw)"
    } //@ end AIObj::aiAction (Uint32 dt, AIObj **f, AIObj **m, DynamicObj **c, DynamicObj **flare, DynamicObj **chaff)

void AIObj::aiinit ()
    {
    int i;
    acttype = 0;
    dualshot = false;
    intelligence = 100;
    aggressivity = 100;
    precision = 100;
    Durability = 0.01F;
    ai = true;
    active = true;
    draw = true;
    target = NULL;
    dtheta = 0;
    dgamma = 0;
    id = MISSILE1;
    impact = 30;
    manoevertheta = 0;
    manoeverheight = 0;
    manoeverthrust = 0;
    idle = 0;
    smokettl = 0;
    firecannonttl = 0;
    firemissilettl = 0;
    fireflarettl = 0;
    firechaffttl = 0;
    flares = 0;
    aw = 0;
    source = NULL;
    points = 0;
    elevatoreffect = 0;
    ruddereffect = 0;
    gamma = 180;
    recgamma = 180;
    dgamma = 0;
    theta = 0;
    maxgamma = 70;
    maxtheta = 90;
    missiletype = 0;
    autofire = false;
    ttl = -1;
    ttf = 30 * timestep;
    for (i = 0; i < missiletypes; i ++)
        {
        missiles [i] = 0;
        }
    for (i = 0; i < missileracks; i ++)
        {
        missilerack [i] = -1;
        missilerackn [i] = 0;
        }
    bomber = 0;
    timer = 0;
    ammo = -1;
    manoeverstate = 11;
    rectheta = 90;
    } //@ end AIObj::aiinit ()

AIObj::AIObj ()
    {
    o = NULL;
    zoom = 1.0;
    aiinit ();
    smoke = new CSmoke (0);
    }

AIObj::~AIObj ()
    {
    delete smoke;
    }

AIObj::AIObj (Space *space2, CModel *o2, float zoom2)
    {
    this->space = space2;
    o = o2;
    zoom = zoom2;
    aiinit ();
    smoke = new CSmoke (0);
    space->addObject (this);
    }

void AIObj::decreaseMissile (int id)
    {
    char buf [STDSIZE];
    int i;
    id -= MISSILE1;
    if (id < 0 || id >= missiletypes)
        {
        sprintf (buf, "Wrong missile ID in %s, line %d", __FILE__, __LINE__);
        display (buf, LOG_ERROR);
        }
    missiles [id] --;
    int ptrrack = 0, maxrack = 0;
    for (i = 0; i < missileracks; i ++)
        if (missilerack [i] == id)
            if (missilerackn [i] > maxrack)
                {
                ptrrack = i;
                maxrack = missilerackn [i];
                }
    if (maxrack > 0)
        {
        missilerackn [ptrrack] --;
        refscale [ptrrack * 3 + 2 - missilerackn [ptrrack]] = 0;
        }
    }

void AIObj::fireCannon (DynamicObj *MachineGunBullet, float phi)
    {
    if (firecannonttl > 0)
        {
        return;
        }

    if (ammo == 0)
        {
        return;
        }
    ammo --;
    MachineGunBullet->zoom = 0.05; // Bullets look better when visually scaled to 0.05.
    MachineGunBullet->thrust = 0;
    MachineGunBullet->recthrust = MachineGunBullet->thrust;
    MachineGunBullet->manoeverability = 0.0;
    MachineGunBullet->maxthrust = 0;
    if (target != NULL && ai)
        {
        if (target->active)
            {
            // exact calculation to hit enemy (non-static turret!)
            if (id >= FIGHTER1 && id <= FIGHTER2)
                {
                MachineGunBullet->gamma = gamma;
                }
            else
                {
                MachineGunBullet->gamma = 180.0 + atan ((target->tl->y - tl->y) / distance (target)) * 180.0 / pitab;
                }
            }
        }
    else
        {
        MachineGunBullet->gamma = gamma;    //@ + 90.0;
        }
    MachineGunBullet->party = party;
    MachineGunBullet->ttl = 80 * timestep;
    MachineGunBullet->Durability = 1;
    MachineGunBullet->immunity = (int) (zoom * 9) * timestep; //@ Make myself immune to my own shots for awhile.
    MachineGunBullet->source = this;
    MachineGunBullet->phi = phi;
    MachineGunBullet->theta = theta;
    initValues (MachineGunBullet, phi);
    float fac = 0.7F;
    MachineGunBullet->forcex += COS(MachineGunBullet->gamma) * SIN(MachineGunBullet->phi) * fac;
    MachineGunBullet->forcey -= SIN(MachineGunBullet->gamma) * fac;
    MachineGunBullet->forcez += COS(MachineGunBullet->gamma) * COS(MachineGunBullet->phi) * fac;
    MachineGunBullet->activate ();
    firecannonttl += 45;
    if (day)
        {
        if (dualshot)
            {
            MachineGunBullet->o = &model_cannon1b;
            }
        else
            {
            MachineGunBullet->o = &model_cannon1;
            }
        }
    else
        {
        if (dualshot)
            {
            MachineGunBullet->o = &model_cannon2b;
            }
        else
            {
            MachineGunBullet->o = &model_cannon2;
            }
        }
    }

void AIObj::fireCannon (DynamicObj **MachineGunBullet, float phi)
    {
    int i;
    if (firecannonttl > 0)
        {
        return;
        }
    if (ammo == 0)
        {
        return;
        }
    for (i = 0; i < maxMachineGunBullet; i ++)
        {
        if (!MachineGunBullet [i]->active)
            {
            break;
            }
        }
    if (i < maxMachineGunBullet)
        {
        fireCannon (MachineGunBullet [i], phi);
        }
    }

void AIObj::fireCannon (DynamicObj **MachineGunBullet)
    {
    if (firecannonttl > 0)
        {
        return;
        }
    if (ammo == 0)
        {
        return;
        }
    fireCannon (MachineGunBullet, phi);
    }

bool AIObj::fireChaff (DynamicObj **chaff, AIObj **missile)
    {
    int i, i2;
    if (chaffs <= 0)
        {
        return false;
        }
    if (firechaffttl > 0)
        {
        return false;
        }
    for (i = 0; i < maxchaff; i ++)
        {
        if (chaff [i]->ttl <= 0)
            {
            break;
            }
        }
    if (i < maxchaff)
        {
        fireChaff2 (chaff [i]);
        chaffs --;
        firechaffttl = 8 * timestep;
        for (i2 = 0; i2 < maxmissile; i2 ++)
            {
            if (missile [i2]->ttl > 0)
                {
                if (missile [i2]->id > MISSILE_AIR3) // only radar seeking missiles
                    if (missile [i2]->target == this)   // only change target if angle is good
                        {
                        bool hit = false;
                        if (myrandom ((int) (fabs (elevatoreffect) * 90 + 20)) > 50)
                            {
                            hit = true;
                            }
                        if (hit)
                            {
                            if (DebugLevel == LOG_ALL)
                                {
                                display ((char*)"AIObj::fireChaff() Missile to chaff", LOG_ALL);
                                }

                            missile [i2]->target = chaff [i];
                            }
                        }
                }
            }
        return true;
        }
    return false;
    }

void AIObj::fireChaff2 (DynamicObj *chaff)
    {
    char buf [STDSIZE];
    if (debug == LOG_ALL)
        {
        sprintf (buf, "Chaff: party=%d", party);
        display (buf, LOG_ALL);
        }
    chaff->dinit ();
    chaff->thrust = 0;
    chaff->realspeed = 0;
    chaff->recthrust = 0;
    chaff->manoeverability = 0.0;
    chaff->maxthrust = 1.0;
    chaff->gamma = 0;
    chaff->party = party;
    chaff->ttl = 80 * timestep;
    chaff->Durability = 1;
    chaff->immunity = (int) (zoom * 12) * timestep;
    chaff->source = this;
    chaff->phi = phi;
    chaff->id = CHAFF1;
    initValues (chaff, phi);
    chaff->activate ();
    chaff->explode = 0;
    chaff->zoom = 0.12F;
    } //@ end AIObj::fireChaff2 (DynamicObj *chaff)

bool AIObj::fireFlare (DynamicObj **flare, AIObj **missile)
    {
    int i, i2;
    if (flares <= 0)
        {
        return false;
        }
    if (fireflarettl > 0)
        {
        return false;
        }
    for (i = 0; i < maxflare; i ++)
        {
        if (flare [i]->ttl <= 0)
            {
            break;
            }
        }
    if (i < maxflare)
        {
        fireFlare2 (flare [i]);
        flares --;
        fireflarettl = 8 * timestep;
        for (i2 = 0; i2 < maxmissile; i2 ++)
            {
            if (missile [i2]->ttl > 0)
                {
                if (missile [i2]->id >= MISSILE_AIR2 && missile [i2]->id <= MISSILE_AIR3) // only heat seeking missiles
                    if (missile [i2]->target == this)   // only change target if angle is good
                        {
                        bool hit = false;
                        if (myrandom ((int) (fabs (elevatoreffect) * 90 + 20)) > 50)
                            {
                            hit = true;
                            }
                        if (hit)
                            {
                            if (DebugLevel == LOG_ALL)
                                {
                                display ((char*)"AIObj::fireFlare() Missile to flare", LOG_ALL);
                                }
                            missile [i2]->target = flare [i];
                            }
                        }
                }
            }
        return true;
        }
    return false;
    }

void AIObj::fireFlare2 (DynamicObj *flare)
    {
    char buf [STDSIZE];
    if (DebugLevel == LOG_ALL)
        {
        sprintf (buf, "Flare: party=%d", party);
        display (buf, DebugLevel);
        }
    flare->dinit ();
    flare->thrust = 0;
    flare->realspeed = 0;
    flare->recthrust = 0;
    flare->manoeverability = 0.0;
    flare->maxthrust = 1.0;
    flare->gamma = 0;
    flare->party = party;
    flare->ttl = 80 * timestep;
    flare->Durability = 1;
    flare->immunity = (int) (zoom * 12) * timestep;
    flare->source = this;
    flare->phi = phi;
    flare->id = FLARE1;
    initValues (flare, phi);
    flare->activate ();
    flare->explode = 0;
    }

bool AIObj::fireMissile (int id, AIObj **missile, AIObj *target)
    {
    display ((char*)"AIObj::fireMissile (int id, AIObj **missile, AIObj *target)", LOG_MOST);
    int i;
    if (!haveMissile (id))
        {
        return false;
        display ((char*)"AIObj::fireMissile (int id, AIObj **missile, AIObj *target) returned false due to !haveMissile(id).", LOG_MOST);
        }
    if (ttf > 0)
        {
        return false;
        display ((char*)"AIObj::fireMissile (int id, AIObj **missile, AIObj *target) returned false due to ttf>0.", LOG_MOST);
        }
    for (i = 0; i < maxmissile; i ++)
        {
        if (missile [i]->ttl <= 0)
            {
            display ((char*)"AIObj::fireMissile (int id, AIObj **missile, AIObj *target) breaking out due to missile [i]->ttl <= 0.", LOG_MOST);
            break;
            }
        }
    if (i < maxmissile)
        {
        fireMissile2 (id, missile [i], target);
        decreaseMissile (id);
        firemissilettl = 20 * timestep;
        display ((char*)"AIObj::fireMissile (int id, AIObj **missile, AIObj *target) returned true as expected.", LOG_MOST);
        return true;
        }
    return false;
    display ((char*)"AIObj::fireMissile (int id, AIObj **missile, AIObj *target) returned false by default.", LOG_MOST);
    }

bool AIObj::fireMissile (AIObj **missile, AIObj *target)
    {
    display ((char*)"AIObj::fireMissile (AIObj **missile, AIObj *target)", LOG_MOST);
    if (ttf > 0)
        {
        return false;
        }
    return fireMissile (missiletype + MISSILE1, missile, (AIObj *) target);
    }

bool AIObj::fireMissile (int id, AIObj **missile)
    {
    display ((char*)"AIObj::fireMissile (int id, AIObj **missile)", LOG_MOST);
    if (ttf > 0)
        {
        display ((char*)"AIObj::fireMissile (int id, AIObj **missile) returned false due to ttf >0.",LOG_MOST);
        return false;
        }
    display ((char*)"AIObj::fireMissile (int id, AIObj **missile) returning true as expected.",LOG_MOST);
    return fireMissile (id, missile, (AIObj *) target);
    }

bool AIObj::fireMissile (AIObj **missile)
    {
    display ((char*)"AIObj::fireMissile (AIObj **missile)", LOG_MOST);
    if (ttf > 0)
        {
        return false;
        }
    return fireMissile (missiletype + MISSILE1, missile);
    }
//@
//@ AIObj::fireMissile2
//@
//@
void AIObj::fireMissile2 (int id, AIObj *missile, AIObj *target)
    { // Get here when pilot launches an air-to-ground rocket
    sprintf (DebugBuf, "Rocket: party=%d, id=%d", party, id);
    display (DebugBuf, LOG_MOST);
    ttf = 50 * timestep;
    missile->dinit ();
    missile->aiinit ();
    missile->newinit (id, party, 0);
    initValues (missile, phi);
    missile->id = id;
    missile->explode = 0;
    missile->thrust = thrust + 0.001;
    missile->recthrust = missile->maxthrust;
    missile->gamma = gamma -10;
    missile->target = target;
    missile->recgamma = gamma -10;
    missile->Durability = 1;
    missile->party = party;
    missile->immunity = (45 + (int) (zoom * 6.0)) * timestep;
    missile->dtheta = 0;
    missile->dgamma = 0;
    missile->source = this;
    if (missile->id == MISSILE_DF1)
       { //@ dumb Rocket
       display ((char*)"AIObj::fireMissile2() dropped MISSILE_DF1", LOG_MOST);
       float RocketLaunchGammaDelta = 0.0;
       RocketLaunchGammaDelta = fabs(fplayer->gamma - 180) / -2.7;
       RocketLaunchGammaDelta -= 5.0;
       missile->gamma = fplayer->gamma + RocketLaunchGammaDelta; //@ Initial missile gamma when it leaves the rail. Was -20
       missile->tl->x = fplayer->tl->x;
       missile->tl->z = fplayer->tl->z;
       missile->tl->y = fplayer->tl->y - 0.01; // This is the "drop distance" that rockets fall down before their motors ignite.
       missile->realspeed = fplayer->realspeed * 1.1;
       missile->immunity = (60 + (int) (zoom * 6.0)) * timestep; // Avoid blowing ourselves up
       sprintf (DebugBuf, "AIObj::fireMissile2() (Rocket). fplayer->gamma =%f", fplayer->gamma);
       display (DebugBuf, LOG_MOST);
       sprintf (DebugBuf, "AIObj::fireMissile2() (Rocket). RocketLaunchGammaDelta =%f", RocketLaunchGammaDelta);
       display (DebugBuf, LOG_MOST);
       sprintf (DebugBuf, "AIObj::fireMissile2() (Rocket). missile->gamma =%f", missile->gamma);
       display (DebugBuf, LOG_MOST);
       }
    if (missile->id == BOMB01)
       { //@ dumb Bomb
       display ((char*)"AIObj::fireMissile2() dropped BOMB02", LOG_MOST);
       missile->BombReleaseVelocity = fplayer->realspeed; // Bomb gets player's velocity when dropped
       missile->immunity = (60 + (int) (zoom * 6.0)) * timestep; // Avoid blowing ourselves up
       missile->gamma -=10; //@ Bombs descend rapidly below our flight path
       missile->recgamma -=10;
       if (missile->gamma <0)
          {
          missile->gamma = 0;
          missile->recgamma = 0;
          }
       }
    if (missile->id > BOMB01 && missile->id < FIGHTER1)
       { //@ Get here if it's a guided missile of some type
       MissileFired = true; //@ Signal SendNetworkApiPacket() to alert peer players
       }
    missile->activate ();
    if (id >= FIGHTER1 && id <= FIGHTER2)
        {
        missile->manoeverheight = 30 * timestep;
        missile->recheight = missile->tl->y - l->getHeight (missile->tl->x, missile->tl->z) - 4;
        }
    } //@ end AIObj::fireMissile2

bool AIObj::fireMissileAir (AIObj **missile, AIObj *target)
    {
    if (ttf > 0)
        {
        return false;
        }
    if (target->id >= MOVING_GROUND)
        {
        return false;
        }
    if (haveMissile (MISSILE_AIR3))
        {
        return fireMissile (MISSILE_AIR3, missile, (AIObj *) target);
        }
    else if (haveMissile (MISSILE_AIR2))
        {
        return fireMissile (MISSILE_AIR2, missile, (AIObj *) target);
        }
    else if (haveMissile (BOMB01))
        {
        return fireMissile (BOMB01, missile, (AIObj *) target);
        }
    return false;
    }

bool AIObj::fireMissileAirFF (AIObj **missile, AIObj *target)
    {
    if (ttf > 0)
        {
        return false;
        }
    if (target->id >= MOVING_GROUND)
        {
        return false;
        }
    if (haveMissile (MISSILE_FF2))
        {
        return fireMissile (MISSILE_FF2, missile, (AIObj *) target);
        }
    else if (haveMissile (MISSILE_FF1))
        {
        return fireMissile (MISSILE_FF1, missile, (AIObj *) target);
        }
    return false;
    }

bool AIObj::fireMissileGround (AIObj **missile)
    {
    if (ttf > 0)
        {
        return false;
        }
    if (target->id < MOVING_GROUND)
        {
        return false;
        }
    if (haveMissile (MISSILE_GROUND2))
        {
        return fireMissile (MISSILE_GROUND2, missile, (AIObj *) target);
        }
    else if (haveMissile (MISSILE_GROUND1))
        {
        return fireMissile (MISSILE_GROUND1, missile, (AIObj *) target);
        }
    return false;
    }

int AIObj::firstMissile ()
    {
    int i = 0;
    while (!missiles [i])
        {
        i ++;
        if (i >= missiletypes)
            {
            return 0;
            }
        }

    ttf = 50 * timestep;
    return i;
    }

bool AIObj::haveMissile (int id)
    {
    char buf [STDSIZE];
    id -= MISSILE1;
    if (id < 0 || id >= missiletypes)
        {
        sprintf (buf, "Wrong missile ID in %s, line %d", __FILE__, __LINE__);
        display (buf, LOG_ERROR);
        }
    if (missiles [id] > 0)
        {
        return true;
        }
    return false;
    }

bool AIObj::haveMissile () // due to missiletype
    {
    if (missiles [missiletype] > 0)
        {
        return true;
        }
    return false;
    }

void AIObj::initValues (DynamicObj *dobj, float phi)
    {
    float fac = zoom / 8;
    if (dobj->id == FLARE1 || dobj->id == CHAFF1)
        {
        fac = -fac;
        }
    // use the exact polar coordinates because of gamma and theta
    float cgamma = gamma;
    dobj->tl->x = tl->x + COS(cgamma) * SIN(phi) * fac;
    dobj->tl->y = tl->y - SIN(cgamma) * fac;
    if ((id >= FLAK1 && id <= FLAK2) || (id >= TANK1 && id <= TANK2))
        {
        dobj->tl->y += fac;
        }
    dobj->tl->z = tl->z + COS(cgamma) * COS(phi) * fac;
    dobj->phi = phi;
    dobj->rectheta = dobj->theta;
    dobj->forcex = forcex;
    dobj->forcey = forcey;
    dobj->forcez = forcez;
    dobj->rot->setAngles ((short) (90 + dobj->gamma - 180), (short) dobj->theta + 180, (short) -dobj->phi);
    }

void AIObj::missileCount ()
    {
    if (id < FIGHTER1 || id > FIGHTER2)
        {
        return;
        }
    int i;
    for (i = 0; i < missiletypes; i ++)
        {
        missiles [i] = 0;
        }
    for (i = 0; i < missileracks; i ++)
        {
        if (missilerackn [i] > 0)
            {
            missiles [missilerack [i]] += missilerackn [i];
            }
        }
    }


void AIObj::newinit (int id, int party, int intelligence, int precision, int aggressivity)
    {
    int i;
    ai = true;
    this->id = id;
    this->party = party;
    manoeverstate = 2;
    activate ();
    for (i = 0; i < missileracks; i ++)
        {
        missilerackn [i] = 0;
        }
    ammo = -1;
    bomber = 0;
    dualshot = false;
    //
    // Adjust the size of the "hit bubble" around aircraft, tanks,
    // and etc. for people with poor eyesight or otherwise requesting
    // enhanced video handling if they are also lacking a real
    // joystick:
    //
    float cubefac;  // Hit bubble size multiplier for aircraft
    float cubefac1; // Hit bubble size multiplier for tanks, rockets, etc.
    if ((NetworkMode & 128) && (NetworkMode & 32))
       { // Get here if configured for enhanced video and console game controller
       // Expanded hit bubble multiplier
       cubefac = 0.9F; // aircraft
       cubefac1 = 0.9F; // tanks, rockets, etc.
       }
    else
       { // Normal hit bubble multiplier
       cubefac = 0.6F; // aircraft
       cubefac1 = 0.7F; // tanks, rockets, etc.
       }
    float missilethrustbase = 6.5F;
    o = getModel (id);
    o->cubex = zoom;
    o->cubey = zoom;
    o->cubez = zoom;
    if (id == STATIC_AIRFIELD00)
       {
       o->cubex *= 90.0;
       o->cubey *= 4.0;
       o->cubez *= 28.0; //@ was 28.0
       maxDurability = AIRFIELDMAXDURABILITY;  //@ Defined in common.h
       Durability = AIRFIELDMAXDURABILITY;
       }
    if (id == CANNON1)
       {
       statLethality = 2;
       impact = 2;
       }
    if (id == STATIC_RADARREFLECTOR)
       {
       statLethality = 0;
       impact = 00;
       maxDurability = 65000;
       Durability = 65000;
       o->cubex *= 5.0;
       o->cubey *= 1.0;
       o->cubez *= 5.0; //@ was 8.0
       }
    if (id == FIGHTER_P38L) // Recalibrated 25Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.70;
        manoeverability = 0.1685;
        maxDurability = 510;
        zoom = 0.39;
        maxtheta = 90.0;
        maxgamma = 28.0; //@ P38L: 28 degrees yields 4090FPM @ 2.25 thrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 2450;
        impact = 1000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 100.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778; //@ .133 = 200 MPH
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=4000;
        FlapsLevelElevatorEffect4=11000;
        SpeedBrakePower=1.01;
        MaxFullPowerAltRatio = 0.57; //@ 0.0.57 yields 25000ft
        maxthrust = 2.25; //@ P38L: 2.25 yields 4090FPM @ 27deg
        inertia = 3.0; //@ P38L: 3.0 yields 3000 - 4000ft zoom.
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.3455; //@ P38L: 360MPH / 1042 = .3455
        CompressibilitySpeed = 0.3503; // P38L: 365MPH / 1042 = .3503
        // P38L: Top speed was 414MPH / 1042 = .3973 at 25000ft.
        CompressibilitySpeedWithSpeedBrakes = 0.4031; // P38L: 420MPH / 1042 = .4031
        DiveSpeedLimit1 = 0.4414; // P38L: 460MPH / 1042 = .4414
        DiveSpeedStructuralLimit = 0.5710; // P38L: 595MPH / 1042 = .5710
        WepCapable = true;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 0.0;
        } //@ end FIGHTER_P38L
    if (id == FIGHTER_FIATG55) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.65;
        manoeverability = 0.1541;
        maxDurability = 420;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26.0; //@ G55: 23 yields 3450FPM with maxthrust 1.9753
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 9.6;
        ammo = 1600;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.140;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.1234475; //@ G55: should climb 3450FPM
        MaxFullPowerAltRatio = 0.432; //@ 0.432 yields 19,000 ft.
        inertia = 2.4853;
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.3455; // Faster than begins to regulate overspeed. 0.350 yields 360MPH
        // G55: Top speed was 417MPH / 1042 = .4002 at 19,000ft.
        CompressibilitySpeed = 0.4031; // G55: 420MPH / 1042 = .4031
        CompressibilitySpeedWithSpeedBrakes = 0.4031; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.4174; // G55: 435MPH / 1042 = .4174
        DiveSpeedStructuralLimit = 0.4366; // 455MPH / 1042 = .4366
        } //@ end FIGHTER_FIATG55
    if (id == FIGHTER_A6M2) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.21;
        maxDurability = 210;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 24.5; //@ A6M2:
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 3.8;
        ammo = 1600;
        impact = 300;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 100.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .166;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=2400;
        FlapsLevelElevatorEffect2=2400;
        FlapsLevelElevatorEffect3=2400;
        FlapsLevelElevatorEffect4=2400;
        SpeedBrakePower=1.0;
        MaxFullPowerAltRatio = 0.3450; // 0.3450 yields 14930FT (max speed for this aircraft was 14930ft.)
        inertia = 1.50;
        deadweight = 0.07;
        maxthrust = 1.94575; //@ A6M5: should climb 3300FPM
        SeaLevelSpeedLimitThreshold = 0.2831; // A6M5: 295MPH / 1042 = .2831
        CompressibilitySpeed = 0.2879; // A6M5: 300MPH / 1042 = .2879
        CompressibilitySpeedWithSpeedBrakes = 0.2879; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.3839; // A6M5: 400 MPH / 1042 = .3839
        DiveSpeedStructuralLimit = 0.40786; // A6M5: 425MPH /1042 = .40786
        WepCapable = false;
        StallSpeed = 0.0854; // A6M5: 89MPH / 1042 = .0854
        ServiceCeilingAltitude = 1500;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 0.20;
        } //@ end FIGHTER_A6M2
    if (id == FIGHTER_KI43) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.2000;
        maxDurability = 180;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 27; //@ Ki43: 27 yields 3873FPM@ maxthrust 2.52
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 1.860;
        ammo = 1600;
        impact = 280;
        maxthrust = 2.709; // Ki43: should climb 3873FPM
        MaxFullPowerAltRatio = 0.3132; //@ 0.3132 yields 13780FT (Ki43 best performance alt)
        inertia = 1.0284; // Ki43: 1.0284 yields zoom climb of about 1600ft.
        deadweight = 0.07;
        SeaLevelSpeedLimitThreshold = 0.2831; // Ki43: Faster than begins to regulate overspeed. 0.300 yields 295 MPH
        CompressibilitySpeed = 0.2927; // Ki43: 305MPH / 1042 = .2927
        CompressibilitySpeedWithSpeedBrakes = 0.2927; // Replaces above setting when SpeedBrakes are active.
        // Ki43: Top speed was 347MPH / 1043 = .3330
        DiveSpeedLimit1 = 0.3503; // Ki43: 365MPH / 1042 = .3503
        DiveSpeedStructuralLimit = 0.3599; // Ki43: 375MPH / 1042 = .3599
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .166;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=2400;
        FlapsLevelElevatorEffect2=2400;
        FlapsLevelElevatorEffect3=2400;
        FlapsLevelElevatorEffect4=2400;
        SpeedBrakePower=1.0;
        WepCapable = false;
        StallSpeed = 0.110;
        ServiceCeilingAltitude = 1500;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 1.0;
        } //@ end FIGHTER_KI43
    if (id == FIGHTER_IL16) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.2016;
        maxDurability = 300;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 21; //@ IL2: 21 degrees yields 2537FPM climb at maxthrust 1.4
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.6;
        ammo = 1600;
        impact = 300;
        maxthrust = 2.179025;
        MaxFullPowerAltRatio = 0.222; //@ 9800 ft /44000 ft = .222
        inertia = 1.9711;
        deadweight = 0.07;
        SeaLevelSpeedLimitThreshold = 0.2421; //@ IL16: Regulates sea level speed to 245MPH
        CompressibilitySpeed = 0.2428; //@ IL16: 0.2428 = 253MPH onset of compressibility
        CompressibilitySpeedWithSpeedBrakes = 0.2428; // Replaces above setting when SpeedBrakes are active.
        // I16: Top speed was 275MPH / 1042 = .2639 / 1042 at 9800ft.
        DiveSpeedLimit1 = 0.2831; // IL16: 295MPH / 1042 = .2831
        DiveSpeedStructuralLimit = 0.3071; // 320MPH / 1042 = .3071
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .166;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=2400;
        FlapsLevelElevatorEffect2=2400;
        FlapsLevelElevatorEffect3=2400;
        FlapsLevelElevatorEffect4=2400;
        SpeedBrakePower=1.0;
        WepCapable = false;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1500;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_IL16
    if (id == FIGHTER_F4F) // Recalibrated 24Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1872;
        maxDurability = 480;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 19.5; //@ F4F: 19.5 degrees yield 2200FMP@maxthrust 1.48
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.1;
        ammo = 1600;
        impact = 800;
        maxthrust = 2.20375;
        MaxFullPowerAltRatio = 0.500;  //@ 22000 ft /44000 ft = .500
        inertia = 2.2282;
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.2792; //@F4F: .2792=291MPH. Faster than begins to regulate overspeed.
        // F4F: Maximum speed was 331MPH / 1042 = .3177
        CompressibilitySpeed = 0.3598; // F4F: 375MPH / 1042 = .3598
        CompressibilitySpeedWithSpeedBrakes = 0.3598; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.3695; // F4F: 385MPH / 1042 = .3695
        DiveSpeedStructuralLimit = 0.4031; // F4F: 420MPH / 1042 = .4031
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_F4F
    if (id == FIGHTER_F6F) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.57;
        manoeverability = 0.1857;
        maxDurability = 540;
        zoom = 0.36;
        maxtheta = 90.0;
        maxgamma = 27; //@ F6F: 27 yields 3500FPM @2.30 thrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.2;
        ammo = 1600;
        impact = 800;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        maxthrust = 2.46; //@ F6F: 2.46 yields 3500FPM@27 degrees
        MaxFullPowerAltRatio = 0.557;   //@ 24550 ft /44000 ft = .557
        inertia = 2.8281; // F6F zooms to 1700-2600ft from Sea Level at 312MPH
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.29942; //@ F6F: 312MPH / 1042 = .2986
        // F6F: Top speed was 391MPH / 1042 = .3752 at 24550ft
        CompressibilitySpeed = 0.3829; // F6F: 399MPH / 1042 = .3829
        CompressibilitySpeedWithSpeedBrakes = 0.3829; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.4175; // F6F: 435MPH / 1042 = .4175
        DiveSpeedStructuralLimit = 0.510; // F6F: 531MPH /1042 = .510
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_F6F
    if (id == FIGHTER_F4U) // Recalibrated 25Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.70;
        manoeverability = 0.1332;
        maxDurability = 550;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 27.0;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.2;
        ammo = 1600;
        impact = 750;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 109.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        maxthrust = 2.44; // F4u: 2.44 sustains 3700FPM @ 27 degrees
        MaxFullPowerAltRatio = 0.557;   //@ 24550 ft /44000 ft = .557
        inertia = 2.0134; // F4u: 2.0134 yields 2000ft zoom
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.3426; //@ F4u: 357 MPH / 1042 = .3416
        CompressibilitySpeed = 0.3839; // F4u: 400MPH / 1042 = .3839
        CompressibilitySpeedWithSpeedBrakes = 0.3839; // Replaces above setting when SpeedBrakes are active.
        // F4u: Top speed 433MPH / 1042 = .4155 @ 25000ft
        DiveSpeedLimit1 = 0.4607; // F4u: 480MPH / 1042 = .4607
        DiveSpeedStructuralLimit = 0.5422; // F4u: 565MPH / 1042 = .5422
        WepCapable = true;
        StallSpeed = 0.135;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.3;
        } //@ end FIGHTER_F4U
    if (id == FIGHTER_P47D) // Recalibrated 25Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.72;
        manoeverability = 0.1267;
        maxDurability = 1200;
        zoom = 0.36;
        maxtheta = 90.0;
        maxgamma = 24; // P47D: 24 degrees yield 3200FPM @ maxthrust 2.142
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.8;
        ammo = 1600;
        impact = 1000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.135;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        // P47D: Top speed was 433MPH / 1042 = .4155 at 30,000 feet.
        maxthrust = 2.30265; // P47D: should climb 3200FPM
        deadweight = 0.13;
        inertia = 2.571; //@ P47: 3.0 yields 3750FT zoom
        MaxFullPowerAltRatio = 0.685; //@ 30000 ft /44000 ft = .685
        SeaLevelSpeedLimitThreshold = 0.3378;  //@ P47D: 352 MPH / 1042 = .3378
        CompressibilitySpeed = 0.4414; // P47: 460MPH / 1042  = .4414
        CompressibilitySpeedWithSpeedBrakes = 0.4414; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.4606; // P47: 480MPH / 1042 = .4606
        DiveSpeedStructuralLimit = 0.5086; // P47: 530MPH / 1042 = .5086
        } //@ end FIGHTER_P47D
    if (id == FIGHTER_FW190) // Recalibrated 24Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.72;
        manoeverability = 0.1450;
        maxDurability = 580;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26; // 26 Degrees yield 2950FPM climb @ 2.00 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 9.55;
        ammo = 1600;
        impact = 750;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 108.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        maxthrust = 2.15; // FW190: should climb 2950FPM
        inertia = 2.0568;
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.466; //@ 20500 ft /44000 ft = .466
        SeaLevelSpeedLimitThreshold = 0.3349;  //@ FW190A8: 349 MPH / 1042 = .3349
        CompressibilitySpeed = 0.3791; // FW190: 395MPH /1042 = .3791
        CompressibilitySpeedWithSpeedBrakes = 0.3791; // Replaces above setting when SpeedBrakes are active.
        // Fw190: Top Speed was 408MPH / 1042 = .39155 at 20500ft.
        DiveSpeedLimit1 = 0.4078; // FW190: 425MPH / 1042 = .4078
        DiveSpeedStructuralLimit = 0.45;
        WepCapable = true;
        StallSpeed = 0.134;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_FW190
    if (id == FIGHTER_P51D) // Recalibrated 07Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1440;
        maxDurability = 510;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 27; // P51D: 27 degrees yields 3200FPM @ maxthrust 1.95
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.2;
        ammo = 1600;
        impact = 750;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        deadweight = 0.13;
        WepCapable = true;
        StallSpeed = 0.135;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.3005; // P51D:  should climb 3200FPM @ 27 degrees gamma
        inertia = 1.9711; //@ P51D: 2.3 yields 2000FT zoom
        MaxFullPowerAltRatio = 0.548; //@ 24100 ft /44000 ft = .548
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.3531;  //@ P51D: 368 MPH / 1042 = .3531
        DiveSpeedLimit1 = 0.3873; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.45; // Faster than this will induce severe airframe damage.
        } //@ end FIGHTER_P51D
    else if (id == FIGHTER_HAWK) // Recalibrated 10Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 3;
        DefensiveLethality = 0;
        maxthrust = 3.5; //@ Hawk: 3.5 yields 11000FPM@28degrees
        RollRate = 0.70;
        manoeverability = 0.11330;
        maxDurability = 460;
        zoom = 0.39;
        maxtheta = 90.0;
        maxgamma = 55; //@ Hawk: 55 degrees yields 11000FPM climb
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 12.0;
        ammo = 1200;
        impact = 1000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .188;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.2;
        MaxFullPowerAltRatio = 0.68; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        inertia = 3.0; //@ Hawk: 3.0 yields 10300ft zoom climb
        deadweight = 0.13;
        CompressibilitySpeed = 0.5200; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.5000; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.6236; // Faster than begins to regulate overspeed. 0.36 ~= 414 MPH
        DiveSpeedLimit1 = 0.6238; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.6813; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.185;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.7;
        TorqueMultiplier = 0.0;
        } //@ end FIGHTER_HAWK
    else if (id == BOMBER_B17) // Recalibrated 02Aug2024
        {
        o->cubex = zoom * cubefac * 2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 2;
        HistoricPeriod = 1;
        DefensiveLethality = 39;
        RollRate = 0.28;
        manoeverability = 0.1125;
        maxDurability = 8400;
        zoom = 1.0;
        maxtheta = 90.0;
        maxgamma = 22.5; //@ B17: 22.5 yields 2274FPM @ 2.500 thrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.0;
        ammo = 2450;
        impact = 5000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=2400;
        FlapsLevelElevatorEffect4=2400;
        SpeedBrakePower=1.0;
        maxthrust = 2.6875; //@ should climb 2274FPM @ 22.5 degrees gamma
        inertia = 4.285; //@ B17: 4.285 yields 2100FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = .566; //@ 24900 ft /44000 ft = .566
        CompressibilitySpeed = 0.25; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.25; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.2111; //@ B17: 220 MPH / 1042 = .2111
        DiveSpeedLimit1 = 0.28; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.35; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.110;
        ServiceCeilingAltitude = 1360;
        FuelBurnRate = 0.5;
        TorqueMultiplier = -0.5;
        } //@ end BOMBER_B17
    else if (id == BOMBER_B24) // Recalibrated 10Jul2024
        {
        o->cubex = zoom * cubefac * 2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 2;
        HistoricPeriod = 2;
        DefensiveLethality = 30;
        RollRate = 0.26;
        manoeverability = 0.1080;
        maxDurability = 7800;
        zoom = 1.0;
        maxtheta = 90.0;
        maxgamma = 22.5; //@ B24: 20.0 yields 2307FPM@sealevel
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.0;
        ammo = 2450;
        impact = 4000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=2400;
        FlapsLevelElevatorEffect4=2400;
        SpeedBrakePower=1.0;
        maxthrust = 2.5919325; //@ B24: should climb 2200FPM.
        inertia = 3.5994; //@ B24: 4.2 yields zoom climbs from 2000 to 3600ft.
        deadweight = 0.13;
        MaxFullPowerAltRatio = .568; //@ 25000 ft /44000 ft = .568
        SeaLevelSpeedLimitThreshold = 0.2207; //@ B24: 230 MPH / 1042 = .2207
        CompressibilitySpeed = 0.25; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.25; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.28; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.35; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1360;
        FuelBurnRate = 0.5;
        TorqueMultiplier = -0.5;
        } //@ end BOMBER_B24
    else if (id == FIGHTER_SPIT9) // Recalibrated 24Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.58;
        manoeverability = 0.1699;
        maxDurability = 420;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 27.0; //@ SPIT9: 27.0 yields 3800FPM @ 2.08 thrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.33;
        ammo = 2450;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1700;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.236; //@ SPIT9: should climb about 3800FPM
        inertia = 1.714; //@ SPIT9: 1.714 yields 2000FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.477; //@ 21000 ft /44000 ft = .477
        SeaLevelSpeedLimitThreshold = 0.3397; //@ SPIT9: 354 MPH / 1042 = .3397
        CompressibilitySpeed = 0.35; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.35; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.3806; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.48; // Faster than this will induce severe airframe damage.
        } //@ FIGHTER_SPIT9
    else if (id == FIGHTER_ME109G) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1512;
        maxDurability = 390;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26; //@ ME109G: 26.0 yields 3350FPM @ 2.05 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 2450;
        impact = 500;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        inertia = 2.0; //@ ME109G: 1.8 yields 1700 - 2100 FT zoom
        deadweight = 0.13;
        maxthrust = 2.20375; //@ ME109G: should climb about 3350FPM @ 26 deg gamma
        MaxFullPowerAltRatio = 0.596; //@ 26247 ft /44000 ft = .596
        SeaLevelSpeedLimitThreshold = 0.3099; //@ ME109G: 323 MPH / 1042 = .3099
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.38; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.44; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 2.0;
        TorqueMultiplier = -1.0;
        } //@ FIGHTER_ME109G
    else if (id == FIGHTER_HURRICANE) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.1863;
        maxDurability = 450;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26.0; //@ Hurricane: 26.0 yields 2800 FPM @ 1.935 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.5;
        ammo = 1600;
        impact = 700;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 105.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        WepCapable = true;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.080125; //@ Hurricane: should climb 2800FPM
        inertia = 1.9711; //@ Hurricane: 2.3 yields 2050 feet.
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.477;  //@ 21000 ft /44000 ft = .477
        SeaLevelSpeedLimitThreshold = 0.2985; //@ Hurricane: 311 MPH / 1042 = .2985
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.35; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.42; // Faster than this will induce severe airframe damage.
        } //@ FIGHTER_HURRICANE
    else if (id == FIGHTER_P40) // Recalibrated 24Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.1449;
        maxDurability = 480;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 14; //@ P40: 14 yields 2075FPM@1.35maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.24;
        ammo = 2450;
        impact = 700;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 1.935; //@ P40: should climb 2200FPM
        inertia = 2.3996; //@ P40: 2.3996 yields 1600 - 2000FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.341;   //@ 15000 ft /44000 ft = .341
        SeaLevelSpeedLimitThreshold = 0.3052; //@ P40: 318 MPH / 1042 = .3052
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.36; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.49; // Faster than this will induce severe airframe damage.
        } //@ FIGHTER_P40
    else if (id == FIGHTER_P39) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1418;
        maxDurability = 480;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 30; //@ P39: 26 degrees yield 3600FPM @ 2.05 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 36.000000;
        ammo = 2450;
        impact = 700;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 103.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        maxthrust = 2.20375; //@ P39: should climb 3600FPM
        inertia = 2.4853; //@ P39: 2.4853 yields 2100FT zoom
        MaxFullPowerAltRatio = 0.309;   //@ 13600 ft /44000 ft = .309
        SeaLevelSpeedLimitThreshold = 0.3157; //@ P39: 329 MPH / 1042 = .3157
        CompressibilitySpeed = 0.34; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.34; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.38; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.45; // Faster than this will induce severe airframe damage.
        deadweight = 0.13;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ FIGHTER_P39
    else if (id == FIGHTER_YAK9) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1282;
        maxDurability = 375;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 27; //@ YAK9: 27 degrees yield 3280FPM @ 1.94 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.2;
        ammo = 1600;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=1600;
        FlapsLevelElevatorEffect2=3200;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower=1.00;
        inertia = 2.0568; //@ YAK9: 2.4 yields 2920FT zoom
        deadweight = 0.13;
        maxthrust = 2.0855; //@ YAK9: should climb 3280FPM @ 27 degrees gamma
        MaxFullPowerAltRatio = 0.441; //@ 19400 ft /44000 ft = .441
        SeaLevelSpeedLimitThreshold = 0.3378; //@ YAK9: 352 MPH / 1042 = .3378
        CompressibilitySpeed = 0.34; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.34; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.36; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.42; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ FIGHTER_YAK9
    else if (id == FIGHTER_N1K1)  // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1483;
        maxDurability = 450;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 29.0; //@ N1K1: 29.0 yields 3950FPM @ 2.277 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 3.64;
        ammo = 2450;
        impact = 700;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        inertia = 1.9711; //@ N1K1: 2.3 yields 2200FT zoom
        deadweight = 0.13;
        maxthrust = 2.447775; //@ N1K1: should climb 3950FPM @ 29 degrees
        MaxFullPowerAltRatio = 0.455; //@ 20000 ft /44000 ft = .455
        SeaLevelSpeedLimitThreshold = 0.3378; //@ N1K1: 355 MPH / 1042 = .3378
        CompressibilitySpeed = 0.36; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.36; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.375; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.46; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 1.0;
        } //@ FIGHTER_N1K1
    if (id == BOMBER_JU87) // Recalibrated 11Jul2024
        {
        o->cubex = zoom * cubefac * 1.2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.2;
        HistoricPeriod = 1;
        DefensiveLethality = 6;
        RollRate = 0.33;
        manoeverability = 0.1183;
        maxDurability = 2000;
        zoom = 0.4;
        maxtheta = 90.0;
        maxgamma = 21;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 3.2;
        ammo = 2450;
        impact = 1300;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1770;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=3200;
        FlapsLevelElevatorEffect2=3200;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower=2.60;
        maxthrust = 2.495935; // Ju87: should climb 1300FPM when NOT lugging bombs.
        inertia = 3.333; //@ JU87: 3.8904 yields 1450FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.307; //@ 13500 ft /44000 ft = .307
        SeaLevelSpeedLimitThreshold = 0.2025; //@ JU87: 211 MPH / 1042 = .2025
        CompressibilitySpeed = 0.25; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.23; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.27; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.34; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.110;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end BOMBER_JU87
    if (id == BOMBER_G5M) // Recalilbrated 11Jul2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 1;
        DefensiveLethality = 10;
        RollRate = 0.32;
        manoeverability = 0.1161;
        maxDurability = 601;
        zoom = 0.70;
        maxtheta = 90.0;
        maxgamma = 23; //@ G5M: 20 yields 1700FPM@1.55maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.6;
        ammo = 2450;
        impact = 2500;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .160;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        maxthrust = 2.5919325; //@ G5M: should climb 1900FPM
        inertia = 2.571; //@ G5M: 3.0 yields zoomclimb crest of 1790ft.
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.314; //@ 13800 ft /44000 ft = .314
        SeaLevelSpeedLimitThreshold = 0.2015;  //@ G4M: 210 MPH / 1042 = .2015
        CompressibilitySpeed = 0.23; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.23; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.25; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.29; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        } //@ end BOMBER_G5M
    if (id == BOMBER_B25) // Recalibrated 02Aug2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 1;
        DefensiveLethality = 12;
        RollRate = 0.39;
        manoeverability = 0.133;
        maxDurability = 2200;
        zoom = 0.70;
        maxtheta = 90.0;
        maxgamma = 17; // B25: 17 degrees yield 1530FPM sustained climb @ maxthrust 2.009
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 56.64;
        ammo = 2450;
        impact = 2000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        maxthrust = 2.159675; //@ B25: should climb 1530FPM @ 17 degrees gamma
        inertia = 3.423; //@ B25: 3.423 yields 1700 FT zoom @ maxthrust 2.009
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.61;
        SeaLevelSpeedLimitThreshold = 0.227272727273; //@ B25: 230MPH
        CompressibilitySpeed = 0.24; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.24; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.28; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.38; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1200;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        } //@ end BOMBER_B25
    if (id == BOMBER_B26) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 2;
        DefensiveLethality = 12;
        RollRate = 0.41;
        manoeverability = 0.1252;
        maxDurability = 1800;
        zoom = 0.70;
        maxtheta = 90.0;
        maxgamma = 20; //@ B26: 20 yields 2350FPM @ 2.3218 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 22.82;
        ammo = 2450;
        impact = 2000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .180;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        maxthrust = 2.495935; //@ B26: should climb 2350FPM
        inertia = 2.9995; //@ B25: 2.9995 yields 1900FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.61;
        SeaLevelSpeedLimitThreshold = 0.266; //@ B25: 255MPH
        CompressibilitySpeed = 0.290; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.290; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.33; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.38; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.132;
        ServiceCeilingAltitude = 1200;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        } //@ end BOMBER_B26
    if (id == FIGHTER_LA5) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.62;
        manoeverability = 0.1400;
        maxDurability = 425;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26.0; // LA5: 26 degrees holds steeper climb than LA7
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 7.84;
        ammo = 2450;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 109.0; // LA5: A tad faster than LA7.
        ClipDistance = 0.03;
        FlapSpeed = .1770;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.131;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.28; //@ LA5: 2.28 yields 3000fpm @ 26deg gamma
        inertia = 2.0568; //@ LA5: 2.0568 yields 2000FT zoom
        deadweight = 0.125; // LA5: Slightly lighter than LA7
        MaxFullPowerAltRatio = 0.60;
        SeaLevelSpeedLimitThreshold = 0.355; //@LA5: 0.355 yields 370MPH
        CompressibilitySpeed = 0.360; // 375mph
        CompressibilitySpeedWithSpeedBrakes = 0.360; // 375mph
        DiveSpeedLimit1 = 0.4031; // Faster than this induces extra turbulence. 420mph
        DiveSpeedStructuralLimit = 0.441; // Faster than this will induce severe airframe damage. 460mph
        } //@ end FIGHTER_LA5
    if (id == FIGHTER_LA7) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.62;
        manoeverability = 0.1400;
        maxDurability = 425;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26.0; // LA7: 26 degrees holds 3100fpm climb @ 2.10 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 7.84;
        ammo = 2450;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1770;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.131;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.29; //@ LA7: 2.29 yields 3100fpm @ 26deg gamma
        inertia = 2.0568; //@ LA7: 2.0568 yields 2400FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.60;
        SeaLevelSpeedLimitThreshold = 0.355; //@LA5: 0.355 yields 370MPH
        CompressibilitySpeed = 0.360; // 375mph
        CompressibilitySpeedWithSpeedBrakes = 0.360; // 375mph
        DiveSpeedLimit1 = 0.4031; // Faster than this induces extra turbulence. 420mph
        DiveSpeedStructuralLimit = 0.441; // Faster than this will induce severe airframe damage. 460mph
        } //@ end FIGHTER_LA7
    if (id == FIGHTER_IL2) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 2;
        DefensiveLethality = 3;
        RollRate = 0.40;
        manoeverability = 0.130;
        maxDurability = 3500;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 21; // IL2: 21 degrees yield 2440FPM @ 2.1432 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 1600;
        impact = 1300;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .180;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=2400;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower=2.10;
        MaxFullPowerAltRatio = 0.45;
        inertia = 2.3139; //@ IL2: 2.3139 yields 1600FT zoom climb from 217MPH
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.45;
        maxthrust = 2.30394; //@ IL2: should climb 2450FPM
        SeaLevelSpeedLimitThreshold = 0.2082; //@ IL2: 217MPH
        CompressibilitySpeedWithSpeedBrakes = 0.2351; // IL2: 245MPH
        CompressibilitySpeed = 0.2687; // IL2: 280MPH
        DiveSpeedLimit1 = 0.2783; // IL2: 290MPH
        DiveSpeedStructuralLimit = 0.355; // IL2: 370MPH
        WepCapable = false;
        ServiceCeilingAltitude = 1280;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_IL2
    if (id == FIGHTER_MACCIC202) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1555;
        maxDurability = 410;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26; // MACCI202: 26 degrees yield 3540FPM @ 2.05 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 1.8;
        ammo = 2450;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 105.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1700;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        MaxFullPowerAltRatio = 0.68; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        inertia = 1.9711;
        deadweight = 0.13;
        maxthrust = 2.20375; //@ MACCIC202: should climb 3540FPM @ 26 degrees gamma
        SeaLevelSpeedLimitThreshold = 0.2985; //@ C.202: 311 MPH / 1042 = .2985
        CompressibilitySpeed = 0.33;
        CompressibilitySpeedWithSpeedBrakes = 0.33;
        DiveSpeedLimit1 = 0.35;
        DiveSpeedStructuralLimit = 0.42; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_MACCIC202
    if (id == BOMBER_LANCASTER) // Recalibrated 17Jul2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 1;
        DefensiveLethality = 7;
        RollRate = 0.30;
        manoeverability = 0.0990;
        maxDurability = 6000;
        zoom = 1.0;
        maxtheta = 90.0;
        maxgamma = 13; //@ Lancaster: 16 yields 1500FPM@1.75maxthrust. 14 yields 1280FPM@1.75maxthrust. 13 yields 1240FPM@1.75maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.0;
        ammo = 2450;
        impact = 5000;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .140;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        maxthrust = 2.3999375; //@ LANC: should climb 1280FPM.
        inertia = 3.5994; //@ LANC: 4.2 yields zoom climbs from 2000 to 3600ft.
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.40;
        SeaLevelSpeedLimitThreshold = 0.2207; //@ LANC: 230 MPH / 1042 = .2207
        CompressibilitySpeed = 0.240; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.240; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.28; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.34; // Faster than this will induce severe airframe damage
        WepCapable = false;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1200;
        FuelBurnRate = 0.5;
        TorqueMultiplier = -0.5;
        } //@ end BOMBER_LANCASTER
    if (id == BOMBER_MOSQUITOB) // Recalibrated 17Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.38;
        manoeverability = 0.1166;
        maxDurability = 1310;
        zoom = 0.70;
        maxtheta = 90.0;
        maxgamma = 20.0; //@ Mossie: 20.0 yields 3364FPM @ 20 degrees. 20 degrees yield 3027@1.6maxthrust. 1.55 yields 2565FPM@1.55maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 32.0; // 4x20mm and 4x30cal, all in nose, forward-firing, fixed. Lethality bonus for optimal aiming.
        ammo = 2450;
        impact = 1700;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .177;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        MaxFullPowerAltRatio = 0.67; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        maxthrust = 2.06394625; //@ Mossie: should climb 2850fpm
        inertia = 2.9995; //@ Mossie: 3.5 yields 3480
        deadweight = 0.14;
        SeaLevelSpeedLimitThreshold = 0.35124; //@ Mossie: 0.35124 yields 366MPH
        CompressibilitySpeed = 0.3618; // Mosquito: 377MPH / 1042 = .3618
        CompressibilitySpeedWithSpeedBrakes = 0.3618; // Mosquito: 377MPH / 1042 = .3618
        // Mosquito: Top speed was 390MPH / 1042 = .3743 at 22000ft.
        DiveSpeedLimit1 = 0.4414; // Mosquito: 460MPH / 1042 = .4414
        DiveSpeedStructuralLimit = 0.4894; // Mosquito: 510MPH / 1042 = .4894
        WepCapable = true;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        } //@ end BOMBER_MOSQUITOB
    if (id == FIGHTER_TYPHOON) // Recalibrated 01Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1404;
        maxDurability = 610;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 25;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 9.600000;
        ammo = 2450;
        impact = 700;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        ClipDistance = 0.03;
        FlapSpeed = .1770;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        MaxFullPowerAltRatio = 0.68; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        WepCapable = true;
        StallSpeed = 0.135;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.447775; // Typhoon. should climb 2740FPM
        StaticDrag = 114.0; // Typhoon
        inertia = 1.9711; // Typhoon 2.3 yields 2000FT zoom
        deadweight = 0.15; // Typhoon
        MaxFullPowerAltRatio = 0.67; // Typhoon 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        SeaLevelSpeedLimitThreshold = 0.3369;  // Typhoon 351MPH / 1042 = .3369
        CompressibilitySpeed = 0.3598; // Typhoon 375MPH / 1042 = .3598
        CompressibilitySpeedWithSpeedBrakes = 0.3598; // Typhoon 375MPH / 1042 = .3598
        DiveSpeedLimit1 = 0.3873; // Typhoon 420MPH / 1042 = .4030
        DiveSpeedStructuralLimit = 0.44146; // Typhoon 460MPH / 1042 = .44146
        } //@ end FIGHTER_TYPHOON
    if (id == FIGHTER_YAK1) // Recalibrated 02Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1512;
        maxDurability = 390;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 25; //@ Yak1: 25.0 yields 3000FPM @ 1.8753maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 2450;
        impact = 500;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 2.0;
        TorqueMultiplier = -1.0;
        inertia = 1.5426; // Yak1: 1.8 yields 1700 - 2500 FT zoom
        deadweight = 0.13;
        maxthrust = 2.0159475; //@ Yak1: should climb 3050FPM
        MaxFullPowerAltRatio = 0.596; //@ 26247 ft /44000 ft = .596
        SeaLevelSpeedLimitThreshold = 0.3099; //Yak1: 323 MPH / 1042 = .3099
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.38; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.44; // Faster than this will induce severe airframe damage.
        } //@ end FIGHTER_YAK1
    if (id == BOMBER_B29) // Recalibrated 18Jul2024
        {
        o->cubex = zoom * cubefac * 3;
        o->cubey = zoom * cubefac * 2;
        o->cubez = zoom * cubefac * 3;
        HistoricPeriod = 2;
        DefensiveLethality = 30;
        RollRate = 0.28;
        manoeverability = 0.0900;
        maxDurability = 17550;
        zoom = 1.25;
        maxtheta = 90.0;
        maxgamma = 13.0;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.0;
        ammo = 2450;
        impact = 7000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        MaxFullPowerAltRatio = .69;
        deadweight = 0.13;
        WepCapable = false;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1400;
        FuelBurnRate = 0.33;
        TorqueMultiplier = -0.3;
        maxthrust = 2.65; // B29: should climb 900 FPM
        StaticDrag = 114.0; // B29
        inertia = 4.285; // B29
        deadweight = 0.18; // B29
        MaxFullPowerAltRatio = 0.69; // B29:  0.69 yields 25000ft
        SeaLevelSpeedLimitThreshold = 0.3023;  // B29 315MPH
        CompressibilitySpeed = 0.3598; // B29 375MPH / 1042 = .3598
        CompressibilitySpeedWithSpeedBrakes = 0.3598; // B29 375MPH / 1042 = .3598
        DiveSpeedLimit1 = 0.3743; // B29 390MPH / 1042 = .3743
        DiveSpeedStructuralLimit = 0.3935; // B29 410MPH / 1042 = .3935
        } //@ end BOMBER_B29
    if (id == FIGHTER_DW520) // Recalibrated 02Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1512;
        maxDurability = 390;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 26; //@ Yak1: 26.0 yields 3500FPM@1.7maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 2450;
        impact = 500;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        maxthrust = 2.0159475; //@ Dw520: should climb about 2900FPM
        inertia = 1.5426; // Dw520: 1.8 yields 1700 - 2500 FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.596; // Dw520: 26247 ft /44000 ft = .596
        SeaLevelSpeedLimitThreshold = 0.312; //Dw520: 325 MPH / 1042 = .312
        CompressibilitySpeed = 0.33;
        CompressibilitySpeedWithSpeedBrakes = 0.33;
        DiveSpeedLimit1 = 0.38; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.44; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 2.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_DW520
    if (id == BOMBER_SB2C) // Recalibrated 18Jul2024
        {
        o->cubex = zoom * cubefac * 1.2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.2;
        HistoricPeriod = 2;
        DefensiveLethality = 6;
        RollRate = 0.33;
        manoeverability = 0.1260;
        maxDurability = 2500;
        zoom = 0.4;
        maxtheta = 90.0;
        maxgamma = 18.5; //@ SB2C: 19 degrees yield 1900FPM@1.7maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.0;
        ammo = 2450;
        impact = 1400;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .180;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=3200;
        FlapsLevelElevatorEffect2=3200;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower=2.60;
        WepCapable = false;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -0.8;
        maxthrust = 2.399975; // SB2C: should climb 1800FPM
        StaticDrag = 114.0; // SB2C
        inertia = 1.9711; // SB2C 2.3 yields 2000FT zoom
        deadweight = 0.13; // SB2C
        MaxFullPowerAltRatio = 0.49; // SB2C 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        SeaLevelSpeedLimitThreshold = 0.2591;  // SB2C 270MPH / 1042 = .2591
        CompressibilitySpeed = 0.2975; // SB2C 310MPH / 1042 = .2975
        CompressibilitySpeedWithSpeedBrakes = 0.2831; // SB2C 295MPH / 1042 = .2831
        DiveSpeedLimit1 = 0.3167; // SB2C 330MPH / 1042 = .3167
        DiveSpeedStructuralLimit = 0.3551; // SB2C 370MPH / 1042 = .3551
        } //@ end BOMBER_SB2C
    if (id == BOMBER_TBF) // Recalibrated 18Jul2024
        {
        o->cubex = zoom * cubefac * 1.2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.2;
        HistoricPeriod = 1;
        DefensiveLethality = 7;
        RollRate = 0.33;
        manoeverability = 0.1278;
        maxDurability = 3000;
        zoom = 0.4;
        maxtheta = 90.0;
        maxgamma = 20.0; //@ TBF: 20.0 yields 1940FPM@1.8maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 3.2;
        ammo = 2450;
        impact = 1300;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .180;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=3200;
        FlapsLevelElevatorEffect2=3200;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower=2.50;
        WepCapable = false;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -0.8;
        maxthrust = 2.68793; // TBF: should climb 2200FPM
        StaticDrag = 114.0; // TBF
        inertia = 1.9711; // TBF 2.3 yields 2000FT zoom
        deadweight = 0.13; // TBF
        MaxFullPowerAltRatio = 0.49; // TBF 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        SeaLevelSpeedLimitThreshold = 0.238;  // TBF 248MPH / 1042 = .238
        CompressibilitySpeed = 0.2975; // TBF 310MPH / 1042 = .2975
        CompressibilitySpeedWithSpeedBrakes = 0.2975; // TBF 310MPH / 1042 = .2831
        DiveSpeedLimit1 = 0.3167; // TBF 330MPH / 1042 = .3167
        DiveSpeedStructuralLimit = 0.3551; // TBF 370MPH / 1042 = .3551
        } //@ end BOMBER_TBF
    if (id == FIGHTER_ME163) // Recalibrated 18Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.65;
        manoeverability = 0.1620;
        maxDurability = 600; //@ Being a small target helps...
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 75; //@ ME163: 60 degrees yield
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 48.0;
        ammo = 120;
        impact = 400;
        BlackoutSensitivity = 24.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 95.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .180;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        inertia = 1.4569; //@ ME163: 1.7 yields 5700FT zoom.
        deadweight = 0.13;
        maxthrust = 3.9292; //@ ME163: 2.8 yields
        MaxFullPowerAltRatio = 1.00; //@ Rockets don't gasp for air at any altitude.
        CompressibilitySpeed = 0.44; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.44; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.533596837945; //@Me163: 0.533596837945 yields 540MPH.
        DiveSpeedLimit1 = 0.55; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.66; // Faster than this will induce severe airframe damage.
        WepCapable = false;
        StallSpeed = 0.175;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 0.0;
        } //@ end FIGHTER_ME163
    if (id == FIGHTER_TEMPEST) // Recalibrated 24Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.127;
        maxDurability = 450;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 29; //@ tempest: 29 degrees yield 4850FPM@1.9maxthrust. 29 degrees yield 4500FPM@1.8maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 10.9;
        ammo = 2450;
        impact = 700;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1770;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1200;
        FlapsLevelElevatorEffect3=1600;
        FlapsLevelElevatorEffect4=2000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.140;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        inertia = 1.9711;  //@ Tempest: 2.6 yields 3260FT zoom.
        deadweight = 0.13;
        maxthrust = 2.44793625; //@ Tempest: should climb 4500FPM
        MaxFullPowerAltRatio = 0.48; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        SeaLevelSpeedLimitThreshold = 0.361; //@ Tempest: 0.361 yields 376MPH
        CompressibilitySpeed = 0.39;
        CompressibilitySpeedWithSpeedBrakes = 0.39;
        DiveSpeedLimit1 = 0.38; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.46; // Faster than this will induce severe airframe damage.
        } //@ end FIGHTER_TEMPEST
    if (id == FIGHTER_D3A) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac * 1.2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.2;
        HistoricPeriod = 1;
        DefensiveLethality = 1;
        RollRate = 0.40;
        manoeverability = 0.1181;
        maxDurability = 1300;
        zoom = 0.4;
        maxtheta = 90.0;
        maxgamma = 17.0; //@ D3A: 17.0 yields 1877FPM@1.5maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 1.8;
        ammo = 2450;
        impact = 1300;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=3200;
        FlapsLevelElevatorEffect2=3200;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower=1.90;
        WepCapable = false;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 1.0;
        // D3A Top speed 240MPH @ 9000ft.
        MaxFullPowerAltRatio = 0.2045; // 9000/44000 = .2045
        maxthrust = 2.495935;  //@ D3A: should climb 1877FPM
        inertia = 2.8281; //@ D3A: 3.3 yields 1730FT zoom climb.
        deadweight = 0.13;
        CompressibilitySpeed = 0.2399; // D3a: 250MPH
        CompressibilitySpeedWithSpeedBrakes = 0.21;
        SeaLevelSpeedLimitThreshold = 0.2015; //@ D3A: 0.2015 yields 210MPH
        DiveSpeedLimit1 = 0.25; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.29; // Faster than this will induce severe airframe damage
        } //@ end FIGHTER_-D3A
    if (id == BOMBER_B5N) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac * 1.2;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.2;
        HistoricPeriod = 1;
        DefensiveLethality = 1;
        RollRate = 0.33;
        manoeverability = 0.1422;
        maxDurability = 1650;
        zoom = 0.4;
        maxtheta = 90.0;
        maxgamma = 16.0; //@ B5N: 16.0 degrees yield 1363FPM@1.5maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 1.8;
        ammo = 2450;
        impact = 1400;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=3200;
        FlapsLevelElevatorEffect2=3200;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=3200;
        SpeedBrakePower = 1.90;
        WepCapable = false;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        // B5N: Top speed 235MPH. Climb 1283 FPM
        MaxFullPowerAltRatio = 0.48;
        inertia = 2.8281; //@ B5N: 3.3 yields 1600ft zoom climb.
        deadweight = 0.13;
        maxthrust = 2.15994375; // B5N: should climb 1363FPM
        SeaLevelSpeedLimitThreshold = 0.187; //@ B5N: 0.187 yields 195MPH.
        CompressibilitySpeed = 0.220; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.195; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.230; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.260; // Faster than this will induce severe airframe damage
        } //@ end BOMBER_B5N
    if (id == BOMBER_DAUNTLESS) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 6;
        RollRate = 0.40;
        manoeverability = 0.1382;
        maxDurability = 2000;
        zoom = 0.39;
        maxtheta = 90.0;
        maxgamma = 19.0 ;//@ Dauntless: 19.0 yields 1716FPM@1.5maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.1;
        ammo = 2450;
        impact = 1000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower = 2.0;
        WepCapable = false;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        // Douglas Dauntless: Top speed: Climb rate: Top speed 255MPH at 21000ft sustained climb rate 1700FPM
        MaxFullPowerAltRatio = 0.66; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        maxthrust = 2.63993125; //@ Dauntless: 2.75 yields 1750FPM sustained climb
        inertia = 2.35675; //@ Dauntless: 2.75 yields 1600FT zoom climb.
        deadweight = 0.13;
        CompressibilitySpeed = 0.225; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.225; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.2111; //@ Dauntless: 0.2111 yields 220MPH.
        DiveSpeedLimit1 = 0.29; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.40; // Faster than this will induce severe airframe damage.
        } //@ end BOMBER_DAUNTLESS
    if (id == FIGHTER_ME110) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 2;
        RollRate = 0.47;
        manoeverability = 0.1195;
        maxDurability = 480;
        zoom = 0.39;
        maxtheta = 90.0;
        maxgamma = 17.0; //@ ME110: 17.0 degrees yield 2514FPS@1.8maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 10.9;
        ammo = 2450;
        impact = 1000;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        // Me110 top speed: 370MPH  Climb rate: 2500FPM
        SpeedBrakePower=1.00;
        maxthrust = 2.5919325; //@ ME110: should climb 2500FPM
        MaxFullPowerAltRatio = 0.67; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        inertia = 2.571; //@ ME110: 3.0 yields 2800FT zoom climb.
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.326086956522; //@ Me110: 0.326086956522 yields 330MPH.
        CompressibilitySpeed = 0.30; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.30; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.35; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.38; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_ME110
    if (id == BOMBER_DORNIER) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 1;
        DefensiveLethality = 6;
        RollRate = 0.35;
        manoeverability = 0.15;
        maxDurability = 1850;
        zoom = 0.70;
        maxtheta = 90.0;
        maxgamma = 20; //@ Dornier: 18 yields 1626FPM@1.55maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.6;
        ammo = 2450;
        impact = 1600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        WepCapable = false;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        // Dornier: Top Speed = 255MPH   Climb rate = 1600FPM
        maxthrust = 2.30394; //@ Dornier: should climb 1626FPM
        MaxFullPowerAltRatio = 0.61;
        inertia = 2.571; //@ Dornier: 3.0 yields 1244FT zoom climb.
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.212450592885; //@ Dornier: 0.212450592885 yields 215MPH
        CompressibilitySpeed = 0.20; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.20; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.24; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.32; // Faster than this will induce severe airframe damage
        } //@ end BOMBER_DORNIER
    if (id == BOMBER_HE111) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 1;
        DefensiveLethality = 7;
        RollRate = 0.33;
        manoeverability = 0.1139;
        maxDurability = 2200;
        zoom = 0.75;
        maxtheta = 90.0;
        maxgamma = 13;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.6;
        ammo = 2450;
        impact = 2000;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        WepCapable = false;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        // Heinkel He111 top speed: 273MPH   Climb: 850FPM
        MaxFullPowerAltRatio = 0.61;
        inertia = 4.0279; //@ He111: 4.7 yields 1950FT zoom
        deadweight = 0.13;
        maxthrust = 2.495935; //@ HE111: should climb 900FPM
        SeaLevelSpeedLimitThreshold = 0.23023715415; //@ He111: 0.23023715415 yields 233.
        CompressibilitySpeed = 0.25; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.25; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.28; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.300; // Faster than this will induce severe airframe damage
        } //@ end BOMBER_HE111
    if (id == BOMBER_JU88) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac * 1.4;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac * 1.4;
        HistoricPeriod = 1;
        DefensiveLethality = 6;
        RollRate = 0.33;
        manoeverability = 0.1224;
        maxDurability = 1250;
        zoom = 0.70;
        maxtheta = 90.0;
        maxgamma = 12; //@ JU88: 8 degrees yield 1300FPM@2.1maxthrust.
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 2.6;
        ammo = 2450;
        impact = 1300;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .180;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=6400;
        SpeedBrakePower=1.00;
        WepCapable = false;
        StallSpeed = 0.125;
        ServiceCeilingAltitude = 1026;
        FuelBurnRate = 0.75;
        TorqueMultiplier = -0.7;
        // Ju88 Max speed: 317MPH  climb rate: 770FPM (loaded)
        MaxFullPowerAltRatio = 0.61;
        inertia = 3.5994; //@ JU88: 4.2 yields 3300FT zoom climb.
        deadweight = 0.13;
        maxthrust = 2.63993125; //@ JU88: 2.75 should climb 1050FPM
        SeaLevelSpeedLimitThreshold = 0.27371541502; //@ Ju88: 0.27371541502 yields 277MPH
        CompressibilitySpeed = 0.25; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.25; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.30; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.37; // Faster than this will induce severe airframe damage
        } //@ end BOMBER_JU88
    if (id == FIGHTER_KI84) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.175;
        maxDurability = 510;
        zoom = 0.39;
        maxtheta = 90.0;
        maxgamma = 26.0; //@ Ki84: 26.0 yields 4300 FPM @ 2.10 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.0;
        ammo = 1600;
        impact = 700;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 100.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778; //@ .133 = 200 MPH
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=4000;
        FlapsLevelElevatorEffect4=11000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 0.0;
        // Ki84: Max speed 426MPH, climb 4300FPM
        MaxFullPowerAltRatio = 0.50;
        inertia = 2.1; //@ Ki84: 2.1 yields 2900ft zoom.
        deadweight = 0.13;
        maxthrust = 2.27; //@ Ki84: should climb 4300FPM
        SeaLevelSpeedLimitThreshold = 0.3455; //@ Ki84: 360MPH / 1042 = .3455
        CompressibilitySpeed = 0.3503; // Ki84: 365MPH / 1042 = .3503
        CompressibilitySpeedWithSpeedBrakes = 0.3503;
        DiveSpeedLimit1 = 0.4031;
        DiveSpeedStructuralLimit = 0.425;
        } //@ end FIGHTER_KI84
    if (id == FIGHTER_KI61) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1454;
        maxDurability = 480;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 22;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.500;
        ammo = 2450;
        impact = 800;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .166;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        // Ki61: Max speed =  368MPH  climb rate = 2990
        maxthrust = 2.3515625; //@ Ki61: should climb 3215FPM
        MaxFullPowerAltRatio = 0.66; //@ 0.48 yields 15000ft   0.66 yields 21000ft  0.69 yields 25000ft
        inertia = 1.9711; //@ 2.3 yields 2590FT zoom climb.
        deadweight = 0.13;
        CompressibilitySpeed = 0.29; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.29; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.324110671937; //@ Ki61: 0.324110671937 yields 328MPH.
        DiveSpeedLimit1 = 0.34; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.42; // Faster than this will induce severe airframe damage.
        } //@ end FIGHTER_KI61
    if (id == FIGHTER_GENERIC01) // Recalibrated 19Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.1872;
        maxDurability = 480;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 19.5; //@ F4F: 19.5 degrees yield 2200FMP@maxthrust 1.48
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.1;
        ammo = 1600;
        impact = 800;
        maxthrust = 2.35193875;
        MaxFullPowerAltRatio = 0.500;  //@ 22000 ft /44000 ft = .500
        inertia = 2.2282;
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.2792; //@Generic: .2792=291MPH. Faster than begins to regulate overspeed.
        // Generic: Maximum speed was 331MPH / 1042 = .3177
        CompressibilitySpeed = 0.3598; // Generic: 375MPH / 1042 = .3598
        CompressibilitySpeedWithSpeedBrakes = 0.3598; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.3695; // Generic: 385MPH / 1042 = .3695
        DiveSpeedStructuralLimit = 0.4031; // Generic: 420MPH / 1042 = .4031
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_GENERIC01
    if (id == FIGHTER_A6M5) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.50;
        manoeverability = 0.1987;
        maxDurability = 210;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 24.5; //@ A6M5: 24.5 yields 3330FPS @ 1.88 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 3.8;
        ammo = 1600;
        impact = 300;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 100.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .166;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=2400;
        FlapsLevelElevatorEffect2=2400;
        FlapsLevelElevatorEffect3=2400;
        FlapsLevelElevatorEffect4=2400;
        SpeedBrakePower=1.0;
        MaxFullPowerAltRatio = 0.3450; // 0.3450 yields 14930FT (max speed for this aircraft was 14930ft.)
        inertia = 1.5426;
        deadweight = 0.07;
        maxthrust = 2.021; //@ A6M5: should climb 3300FPM
        SeaLevelSpeedLimitThreshold = 0.2831; // A6M5: 295MPH / 1042 = .2831
        CompressibilitySpeed = 0.2879; // A6M5: 300MPH / 1042 = .2879
        CompressibilitySpeedWithSpeedBrakes = 0.2879; // Replaces above setting when SpeedBrakes are active.
        // A6M5: top speed was 331MPH / 1042 = .3176 at 14930
        DiveSpeedLimit1 = 0.3839; // A6M5: 400 MPH / 1042 = .3839
        DiveSpeedStructuralLimit = 0.40786; // A6M5: 425MPH /1042 = .40786
        WepCapable = false;
        StallSpeed = 0.0854; // A6M5: 89MPH / 1042 = .0854
        ServiceCeilingAltitude = 1500;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 0.20;
        } //@ end FIGHTER_A6M5
    if (id == FIGHTER_SPIT5) // Recalibrated 27Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 1;
        DefensiveLethality = 0;
        RollRate = 0.58;
        manoeverability = 0.172;
        maxDurability = 420;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 27.0; //@ SPIT
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 4.33;
        ammo = 2450;
        impact = 600;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1700;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.1285; //@ SPIT
        inertia = 1.714; //@ SPIT9: 1.714 yields 2000FT zoom
        deadweight = 0.13;
        MaxFullPowerAltRatio = 0.477; //@ 21000 ft /44000 ft = .477
        SeaLevelSpeedLimitThreshold = 0.3397; //@ SPIT9: 354 MPH / 1042 = .3397
        CompressibilitySpeed = 0.35; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.35; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.3806; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.48; // Faster than this will induce severe airframe damage.
        } //@ end FIGHTER_SPIT5
    if (id == FIGHTER_P51B) // Recalibrated 02Aug2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.16;
        maxDurability = 510;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 28;
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 6.2;
        ammo = 1600;
        impact = 750;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        WepCapable = true;
        StallSpeed = 0.135;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        inertia = 1.8854; //@ P51B: 2.3 yields 2000FT zoom
        deadweight = 0.13;
        maxthrust = 1.91995;
        MaxFullPowerAltRatio = 0.548; //@ 24100 ft /44000 ft = .548
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active. Was .29
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        SeaLevelSpeedLimitThreshold = 0.3531;  //@ P51B: 368 MPH / 1042 = .3531
        DiveSpeedLimit1 = 0.3873; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.45; // Faster than this will induce severe airframe damage.
        } //@ end FIGHTER_P51B
    if (id == FIGHTER_P47B) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.72;
        manoeverability = 0.13;
        maxDurability = 1200;
        zoom = 0.36;
        maxtheta = 90.0;
        maxgamma = 24; // P47D: 24 degrees yield 3200FPM @ maxthrust 2.142
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.8;
        ammo = 1600;
        impact = 1000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 110.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.00;
        WepCapable = true;
        StallSpeed = 0.135;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = -1.0;
        maxthrust = 2.2575; // P47B: should climb 3200FPM
        deadweight = 0.13;
        inertia = 2.55; //@ P47B: 3.0 yields 3750FT zoom
        MaxFullPowerAltRatio = 0.685; //@ 30000 ft /44000 ft = .685
        SeaLevelSpeedLimitThreshold = 0.3378;  //@ P47B: 352 MPH / 1042 = .3378
        CompressibilitySpeed = 0.4414; // P47: 460MPH / 1042  = .4414
        CompressibilitySpeedWithSpeedBrakes = 0.4414; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.4606; // P47: 480MPH / 1042 = .4606
        DiveSpeedStructuralLimit = 0.5086; // P47: 530MPH / 1042 = .5086
        } //@ end FIGHTER_P47B
    if (id == FIGHTER_ME109F) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.55;
        manoeverability = 0.16;
        maxDurability = 390;
        zoom = 0.35;
        maxtheta = 90.0;
        maxgamma = 25; //@ ME109F: 26.0 yields 3350FPM @ 2.05 maxthrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 2450;
        impact = 500;
        BlackoutSensitivity = 22.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 104.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .170;
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=3200;
        FlapsLevelElevatorEffect4=8000;
        SpeedBrakePower=1.0;
        inertia = 2.0; //@ ME109: 1.8 yields 1700 - 2100 FT zoom
        deadweight = 0.13;
        maxthrust = 2.16075; //@ ME109: should climb 3350FPM
        MaxFullPowerAltRatio = 0.596; //@ 26247 ft /44000 ft = .596
        SeaLevelSpeedLimitThreshold = 0.3099; //@ ME109: 323 MPH / 1042 = .3099
        CompressibilitySpeed = 0.33; // Faster than this degrades elevator and aileron response unless SpeedBrakes are available and active.
        CompressibilitySpeedWithSpeedBrakes = 0.33; // Replaces above setting when SpeedBrakes are active.
        DiveSpeedLimit1 = 0.38; // Faster than this induces extra turbulence
        DiveSpeedStructuralLimit = 0.44; // Faster than this will induce severe airframe damage.
        WepCapable = true;
        StallSpeed = 0.130;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 2.0;
        TorqueMultiplier = -1.0;
        } //@ end FIGHTER_ME109F
    if (id == FIGHTER_P38F) // Recalibrated 26Jul2024
        {
        o->cubex = zoom * cubefac;
        o->cubey = zoom * cubefac;
        o->cubez = zoom * cubefac;
        HistoricPeriod = 2;
        DefensiveLethality = 0;
        RollRate = 0.70;
        manoeverability = 0.17;
        maxDurability = 510;
        zoom = 0.39;
        maxtheta = 90.0;
        maxgamma = 27.0; //@ P38: 27 degrees yields 4090FPM @ 2.07 thrust
        missilerackn [0] = 0;
        missilerackn [1] = 0;
        missilerackn [2] = 0;
        missilerackn [3] = 0;
        missilerack [0] = 0;
        missilerack [1] = 0;
        missilerack [2] = 0;
        missilerack [3] = 0;
        flares = 0;
        chaffs = 0;
        statLethality = 8.0;
        ammo = 2450;
        impact = 1000;
        BlackoutSensitivity = 20.0F;
        RedoutSensitivity = 40.0F;
        StaticDrag = 100.0; //@ was 100.0
        ClipDistance = 0.03;
        FlapSpeed = .1778; //@ .133 = 200 MPH
        FlapsLevelElevatorEffect0=0;
        FlapsLevelElevatorEffect1=800;
        FlapsLevelElevatorEffect2=1600;
        FlapsLevelElevatorEffect3=4000;
        FlapsLevelElevatorEffect4=11000;
        SpeedBrakePower=1.01;
        MaxFullPowerAltRatio = 0.57; //@ 0.0.57 yields 25000ft
        maxthrust = 2.1715; //@ P38: 2.07 yields 4090FPM @ 27deg
        inertia = 2.9; //@ P38: 3.0 yields 3000 - 4000ft zoom.
        deadweight = 0.13;
        SeaLevelSpeedLimitThreshold = 0.3455; //@ P38: 360MPH / 1042 = .3455
        CompressibilitySpeed = 0.3503; // P38: 365MPH / 1042 = .3503
        // P38L: Top speed was 414MPH / 1042 = .3973 at 25000ft.
        CompressibilitySpeedWithSpeedBrakes = 0.4031; // P38L: 420MPH / 1042 = .4031
        DiveSpeedLimit1 = 0.4414; // P38: 460MPH / 1042 = .4414
        DiveSpeedStructuralLimit = 0.5710; // P38: 595MPH / 1042 = .5710
        WepCapable = true;
        StallSpeed = 0.120;
        ServiceCeilingAltitude = 1760;
        FuelBurnRate = 1.0;
        TorqueMultiplier = 0.0;
        } //@ end FIGHTER_P38F
    if (id >= FIGHTER1 && id <= FIGHTER2)
        {
        recthrust = maxthrust;
        Durability = maxDurability;
        thrust = recthrust = maxthrust;
        smoke->type = 1;
        impact = 2;
        forcez = recthrust;
        }
    if (id == FLAK_AIR1)
        {
        maxthrust = 0;
        thrust = 0;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 12.0;
        Durability = maxDurability = 240;
        zoom = 0.35;
        }
    if (id == FLARAK_AIR1)
        {
        maxthrust = 0;
        thrust = 0;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 6.0;
        Durability = maxDurability = 210;
        zoom = 0.3;
        missiles [6] = 100;
        }
    if (id >= FLAK1 && id <= FLAK2)
        {
        o->cubex = zoom * cubefac1;
        o->cubey = zoom * cubefac1;
        o->cubez = zoom * cubefac1;
        }
    if (id == TANK_AIR1)
        {
        maxthrust = 0.04;
        thrust = 0;
        gamma = 180;
        theta = 0;
        phi = 0;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 8.0;
        Durability = maxDurability = 600;
        zoom = 0.35;
        o->cubex = zoom * 0.7;
        o->cubey = zoom * 0.45;
        o->cubez = zoom * 0.7;
        }
    else if (id == TANK_GROUND1)
        {
        maxthrust = 0.0001;
        thrust = 0;
        gamma = 180;
        theta = 0;
        phi = 0;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 8.0;
        Durability = maxDurability = 300;
        zoom = 0.4;
        o->cubex = zoom * 0.7;
        o->cubey = zoom * 0.5;
        o->cubez = zoom * 0.7;
        }
    else if (id == TANK_PICKUP1)
        {
        maxthrust = 0;
        thrust = 0.02;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 0;
        Durability = maxDurability = 90;
        zoom = 0.25;
        o->cubex = zoom * 0.7;
        o->cubey = zoom * 0.55;
        o->cubez = zoom * 0.7;
        }
    else if (id == TANK_TRUCK1)
        {
        maxthrust = 0;
        thrust = 0.02;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 0;
        Durability = maxDurability = 60;
        zoom = 0.45;
        o->cubex = zoom * 0.6;
        o->cubey = zoom * 0.35;
        o->cubez = zoom * 0.6;
        }
    else if (id == TANK_TRUCK2)
        {
        maxthrust = 0;
        thrust = 0.02;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 0;
        Durability = maxDurability = 120;
        zoom = 0.4;
        o->cubex = zoom * 0.6;
        o->cubey = zoom * 0.35;
        o->cubez = zoom * 0.6;
        }
    else if (id == TANK_TRSAM1)
        {
        maxthrust = 0;
        thrust = 0.02;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 0;
        Durability = maxDurability = 150;
        zoom = 0.35;
        missiles [6] = 200;
        o->cubex = zoom * 0.7;
        o->cubey = zoom * 0.6;
        o->cubez = zoom * 0.7;
        }
    if (id >= TANK1 && id <= TANK2)
        {
        maxthrust = 0.0001;
        thrust = 0;
        gamma = 180;
        theta = 0;
        phi = 0;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 8.0;
        Durability = maxDurability = 300;
        zoom = 0.4;
        o->cubex = zoom * 0.7;
        o->cubey = zoom * 0.5;
        o->cubez = zoom * 0.7;
        }
    if (id == SHIP_CRUISER)
        {
        zoom = 5.0;
        maxthrust = 0.05;
        thrust = 0.05;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 4.0; //@ was 4.0
        impact = 200;
        Durability = maxDurability = 30000;
        missiles [6] = 200;
        o->cubex = zoom * 0.35;
        o->cubey = zoom * 0.1;
        o->cubez = zoom * 0.35;
        }
    else if (id == SHIP_DESTROYER1)
        {
        zoom = 2.5;
        maxthrust = 0.05;
        thrust = 0.05;
        maxgamma = 0;
        maxtheta = 0.03;
        manoeverability = 6.0; //@ was 6.0
        impact = 300;
        Durability = maxDurability = 15000;
        o->cubex = zoom * 0.4;
        o->cubey = zoom * 0.12;
        o->cubez = zoom * 0.4;
        }
    if (id == BOMB01)
        {
        intelligence = 0;
        maxthrust = 0.01 * missilethrustbase; //@ was 0.01 then .005
        RollRate = 0.0;
        manoeverability = 0.0;
        ai = true;
        StaticDrag = 3000;  //@ was 8
        ttl = 2000 * timestep;
        impact = 30000;
        CompressibilitySpeed = BombCompressibilitySpeed;
        }
    else if (id == MISSILE_AIR2)
        {
        intelligence = 100;
        maxthrust = 0.5 * missilethrustbase;
        RollRate = 3.5; //@ old 3.5
        manoeverability = 4.5;
        StaticDrag = 8;
        ttl = 320 * timestep;
        impact = 2100;
        }
    else if (id == MISSILE_AIR3)
        {
        intelligence = 100;
        maxthrust = 0.65 * missilethrustbase;
        RollRate = 4.5;
        manoeverability = 5.5; //@ was 2.0
        StaticDrag = 8;
        ttl = 340 * timestep;
        impact = 2200;
        }
    else if (id == MISSILE_GROUND1)
        {
        intelligence = 10;
        maxthrust = 0.60 * missilethrustbase;
        RollRate = 1.2;
        manoeverability = 1.0; //@ was 1.0
        ai = true;
        StaticDrag = 8;
        ttl = 300 * timestep;
        impact = 3000;
        }
    else if (id == MISSILE_GROUND2)
        {
        intelligence = 10;
        maxthrust = 0.75 * missilethrustbase;
        RollRate = 1.5;
        manoeverability = 1.0; //@ was 1.0
        ai = true;
        StaticDrag = 8;
        ttl = 400 * timestep;
        impact = 4000;
        }
    else if (id == MISSILE_DF1)
        {
        intelligence = 1;
        maxthrust = 1.40 * missilethrustbase;
        RollRate = 0.0;
        manoeverability = 0.0;
        ai = true;
        StaticDrag = 1;
        ttl = 350 * timestep;
        impact = 8000; //@ Was 8000
        CompressibilitySpeed = 1.40;
        inertia = 0.01;
        }
    else if (id == MISSILE_FF1)
        {
        intelligence = 100;
        maxthrust = 0.85 * missilethrustbase;
        RollRate = 2.0;
        manoeverability = 5.0;
        StaticDrag = 10;
        ttl = 300 * timestep;
        impact = 2100;
        }
    else if (id == MISSILE_FF2)
        {
        intelligence = 100;
        maxthrust = 0.90 * missilethrustbase;
        RollRate = 3.0;
        manoeverability = 6.0; //@ was 2.0
        StaticDrag = 10;
        ttl = 320 * timestep;
        impact = 2200;
        }
    else if (id == MISSILE_MINE1)
        {
        intelligence = 0;
        maxthrust = 0.1;
        RollRate = 1.0;
        manoeverability = 1.0; //@ was 1.0
        ai = true;
        StaticDrag = 8;
        ttl = -1;
        impact = 500;
        zoom = 0.3;
        }
    if (id >= MISSILE1 && id <= MISSILE2)
        {
        o->cubex = zoom;
        o->cubey = zoom;
        o->cubez = zoom;
        }
    if (id >= STATIC_PASSIVE)
        {
        intelligence = 0;
        maxthrust = 0;
        RollRate = 0;
        manoeverability = 0;
        impact = 5;
        maxtheta = 0;
        maxgamma = 0;
        }
    if (id == STATIC_CONTAINER1)
        {
        Durability = maxDurability = 90;
        zoom = 1.0;
        impact = 20;
        o->cubex = zoom * 0.4;
        o->cubey = zoom * 0.35;
        o->cubez = zoom * 0.9;
        }
    if (id == STATIC_BATTERY)
        {
        Durability = maxDurability = AIRFIELDMAXDURABILITY/2.0;
        zoom = 6.0;
        impact = 2000;
        o->cubex = zoom * 0.20; //@ Altitude of artillery battery's hit bubble
        o->cubey = zoom * 0.16; //@ Width of artillery battery's hit bubble
        o->cubez = zoom * 1.05; //@ Length of artillery battery's hit bubble
        }
    if (id == STATIC_BATTLESHIP)
        {
        Durability = maxDurability = AIRFIELDMAXDURABILITY;
        zoom = 12.0;
        impact = 9000;
        o->cubex = zoom * 1.00; //@ X dimension of battleship's hit bubble footprint
        o->cubey = zoom * 0.16; //@ Height of battleship's hit bubble
        o->cubez = zoom * 1.00; //@ Z dimension of battleship's hit bubble footprint
        }
    if (id == STATIC_DESTROYER)
        {
        Durability = maxDurability = 20000;
        zoom = 6.0;
        impact = 1000;
        o->cubex = zoom * 0.55; //@ X dimension of destroyer's hit bubble footprint
        o->cubey = zoom * 0.08; //@ Height of destroyer's hit bubble
        o->cubez = zoom * 0.55; //@ Z dimension of destroyer's hit bubble
        }
    if (id == STATIC_CARRIER00)
        {
        Durability = maxDurability = 120000;
        zoom = 12.0;
        impact = 7000;
        o->cubex = zoom * 1.00; //@ X dimension of carrier's hit bubble footprint
        o->cubey = zoom * 0.01; //@ Height of carrier's hit bubble.
        o->cubez = zoom * 1.00; //@ Z dimension of carrier's hit bubble footprint
        }
    if (id == STATIC_HALL2)
        {
        Durability = maxDurability = 900;
        zoom = 2.5;
        impact = 20;
        o->cubex = zoom;
        o->cubey = zoom * 0.45;
        o->cubez = zoom;
        }
    if (id == STATIC_OILRIG1)
        {
        Durability = maxDurability = 1400;
        zoom = 3.5;
        impact = 20;
        o->cubex = zoom * 0.95;
        o->cubey = zoom * 0.5;
        o->cubez = zoom * 0.95;
        }
    if (id == STATIC_COMPLEX1)
        {
        Durability = maxDurability = 5000;
        zoom = 2.0;
        impact = 20;
        o->cubex = zoom * 0.75;
        o->cubey = zoom * 0.6;
        o->cubez = zoom * 0.75;
        }
    if (id == STATIC_RADAR1)
        {
        Durability = maxDurability = 500;
        zoom = 1.3;
        impact = 20;
        o->cubex = zoom * 0.5;
        o->cubey = zoom * 0.7;
        o->cubez = zoom * 0.5;
        }
    if (id == STATIC_BASE1)
        {
        Durability = maxDurability = 5500;
        zoom = 4.0;
        impact = 20;
        o->cubex = zoom * 0.7;
        o->cubey = zoom * 0.5;
        o->cubez = zoom * 0.7;
        }
    if (id == STATIC_DEPOT1)
        {
        Durability = maxDurability = 3000;
        zoom = 1.5;
        impact = 20;
        o->cubex = zoom;
        o->cubey = zoom * 0.5;
        o->cubez = zoom;
        }
    if (id == STATIC_BARRIER1)
        {
        Durability = maxDurability = 1000;
        zoom = 12.0;
        impact = 2000;
        o->cubex = 0.8;
        o->cubey = 11;
        o->cubez = 11;
        }
    this->intelligence = intelligence;
    this->precision = precision;
    this->aggressivity = aggressivity;
    missileCount ();
    } //@ end AIObj::newinit ()

void AIObj::newinit (int id, int party, int intelligence)
    {
    newinit (id, party, intelligence, intelligence, intelligence);
    }

int AIObj::nextMissile (int from)
    {
    int i = from + 1;
    if (i >= missiletypes)
        {
        i = 0;
        }
    while (!missiles [i])
        {
        i ++;
        if (i >= missiletypes)
            {
            i = 0;
            }
        if (i == from)
            {
            break;
            }
        }
    ttf = 50 * timestep;
    return i;
    }

bool AIObj::selectMissileAir (AIObj **missile)
    {
    bool sel = false;
    if (haveMissile (MISSILE_AIR3))
        {
        missiletype = MISSILE_AIR3 - MISSILE1;
        sel = true;
        }
    else if (haveMissile (MISSILE_AIR2))
        {
        missiletype = MISSILE_AIR2 - MISSILE1;
        sel = true;
        }
    else if (haveMissile (BOMB01))
        {
        missiletype = BOMB01 - MISSILE1;
        sel = true;
        }
    return sel;
    }

bool AIObj::selectMissileAirFF (AIObj **missile)
    {
    bool sel = false;
    if (haveMissile (MISSILE_FF2))
        {
        missiletype = MISSILE_FF2 - MISSILE1;
        sel = true;
        }
    else if (haveMissile (MISSILE_FF1))
        {
        missiletype = MISSILE_FF1 - MISSILE1;
        sel = true;
        }
    return sel;
    }

bool AIObj::selectMissileGround (AIObj **missile)
    {
    bool sel = false;
    if (haveMissile (MISSILE_GROUND2))
        {
        missiletype = MISSILE_GROUND2 - MISSILE1;
        sel = true;
        }
    else if (haveMissile (MISSILE_GROUND1))
        {
        missiletype = MISSILE_GROUND1 - MISSILE1;
        sel = true;
        }
    return sel;
    }

void AIObj::targetNearestEnemy (AIObj **f)
    {
    int i;
    float d = 1E12; //@10000 is too low
    ttf = 50 * timestep;
    for (i = 0; i < maxfighter; i ++)
        { //@ Examine all objects in mission one at a time
        if (this != f [i] && party != f [i]->party && f [i]->active)
            { //@ Get here if object is not me, but it's hostile and active
            float phi = getAngle (f [i]); //@ Get compass intersect angle
            float d2 = distance (f [i]) * (60 + fabs (phi)); // prefer enemies in front

            if (d2 < d)
                {
                d = d2;
                target = f [i];
                }
            }
        }
    if (!ai && target)
        if (distance (target) > 400)
            {
            target = NULL;
            }
    }

void AIObj::targetNearestGroundEnemy (AIObj **f)
    {
    int i;
    float d = 1E12; //@10000 is too low
    ttf = 50 * timestep;
    for (i = 0; i < maxfighter; i ++)
        {
        if (this != f [i] && party != f [i]->party && f [i]->active)
            {
            float phi = getAngle (f [i]);
            float d2 = distance (f [i]) * (60 + fabs (phi)); // prefer enemies in front
            if (bomber)
                if (f [i]->id < MOVING_GROUND)
                    {
                    d2 += 1E10;    // only use this target if no ground targets exist
                    }
            if (d2 < d)
                {
                d = d2;
                target = f [i];
                }
            }
        }
    if (target)
        if (distance (target) > 400)
            {
            target = NULL;
            }
    }

void AIObj::targetNext (AIObj **f)
    {
    int i;
    ttf = 50 * timestep;
    if (target == ThreeDObjects[0])
        {
        //@ Get here when "DynamicObj::checkDurability()" determines that the
        //@ last, selected object in the mission has just been destroyed. In
        //@ that case, we select NOTHING in order to avoid a segmentation
        //@ fault:
        target = f [0]; // Special case. Select NOTHING.
        return; // and keep it that way!
        }
    for (i = 0; i < maxfighter; i ++)
        if (target == f [i])
            {
            break;
            }
    int z = 0;
    do
        {
        i ++;
        if (i >= maxfighter)
            {
            i = 0;
            }
        if (f [i] == this)
            {
            i ++;
            z ++;
            }
        if (i >= maxfighter)
            {
            i = 0;
            }
        }
    while ((!f [i]->active || distance (f [i]) > 11000) && z <= 1); //@  was > 400
    target = f [i];
    if (z > 1 && !ai)
        {
        target = NULL;
        }
    } //@ end AIObj::targetNext ()

void AIObj::targetPrevious (AIObj **f)
    {
    int i;
    ttf = 50 * timestep;
    if (target == NULL)
        {
        target = f [0];
        }
    for (i = 0; i < maxfighter; i ++)
        if (target == f [i])
            {
            break;
            }
    int z = 0;
    do
        {
        i --;
        if (i < 0)
            {
            i = maxfighter - 1;
            }
        if (f [i] == this)
            {
            i --;
            z ++;
            }
        if (i < 0)
            {
            i = maxfighter - 1;
            }
        }
    while ((!f [i]->active || distance (f [i]) > 11000) && z <= 1);
    target = f [i];
    if (z > 1 && !ai)
        {
        target = NULL;
        }
    } //@ end AIObj::targetPrevious ()





void DynamicObj::activate ()
    {
    active = true;
    draw = true;
    }

// check the objects Durability value for damage. Explode/sink if necessary. Start
// Mission-ending flags and timers if airfields are destroyed or nearly destroyed.
//
void DynamicObj::checkDurability ()
{
if ((id == CANNON1) || (id == CANNON2))
   { //@ Get here if the examined object is a bullet
   return; // Bullets don't need any special treatment.
   }
if (id == STATIC_AIRFIELD00)
   { //@ Get here if the examined object is alive and an airfield.
   if ((Durability < (maxDurability * 0.25)) && (active))
      { // Get here if the examined object is alive but so damaged it must die.
      //display ((char *)"checkDurability(): Detected heavily damaged airfield.", LOG_MOST);
      //
      //@ This logic should be enhanced so that any surviving RADAR antennas
      //@ on the same airfield are also destroyed and explode into a pile of
      //@ rubble. It will be necessary to to determine WHICH airfield has
      //@ is being destroyed based on the its XZ position and the current mission.
      //@
      if (Durability)
         {
         Durability = 0.0;
         }
      if (!explode)
         {
         //display ((char *)"DynamicObj::checkDurability(): explode attribute is FALSE.", LOG_MOST);
         explode = 1;
         }
      if (active)
         {
         active = false;
         }
      if ((!MissionEndingTimer) && (!MissionEndingTimer2))
         {
         display ((char *)"checkDurability(): Setting MissionEndingTimer to 13000.", LOG_MOST);
         MissionEndingTimer = 13000;
         }
      // After destroying that airfield, we should also destroy any surviving, associated
      // RADAR antenna. But in order to do that we must first determine WHICH airfield was
      // destroyed. We will do that by examining the XZ position within each possible mission:
      display ((char *)"DynamicObj::checkDurability: Destroyed an airfield.", LOG_MOST);
      sprintf (DebugBuf,"DynamicObj::Destroyed airfield XZ position = %f, %f.", tl->x, tl->z);
      display (DebugBuf, LOG_MOST);
      switch (CurrentMissionNumber)
      {
      case (MISSION_NETWORKBATTLE01):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE01.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[MissionObjectRadarBlue1]->Durability = 0.0;
            ThreeDObjects[MissionObjectRadarBlue1]->explode = 1;
            ThreeDObjects[MissionObjectRadarBlue1]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[MissionObjectRadarRed1]->Durability = 0.0;
            ThreeDObjects[MissionObjectRadarRed1]->explode = 1;
            ThreeDObjects[MissionObjectRadarRed1]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE02):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE02.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[MissionObjectRadarBlue1]->Durability = 0.0;
            ThreeDObjects[MissionObjectRadarBlue1]->explode = 1;
            ThreeDObjects[MissionObjectRadarBlue1]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[MissionObjectRadarRed1]->Durability = 0.0;
            ThreeDObjects[MissionObjectRadarRed1]->explode = 1;
            ThreeDObjects[MissionObjectRadarRed1]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE03):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE03.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[MissionObjectRadarBlue1]->Durability = 0.0;
            ThreeDObjects[MissionObjectRadarBlue1]->explode = 1;
            ThreeDObjects[MissionObjectRadarBlue1]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[MissionObjectRadarRed1]->Durability = 0.0;
            ThreeDObjects[MissionObjectRadarRed1]->explode = 1;
            ThreeDObjects[MissionObjectRadarRed1]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE04):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE04.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE05):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE05.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE06):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE06.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE07):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE07.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE08):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE08.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE09):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE09.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      case (MISSION_NETWORKBATTLE10):
         {
         display ((char *)"DynamicObj::checkDurability: Destroyed an airfield within MISSION_NETWORKBATTLE10.", LOG_MOST);
         if (tl->x == -304)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 28.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[26]->Durability = 0.0;
            ThreeDObjects[26]->explode = 1;
            ThreeDObjects[26]->active = 0;
            }
         if (tl->x == 207.5)
            {
            display ((char *)"DynamicObj::checkDurability: Destroyed airfield 29.", LOG_MOST);
            // Destroy associated RADAR antenna:
            ThreeDObjects[27]->Durability = 0.0;
            ThreeDObjects[27]->explode = 1;
            ThreeDObjects[27]->active = 0;
            }
         break;
         }
      default:
         {
         display ((char *)"DynamicObj::checkDurability: CurrentMissionNumber is Invalid.", LOG_MOST);
         }
      }
      return;
      }
   } //@ End "if (id == STATIC_AIRFIELD00)"
if (Durability <= 0 && active)
   { //@ Get here if the object under examination is alive but so damaged it must die.
   explode = 1;
   active = false;
   }
} //@ end DynamicObj::checkDurability

// check whether the object is exploding or sinking and deactivate if necessary
void DynamicObj::checkExplosion (Uint32 dt) //@ dt represents "delta time"
    {
    if (explode > 0)
        {
        if (explode == 1)
            {
            ttl = -1;
            if (
               id == STATIC_CONTAINER1 ||
               id == STATIC_RADAR1 ||
               id == STATIC_COMPLEX1 ||
               id == STATIC_DEPOT1 ||
               id == TANK1 ||
               id == STATIC_AIRFIELD00
               )
                {
                //@
                //@ Invoke "setExplosion() with 2 arguments:
                //@ 1 of 2: Diameter of flameball
                //@ 2 of 2: Time duration of flameball
                //@
                setExplosion (2.0, 100 * timestep);
                setBlackSmoke (14.0, 600 * timestep);
                }
            else if (id == STATIC_OILRIG1)
                {
                setExplosion (3.0, 40 * timestep);
                setBlackSmoke (5.5, 80 * timestep);
                }
            else
                { //@ Get here for other objects (like Bombs) that are exploding
                float zoom2 = zoom * 2;

                if (zoom2 > 2)
                    {
                    zoom2 = 2;
                    }
                setExplosion (zoom2, 35 * timestep);
                setBlackSmoke (1.0, 60 * timestep);
                }
            }
        if (id >= STATIC_GROUND || (id >= MOVING_GROUND && id <= MOVING_WATER))
            {
            if (explode >= 25 * timestep && ttl == -1)
                {
                setExplosion (zoom * 2, 35 * timestep);
                setBlackSmoke (1.0, 60 * timestep);
                ttl = -2;
                }
            if (explode >= 30 * timestep && ttl == -2)
                {
                setExplosion (zoom * 2, 35 * timestep);
                setBlackSmoke (1.0, 60 * timestep);
                ttl = -3;
                }
            }
        if (explode >= 35 * timestep)
            {
            deactivate ();
            ttl = -1;
            explode += dt;
            setBlackSmoke (18.0, 600 * timestep);
            if (id == STATIC_RADARREFLECTOR)
               {
               //@ Get here immediately after operator destroys one of the rotating RADAR antennas.
               //@ We need to determine which team has suffered loss of RADAR and diminish the
               //@ associated airfield's "Durability" attribute beneath 40% in order to force
               //@ and propogate failure of all RADAR-associated functions. We will determine
               //@ the team affiliation by looking at "tl->x", the "X" position on the map.
               if (tl->x > 0)
                  { //@ Get here when RedTeam RadarReflector is destroyed.
                  if (ThreeDObjects[MissionObjectHqRed]->Durability > (ThreeDObjects[MissionObjectHqRed]->maxDurability * 0.4))
                     {
                     ThreeDObjects[MissionObjectHqRed]->Durability = ThreeDObjects[MissionObjectHqRed]->maxDurability * 0.39;
                     RadarReflectorRedHasBeenDestroyedAtLeastOnce = true;
                     }
                  }
               else
                  { //@ Get here when BlueTeam RadarReflector is destroyed.
                  if (ThreeDObjects[MissionObjectHqBlue]->Durability > (ThreeDObjects[MissionObjectHqBlue]->maxDurability * 0.4))
                     {
                     ThreeDObjects[MissionObjectHqBlue]->Durability = ThreeDObjects[MissionObjectHqBlue]->maxDurability * 0.39;
                     RadarReflectorBlueHasBeenDestroyedAtLeastOnce = true;
                     }
                  }
               }
            if (((id != STATIC_AIRFIELD00) && (id != STATIC_RADARREFLECTOR) && (id >= STATIC_GROUND))|| ((id >= MOVING_GROUND) && (id <= MOVING_WATER)))
                {
                explode = 0;
                draw = true;
                id = STATIC_PASSIVE;
                Durability = 100000; //@ Prevent repetitive explosions
                o = &model_rubble1;  //@ Replace image with rubble
                zoom *= 0.7F;
                if (zoom > 1)
                    {
                    zoom = 1;
                    }
                //@
                //@ Make sure the height of the object diminishes to simulate it tumbling toward ground
                //@
                tl->y = l->getExactHeight (tl->x, tl->z) + zoom / 4;
                }
            }
        else
            {
            explode += dt;
            }
        } //@ end if (explode > 0)
    if (sink)
        {
        sink += dt;
        if (sink > 100 * timestep)
            {
            deactivate ();
            ttl = -1;
            }
        }
    } //@ end DynamicObj::checkExplosion (Uint32 dt)

// check for a looping, this is tricky :-)
bool DynamicObj::checkLooping ()
    {
    if (gamma > 270)
        {
        gamma = 540 - gamma;
        theta += 180;
        phi += 180;
        rectheta += 180;
        if (theta >= 360)
            {
            theta -= 360;
            }

        if (rectheta >= 360)
            {
            rectheta -= 360;
            }

        if (phi >= 360)
            {
            phi -= 360;
            }
        return true; //@ We looped past vertical.
        }
    else if (gamma < 90)
        {
        gamma = 180 - gamma;
        theta += 180;
        phi += 180;
        rectheta += 180;
        if (theta >= 360)
            {
            theta -= 360;
            }
        if (rectheta >= 360)
            {
            rectheta -= 360;
            }
        if (phi >= 360)
            {
            phi -= 360;
            }
        return true; //@ We looped past vertical
        }
    return false; //@ We have NOT looped thru vertical
    } // end DynamicObj::checkLooping ()


//
// check for collision between two mission objects. All attributes of one of the two objects
// can be directly referenced, and all of the attributes of the other object can be indirectly
// referenced through "d", with syntax like "d->id".
//
// Simplified model, each model is surrounded by a cube. This works pretty well, but we must
// use more than one model for complex models or scenes
//
void DynamicObj::collide (DynamicObj *d, Uint32 dt) // d must be the medium (MachineGunBullet, missile)
    {
    //@
    //@ object "d" represents the "target" of the impact, or the other object with
    //@ which we may have collided.
    //@
    if (immunity > 0 || d->immunity > 0)
        {
        return;    //@ Prevents shooting yourself!
        }
    if (explode > 0 || sink > 0)
        {
        return;
        }
    bool collide = false;
    if (    tl->x + o->cubex >= d->tl->x - d->o->cubex && tl->x - o->cubex <= d->tl->x + d->o->cubex &&
            tl->y + o->cubey >= d->tl->y - d->o->cubey && tl->y - o->cubey <= d->tl->y + d->o->cubey &&
            tl->z + o->cubez >= d->tl->z - d->o->cubez && tl->z - o->cubez <= d->tl->z + d->o->cubez)
        {
        collide = true;
        }
    if (collide)
        { //@ Get here whenever an object being tested for collision has collided with any other object.
        if (id == STATIC_BATTERY)
           { //@ Get here if the object struck an artillery battery
           if (d == (DynamicObj *) fplayer  )
              { //@ Get here if the object that collided with the Battery was the player
              display ((char*)"DynamicObj::collide() player collided with an artillery battery", LOG_MOST);
              fplayer->Durability -= 12;
              }
           }
        if (id == STATIC_BATTLESHIP)
           { //@ Get here if the object struck a battleship
           if (d == (DynamicObj *) fplayer  )
              { //@ Get here if the object that collided with the Battleship was the player
              display ((char*)"DynamicObj::collide() player collided with a Battleship", LOG_MOST);
              fplayer->Durability -= 12;
              }
           }
        if (id == STATIC_DESTROYER)
           { //@ Get here if the object struck a destroyer
           if (d == (DynamicObj *) fplayer  )
              { //@ Get here if the object that collided with the Destroyer was the player
              display ((char*)"DynamicObj::collide() player collided with a Destroyer", LOG_MOST);
              fplayer->Durability -= 12;
              }
           }
        if (id == STATIC_AIRFIELD00)
           { //@ Get here if the object has collided with airfield facilities
           if (d->id > FIGHTER1 && d->id < FIGHTER2)
              { //@ Get here if the airfield collision was caused by an aircraft
              if (
                 tl->x + 1 >= d->tl->x - 1 && tl->x - 1 <= d->tl->x + 1 &&
                 tl->y + 1 >= d->tl->y - 1 && tl->y - 1 <= d->tl->y + 1 &&
                 tl->z + 1 >= d->tl->z - 1 && tl->z - 1 <= d->tl->z + 1
                 )
                    { //@ Get here if the aircraft crashed into the radar building at the center of the airfield facilities
                    if (d == (DynamicObj *) fplayer)
                       { //@ Get here if the colliding aircraft was flown by the player.
                       fplayer->Durability -= 4.0F; //@ Damage player due to collision with radar building
                       }
                    }
              else
                    { //@ Get here if the aircraft missed all of the buildings and just penetrated the airfield area.
                    return; //@ Don't inflict any damage.
                    }
              }
           else if (d->id == BOMB01)
              { //@ Get here if a bomb struck an airfield.
              d->Durability -= 30000.0; //@ Hard-coded to match "impact" member of BOMB01
              DamageInNetQueue += 30000.0; //@ Hard-coded to match "impact" member of BOMB01
              display ((char*)"DynamicObj::collide() bomb hit. DamageInNetQueue += 30000.0", LOG_MOST);
              }
           else if (d->id == MISSILE_DF1)
              { //@ Get here if a rocket struck an airfield.
              d->Durability -= 8000; //@ Hard-coded to match "impact" member of MISSILE_DF1
              DamageInNetQueue += 8000.0; //@ Hard-coded to match "impact" member of MISSILE_DF1
              display ((char*)"DynamicObj::collide() missile hit. DamageInNetQueue += 8000.0", LOG_MOST);
              }
           } //@ End of collisions with airfield facilities
        if (this == (DynamicObj *) fplayer && d->id >= AIR && d->id < MOVING_GROUND)
            { // Get here if the player has collided with another aircraft
            Durability = -1.0F; // Damage the player
            d->Durability = -1.0F; // Damage the other aircraft with which we collided
            fplayer->target = NULL; //@ Ensure we NEVER target the aircraft with which we collided
            display ((char *)"DynamicObj::collide() reset player target to 0 due to collision with aircraft.", LOG_MOST);
            }
        if (id < STATIC_PASSIVE || (id >= STATIC_PASSIVE && d->id >= MISSILE1 && d->id <= MISSILE2))
            { //@ Get here under several impact circumstances, such as when a rocket strikes a battleship....
            Durability -= (float) d->impact; //@ Inflict damage according to whatever hit us.
            //@
            //@ Now, in the server-based, online, multi-user missions, it is also necessary to
            //@ Damage the object that hit us. This ensures its destruction and prevents it
            //@ hitting us over and over again and again. Note that special treatment causes
            //@ segmentation faults in offline missions, so we test to make sure this is an
            //@ online mission beforehand.
            //@
            if (
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE01 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE02 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE03 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE04 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE05 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE06 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE07 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE08 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE09 ||
               CurrentMissionNumber ==  MISSION_NETWORKBATTLE10 ||
               CurrentMissionNumber ==  MISSION_TUTORIAL3
               )
               { //@ Get here if this is an online, server-based, multi-user mission.
               d->Durability -= 500; //@ Damage the object that hit us. Prevent multiple explosions
               }
            DamageInNetQueue += (float)d->impact;
            //@sprintf (DebugBuf, "DynamicObj::collide() impact. DamageInNetQueue += d->impact or %f", d->impact);
            //@display (DebugBuf, LOG_MOST);
            }
        if (d->id == CANNON1)
           {
           Durability -= fplayer->statLethality;
           if ((difficulty > 3) && (myrandom(100) < 5))
              { //@ Get here for 5% of impacts. Simulate hitting something vital.
              Durability -= ((fplayer->statLethality) * 40);
              DamageInNetQueue += ((fplayer->statLethality) * 40);
              }
           }
        if (d->id == CANNON2)
           {
           Durability -= fplayer->statLethality;
           if ((difficulty > 3) && (myrandom(100) < 5))
              { //@ Get here for 5% of impacts. Simulate hitting something vital.
              Durability -= ((fplayer->statLethality) * 40);
              DamageInNetQueue += ((fplayer->statLethality) * 40);
              }
           }
        if (d->source->party == party)
           { // Somebody is attempting fratricide
           if (d->source == (DynamicObj *) fplayer)
              { // player is shooting his own team
              if (id == STATIC_AIRFIELD00)
                 { //@ Get here if the player is shooting at his own airfield
                 //sprintf (SystemMessageBufferA, "YOU ARE SHOOTING YOUR OWN AIRFIELD!");
                 //NewSystemMessageNeedsScrolling = true;
                 //fplayer->Durability -= 0.02;
                 }
              }
           }
        if ((d->id != BOMB01) && (d->id != MISSILE_DF1))
           { //@ Get here when two mission objects collide. Inflict & accumulate appropriate damage.
           // display ("DynamicObj::collide()1: Two mission objects collided.", LOG_MOST);
           // sprintf (DebugBuf, "DynamicObj::collide()2: d->id = %d", d->id);
           // display (DebugBuf, LOG_MOST);
           // sprintf (DebugBuf, "DynamicObj::collide()3: id = %d", id);
           // display (DebugBuf, LOG_MOST);
           if (id == STATIC_CARRIER00)
              {
              //@ display ("DynamicObj::collide()4: The aircraft collided with an aircraft carrier.", LOG_MOST);
              if (d->id == fplayer->id)
                 {
                 //@ display ("DynamicObj::collide()5: The aircraft type is the same as flown by the player.", LOG_MOST);
                 if (d->phi == fplayer->phi)
                    { // Get here if the player has collided with an aircraft carrier.
                    //@ display ("DynamicObj::collide()6: The aircraft phi is the same as flown by the player.", LOG_MOST);
                    PlayerCollidedWithAircraftCarrier = true;
                    }
                 }
              }
           if (!PlayerCollidedWithAircraftCarrier)
              {
              DamageInNetQueue += fplayer->statLethality; // Inflict damage from unfortunate collision
              }
           }
        if (d->source != NULL && active)   // only for missiles/cannons
            { //@ Get here if this object was "launched" from some "source" object like a bullet or missile.
            if (Durability <= 0)
                { //@ Get here after this object has already impacted or exploded.
                if (active && draw && !killed)
                   {
                   if (d->source->id >= FIGHTER1 && d->source->id <= FIGHTER2)
                       { //@ Get here if the source of this collision was launched from a fighter aircraft
                       killed = true;
                       DamageInNetQueue += 500000; //@ Compel peer to explode
                       display ((char*)"DynamicObj::collide() Fighter killed something. DamageInNetQueue += 500000.0", LOG_MOST);
                       if (id >= FIGHTER1 && id <= FIGHTER2)
                           { //@ Get here whenever the player shoots down another aircraft
                           Sentient = 0; //@ Make it clear this player should next appear as a bot.
                           d->source->fighterkills ++;
                           fplayer->target = NULL; //@ Ensure we are NOT targeting a destroyed aircraft.
                           //@
                           //@ Update appropriate global "RecentVictim" variables with data
                           //@ about the aircraft we just destroyed, so that it can be written
                           //@ into the OnlineScoreLog.LAC file by the "UpdateOnlineScoreLogFile()"
                           //@ function:
                           //@
                           RecentVictim = id;
                           RecentVictimAltitude = tl->y;
                           RecentVictimXPosition = tl->x;
                           RecentVictimZPosition = tl->z;
                           RecentVictimGamma = gamma;
                           RecentVictimPhi = phi;
                           RecentVictimTheta = theta;
                           RecentVictimVelocity = realspeed * 0.8; //@ Calibrated with a fudge factor after iterative experience
                           }
                       else if (id >= SHIP1 && id <= SHIP2)
                           {
                           d->source->shipkills ++;
                           }
                       else if ((id >= FLAK1 && id <= FLAK2) || (id >= TANK1 && id <= TANK2))
                           {
                           d->source->tankkills ++;
                           }
                       if (id == STATIC_DEPOT1)
                           { //@ Get here if the object struck one of the bunker buildings.
                           if (tl->x > 0)
                              { //@ Get here if we are in RedTeam territory
                              display ((char*)"DynamicObj::collide() RedTeam Bunker Destroyed.", LOG_MOST);
                              //@
                              //@ Damage RedTeam HQ airfield 1%
                              //@
                              ThreeDObjects[MissionObjectHqRed]->Durability -= 2400;
                              }
                       else
                              { //@ Get here if we are in BlueTeam territory
                              display ((char*)"DynamicObj::collide() BlueTeam Bunker Destroyed.", LOG_MOST);
                              //@
                              //@ Damage BlueTeam HQ airfield 1%
                              //@
                              ThreeDObjects[MissionObjectHqBlue]->Durability -= 2400;
                              }
                           }
                       }
                   }
                }
            }
       //@
       //@ Now, since an object has been damaged, check to see if we should make it burn and smoke:
       //@
       if (!PlayerCollidedWithAircraftCarrier)
           { //@ If this collision is not a landing on an aircraft carrier, burn and smoke is OK.
           int DamageTemp = (int)DamageInNetQueue;
           if (DamageTemp > 4000)
              {
              DamageTemp = 4000;
              }
           setExplosion (0.2, 20 * timestep * DamageTemp/500);
           setBlackSmoke (0.5, 30 * timestep * DamageTemp/20);
           }
        }
    } //@ end DynamicObj::collide (DynamicObj *d, Uint32 dt)


// check whether the object collides on the ground and alter gamma and y-translation
//@
//@ This function is called whenever a vehicle (player, bot, or network peer) touches
//@ the planetary surface (water, flat earth, or sloping earth). It must calculate and
//@ inflict any resulting damage upon the associated vehicle. If the vehicle belongs
//@ to the player, then appropriate sound effects can also be activated.
//@
void DynamicObj::crashGround (Uint32 dt)
    {
    static bool NoseWheelDamageInflicted; //@ A semaphore to ensure nose wheel damage is only inflicted on first pass
    static bool TireSqueakSounded; //@ A semaphore to ensure that wheel squeak is only sounded on first pass.
    static bool LandingDamageSounded; //@ A semaphore to ensure that landing damage is sounded only on first pass.
    static bool OceanCrashSounded; //@ A semaphore to ensure that ocean crash is sounded only on first pass.
    static bool BellyScrapeSounded; //@ A semaphore to ensure that bellyscrape is sounded only on first pass.
    static bool WheelRolloutSounded; //@ A semaphore to ensure that WheelRollout is sounded only on the first pass.
    if (id >= MOVING_GROUND)
        { //@ Get here if our vehicle is NOT an aircraft
        return;
        }
    float TerrainHeightHere = l->getExactHeight (tl->x, tl->z);
    float height = tl->y - TerrainHeightHere;
    if (id >= CANNON1 && id <= CANNON2)
        { //@ Get here if tracking bullets or chaff
        if (tl->y < TerrainHeightHere)
           {
           setExplosion (3.0, 30 * timestep); //@ Was 1.2
           deactivate ();
           }
        }
    if (height < zoom || (height < 4 && PlayerCollidedWithAircraftCarrier))
        { //@ Get here if the current object's altitude ever descends below terrain level.
        if (this == (DynamicObj *) fplayer)
           { //@ Get here if object is the player
           RearmRefuelRepair();
           tl->y -= (height - zoom); //@ Continuously raise high enough to eliminate drag and permit takeoff
           if (height < 4 && PlayerCollidedWithAircraftCarrier)
             {
             tl->y += 1.0;  // Raise player aircraft to height of carrier deck.
             }
           }
        else
           { //@ Get here if object is NOT the player
           if (Sentient > 3) //@ was 3
              { //@ Get here when a sentient player is on the ground. Keep him alive.
              tl->y -= (height - zoom*0.3); //@ Continuously raise height above ground, but not so high, so it looks better.
              if (NetPeerNotAssertingEngineThrust[MyMissionPlayerNumber - 1])
                 { // Get here when a networked, sentient player is on the ground asserting zero engine thrust.
                 OnTheGroundNotAssertingEngineThrust = true;
                 //sprintf (DebugBuf, "crashGround(): Aircraft of Player %d OnTheGroundNotAssertingEngineThrust.\n", MyMissionPlayerNumber);
                 //display (DebugBuf, LOG_MOST);
                 }
              else
                 {
                 OnTheGroundNotAssertingEngineThrust = false;
                 }
              }
           else
              { //@ Get here when a non-Sentient mission object crashes into the ground. Destroy it!
              //@
              //@ The following block of code is essential to prevention of segmentation faults under
              //@ certain, rare conditions. Among them: MISSION_FREEFLIGHTWW2 and MISSION_TUTORIAL
              //@ suffer segmentation faults whenever one of the player's bullets collides with the
              //@ ground unless this code is activated for them. It deactivates bots and certain
              //@ other objects prior to their destruction by explosion.
              //@
              if ((CurrentMissionNumber == MISSION_FREEFLIGHTWW2) || (CurrentMissionNumber == MISSION_TUTORIAL) || (this->id !=0))
                 { //@ Get here if crashing object is NOT the player.
                 sprintf (
                         DebugBuf,
                         "crashGround(): Bot #%d destroyed due to impact with ground. Type =%d.",
                         this->MyMissionPlayerNumber,
                         this->id
                         );
                 display (DebugBuf, LOG_MOST);
                 setExplosion (3.0, 30 * timestep);
                 deactivate();
                 float Xdistance;
                 float Zdistance;
                 float XZdistance;
                 Xdistance = (fabs)(fplayer->tl->x - tl->x);
                 Zdistance = (fabs)(fplayer->tl->z - tl->z);
                 XZdistance = (Xdistance + Zdistance) * 1.5; //@ Sum distances and scale nicely
                 if (XZdistance > 126)
                    {
                    XZdistance = 126;
                    }
                 sound->setVolume (SOUND_EXPLOSION1, (126 - (int)XZdistance));
                 sound->play (SOUND_EXPLOSION1, false);
                 } //@ end "Get here if crashing object is NOT the player."
              }
           }
        if (realspeed < StallSpeed * 0.5)
           { //@ Get here if current object is on the ground and way too slow to fly.
           //@ display ((char *)"crashGround(): realspeed less than half of StallSpeed.", LOG_MOST);
           if (gamma > 180)
              { //@ Get here if our climb angle is high
              //@ display ((char *)"crashGround(): Climb angle is high. Gradually lowering it.", LOG_MOST);
              gamma -= (.005 * timestep); //@ Gradually lower our nose toward horizontal
              }
           if (gamma < 180)
              {
              //@ display ((char *)"crashGround(): Climb angle has been set to flat 180.", LOG_MOST);
              gamma = 180;
              }
           if (OnTheGroundTimer > 3000)
              {
              //@ display ((char *)"crashGround() OnTheGroundTimer > 3000. Leveling the wings.", LOG_MOST);
              theta = 0; //@ Level the wings.
              }
           }
        else
           { //@ If we were on an aircraft carrier deck, we're about to get off....
           PlayerCollidedWithAircraftCarrier = false;
           }
        if (Durability > 0)
            {
            if (id >= MISSILE1 && id <= MISSILE2)
                {
                setExplosion (1.2, 30 * timestep);
                setBlackSmoke (1.2, 30 * timestep);
                }
            }
        float decfac = 200.0F; //@ Strength of ground collision damage
        if (realism && this == (DynamicObj *) fplayer && game == GAME_PLAY)
            { //@ Object is player during flight
            display ((char *)"crashGround(): Setting OnTheGround and disabling WindNoiseOn.", LOG_MOST);
            OnTheGround = true;
            WindNoiseOn = false; //@ Turn off WindNoise to signal logic that enables it in flight
            if (fplayer->realspeed < (fplayer->StallSpeed * 1.0))
               { //@ Get here if we've collided with the ground but speed is low enough for safe landing
               display ((char *)"crashGround() On the ground and slow enough for safe landing.", LOG_MOST);
               if (gamma < 174.0 && !NoseWheelDamageInflicted)
                  { //@ Nose low landing. Probable damage to nose wheel.
                  display ((char *)"crashGround() Nose low landing. Inflicting resulting damage.", LOG_MOST);
                  Durability -= ((fplayer->realspeed * decfac * dt / timestep) * 7); //@ inflict damage
                  NoseWheelDamageInflicted = true;
                  }
               float height2 = tl->y - l->getExactHeight (tl->x+1, tl->z);
               float height3 = tl->y - l->getExactHeight (tl->x-1, tl->z);
               float height4 = tl->y - l->getExactHeight (tl->x, tl->z+1);
               float height5 = tl->y - l->getExactHeight (tl->x, tl->z-1);
               float diff1 = (fabs)(height2 - height3);
               float diff2 = (fabs)(height3 - height4);
               float diff3 = (fabs)(height4 - height5);
               if (diff1 < 0.4 && diff2 < 0.4 && diff3 < 0.4)
                  { //@ Get here if we have landed on flat ground
                  display ((char *)"crashGround() Player has landed on flat ground.", LOG_MOST);
                  //@
                  //@ Check for ocean landing
                  //@
                  if (fabs(l->getExactHeight(tl->x, tl->z) + SeaLevel) < 0.1)
                     { //@ Get here when colliding with something over SeaLevel terrain
                     if (!OceanCrashSounded)
                        {
                        float TempTest1 = fabs(l->getExactHeight(tl->x, tl->z));
                        sprintf (DebugBuf, "crashGround(): Ocean Landing Impact. Altitude = %f,  SeaLevel = %f", TempTest1, SeaLevel);
                        display (DebugBuf, LOG_MOST);
                        sound->setVolume (SOUND_CRASHOCEAN00, 90);
                        sound->play (SOUND_CRASHOCEAN00, false);
                        Durability -= ((fplayer->realspeed * decfac * dt / timestep) * 15.0); //@ Glug glug...
                        if (fplayer->UndercarriageLevel)
                           { //@ Get here if landing gear is down while crashing in the ocean.
                           Durability -= ((fplayer->realspeed * decfac * dt / timestep) * 190.0); //@ Additional damage.
                           }
                        OceanCrashSounded = true;
                        LandedAtSafeSpeed = true;
                        }
                     // Stop player forward motion:
                     accx = 0;
                     accy = 0;
                     accz = 0;
                     fplayer->maxthrust *= 0.999;
                     //fplayer->thrust = 0.0;
                     fplayer->FuelLevel = 0.0;
                     fplayer->realspeed *= 0.99; //@ Slow down and stop
                     LandedAtSafeSpeed = true;
                     } //@ end "Get here when colliding with something over SeaLevel terrain".
                  else if (fplayer->UndercarriageLevel)
                     { //@ Get here if undercarriage is down for landing.
                     display ((char *)"crashGround() Undercarriage is down.", LOG_MOST);
                     if ((fabs(fplayer->theta)) < 5.0)
                        { //@ Landed at safe speed on runway with undercarriage safely down.
                        display ((char *)"crashGround() Landed at safe speed on flat ground with undercarriage down and wings level enough. No new landing damage.", LOG_MOST);
                        sprintf (DebugBuf, "crashGround(): Damage = %f", fplayer->Durability);
                        display (DebugBuf, LOG_MOST);
                        Durability -= 0; //@ No damage for normal, safe landing.
                        if (fplayer->thrust < 0.01)
                           {
                           //@ Get here if pilot has minimized throttle to stop. Slow way, Way, WAY down...
                           display ((char *)"crashGround(): Player has minimized throttle. Clearing SpeedHistoryArrayFlag and diminishing realspeed by 10 percent.", LOG_MOST);
                           ClearSpeedHistoryArrayFlag = true;
                           fplayer->realspeed *= 0.9;
                           if (fplayer->realspeed < 0.04)
                              { //@ Get here after realspeed gets slow enough to demand stopping on runway
                              fplayer->realspeed = 0;
                              }
                           fplayer->thrust *= 0.9999;
                           fplayer->recthrust *= 0.9999; //@ This doesn't seem to help stop us on the runway.
                           }
                        if (TrueAirSpeed < 50.00 && (
                                                    fplayer->id == BOMBER_B17       ||
                                                    fplayer->id == BOMBER_B24       ||
                                                    fplayer->id == BOMBER_JU87      ||
                                                    fplayer->id == BOMBER_G5M       ||
                                                    fplayer->id == BOMBER_B25       ||
                                                    fplayer->id == BOMBER_B26       ||
                                                    fplayer->id == BOMBER_B29       ||
                                                    fplayer->id == BOMBER_JU88      ||
                                                    fplayer->id == BOMBER_DORNIER   ||
                                                    fplayer->id == BOMBER_HE111     ||
                                                    fplayer->id == BOMBER_LANCASTER
                                                    )
                           )
                           { //@ Get here only if the player comepletes a reasonble "touch and go" landing in a bomber.
                           LandedAtSafeSpeed = true; //@ Set global static semaphore
                           UpdateOnlineScoreLogFileWithLandings();
                           //@ Now, if we've already logged this Takeoff, reset TakeoffLogged flag in preparation for next takeoff.
                           if (TakeoffLogged == true)
                              {
                              TakeoffLogged = false;
                              }
                           }
                        else if (TrueAirSpeed < 29)
                           { //@ Get here if we're in a fighter aircraft and have slowed below 29
                           display ((char *)"crashGround(): Player is in a fighter, on the ground, and has TrueAirSpeed below 29. Setting LandedAtSafeSpeed and resetting all speed metrics.", LOG_MOST);
                           LandedAtSafeSpeed = true; //@ Set global static semaphore
                           fplayer->InertiallyDampenedPlayerSpeed = 0;
                           fplayer->accx = 0;
                           fplayer->accy = 0;
                           fplayer->accz = 0;
                           UpdateOnlineScoreLogFileWithLandings();
                           //@ Now, if we've already logged this Takeoff, reset TakeoffLogged flag in preparation for next takeoff.
                           if (TakeoffLogged == true)
                              {
                              TakeoffLogged = false;
                              }
                           }
                        if (!TireSqueakSounded)
                           {
                           sound->setVolume (SOUND_TIRESQUEAK1, 90);
                           sound->play (SOUND_TIRESQUEAK1, false);
                           TireSqueakSounded = true;
                           display ((char *)"crashGround(): TireSqueakSounded.", LOG_MOST);
                           }
                        }
                     if ((fabs(fplayer->theta)) > 10.0 && (fplayer->realspeed > 0.03 && !LandedAtSafeSpeed))
                        { //@ Get here if the player's aircraft is trying to land upside down or on its side
                        Durability =- 15;
                        fplayer->theta = 0;
                        sound->setVolume (SOUND_BELLYSCRAPE00, 90);
                        sound->play (SOUND_BELLYSCRAPE00, false);
                        display ((char *)"crashGround(): BellyScrape Sounded due to sideways landing attempt.", LOG_MOST);
                        }
                     else
                        { //@ Landed at safe speed, undercarriage down, NOT upside-down
                        if (!WheelRolloutSounded)
                           {
                           sound->setVolume (SOUND_WHEELROLLOUT00, 90);
                           sound->play (SOUND_WHEELROLLOUT00, false);
                           WheelRolloutSounded = true;
                           display ((char *)"crashGround(): WheelRollout Sounded.", LOG_MOST);
                           }
                        }
                     //@
                     //@ Preload entire SpeedHistoryArray[] when the user tries to take off again, in order
                     //@ to improve takeoff acceleration. Detect this situation by watching for throttle
                     //@ greater than 90%:
                     //@
                     if (fplayer->thrust > 1.0)
                        { //@ Get here whenever the user is still on the ground after landing and asserts high throttle for takeoff
                        unsigned char HistoryArrayPointer;
                        //@ Fill every entry of SpeedHistoryArray[] with 60% of StallSpeed to help takeoff acceleration
                        for (HistoryArrayPointer=0; HistoryArrayPointer<=9; HistoryArrayPointer++)
                           {
                           SpeedHistoryArray[HistoryArrayPointer] = (fplayer->StallSpeed) * 0.6; //@ Was 0.7
                           }
                        }
                     }
                  else
                     { //@ Get here if pilot hasn't lowered landing gear
                     if (!BellyScrapeSounded)
                        {
                        sound->setVolume (SOUND_BELLYSCRAPE00, 90);
                        sound->play (SOUND_BELLYSCRAPE00, false);
                        BellyScrapeSounded = true;
                        display ((char *)"crashGround(): BellyScrape Sounded due to gear-up landing attempt.", LOG_MOST);
                        }
                     if (!GearUpDamageAlreadyInflicted)
                        {//@ Get here if we are still skidding with enough speed to inflict damage
                        Durability -= fplayer->realspeed * decfac * dt * 28.0 / timestep;; //@ inflict a single full measure of damage
                        GearUpDamageAlreadyInflicted = true; //@ Set semaphore
                        display ((char *)"crashGround(): inflicting crash damage due to gear-up landing attempt.", LOG_MOST);
                        }
                     if (fplayer->gamma > 0)
                        { //@ Collapsed nose gear. Skew level setting a bit...
                        fplayer->gamma -= 2.0;
                        display ((char *)"crashGround(): dropping gamma due to gear-up landing attempt.", LOG_MOST);
                        LandedAtSafeSpeed = true;
                        accx = 0;
                        accy = 0;
                        accz = 0;
                        fplayer->realspeed *= 0.99; //@ Slow down and stop
                        }
                     //@ This would be a good place to play a terrible skid sound effect
                     }
                  } //@ end "Get here if we have landed on flat ground".
               else
                  { //@ Get here if we have landed on NON flat ground
                  //@
                  //@ Inflict damage proportional to speed
                  //@
                  display ((char *)"crashGround(): Landed on non-flat ground.", LOG_MOST);
                  Durability -= fplayer->realspeed * decfac * dt / timestep;
                  if (!LandingDamageSounded)
                     {
                     sound->setVolume (SOUND_DAMAGE00, 90);
                     sound->play (SOUND_DAMAGE00, false);
                     LandingDamageSounded = true;
                     display ((char *)"crashGround(): LandingDamage Sounded due to non-flat ground.", LOG_MOST);
                     }
                  } //@ end "Get here if we have landed on NON flat ground".
               }
            else
               { //@ Get here if our speed is too high for safe landing.
               //@
               //@ The following conditional test is an ugly hack and it really shouldn't
               //@ be necessary to test "LandedAtSafeSpeed" before inflicting crash damage,
               //@ but due to some logic that is incomprehensible to me as I write this,
               //@ fplayer->realspeed increases rapidly while idling on the runway if my
               //@ landing gear are not deployed. Eventually it builds up to unsafe speed
               //@ and triggers damage unless I use this "LandedAtSafeSpeed" hack to
               //@ bypass that effect. I really should figure out why fplayer->realspeed
               //@ increases while idling on the runway with no landing gear and fix this
               //@ problem accordingly...
               //@
               if (!LandedAtSafeSpeed)
                  { //@ Ugly hack: Don't inflict damage if our original landing speed was safe.
                  display ((char *)"crashGround(): NOT LandedAtSafeSpeed.", LOG_MOST);
                  Durability -= fplayer->realspeed * decfac * dt / timestep;
                  if (!LandingDamageSounded)
                     {
                     sound->setVolume (SOUND_DAMAGE00, 90);
                     sound->play (SOUND_DAMAGE00, false);
                     LandingDamageSounded = true;
                     display ((char *)"crashGround(): LandingDamageSounded due to excessive landing speed.", LOG_MOST);
                     }
                  }
               if (Durability < 0.5)
                  { //@ Get here if we crashed and got killed.
                  setExplosion (0.2, 25 * timestep);
                  setBlackSmoke (0.5, 25 * timestep);
                  UpdateOnlineScoreLogFileWithCrashes(); //@ Log the crash.
                  }
               }
            }
        else
            { //@ Get here if object is a bot (or a network peer) (not the player).
            //@
            //@ Test object's realspeed. If it is still moving fast, inflict damage. If
            //@ it has slowed to near stopping, stop inflicting damage so it doesn't
            //@ just look like a fireball....
            //@
            if (id == BOMB01)
               { //@ Make sure bombs accrue collision damage when they hit the ground regardless of speed.
               Durability -= decfac * dt / timestep;
               }
            if (realspeed > 0.33)
               { //@ Get here if object is still moving fast enough to accrue damage.
               if (id != BOMB01)
                  { //@ accrue collision damage for any other object that hits ground at high speed:
                  Durability -= decfac * dt / timestep;
                  }
                  if (Durability < 0 && (id >= FIGHTER1 && id <= FIGHTER2))
                   {
                   setExplosion (0.2, 25 * timestep);
                   setBlackSmoke (0.5, 25 * timestep);
                   active = false;
                   }
               }
            }
        }
    else
       { //@ Get here if object is NOT on the ground.
       if (this == (DynamicObj *) fplayer && ((height > zoom + 1.0)))
          { //@ Get here if player is in flight. Reset appropriate semaphores:
          OnTheGround = false;
          PlayerCollidedWithAircraftCarrier = false; //@ Another ugly hack semaphore.
          OnTheGroundNotAssertingEngineThrust = false;
          if (LandedAtSafeSpeed)
             { //@ Get here if we have landed and then taken off.
             //@ Log this landing in OnlineScoreLog
             UpdateOnlineScoreLogFileWithTakeoffs();
             //@ This is a good place to reset any variables that
             //@ were used during the previous landing sequence.
             LandedAtSafeSpeed = false; //@ Reset ugly hack semaphore.
             Me163LandingTimer = 90000; //@ Reset high enough to slow next landing service too...
             LandingTimer = 0;
             }
          //@ Reset LandingLogged semaphore to help "UpdateOnlineScoreLogFileWithLandings()"
          LandingLogged = false; //@ Prevent unwanted looping in log updates.
          GearUpDamageAlreadyInflicted = false;
          NoseWheelDamageInflicted = false;
          TireSqueakSounded = false;
          LandingDamageSounded = false;
          OceanCrashSounded = false;
          BellyScrapeSounded = false;
          WheelRolloutSounded = false;
          }
       }
    } //@ end DynamicObj::crashGround (Uint32 dt)


void DynamicObj::deactivate ()
    {
    active = false;
    draw = false;
    }

void DynamicObj::dinit ()
    {
    rot->a = 90;
    phi = 0;
    theta = 0;
    gamma = 180;
    rectheta = 0;
    tl->z = 0;
    tl->x = 0;
    forcex = 0;
    forcez = 0;
    forcey = 0;
    maxthrust = 0.3;
    braking = 0;
    manoeverability = 0.5;
    thrust = maxthrust;
    recthrust = thrust;
    recheight = 5.0;
    ttl = -1;
    Durability = 0.01F;
    maxDurability = 0.01F;
    immunity = 0;
    recgamma = 180;
    id = CANNON1;
    impact = 7;
    source = NULL;
    points = 0;
    party = 0;
    elevatoreffect = 0;
    ruddereffect = 0;
    rolleffect = 0;
    maxgamma = 70;
    maxtheta = 90;
    gamma = 180;
    theta = 0;
    explode = 0;
    sink = 0;
    RollRate = 1.0;
    fighterkills = 0;
    shipkills = 0;
    tankkills = 0;
    otherkills = 0;
    killed = false;
    realism = physics;
    accx = accy = accz = 0;
    DragEffect=1.0;
    } //@ end DynamicObj::dinit()

float DynamicObj::distance (DynamicObj *target)
    {
    float dx = target->tl->x - tl->x;
    float dz = target->tl->z - tl->z;
    float dy = target->tl->y - tl->y;
    return sqrt (dx * dx + dz * dz + dy * dy);
    }

float DynamicObj::distanceXZ (DynamicObj *target)
    {
    float dx = target->tl->x - tl->x;
    float dz = target->tl->z - tl->z;
    float answer = sqrt (dx * dx + dz * dz);
    return answer;
    }

DynamicObj::DynamicObj ()
    {
    dinit ();
    }

DynamicObj::DynamicObj (Space *space2, CModel *o2, float zoom2)
    {
    this->space = space2;
    o = o2;
    zoom = zoom2;
    dinit ();
    space->addObject (this);
    }

// return heading difference towards enemy
int DynamicObj::getAngle (DynamicObj *o)
    {
    float dx2 = o->tl->x - tl->x, dz2 = o->tl->z - tl->z;
    int a, w = (int) phi;
    if (dz2 > -0.0001 && dz2 < 0.0001)
        {
        dz2 = 0.0001;
        }
    a = (int) (atan (dx2 / dz2) * 180 / PI);
    if (dz2 > 0)
        {
        if (dx2 > 0)
            {
            a -= 180;
            }
        else
            {
            a += 180;
            }
        }
    int aw = a - w;

    if (aw < -180)
        {
        aw += 360;
        }
    if (aw > 180)
        {
        aw -= 360;
        }
    return aw;
    }

// return elevation difference towards enemy
int DynamicObj::getAngleH (DynamicObj *o)
    {
    float disttarget = distance (o);
    return (int) (atan ((o->tl->y - tl->y) / disttarget) * 180 / PI - (gamma - 180));
    }

//@
//@ DynamicObj::move (Uint32 dt)
//@
//@ Discrete movement, called about timestep times per second,
//@ timer-dependant, currently without extra thread (GLUT)!
//@
//@ ("dt" represents the passing of time in milliseconds, and
//@ it is used as a component of time-dependent calculations
//@ such as computing speed from changes in position over time.
void DynamicObj::move (Uint32 dt)
    {
    float DegreesToRadiansFactor = 0.01745333;
    float SpeedHistoryAccumulator = 0;
    unsigned char HistoryArrayPointer;
    if (dt <= 0)
        {
        return;
        }
    if (OnTheGround)
       {
       CalculateTrueAirspeed();
       }
    if (OnTheGroundNotAssertingEngineThrust)
       { // Get here if this is a sentient networked aircraft, on the ground, engines NOT asserting thrust
       if (OneSecondTimer%10 == 0)
          { // Get here 10% of the time (Not necessary to test crashground very frequently)
          crashGround (dt); // update ground collision status to confirm this aircraft is STILL on the ground.
          }
       return; // Don't let this aircraft jitter or move.
       }
    //@
    //@ Now, if we've ever used map mode, then our "view"
    //@ distance setting has been optimized for that mode, which
    //@ will de-optimize it for general-purpose use. This is a
    //@ handy place to reset "view" to its "ConfiguredViewDistance"
    //@ if we've been finished with map mode for at least
    //@ a couple of seconds. Let's check that timer....
    //@
    if (ViewResetTimer >0)
       { //@ Get here if we've recently used Bombsight mode
       ViewResetTimer += dt; //@ In that case age the timer.
       if (ViewResetTimer > 2000)
          { //@ Get here if it's time to reset our view distance
          view = ConfiguredViewDistance; //@ Restore "view"
          ViewResetTimer = 0;
          }
       }
    if (realspeed <= 0)
        {
        realspeed = 1.0F;
        }
    float brakepower = 1.0F;
    float timefac = (float) dt / (float) timestep;
    checkExplosion (dt); // check if this object is exploding
    if (sink > 0)   // only ships (they will not explode)
        {
        tl->y -= 0.02 * timefac; // sink down
        gamma = recgamma = 180.0 + 0.5 * (float) sink / timestep; // change angle when sinking
        return; // and exit move()
        }
    if (!active && !draw)
        {
        return;    // exit if not active
        }
    if (id == BOMB01)
       { //@ Get here whenever a bomb is in flight.
       //@
       //@ Experience calibrating the Norden Bombsight has revealed that it is desriable
       //@ to make bombs fall a little faster in order to keep their impact points
       //@ from extending beyond the visible limits of our map mode. However, doing
       //@ this is difficult due to the limited resolution of our single-precision
       //@ floating-point math. We found it helpful to balance undercorrection
       //@ versus overcorrection by making corrections only in only about 5% to 10% of
       //@ the cycles through this logic. This is tracked by two new local variables
       //@ named "Cycle" and "CycleLimit". "Cycle" is incremented every time we enter
       //@ this logic. When it reaches "CycleLimit", we accelerate bomb descent
       //@ just a tiny bit. Although the value of "CycleLimit" is nominally set around
       //@ "14", with experience, we learned to adjust it up or down according to
       //@ the player's altitude as indicated by "tl-y" in order to better match
       //@ predictions from our Norden bombsight logic.
       //@
       unsigned char CycleLimit = 11; //@ 11 is a good default limit when DisplayedAirSpeed is between 210 and 240MPH.
       if (tl->y < 410) // 17,000 feet
          {
          CycleLimit = 7; //@ Accelerate bomb fall rate substantially.
          }
       else if (337.0) //@ 14,000 feet
          { //@ Get here if our speed is low. We need to retard bomb flight path by an additional 1/4 runway length.
          CycleLimit = 10; //@ 10 falls well at 195MPH
          }
       else if (265.0) //@ 11,000 feet
          {
          CycleLimit = 15; //@ 15 falls well at 225MPH
          }
       else if (193.0) //@ 8,000 feet
          {
          CycleLimit = 19; //@ 19 falls well at 245MPH
          }
       else if (120.0) //@ 5,000 feet
          {
          CycleLimit = 30; //@ 30 falls well at 260MPH
          }
       else if (83.0) //@ 2,000 feet
          {
          CycleLimit = 48;  //@ 48 falls well at 285MPH
          }
       else if (41.5) //@ 1,000 feet
          {
          CycleLimit = 130; //@ Don't accelerate descent rate very much
          }
       static unsigned char Cycle = 0;
       Cycle++;
       if (Cycle == CycleLimit)
          {
          tl->y -= dt/10; //@ Immediately drop bomb altitude by a few units.
          Cycle = 0;
          }
       recgamma -= dt/12; //@ angle of descent gets steeper and steeper
       gamma -= dt/12;
       if (recgamma < 108)
          {
          recgamma = 108;
          }
       if (gamma < 108)
          {
          gamma = 108;
          }
       }
    if (id >= STATIC_PASSIVE)   // only buildings, static objects
        {
        // set the correct angles to diplay
        rot->setAngles ((short) (90 + gamma - 180), (short) theta + 180, (short) -phi);
        checkDurability ();
        return; // and exit this function
        }
    if (id == FLARE1)   // only flares
        {
        tl->y -= 0.04 * timefac; // fall down (gravity, constant)
        zoom = 0.12F + 0.03F * sin ((float) ttl / (float) timestep / 15); // blink (high frequency)
        phi = camphi; // angles to viewer (player)
        theta = 0;
        gamma = camgamma;
        }
    if (id == CHAFF1)   // only chaff
        {
        tl->y -= 0.04 * timefac; // fall down (gravity, constant)
        zoom = 0.12F + 0.01F * (80 * timestep - ttl) / timestep; // spread out
        phi = camphi; // angles to viewer (player)
        theta = 0;
        gamma = camgamma;
        }

    (void) checkLooping ();
    // The core of directional alterations and force calculations:
    int vz = 1;
    if (gamma < 90 || gamma > 270)
        {
        vz = -1;
        }
    //@ Unless this is a bomb or missile, change heading and elevation due to ailerons and rudder
    if (maxthrust + thrust <= -0.00001 || maxthrust + thrust >= 0.00001)
        { //@ Get here whenever thrust is nonzero.
        //@ Determine the effect of elevator and rudder upon compass direction (phi) and climb attitude (gamma)
        if ((id != BOMB01) && (id != MISSILE_DF1))
           { //@ Get here if this is NOT a bomb or missile.
           phi += vz * SIN(theta) * elevatoreffect * manoeverability * (3.33 + 15.0 * realspeed) * timefac;
           gamma += COS(theta) * elevatoreffect * manoeverability * (3.33 + 15.0 * realspeed) * timefac;
           phi += -vz * COS(theta) * ruddereffect * manoeverability * (0.66 + 3.0 * realspeed) * timefac;
           gamma += SIN(theta) * ruddereffect * manoeverability * (0.66 + 3.0 * realspeed) * timefac;
           // change roll due to roll ;-)
           if (rolleffect)
               {
               theta += rolleffect * (RollRate * (1.0 + realspeed)) * timefac * 5.0F;
               rectheta = theta;
               }
           }
        }
    if (phi < 0)
        {
        phi += 360.0;    // validate heading
        }
    else if (phi >= 360.0)
        {
        phi -= 360.0;
        }
    if (theta < -180 && rectheta < -180)
        {
        rectheta += 360;
        theta += 360;
        }
    else if (theta >= 180 && rectheta >= 180)
        {
        rectheta -= 360;
        theta -= 360;
        }
    if ((recthrust > maxthrust) && (gamma > 180.0) && (difficulty < 3))
        { // Prevent recthrust exceeding maxthrust unless descending
        recthrust = maxthrust;
        }
    //
    // Now adjust thrust upward if the requested value is higher
    // than the actual value, and downward if the requested value
    // is lower than the actual value. The size of the adjustment
    // is inversely proportional to our inertia, so it takes longer
    // for heavier aircraft to accumulate or dissipate thrust than
    // for less massive aircraft.
    //
    float throttlechange;
    if ((difficulty > 3) && (id > FIGHTER1))
       { //@ Don't ignore inertia if configured for higher realism
       throttlechange = maxthrust / (100 * inertia) * timefac;
       }
    else
       { //@ Otherwise we just ignore inertia
       throttlechange = maxthrust / 100 * timefac;
       }
    if (throttlechange < (maxthrust / 100))
       {
       if (OnTheGround)
          { //@ Get here if we need a bigger throttlechange to start rolling after landing
          throttlechange = maxthrust / 100;
          }
       }
    if (recthrust > thrust + throttlechange)   //@ alter throttle effect
        { //@ Advance the throttle
        thrust += (throttlechange);
        }
    else if (recthrust < thrust - throttlechange )
        { //@ Diminish the throttle
        thrust -= (throttlechange);
        }
    //@
    //@ Now test to see if we are dealing with a human operator serving
    //@ as our opponent in Head-to-Head mode. If so, we load thrust
    //@ directly from InPacket. I am not sure this made any difference
    //@ at all. It's difficult to determine, since the symptom I am
    //@ trying to overcome is "network peer jitter", which can only
    //@ be measured by eyeball observation in a peer-to-peer session.
    //@ But I don't think it helped. If I ever find a better solution,
    //@ I should delete this block of code:
    if (NetworkOpponent && (MissionNumber == MISSION_HEADTOHEAD00))
       { //@ Get here if we are working on a human, network opponent.
       //@display ((char*)"AIObj::aiAction() Tracepoint 150120a", LOG_MOST);
       //@ Update the appropriate bot data from InPacket.
       ThreeDObjects[MissionHeadToHead00State]->realspeed = InPacket.UdpObjSpeed;
       ThreeDObjects[MissionHeadToHead00State]->thrust = InPacket.UdpObjThrust;
       ThreeDObjects[MissionHeadToHead00State]->recthrust = InPacket.UdpObjThrust;
       }
    // PHYSICS (simplified model)
    CVector3 vaxis, uaxis, utemp, utemp2, utemp3;
    float gammaup, phiup, thetaup, RealSpeedTemp2;
    bool stop;
    float gravityforce;
    if (id <= CANNON2)
        {  //@ Get here if we are tracking a bullet in flight
        tl->x += forcex * timefac; // add our vector to the translation
        tl->z += forcez * timefac;
        tl->y += forcey * timefac;
        goto cannondone; // jump down to decrease ttl and test collision
        }
    //@ axis pointing through the fighter's nose
    vaxis.set (COS(gamma) * SIN(phi), SIN(gamma), COS(gamma) * COS(phi));
    if (realism)
        {
        //@ axis pointing upwards through the cockpit
        gammaup = gamma + 90;
        thetaup = -theta;
        phiup = phi;
        uaxis.set (COS(gammaup) * SIN(phiup), SIN(gammaup), COS(gammaup) * COS(phiup)); // upward axis (theta = 0)
        //@ now rotate around vaxis using theta
        utemp.take (&uaxis);
        utemp.mul (COS(thetaup));
        utemp2.take (&vaxis);
        utemp2.mul ((1 - COS(thetaup)) * uaxis.dotproduct (&vaxis));
        utemp3.take (&uaxis);
        utemp3.crossproduct (&vaxis);
        utemp3.mul (SIN(thetaup));
        utemp.add (&utemp2);
        utemp.add (&utemp3);
        uaxis.take (&utemp);
        //@ add drag force
        braking = (fabs (ruddereffect * 20.0) + fabs (elevatoreffect * 35.0) + fabs (rolleffect * 18.0) + fplayer->DragEffect)/200;
        brakepower = pow (0.93 - braking, timefac);
        //@
        //@ At this point in the code that follows,
        //@ accy represents deltaY (change in altitude, where + is up)
        //@ accz represents deltaZ (change in EastWest direction, + E)
        //@ accx represents deltaX (change in NorthSouth direction, + = N)
        //@ When any of these three is not changing, the corresponding
        //@ variable goes to zero.
        //@
        accx *= brakepower;
        accy *= brakepower;
        accz *= brakepower;

        //@
        //@ Scale our XYZ terrain position to better match flight math
        //@
        //@
        float TerrainScaler = 0.0;
        float ThrottleThrust = thrust;
        if (Realm != 1)
        {
        TerrainScaler = fplayer-> InertiallyDampenedPlayerSpeed / fplayer->DiveSpeedStructuralLimit;
        TerrainScaler += sin (gamma /57.3);
        }
        //
        // Now derive"ThrottleThrust" from "thrust". Experience has shown that if
        // ThrottleReference is at or near idle, we need to decrease "ThrottleThrust"
        // SUBSTANTIALLY. Accordingly, we make special provision for this situation.
        //
        if (ThrottleReference > -2000)
           { // ThrottleReference is at or near idle. Help aircraft slow down.
           if (gamma > 220)
              { // Nose is pointed very high. Player probably wants to slow down quickly
              ThrottleThrust = thrust * 0.20; // Diminish ThrottleThrust WAY WAY down.
              TrimSpeedHistoryArrayFlag = true;
              }
           else
              { // Nose is NOT pointed very high. Don't diminish ThrottleThrust as much.
              ThrottleThrust = thrust * 0.40; // Diminish ThrottleThrust.
              }
           }
        else
           { // Engine is delivering power for at least some kind of travel.
           ThrottleThrust = thrust * 0.75; // Derive ThrottleThrust from thrust normally.
           }
        if(OnTheGround)
           {
           TerrainScaler = 0.0;
           }

        //@ add throttle force
        accz += (ThrottleThrust + TerrainScaler) * vaxis.z * 0.3 * timefac; //@ was 0.3
        accx += (ThrottleThrust + TerrainScaler) * vaxis.x * 0.3 * timefac; //@ was 0.3
        accy -= (ThrottleThrust + TerrainScaler) * vaxis.y * 0.1 * timefac; //@ was 0.1
        //@ add elevation force
        accz += (ThrottleThrust + TerrainScaler) * uaxis.z * 0.067 * timefac;
        accx += (ThrottleThrust + TerrainScaler) * uaxis.x * 0.067 * timefac;
        accy -= (ThrottleThrust + TerrainScaler) * uaxis.y * 0.067 * timefac * cos((fplayer->theta) * DegreesToRadiansFactor);

        //@ add constant acceleration of gravity:
        accy -= 0.015 * timefac;
        //@ factor the aircraft's weight into altitude effect:
        accy -= fplayer->deadweight * timefac;
        //@
        //@ At this point, I still need to adjust accy to raise or diminish my altitude as a result of
        //@ my aircraft's kinetic momentum and gamma.
        //@
        if (this == (DynamicObj *) fplayer)
           { //@ Player aircraft falls at our standard rate according to this formula:
           accy += sin((gamma - 180)* DegreesToRadiansFactor) * ((fplayer->InertiallyDampenedPlayerSpeed)/ 0.8 );
           }
        else if (id == BOMB01)
           { //@ Get here if the object being analyzed is a bomb.
           //@ In this case, accelerate the rate of falling to match expectations of our Norden Bombsight:
           accy += sin((gamma - 180)* DegreesToRadiansFactor) * (BombReleaseVelocity);
           tl->y += accy/3.0; //@ This approximately doubles the rate of bomb fall.
           }
        else
           { //@ Player aircraft falls at our standard rate according to this formula:
           accy += sin(((gamma - 180)* DegreesToRadiansFactor) * (realspeed / 0.8) );
           }
        //@
        //@ Last divisor was set at 0.8 for a long time, and zoom-climb tweaks are most accurate at that setting.
        //@ However, a lower setting, like 0.4, makes visual appearance much more exciting when diving toward ground
        //@ since the ground seems to "rush up" at the pilot faster. Perhaps someday I should diminish this value down
        //@ to 0.4 or thereabouts, for more exciting visuals, and then recalibrate zoom climb performance to compensate.
        //@

        //@
        //@ Here, I should add momentum in x and z dimensions as a component of realspeed. Note that the player's aircraft is
        //@ handled differently from other moving objects:
        if (this == (DynamicObj *) fplayer)
           {//@ Get here if this is the player's aircraft
           accx -= sin(fplayer->phi * DegreesToRadiansFactor) * ((fplayer->realspeed));
           accz -= cos(fplayer->phi * DegreesToRadiansFactor) * ((fplayer->realspeed));
           }
        else
           {//@ Get here if this is NOT the player's aircraft.
           accx -= sin(phi * DegreesToRadiansFactor) * ((realspeed));
           accz -= cos(phi * DegreesToRadiansFactor) * ((realspeed));
           }
        float stepfac = 0.24;

//interpolate

        timeBetweenInterpolation = interpolationClock - interpolationTimeA;
        interpolationTimeB = interpolationClock + timeBetweenInterpolation;
        interpolationTimeA = interpolationClock; //time A happens before B
        shouldInterpolate = true;

        tlPrevious->x = tlNext->x;
        tlPrevious->y = tlNext->y;
        tlPrevious->z = tlNext->z;

        tl->x += accx * timefac * stepfac;
        tl->z += accz * timefac * stepfac;
        tl->y += accy * timefac * stepfac;

        tlNext->x = tl->x;
        tlNext->y = tl->y;
        tlNext->z = tl->z;

        float scalef = 1.1;
        forcex = accx * stepfac * scalef;
        forcey = accy * stepfac * scalef;
        forcez = accz * stepfac * scalef;
        //@ Increase the effect of gravity:
        gravityforce = sqrt (realspeed) * vaxis.y * 1.10 * timefac; //@ was 1.1
        forcez += gravityforce * vaxis.z;
        forcex += gravityforce * vaxis.x;
        forcey += gravityforce * vaxis.y;
        //@
        //@ At this point, vaxis.y is 0.0 when flying level. It is
        //@ -1.0 when flying straight up, and it is +1.0 when diving
        //@ straight down. At the bottom of a loop, it approaches
        //@ +1.0 smoothly, then diminishes back toward zero
        //@ smoothly as we pull up out of the depth of the loop.
        //@ The opposite is true at the crest of the loop.
        //@
        //@ Also at this point, gravityforce is 0.0 when flying
        //@ level. It increases as the nose points downward, maxing
        //@ out around 0.6 when going straight down. Conversely,
        //@ gravityforce goes negative as the nose points up, but
        //@ it never goes as far in the negative direction. When
        //@ flying straight up, gravityforce is about 0.25. It
        //@ is interesting to note that at the top of a loop, the
        //@ value of gravityforce jumps around erratically,
        //@ sometimes changing by 400% within milliseconds.
        //@
        forcey -= gravityforce * vaxis.y * 2.2;
        }
    stop = false;
    if (id >= TANK1 && id <= TANK2)   // tanks cannot climb steep faces
        {
        float newy = l->getExactHeight (tl->x + forcex, tl->z + forcez) + zoom / 2;

        if (fabs (newy - tl->y) > 0.05)
            {
            stop = true;
            }
        else if (fabs (newy - tl->y) > 2)
            {
            stop = false;
            }
        }
    //
    //  InertiaEffects
    //
    //@ This code block will enhance the basic, legacy flight model mathematics
    //@ with more advanced calculations, including inertial effects for
    //@ supported aircraft. It populates a ten-element array named "SpeedHistoryArray[]"
    //@ with a history of ten prior measurements of the player's "realspeed", which
    //@ are then averaged and mixed back into the current calculation of "realspeed"
    //@ so that our speed is affected by history according to our aircraft's "inertia"
    //@ setting.
    //@
    //@ Update some timers:
    //@
    InertiaTimer += DeltaTime;
    //@ Now InertiaTimer contains the number of milliseconds since we last finished calculating
    //@ Inertial Effects. Our inertia calculations will always proceed in one of ten phases
    //@ as identifed by a new local variable named "InertiaPhase", which I will allocate
    //@ here as follows:
    unsigned static char InertiaPhase;
    //@ Now determine which Inertia Phase is appropriate based on aircraft inertia and the passage of time.
    //@ This logic multiplies InertiaTimer by the current aircraft's "inertia" setting, in order to
    //@ determine the amount of time over which the player's "realspeed" will be averaged to
    //@ create the effect of inertia. For example, if the player's "inertia" setting is equal to
    //@ 1.0, then exactly 10 seconds of "realspeed" history will be averaged. An "inertia" setting
    //@ of 2.0 yields 20 seconds of "realspeed" history, etc.
    if (InertiaTimer < (1000 * inertia))
       {
       InertiaPhase = 0; //@ First of 10 phases is phase "0"
       }
    else if (InertiaTimer < (2000 * inertia))
       {
       InertiaPhase = 1;
       }
    else if (InertiaTimer < (3000 * inertia))
       {
       InertiaPhase = 2;
       }
    else if (InertiaTimer < (4000 * inertia))
       {
       InertiaPhase = 3;
       }
    else if (InertiaTimer < (5000 * inertia))
       {
       InertiaPhase = 4;
       }
    else if (InertiaTimer < (6000 * inertia))
       {
       InertiaPhase = 5;
       }
    else if (InertiaTimer < (7000 * inertia))
       {
       InertiaPhase = 6;
       }
    else if (InertiaTimer < (8000 * inertia))
       {
       InertiaPhase = 7;
       }
    else if (InertiaTimer < (9000 * inertia))
       {
       InertiaPhase = 8;
       }
    else if (InertiaTimer < (10000 * inertia))
       {
       InertiaPhase = 9; // Last of 10 phases is phase "9".
       }
    //@
    //@ Now that we know the time duration over which our "realspeed"
    //@ history is to be averaged and which of the ten InertiaPhases
    //@ is currently active, we can load our current speed data into
    //@ the appropriate position within our SpeedHistoryArray[] array
    //@ as follows:
    //@
    SpeedHistoryArray[InertiaPhase] = (fplayer->realspeed);
    //@
    //@ Special case when we have recently recovered from a stall:
    //@ in that instance, we clear out the entire SpeedHistory[] array:
    if (RecoveredFromStall)
       {
       for (HistoryArrayPointer=0; HistoryArrayPointer<=9; HistoryArrayPointer++)
          {
          SpeedHistoryArray[HistoryArrayPointer] = fplayer->StallSpeed;
          RecoveredFromStall = false;
          }
       }
    //@ This will erase the entire SpeedHistoryArray[]. It ought to be useful at the beginning
    //@ of certain missions where the player should start out at zero velocity.
    //@
    if (ClearSpeedHistoryArrayFlag)
       {
       for (HistoryArrayPointer=0; HistoryArrayPointer<=9; HistoryArrayPointer++)
          {
          SpeedHistoryArray[HistoryArrayPointer] = fplayer->StallSpeed / 1000.0;
          ClearSpeedHistoryArrayFlag = false;
          }
       }
    else if (TrimSpeedHistoryArrayFlag)
       { // FlightModel logic warns us that our speed is VERY high.
       if (ThrottleReference > -2000)
          { // Player throttle indicates he wants to slow down. Help him out!
          float TrimSpeed = (fplayer->StallSpeed) * 1.8;
          for (HistoryArrayPointer=0; HistoryArrayPointer<=9; HistoryArrayPointer++)
             { // Examine all 10 HistoryArray records
             if(SpeedHistoryArray[HistoryArrayPointer] > TrimSpeed)
                { // Gradually diminish this stale record of excessive speed.
                SpeedHistoryArray[HistoryArrayPointer] *= 0.9999;
                }
             ClearSpeedHistoryArrayFlag = false;
             }
          }
       }
    //@
    //@ Now update realspeed with history averaged in from our SpeedHistoryArray[]
    //@ to simulate inertia. Accumulate the sum of our speed history, weighted
    //@ so that newer data has more effect than older data:
    for (HistoryArrayPointer=0; HistoryArrayPointer<=9; HistoryArrayPointer++)
        {
        if (HistoryArrayPointer == 0)
           { // This is the oldest speed data we are still tracking. It is diminished:
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 0.1;
           }
        if (HistoryArrayPointer == 1)
           { // This is the second oldest speed data we are still tracking
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 0.2;
           }
        if (HistoryArrayPointer == 2)
           { // This is the third oldest speed data we are still tracking
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 0.4;
           }
        if (HistoryArrayPointer == 3)
           {
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 0.6;
           }
        if (HistoryArrayPointer == 4)
           {
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 0.8;
           }
        if (HistoryArrayPointer == 5)
           {
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 1.2;
           }
        if (HistoryArrayPointer == 6)
           {
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 1.4;
           }
        if (HistoryArrayPointer == 7)
           { // This is the third-from-newest speed data we are tracking
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 1.6;
           }
        if (HistoryArrayPointer == 8)
           { // This is the second-from-newest speed data we are tracking
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 1.8;
           }
        if (HistoryArrayPointer == 9)
           { // This is the newest speed data we are tracking. It is emphasized:
           SpeedHistoryAccumulator += (SpeedHistoryArray[HistoryArrayPointer]) * 2.0;
           }
        }
    //@
    //@ Now calculate our average speed during the prior 10 seconds, storing
    //@ in "InertiallyDampenedPlayerSpeed":
    //@
    InertiallyDampenedPlayerSpeed =  SpeedHistoryAccumulator / 10.0; //@ Average speed during prior 10 InertiaPhases
    //@
    //@ Now average "InertiallyDampenedPlayerSpeed" into realspeed as follows:
    //@
    //@ We want to calculate inertial effects across a relatively long time interval
    //@ as measured by InertiaTimer. The measurement interval is increased if the
    //@ associated aircraft's "inertia" value is greater than 1.0, and conversely,
    //@ the measurement interval is decreased if the associated aircraft's "inertia"
    //@ is less than 1.0. If the interval has expired,  we must reset InertiaTimer
    //@ as follows:
    //@
    if (InertiaTimer > (int)(10000.0 * inertia))
        {
        InertiaTimer = 0;
        }

    if (!fplayer->ai)
       {
       TestAltitudeAirDensity();
       forcex /= AirDensityDrag;
       forcey /= AirDensityDrag;
       forcez /= AirDensityDrag;
       //@ DebugRJB display ((char*)" ", LOG_MOST);
       //@ DebugRJB sprintf (DebugBuf, "DynamicObj::move() before GammaDrag forcex, y, z, sum =  %f %f %f %f", forcex, forcey, forcez, (fabs(forcex) + fabs(forcey) + fabs(forcez)));
       //@ DebugRJB display (DebugBuf, LOG_MOST);
       TestForExcessGamma();
       forcex /= GammaDrag;
       forcey /= GammaDrag;
       forcez /= GammaDrag;
       //@ DebugRJB sprintf (DebugBuf, "DynamicObj::move()  after GammaDrag forcex, y, z, sum =  %f %f %f %f", forcex, forcey, forcez, (fabs(forcex) + fabs(forcey) + fabs(forcez)));
       //@ DebugRJB display (DebugBuf, LOG_MOST);
       TestForLoopBeyondVertical();
       forcex /= LoopedBeyondVerticalDrag;
       forcey /= LoopedBeyondVerticalDrag;
       forcez /= LoopedBeyondVerticalDrag;
       TestDiveSpeedStructuralLimit();
       forcex /= SpeedBeyondStructuralLimitsDrag;
       forcey /= SpeedBeyondStructuralLimitsDrag;
       forcez /= SpeedBeyondStructuralLimitsDrag;
       TestForFlapEffects();
       forcex /= FlapDrag;
       forcey /= FlapDrag;
       forcez /= FlapDrag;
       TestForUndercarriageEffects();
       forcex /= UndercarriageDrag;
       forcey /= UndercarriageDrag;
       forcez /= UndercarriageDrag;
       TestForSpeedBrakeDrag();
       forcex /= SpeedBrakeDrag;
       forcey /= SpeedBrakeDrag;
       forcez /= SpeedBrakeDrag;
       RegulateXYZForces(forcex, forcey, forcez);
       forcex = RegulatedForceX;
       forcey = RegulatedForceY;
       forcez = RegulatedForceZ;
       RegulateGamma();
       //@ DebugRJB sprintf (DebugBuf, "DynamicObj::move() force x y z w/all drag factors =      %f %f %f %f", forcex, forcey, forcez, (fabs(forcex) + fabs(forcey) + fabs(forcez)));
       //@ DebugRJB display (DebugBuf, LOG_MOST);
       }
    RealSpeedTemp2 = ((forcex * forcex) + (forcez * forcez) + (forcey * forcey));
    if (RealSpeedTemp2 == 0)
      {
      RealSpeedTemp2 = 0.001;
      }
    realspeed = sqrt (RealSpeedTemp2);
    if (!fplayer->ai)
        {
        //@ For human pilot (not AI opponents), include inertia effects
        realspeed = (realspeed + InertiallyDampenedPlayerSpeed)/2;
        TestForWindNoise();
        }
    // objects moving on the ground should always change their elevation due to the surface
    if (id >= TANK1 && id <= TANK2 && thrust > 0 && !stop)
        {
        float newy = l->getExactHeight (tl->x, tl->z) + zoom / 2;
        float dy = newy - tl->y + forcey;
        float dx = fabs (forcex) + fabs (forcez);
        float gamma2 = 0;
        if (fabs (dx) > 0.0001)
            {
            gamma2 = atan (dy / dx);
            }
        gamma = 180.0 + 180.0 / PI * gamma2;
        tl->y = newy;
        }
        // set angles to correctly display the object
        rot->setAngles ((short) (90 + gamma - 180), (short) theta + 180, (short) -phi);
cannondone:
    ;
    if (ttl > 0)
        {
        ttl -= dt; //@ decrease time to live
        if (ttl <= 0)
            {
            ttl = -1;
            if (id >= MISSILE1 && id <= MISSILE2)
                {
                recheight = -10;    // missiles drop
                }
            else
                {
                deactivate ();    // cannon shots vanish
                }
            }
        }

    checkDurability (); // check Durability issues
    crashGround (dt); // check ground collision
    if (immunity > 0)
        {
        immunity -= dt;    //@ immunity should expire after a few moves.
        }
    } //@ End DynamicObj::move()

void DynamicObj::setBlackSmoke (float maxzoom, int len)
    {
    int i;
    for (i = 0; i < maxblacksmoke; i ++) // search a free blacksmoke instance
        if (blacksmoke [i]->ttl <= 0)
            {
            break;
            }
    if (i >= maxblacksmoke)
        {
        i = 0;
        }
    blacksmoke [i]->setBlackSmoke (tl->x, tl->y, tl->z, phi, maxzoom, len);
    } //@ DynamicObj::setBlackSmoke (float maxzoom, int len)

void DynamicObj::setExplosion (float maxzoom, int len)
    {
    int i;
    for (i = 0; i < maxexplosion; i ++) // search a free explosion instance
        if (explosion [i]->ttl <= 0)
            {
            break;
            }
    if (i >= maxexplosion)
        {
        i = 0;
        }
    if (id >= CANNON1 && id <= CANNON2)
       { //@ Get here if the exploding object is a bullet
       //@ For Bullets, set height of explosion equal to the terrain height, and make the size of
       //@ the explosion proportional to the terrain height, so that bullets hitting mountaintops
       //@ make explosions that are big enough to penetrate up to the surface for better visibility,
       //@ while bullets hitting sea-level water make smaller explosions since they are not
       //@ obscured by terrain and are thus more generally visible:
       explosion [i]->setExplosion (tl->x, tl->y+1.0, tl->z, forcex, forcey, forcez, maxzoom/2, len);
       }
    else if (id == MISSILE_DF1)
       { //@ Get here if the exploding object is an air-to-ground rocket. Make explosion bigger.
       explosion [i]->setExplosion (tl->x, tl->y, tl->z, forcex, forcey, forcez, tl->y * 0.4, len);
       }
    else if (id == BOMB01)
       { //@ Get here if the exploding object is a bomb. Make explosion much bigger.
       explosion [i]->setExplosion (tl->x, tl->y, tl->z, forcex, forcey, forcez, tl->y * 0.9, len);
       }
    else if (id == STATIC_AIRFIELD00)
       {
       ;//@ No explosion for airfield. Rely on bullet, rocket, and bomb explosions instead.
       }
    else
       {
       explosion [i]->setExplosion (tl->x, tl->y, tl->z, forcex, forcey, forcez, maxzoom, len);
       }
    } //@ end DynamicObj::setExplosion (float maxzoom, int len)


void DynamicObj::thrustDown ()
    {
    recthrust -= maxthrust / 12;
    if (recthrust < maxthrust /100)
        {
        recthrust = maxthrust / 100;
        }
    //sprintf (DebugBuf, "DynamicObj::thrustDown(): recthrust = %f.", recthrust);
    //display (DebugBuf, LOG_MOST);
    }

void DynamicObj::thrustUp ()
    {
    recthrust += maxthrust / 12;
    if ((recthrust > maxthrust) && (gamma > 180.0) && (difficulty < 3))
        {
        recthrust = maxthrust;
        }
    }
