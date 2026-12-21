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

//@ This file contains all mission data and definitions.

#include <stdio.h>
#include <string.h>

#include "aiobject.h"
#include "common.h"
#include "conf.h"
#include "glland.h"
#include "mission.h"
#include "main.h"
#include "mathtab.h"
#include "NetworkApi.h"

//@ External Variables: */
extern bool AirfieldRepairRateNormalForBlueTeam;
extern bool AirfieldRepairRateNormalForRedTeam;
extern bool AirfieldRepairsAcceleratedForBlueTeam;
extern bool AirfieldRepairsAcceleratedForRedTeam ;
extern bool AirfieldRepairsStoppedForBlueTeam;
extern bool AirfieldRepairsStoppedForRedTeam;
extern bool AllBlueTeamAirfieldsAreHeavilyDamaged;
extern bool AllRedTeamAirfieldsAreHeavilyDamaged;
extern bool AutoPilotActive;
extern bool ClearSpeedHistoryArrayFlag;
extern bool LandedAtSafeSpeed;
extern bool MissionRunning;
extern bool NetworkPlayerKilled;
extern bool NewSystemMessageNeedsScrolling;
extern bool MumbleManagement;
extern bool OnTheGround;
extern bool PeerPacketReceivedInThisMissionState;
extern bool RadarReflectorBlueHasBeenDestroyedAtLeastOnce;
extern bool RadarReflectorRedHasBeenDestroyedAtLeastOnce;
extern bool ReturnedToCombat;
extern bool WindNoiseOn;

extern char DebugBuf[];
extern char MumbleStringR0Mission1Blue[128];
extern char MumbleStringR0Mission1Red[128];
extern char MumbleStringR0Mission2Blue[128];
extern char MumbleStringR0Mission2Red[128];
extern char MumbleStringR0Mission3Blue[128];
extern char MumbleStringR0Mission3Red[128];
extern char SystemMessageBufferA[];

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
extern unsigned char MissionChronoMilestone;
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
extern unsigned char MissionOutPacketCount;
extern unsigned char MissionStateNetworkBattle;
extern unsigned char MumbleChannelPresumed;
extern unsigned char MyNetworkId;
extern unsigned char NetworkApiVersion;
extern unsigned char NetworkOpponent;
extern unsigned char NewestInPacketId;
extern unsigned char PriorChronoMilestone;
extern unsigned char SelectedMissionTarget;
extern unsigned char StaticUpdateSwitcher;

extern char MorseCharacterOut[16];

extern int AirfieldXCenter;
extern int AirfieldXMax;
extern int AirfieldXMin;
extern int AirfieldYCenter;
extern int AirfieldYMax;
extern int AirfieldYMin;
extern int BattleDamageRiskTimer;
extern int HudLadderBarsOnOff;
extern int HudOnOff;
extern int IffOnOff;
extern int lastDurability;
extern int MissionAircraftDamaged;
extern int MapViewOnOff;
extern int MissionEndingTimer;
extern int MissionEndingTimer2;
extern int MissionHeadToHeadPriorAircraft[];
extern int MissionNetworkBattle01PriorAircraft[];
extern int MissionNetworkBattle02PriorAircraft[];
extern int MissionNetworkBattle03PriorAircraft[];
extern int MissionNetworkBattle04PriorAircraft[];
extern int MissionNetworkBattle05PriorAircraft[];
extern int MissionNetworkBattle06PriorAircraft[];
extern int MissionNetworkBattle07PriorAircraft[];
extern int MissionNetworkBattle08PriorAircraft[];
extern int MissionNetworkBattle09PriorAircraft[];
extern int MissionNetworkBattle10PriorAircraft[];
extern int MissionNumber;
extern int NetworkMode; // Mode 0 = PeerToPeer. Mode 1 = ClientServer.
extern int NetworkTransmitTimer;
extern int NetworkTransmitTimerInterval;
extern int PlayerAircraftType;
extern int PlayersOriginalDurability;
extern int PriorStateEndTimer;
extern int RadarOnOff;
extern int RadarWasOn;
extern int RadarZoom; //@ 1=max, 6=min.
extern int StateTransitionTimer;
extern int StaticObjectUpdateTimer;
extern int TrimElevatorSetting;
extern int TrimRudderSetting;

extern unsigned int DisplayedAirSpeed;
extern unsigned int key_DROPCHAFF;
extern unsigned int key_DROPFLARE;
extern unsigned int key_PRIMARY;
extern unsigned int key_RadarZoomIn;
extern unsigned int key_RadarZoomOut;
extern unsigned int key_SECONDARY;
extern unsigned int key_TARGETNEXT;
extern unsigned int key_TARGETPREVIOUS;
extern unsigned int key_WEAPONSELECT;
extern unsigned int MissedPacketCount;
extern unsigned int MissionTenSecondTimer;
extern unsigned int NetworkReceiveTimer;
extern unsigned int NetworkReceiveTimerInterval;
extern unsigned int RefuelRearmRepairDurationTimer;


extern Uint32 DeltaTime;
extern Uint32 LandingTimer;
extern Uint32 Me163LandingTimer;
extern Uint32 MissionHeadToHeadTimer;
extern Uint32 MissionNetworkBattle01Timer;
extern Uint32 MissionNetworkBattle02Timer;
extern Uint32 MissionNetworkBattle03Timer;
extern Uint32 MissionNetworkBattle04Timer;
extern Uint32 MissionNetworkBattle05Timer;
extern Uint32 MissionNetworkBattle06Timer;
extern Uint32 MissionNetworkBattle07Timer;
extern Uint32 MissionNetworkBattle08Timer;
extern Uint32 MissionNetworkBattle09Timer;
extern Uint32 MissionNetworkBattle10Timer;
extern Uint32 MissionNetworkBattleRadarTimer;
extern Uint32 MumbleCommandTimer;
extern Uint32 MumbleTimeRemainingBeforeChannelReset;
extern Uint32 NetworkApiPriorTimer[32];

extern long MilestoneCorrectionTimer;

extern float AutoPilotAltitude;
extern float blackout;
extern float BotHitCone;
extern float BotsBulletTimeToPlayer[11];
extern float BotsDistanceFromPlayer[11];
extern float BotsInterceptGamma[11];
extern float BotsInterceptPhi[11];
extern float BotsPredictedPlayerXIntercept[11];
extern float BotsPredictedPlayerYIntercept[11];
extern float BotsPredictedPlayerZIntercept[11];
extern float CalculatedDamageDueToCurrentRisk;
extern float DamageToClaim;
extern float FratricideShameFactor;
extern float FuelLevelAtLastLanding;
extern float NetDeltaX[32];
extern float NetDeltaY[32];
extern float NetDeltaZ[32];
extern float NetXErr[32];
extern float NetYErr[32];
extern float NetZErr[32];
extern float PlayerSpeedFeetPerMillisecond;
extern float PlayerSpeedNowMPH;
extern float PlayerTravelDuringBulletInterval;
extern float PlayersOriginalMaxGamma;
extern float PlayersOriginalRollRate;
extern float PlayersOriginalMaxThrust;
extern float ThrustReadiness;
extern float redout;
extern float ScreenFOVx;
extern float ScreenFOVy;
extern float SeaLevel;
extern float ThrustFactor[32];

extern float NetworkApiPriorXPosition[];
extern float NetworkApiPriorYPosition[];
extern float NetworkApiPriorZPosition[];

extern LacUdpApiPacket InPacket;
extern LacUdpApiPacket OutPacket;

//@ external Function Prototypes returning int: */
extern int  DiscardAnyInPacketsInQueue();
extern int  GetNetworkApiPacket();
extern int  OpenClientUdpSocket();
extern int  OpenUdpSocketForReceiving();
extern int  OpenUdpSocketForSending();

//@ external Function Prototypes returning bool: */
bool TestForSentience (unsigned char PlayerNumber);

//@ external Function Prototypes returning void: */
extern void CleanPlayerIdStrings();
extern void event_CommsMacro01 ();
extern void event_CommsMacro02 ();
extern void event_CommsMacro03 ();
extern void event_CommsMacro04 ();
extern void event_CommsMacro05 ();
extern void event_CommsMacro06 ();
extern void event_CommsMacro07 ();
extern void event_CommsMacro08 ();
extern void event_CommsMacro09 ();
extern void event_CommsMacro10 ();
extern void event_CommsMacro17 ();
extern void event_CommsMacro18 ();
extern void ConfigureClientUdpSocket();
extern void ConfigureIncomingUdpSocket();
extern void ConfigureOutgoingUdpSocket();
extern void DegradeFlightModelDueToOrdnanceLoad();
extern void event_HudLadderBarsOnOff();
extern void event_IffOnOff();
extern void event_MapViewOnOff();
extern void event_MapZoomIn();
extern void event_RadarOnOff();
extern void event_RadarZoomIn();
extern void event_RadarZoomOut();
extern void event_targetNextRed ();
extern void event_targetPreviousBlue ();
extern void event_targetVocalize();
extern void event_thrustUp ();
extern void event_ToggleUndercarriage();
extern void event_TrimElevatorDn();
extern void event_TrimElevatorUp();
extern void event_ZoomFovOut();
extern void game_quit ();
extern void LoadServerIpAddress();
extern void LoadVariablesFromNetworkApiPacket();
extern void MumbleChannelChange (char MumbleUrl[]);
extern void SendNetworkApiPacket();
extern void setPlaneVolume();
extern void event_UnMuteMorseAll();
extern void UpdateOnlineScoreLogFileWithCalculatedRisks();
extern void UpdateOnlineScoreLogFileWithNewSorties();
extern void VocalizeBlueHqStatus();
extern void VocalizeRedHqStatus();


//@ local variables and Function Prototypes: */
bool MissionHeadToHead00RetrieveFirstDamageDescription();
bool MissionNetworkBattle01RetrieveFirstDamageDescription();
bool MissionNetworkBattle02RetrieveFirstDamageDescription();
bool MissionNetworkBattle03RetrieveFirstDamageDescription();
bool MissionNetworkBattle04RetrieveFirstDamageDescription();
bool MissionNetworkBattle05RetrieveFirstDamageDescription();
bool MissionNetworkBattle06RetrieveFirstDamageDescription();
bool MissionNetworkBattle07RetrieveFirstDamageDescription();
bool MissionNetworkBattle08RetrieveFirstDamageDescription();
bool MissionNetworkBattle09RetrieveFirstDamageDescription();
bool MissionNetworkBattle10RetrieveFirstDamageDescription();

int AirfieldRepairsAcceleratedForRedTeamTimer = 0;
int AirfieldRepairsAcceleratedForBlueTeamTimer = 0;
int AirfieldRepairsStoppedForBlueTeamTimer = 0;
int AirfieldRepairsStoppedForRedTeamTimer = 0;

float DegreesToRadiansFactor = -0.01745333;

void DetermineCurrentAirfield();
void MissionHeadToHead00LoadVariablesFromNetworkApiPacket(int);
void ProcessUdpObjFlightDetails();
void LoadVariablesFromNetworkApiPacket(int);
void RearmRefuelRepair();

//@
//@ ArmPlayerAtRequestedField()
//@
//@ Place player above his requested airfield, headed toward
//@ the opposition, and moving slowly as if still in takeoff mode.
//@ Also, for heavy bombers, degrade bombload if the player has
//@ chosen one of the airfields nearest their opposition:
//@
void ArmPlayerAtRequestedField()
{
display ((char *)"Function Entry: ArmPlayerAtRequestedField()", LOG_MOST);
sprintf (DebugBuf, "ArmPlayerAtRequestedField() AirfieldRequested = %d\n", AirfieldRequested);
display (DebugBuf, LOG_MOST);
sprintf (DebugBuf, "fplayer->missiles[0] = %d\n", fplayer->missiles[0]);
display (DebugBuf, LOG_MOST);
if (MyNetworkId %2)
   { //@ RedTeam
   display ((char *)"ArmPlayerAtRequestedField() RedTeam", LOG_MOST);
   fplayer->party = 1;
   if (AirfieldRequested == 1)
      { //@ Spawn at main airfield
      display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT RED HQ", LOG_MOST);
      fplayer->tl->x = 400; //@ was 181
      fplayer->tl->z = 5.00;
      } //@ End RedTeam Main airfield handling
   if (AirfieldRequested == 2)
      { //@ Spawn at secondary airfield
      display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT RED FIELD2", LOG_MOST);
      fplayer->tl->x = 900; //@ was 181
      fplayer->tl->z = 5.00;
      } //@ End RedTeam secondary airfield handling
   if (AirfieldRequested > 2)
      { //@ Most remote airfield
      display ((char *)"ArmPlayerAtRequestedField() RedTeam Field > 2", LOG_MOST);
      if (fplayer->missiles [0] >= 6)
         { //@ Get here if flying a heavy bomber. Spawn at field 4
         AirfieldRequested = 4;
         display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT RED FIELD4", LOG_MOST);
         fplayer->tl->x = 1900;
         fplayer->tl->z = 5.00;
         }
      else
         { //@ Get here if flying fighter or medium bomber. Spawn at field 3
         AirfieldRequested = 3;
         display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT RED FIELD3", LOG_MOST);
         fplayer->tl->x = 1400;
         fplayer->tl->z = 5.00;
         }
      //@
      //@ Now handle the B29 as a special case, since it required longer, special
      //@ airfields and we want to move its launch point even farther away from
      //@ HQ:
      //@
      if (fplayer->id == BOMBER_B29)
         { //@ Get here if flying a B29. Over-write xz position to move to field 5:
         display ((char *)"ArmPlayerAtRequestedField() SPAWNING RedTeam B29 AT RED FIELD5", LOG_MOST);
         fplayer->tl->x = 2300;
         fplayer->tl->z = 5.00;
         }
      } //@ End Most Remote RedTeam airfield handling
   } //@ End RedTeam handling
else
   { //@ BlueTeam
   display ((char *)"ArmPlayerAtRequestedField() BlueTeam", LOG_MOST);
   fplayer->party = 0;
   if (AirfieldRequested == 1)
      { //@ Spawn at main airfield
      display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT BLUE HQ", LOG_MOST);
      fplayer->tl->x = -500; //@ was -340
      fplayer->tl->z = 5.00;
      } //@ End BlueTeam Main airfield handling
   if (AirfieldRequested == 2)
      { //@ Spawn at secondary airfield
      display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT BLUE FIELD2", LOG_MOST);
      fplayer->tl->x = -1000; //@ was -340
      fplayer->tl->z = 5.00;
      } //@ End BlueTeam secondary airfield handling
   if (AirfieldRequested > 2)
      { //@ Most remote airfield
      display ((char *)"ArmPlayerAtRequestedField() BlueTeam Field > 2", LOG_MOST);
      if (fplayer->missiles[0] >= 6)
         { //@ Get here if flying a heavy bomber. Spawn at field 4
         AirfieldRequested = 4;
         display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT BLUE FIELD4", LOG_MOST);
         fplayer->tl->x = -2000;
         fplayer->tl->z = 5.00;
         }
      else
         { //@ Get here if flying fighter or medium bomber. Spawn at field 3
         AirfieldRequested = 3;
         display ((char *)"ArmPlayerAtRequestedField() SPAWNING AT BLUE FIELD3", LOG_MOST);
         fplayer->tl->x = -1500;
         fplayer->tl->z = 5.00;
         }
      //@
      //@ Now handle the B29 as a special case, since it required longer, special
      //@ airfields and we want to move its launch point even farther away from
      //@ HQ:
      //@
      if (fplayer->id == BOMBER_B29)
         { //@ Get here if flying a B29. Over-write xz position to move to field 5:
         display ((char *)"SPAWNING BlueTeam B29 AT BLUE FIELD5", LOG_MOST);
         fplayer->tl->x = -2400;
         fplayer->tl->z = 5.00;
         }
      } //@ End BlueTeam most remote airfield handling
   } //@ End BlueTeam handling
} //@ end ArmPlayerAtRequestedField()

//@
//@
//@ If the player has set the "AutoPilotActive" flag by pressing the
//@ appropriate keyboard key, then this code will adjust the player's
//@ "theta" (roll) and "gamma" (climb) angles for level flight. If
//@ invoked about 10x/second, this works pretty well....
//@
void AutoPilot()
{
if (AutoPilotActive)
   { //@ Get here if the player has asked for "AutoPilot".
   float AltitudeDifferential = ThreeDObjects[0]->tl->y - AutoPilotAltitude;
   if (fabs(AltitudeDifferential) < 10)
      { //@ Get here if our altitude is pretty close to the desired setting.
      TrimElevatorSetting /=2; //@ Flatten any excess out of our elevator trim.
      }
   float GammaDifferential = ThreeDObjects[0]->gamma - 180;
   if (fabs(GammaDifferential) < 1)
      { //@ Get here if our climb/descent angle is flat
      TrimElevatorSetting /=2; //@ Flatten any excess out of our elevator trim.
      }
   if (AltitudeDifferential < 4)
      { //@ Get here if we are too low. Ascend by raising elevator trim per AltitudeDifferential:
      TrimElevatorSetting += (int)(AltitudeDifferential * -20);
      }
   if (AltitudeDifferential > 4)
      { //@ Get here if we are too high. Descend by dropping elevator trim per AltitudeDifferential:
      TrimElevatorSetting -= (int)(AltitudeDifferential * 20);
      }
   //@ Now enforce reasonable limits on TrimElevatorSetting:
   if (TrimElevatorSetting > 2000)
      {
      TrimElevatorSetting = 2000;
      }
   if (TrimElevatorSetting < -2000)
      {
      TrimElevatorSetting = -2000;
      }
   //@ Now enforce reasonable limits on gamma (climb/descend angle):
   if (ThreeDObjects[0]->gamma > 190)
      {
      ThreeDObjects[0]->gamma = 190;
      TrimElevatorSetting /=2; //@ Flatten any excess out of our elevator trim.
      }
   if (ThreeDObjects[0]->gamma < 170)
      {
      ThreeDObjects[0]->gamma = 170;
      TrimElevatorSetting /=2; //@ Flatten any excess out of our elevator trim.
      }
   //@ Now level out our roll angle:
   if (ThreeDObjects[0]->theta > 5 )
      {
      ThreeDObjects[0]->theta -=2;
      }
   else if (ThreeDObjects[0]->theta < -5)
      {
      ThreeDObjects[0]->theta +=2;
      }
   if (ThreeDObjects[0]->theta > 2)
      {
      ThreeDObjects[0]->theta -= 0.5;
      }
   else if (ThreeDObjects[0]->theta < -2)
      {
      ThreeDObjects[0]->theta += 0.5;
      }
   if (TrimRudderSetting != 0)
      { //@ Get here if the pilot wants to use Rudder Trim to turn while in autopilot mode.
      ThreeDObjects[0]->theta = TrimRudderSetting * -0.0005;
      }
   }
} //@ End AutoPilot()


//@
//@ The following series of new functions, whose names all commence
//@ with "CalcBot", are all called from mission.cpp's huge
//@ "CalcDamageRiskFromNearbyOpposition()" function when one of the
//@ ten possible "bot" aircraft is being analyzed for its risk to
//@ the player. Each receives an input parameter from "1" to "10"
//@ to designate the corresponding bot. Each handles data from the
//@ corresponding element of one or more of the global, floating-
//@ point "Bots...[]" arrays.
//@

//
// CalcBotBulletInterceptTime
//
// This is invoked from CalcDamageRiskFromNearbyOpposition immediately
// after CalcBotDistanceToPlayer(). It determines the amount of time that
// would be required for a bullet to travel "BotsDistanceFromPlayer" from
// the appropriate element of the corresponding array, storing the result
// in the appropriate element of the global "BotsBulletTimeToPlayer[11]"
// array. The time calculations assume an average bullet speed of 2,000
// feet per second, which is typical for a WW2 50-calibre bullet, averaged
// over its effective flight distance of about 3,000 feet. Note that each
// of LAC's units of distance equates to about 50 feet.
//
void CalcBotBulletInterceptTime(int BotNumber)
{
if (NetworkOpponent)
   { // Get here if InPackets are flowing.
   return; // Bots pose no threat to the player.
   }
float BulletTimeInSeconds = (BotsDistanceFromPlayer [BotNumber] / 2000);
BotsBulletTimeToPlayer [BotNumber] = BulletTimeInSeconds * 1000; // Convertto ms.
}

//
// CalcBotDamage
//
// This function is called from CalcDamageRiskFromNearbyOpposition if the
// referenced bot is headed into a position with a good firing solution that
// might reasonably damage the player. It evaluates the distance and all
// other relevant risk factors, determines the amount of damage to claim
// (if any), randomizes it a bit, and returns the damage amount.
//
float CalcBotDamage(int BotNumber)
   {
   float DamageFromReferencedBot = 20000.0 / BotsBulletTimeToPlayer[BotNumber];
   if (NetworkOpponent)
      { // Get here if InPackets are flowing.
      return (0.0); // Bots pose no threat to the player.
      }
   sound->play (SOUND_BEEP2, false);
   return (DamageFromReferencedBot);
   }


//
// CalcBotDistanceToPlayer()
//
// This is the very first function called on behalf of each bot from
// CalcDamageRiskFromNearbyOpposition. It calculates the XYZ distance
// separating the indexed Bot from the Player, storing the result in
// the appropriate element of the "BotsDistanceFromPlayer[]" array.
//
void CalcBotDistanceToPlayer(int BotNumber)
   {
   if (NetworkOpponent)
      { // Get here if InPackets are flowing.
      return; // Bots pose no threat to the player.
      }
   float dx = ThreeDObjects[BotNumber]->tl->x - fplayer->tl->x;
   float dy = ThreeDObjects[BotNumber]->tl->y - fplayer->tl->y;
   float dz = ThreeDObjects[BotNumber]->tl->z - fplayer->tl->z;
   float DistanceInLacUnits = sqrt (dx * dx + dy * dy + dz * dz);
   BotsDistanceFromPlayer[BotNumber] = DistanceInLacUnits * 50.0; // Convert distance to feet.
   }


//
// CalcBotInterceptGamma
//
// This is invoked immediately after CalcBotPredictedPlayerZIntercept,
// when the player's XYZ position has been predicted far enough into the
// future to allow for a bullet to traverse the corresponding distance. It
// calculates the Gamma angle from the indexed bot to that predicted XYZ
// position, storing the result in the corresponding entry of the global
// BotsInterceptGamma[] array.
//
void CalcBotInterceptGamma(int BotNumber)
{
if (NetworkOpponent)
   { // Get here if InPackets are flowing.
   return; // Bots pose no threat to the player.
   }
float rise = 50.0 * (BotsPredictedPlayerYIntercept[BotNumber] - ThreeDObjects[BotNumber]->tl->y);
float length = BotsDistanceFromPlayer[BotNumber];
float sin = rise / length;
float GammaRadians = asin(sin);
float InterceptGamma = GammaRadians * 57.29578;
//
// This calculation of InterceptGamma will range between +90 and -90 degrees.
//
// Now skew Intercept Gamma so horizontal flight is 180 degrees, and
// it never exceeds 270 (straight up) and never gets less than
// 90 (straight down):
//
InterceptGamma += 180.0; // Normalize for horizontal flight
BotsInterceptGamma[BotNumber] = InterceptGamma;
/*
if (BotNumber == 2)
   {
   sprintf (DebugBuf, "CalcBotInterceptGamma(): rise = %f", rise);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotInterceptGamma(): length = %f", length);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotInterceptGamma(): sin = %f", sin);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotInterceptGamma(): GammaRadians = %f", GammaRadians);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotInterceptGamma(): InterceptGamma = %f", InterceptGamma);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotInterceptGamma(): ThreeDObjects[2]->gamma = %f", ThreeDObjects[BotNumber]->gamma);
   display (DebugBuf, LOG_MOST);
   }
*/
}


//
// CalcBotInterceptPhi
//
// This is invoked immediately after CalcBotInterceptGamma, while the
// player's XYZ position has been predicted far enough into the future
// to allow for a bullet to traverse the corresponding distance. It
// calculates the Phi angle from the indexed bot to that predicted XYZ
// position, storing the result in the corresponding entry of the global
// BotsInterceptPhi[] array.
//
void CalcBotInterceptPhi(int BotNumber)
{
if (NetworkOpponent)
   { // Get here if InPackets are flowing.
   return; // Bots pose no threat to the player.
   }
float DistanceX = BotsPredictedPlayerXIntercept[BotNumber] - ThreeDObjects[BotNumber]->tl->x;
float DistanceZ = BotsPredictedPlayerZIntercept[BotNumber] - ThreeDObjects[BotNumber]->tl->z;
float Tangent = DistanceZ / DistanceX;
float PhiRadians = atan(Tangent);
float InterceptPhi = 0;
float InterceptPhiBeforeQuadrantAdjustment = PhiRadians * 57.29578;

// But never let InterceptPhi exceed 360 degrees:
while (InterceptPhiBeforeQuadrantAdjustment > 360.0)
   {
   InterceptPhiBeforeQuadrantAdjustment -= 90.0;
   }
/*
if (BotNumber == 2)
   {
   sprintf (DebugBuf, "CalcBotInterceptPhi(): InterceptPhi Before Quadrant adjustment = %f", InterceptPhiBeforeQuadrantAdjustment);
   display (DebugBuf, LOG_MOST);
   }
*/
// Sometimes that value for InterceptPhi can be off by 180 degrees, since the Tangent ratio is
// the same whether dividing two positive numbers or two negative numbers. Let's adjust for
// that according to the associated cartesian quadrants:
if ((DistanceX < 0) && (DistanceZ < 0))
   { // Quadrant 1
/*
   if (BotNumber == 2)
      {
      display ((char *)"CalcBotInterceptPhi(): Quadrant = 1.", LOG_MOST);
      }
*/
   while (InterceptPhiBeforeQuadrantAdjustment > 90.0)
      { // In quadrant 1 InterceptPhi is always at less than 90 degrees,
      InterceptPhiBeforeQuadrantAdjustment -=90.0;
      }
   while (InterceptPhiBeforeQuadrantAdjustment < 0.0)
      { // In quadrant 1 InterceptPhi is always greater than 0 degrees,
      InterceptPhiBeforeQuadrantAdjustment +=90.0;
      }
   }
else if ((DistanceX < 0) && (DistanceZ > 0))
   { // Quadrant 2
/*
   if (BotNumber == 2)
      {
      display ((char *)"CalcBotInterceptPhi(): Quadrant = 2.", LOG_MOST);
      }
*/
   while (InterceptPhiBeforeQuadrantAdjustment < 90.0)
      { // In quadrant 2, InterceptPhi is never less than 90 degrees.
      InterceptPhiBeforeQuadrantAdjustment += 90.0;
      }
   while (InterceptPhiBeforeQuadrantAdjustment > 180.0)
      { // In quadrant 2, InterceptPhi is never greaterthan 180 degrees.
      InterceptPhiBeforeQuadrantAdjustment -= 90.0;
      }
   }
else if ((DistanceX > 0) && (DistanceZ > 0))
   { // Quadrant 3
/*
   if (BotNumber == 2)
      {
      display ((char *)"CalcBotInterceptPhi(): Quadrant = 3.", LOG_MOST);
      }
*/
   while (InterceptPhiBeforeQuadrantAdjustment < 180.0)
      { // In quadrant 3, InterceptPhi is never less than 180 degrees.
      InterceptPhiBeforeQuadrantAdjustment += 90.0;
      }
   while (InterceptPhiBeforeQuadrantAdjustment > 270)
      { // In quadrant 3, InterceptPhi is never less than 180 degrees.
      InterceptPhiBeforeQuadrantAdjustment -= 90.0;
      }
   }
else
   { // Quadrant 4
/*
   if (BotNumber == 2)
      {
      display ((char *)"CalcBotInterceptPhi(): Quadrant = 4.", LOG_MOST);
      }
*/
   while (InterceptPhiBeforeQuadrantAdjustment < 270.0)
      { // In quadrant 4, InterceptPhi is never less than 270 degrees.
      InterceptPhiBeforeQuadrantAdjustment += 90.0;
      }
   while (InterceptPhiBeforeQuadrantAdjustment > 360)
      { // In quadrant 4, InterceptPhi is never less than 180 degrees.
      InterceptPhiBeforeQuadrantAdjustment -= 90.0;
      }
   }
InterceptPhi = InterceptPhiBeforeQuadrantAdjustment;
// Now, in case anything went wrong and caused InterceptPhi to exceed
// 360 degrees, cycle it down to a proper level:
while (InterceptPhi > 360.0)
   {
   InterceptPhi -= 360.0;
   }
BotsInterceptPhi[BotNumber] = InterceptPhi;
/*
if (BotNumber == 2)
   {
   sprintf (DebugBuf, "CalcBotInterceptPhi(): ThreeDObjects[2]->phi = %f", ThreeDObjects[BotNumber]->phi);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotInterceptPhi(): InterceptPhi = %f", InterceptPhi);
   display (DebugBuf, LOG_MOST);
   }
*/
}


//
// CalcBotPredictedPlayerXIntercept
//
// This is invoked immediately after CalcBotBulletInterceptTime().
// It predicts the player's XPosition after the amount of time
// found in the corresponding position of BotsBulletTimeToPlayer[].
//
// Note that the player's current true airspeed (MPH) is always
// available through the global unsigned int "DisplayedAirSpeed",
// and can be used for calculation as needed.
//
// To maximize performance, this function calculates three global
// floating-point variables (both declared near the top of main()
// according to the usual pattern). Once those two values are
// calculated here and stored globally, they are available for
// subsequent use by other, similar functions related to damage
// claims issued by bots near enough to threaten the player.
// Those three new global variables are:
//
// 1 of 3: PlayerSpeedNowMPH (measured in MPH)
// 2 of 3: PlayerSpeedFeetPerMillisecond (measured in ft/millisecond)
// 3 of 3: PlayerTravelDuringBulletInterval (measured in feet)
//
void CalcBotPredictedPlayerXIntercept(int BotNumber)
{
if (NetworkOpponent)
   { // Get here if InPackets are flowing.
   return; // Bots pose no threat to the player.
   }
PlayerSpeedNowMPH = (float) DisplayedAirSpeed; // Player speed in Miles per hour
PlayerSpeedFeetPerMillisecond = PlayerSpeedNowMPH * 5280.0 / 3600000.0; // Player speed in ft / ms.
PlayerTravelDuringBulletInterval = PlayerSpeedFeetPerMillisecond * BotsBulletTimeToPlayer[BotNumber]; // Total Distance in feet.
float PlayerXTravelDuringBulletInterval = PlayerTravelDuringBulletInterval * COS(fplayer->phi); // X Distance in feet
BotsPredictedPlayerXIntercept[BotNumber] = fplayer->tl->x + (PlayerXTravelDuringBulletInterval / 50.0); // X Position in LAC Units.
/*
if (BotNumber == 2)
   { // Get here to report run-time diagnostics, but only for Bot #2
   sound->play (SOUND_BEEP1, false);
   sprintf (DebugBuf, "\n\n");
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): PlayerSpeedNowMPH = %f.", PlayerSpeedNowMPH);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): PlayerSpeedFeetPerMillisecond = %f.", PlayerSpeedFeetPerMillisecond);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): BotsBulletTimeToPlayer[2] = %f.", BotsBulletTimeToPlayer[BotNumber]);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): PlayerTravelDuringBulletInterval = %f.", PlayerTravelDuringBulletInterval);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): fplayer->phi = %f.", fplayer->phi);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): fplayer->gamma = %f.", fplayer->gamma);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): PlayerXTravelDuringBulletInterval = %f.", PlayerXTravelDuringBulletInterval);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): fplayer->tl->x = %f.", fplayer->tl->x);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerXIntercept(): BotsPredictedPlayerXIntercept[2] = %f.", BotsPredictedPlayerXIntercept[BotNumber]);
   display (DebugBuf, LOG_MOST);
   }
*/
}


//
// CalcBotPredictedPlayerYIntercept
//
// This is invoked immediately after CalcPredictedXIntercept().
// It predicts the player's YPosition after the amount of time
// found in the corresponding position of BotsBulletTimeToPlayer[].
// It uses several global floating-point variables already
// calculated in CalcBotPredictedPlayerXIntercept.
//
void CalcBotPredictedPlayerYIntercept(int BotNumber)
{
if (NetworkOpponent)
   { // Get here if InPackets are flowing.
   return; // Bots pose no threat to the player.
   }
float PlayerYTravelDuringBulletInterval = PlayerTravelDuringBulletInterval * SIN(fplayer->gamma); // Y Distance (altitude) in feet
BotsPredictedPlayerYIntercept[BotNumber] = fplayer->tl->y + (PlayerYTravelDuringBulletInterval / 50.0); // Y Position (altitude) in LAC Units.
/*
if (BotNumber == 2)
   { // Get here to report run-time diagnostics, but only for Bot #2
   sprintf (DebugBuf, "CalcBotPredictedPlayerYIntercept(): PlayerYTravelDuringBulletInterval = %f.", PlayerYTravelDuringBulletInterval);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerYIntercept(): fplayer->tl->y = %f.", fplayer->tl->y);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerYIntercept(): BotsPredictedPlayerYIntercept[2] = %f.", BotsPredictedPlayerYIntercept[BotNumber]);
   display (DebugBuf, LOG_MOST);
   }
*/
}


//
// CalcBotPredictedPlayerZIntercept
//
// This is invoked immediately after CalcPredictedYIntercept().
// It predicts the player's ZPosition after the amount of time
// found in the corresponding position of BotsBulletTimeToPlayer[].
// It uses several global floating-point variables already
// calculated in CalcBotPredictedPlayerXIntercept.
//
void CalcBotPredictedPlayerZIntercept(int BotNumber)
{
if (NetworkOpponent)
   { // Get here if InPackets are flowing.
   return; // Bots pose no threat to the player.
   }
float PlayerZTravelDuringBulletInterval = PlayerTravelDuringBulletInterval * SIN(fplayer->phi); // Z Distance in feet
BotsPredictedPlayerZIntercept[BotNumber] = fplayer->tl->z + (PlayerZTravelDuringBulletInterval / 50.0); // Z Position in LAC Units.
/*
if (BotNumber == 2)
   { // Get here to report run-time diagnostics, but only for Bot #2
   sprintf (DebugBuf, "CalcBotPredictedPlayerZIntercept(): PlayerZTravelDuringBulletInterval = %f.", PlayerZTravelDuringBulletInterval);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerZIntercept(): fplayer->tl->z = %f.", fplayer->tl->z);
   display (DebugBuf, LOG_MOST);
   sprintf (DebugBuf, "CalcBotPredictedPlayerZIntercept(): BotsPredictedPlayerZIntercept[2] = %f.", BotsPredictedPlayerZIntercept[BotNumber]);
   display (DebugBuf, LOG_MOST);
   }
*/
}


//@
//@ CalcDamageRiskFromNearbyOpposition()
//@
//@ This function will calculate the risk of battle damage due to the pilot's recent choice of location
//@ near opposition facilities, ground vehicles, battleships, or aircraft. If the pilot chooses to linger
//@ in areas that are subject to enemy fire, he is accepting the possibility of battle damage. In the
//@ real world, effective combat pilots learn to assess the odds of this kind of damage and they plan
//@ their maneuovers to minimize this risk. Nevertheless, they must sometimes take high risks in order
//@ to do their jobs, and the battle damage that they suffer as a result is generally proportional
//@ to predictable risks.
//@
//@ This function codifies that situation by measuring the amount of time the pilot has lingered near
//@ hostile forces. It also considers the pilot's current speed and recent "jinking" manouevers. Taking
//@ all of those factors into consideration, this function calculates damage amounts that the pilot
//@ must accept.
//@
//@ This function is triggered by expiration of the timer named "BattleDamageRiskTimer", which expires
//@ every few seconds.
//@
//@ This function stores calculated damage in an external global floating-point variable named:
//@
//@ CalculatedDamageDueToCurrentRisk
//@
//@
void CalcDamageRiskFromNearbyOpposition()
{
//@ Local Variables:
static float CalculatedDamageFromAirfields = 0;
static float CalculatedDamageFromAircraft[11] = {0};
static float CalculatedDamageFromBatteries = 0;
static float CalculatedDamageFromBattleships = 0;
static float CalculatedDamageFromDestroyers = 0;
int Mission3dObject; //@ Used to index into each mission 3d Object one at a time
float XDisplacementTemp;
float YDisplacementTemp;
float ZDisplacementTemp;
float TotalXYZDisplacement;
float HostileDamageState;
float JinkingStrength = 0;
CalculatedDamageDueToCurrentRisk = 0;
//@
//@ Cycle through all 3dObjects in the mission to determine whether each poses any risk to us:
//@
for (Mission3dObject = 1; Mission3dObject<=29; Mission3dObject++)
   { //@ Loop through all 3d Objects in the mission
   if (ThreeDObjects[Mission3dObject]->active == true && Mission3dObject%2 != MyNetworkId%2)
      { //@ Get here if the indexed Mission 3d Object is active and hostile
      XDisplacementTemp = fabs (fplayer->tl->x - ThreeDObjects[Mission3dObject]->tl->x);
      if (XDisplacementTemp < 90.0)
         { //@ Get here if this 3dObject is close enough to damage us in the X dimension
         ZDisplacementTemp = fabs (fplayer->tl->z - ThreeDObjects[Mission3dObject]->tl->z);
         if (ZDisplacementTemp < 90.0)
            { //@ Get here if this 3dObject is close enough to damage us in the x and z dimensions
            YDisplacementTemp = fabs (fplayer->tl->y - ThreeDObjects[Mission3dObject]->tl->y);
            if (YDisplacementTemp < 400) //@ 400 yields 10000FT
               { //@ Get here if this 3dObject is close enough to damage us in all 3 dimensions
               if (Mission3dObject > 0 && Mission3dObject < 11)
                  { // Get here if this hostile, nearby object is an active mission aircraft
                  CalcBotDistanceToPlayer(Mission3dObject);
                  CalcBotBulletInterceptTime(Mission3dObject);
                  CalcBotPredictedPlayerXIntercept(Mission3dObject);
                  CalcBotPredictedPlayerYIntercept(Mission3dObject);
                  CalcBotPredictedPlayerZIntercept(Mission3dObject);
                  CalcBotInterceptGamma(Mission3dObject);
                  CalcBotInterceptPhi(Mission3dObject);
                  if (fabs(BotsInterceptGamma[Mission3dObject] - ThreeDObjects[Mission3dObject]->gamma)  < BotHitCone)
                     { // Get here if this bot's gamma angle is within 30 degrees of the required intercept
                     if (fabs(BotsInterceptPhi[Mission3dObject] - ThreeDObjects[Mission3dObject]->phi)  < BotHitCone)
                        { // Get here if this bot's gamma and phi angles are both within 30 degrees of the required intercept
                        if (BotsDistanceFromPlayer[Mission3dObject] == 0.0)
                           { // Get here if BotsDistanceFromPlayer is still at the initial value of 0.0
                           ; // Do Nothing
                           }
                        else
                           { // Get here if this bot is a valid threat pointing to seriously threaten the player.
                           // Calculate and claim damage:
                           CalculatedDamageFromAircraft[Mission3dObject] = CalcBotDamage(Mission3dObject);
                           }
                        }
                     }
                  }
               TotalXYZDisplacement = XDisplacementTemp + YDisplacementTemp/2 + ZDisplacementTemp;
               if (TotalXYZDisplacement < 5.0)
                  { //@ Get here if we are so close that it isn't going to get any easier for bad guys to hit us.
                  TotalXYZDisplacement = 5.0;
                  }
               if (
                    (
                      (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00) ||
                      (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP) ||
                      (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)  ||
                      (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                    )
                    &&
                    fplayer->tl->y > (SeaLevel-30)
                  )
                  { //@ Get here if we are close enough to a hostile airfield, warship,
                  //@ or artillery battery to risk damage. Diminish damage according to distance:
                  if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                     { //@ Get here if damage came from an airfield
                     CalculatedDamageFromAirfields = 4800/TotalXYZDisplacement;
                     CalculatedDamageFromAirfields *= ((ThreeDObjects[Mission3dObject]->Durability) / (ThreeDObjects[Mission3dObject]->maxDurability));
                     }
                  else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                     { //@ Get here if damage came from an artillery battery
                     CalculatedDamageFromBatteries = 2000/TotalXYZDisplacement;
                     }
                  else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                     { //@ Get here if damage came from a battleship
                     CalculatedDamageFromBattleships = 4800/TotalXYZDisplacement;
                     }
                  else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                     { //@ Get here if damage came from a destroyer
                     CalculatedDamageFromDestroyers = 2000/TotalXYZDisplacement;
                     }
                  if (
                     fplayer->id == BOMBER_B17 ||
                     fplayer->id == BOMBER_B24 ||
                     fplayer->id == BOMBER_G5M ||
                     fplayer->id == BOMBER_HE111 ||
                     fplayer->id == BOMBER_LANCASTER ||
                     fplayer->id == BOMBER_B29
                     )
                     { //@ Get here if player is in a big, fat airplane that is easy for gunners to hit.
                     if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                        { //@ Get here if damage came from an airfield
                        CalculatedDamageFromAirfields *= 20; // Big Bombers get hit more often.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                        { //@ Get here if damage came from an artillery battery
                        CalculatedDamageFromBatteries *= 20; //@ Big Bombers get hit more often.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                        { //@ Get here if damage came from a battleship
                        CalculatedDamageFromBattleships *= 20; //@ Big Bombers get hit more often.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                        { //@ Get here if damage came from a destroyer
                        CalculatedDamageFromDestroyers *= 20; //@ Big Bombers get hit more often.
                        }
                     display ((char *)"CalcDamageRiskFromNearbyOpposition() 20x big target penalty.", LOG_MOST);
                     }
                  else if (
                          fplayer->id == BOMBER_B25 ||
                          fplayer->id == BOMBER_B26 ||
                          fplayer->id == BOMBER_B5N ||
                          fplayer->id == BOMBER_DAUNTLESS ||
                          fplayer->id == BOMBER_DORNIER ||
                          fplayer->id == BOMBER_JU87 ||
                          fplayer->id == BOMBER_JU88 ||
                          fplayer->id == BOMBER_MOSQUITOB ||
                          fplayer->id == BOMBER_SB2C||
                          fplayer->id == BOMBER_TBF
                          )
                     { //@ Get here if player is in a medium bomber
                     if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                        { //@ Get here if damage came from an airfield
                        CalculatedDamageFromAirfields *=7; // Medium bombers are also easier to hit.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                        { //@ Get here if damage came from an artillery battery
                        CalculatedDamageFromBatteries *=7; // Medium bombers are also easier to hit.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                        { //@ Get here if damage came from a battleship
                        CalculatedDamageFromBattleships *=7; // Medium bombers are also easier to hit.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                        { //@ Get here if damage came from a destroyer
                        CalculatedDamageFromDestroyers *=7; // Medium bombers are also easier to hit.
                        }
                     display ((char *)"CalcDamageRiskFromNearbyOpposition() 7x Medium bomber penalty.", LOG_MOST);
                     }
                  int volume = (int)(
                                       (
                                       CalculatedDamageFromAirfields +
                                       CalculatedDamageFromBattleships +
                                       CalculatedDamageFromDestroyers +
                                       CalculatedDamageFromBatteries
                                       ) * 18
                                    ) -110;
                  // Prevent excessive acoustic volume to avoid distortion. 127 is absolute max, but lower is safer!
                  if (volume > 80)
                     {
                     volume = 80;
                     }
                  if (volume < 0)
                     {
                     volume = 0;
                     }
                  //@ Diminish damage according to hostile object's damage state:
                  HostileDamageState = ThreeDObjects[Mission3dObject]->Durability / ThreeDObjects[Mission3dObject]->maxDurability;
                  if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                     { //@ Get here if damage came from an airfield
                     CalculatedDamageFromAirfields *= HostileDamageState;
                     }
                  else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                     { //@ Get here if damage came from an artillery battery
                     CalculatedDamageFromBatteries *= HostileDamageState;
                     }
                  else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                     { //@ Get here if damage came from a battleship
                     CalculatedDamageFromBattleships *= HostileDamageState;
                     }
                  else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                     { //@ Get here if damage came from a destroyer
                     CalculatedDamageFromDestroyers *= HostileDamageState;
                     }
                  if (HostileDamageState > 0.4)
                     { //@ Get here if opposing airfield RADAR is still operational. Sound beep and don't diminish damage.
                     sound->setVolume (SOUND_BEEP1, volume); //@ Radar-guided weapon gets beep volume according to distance
                     sound->play (SOUND_BEEP1, false);
                     }
                  else
                     { //@ Get here if opposing airfield RADAR is NOT operational. Skip beep and diminish damage.
                     if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                        { //@ Damage came from an airfield
                        CalculatedDamageFromAirfields *= .30; //@ Without RADAR, enemy airfields cannot hurt us as much.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                        { //@ Damage came from an artillery battery
                        CalculatedDamageFromBatteries *= .30; //@ Without RADAR, enemy airfields cannot hurt us as much.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                        { //@ Damage came from a battleship
                        CalculatedDamageFromBattleships *= .30; //@ Without RADAR, enemy airfields cannot hurt us as much.
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                        { //@ Damage came from a destroyer
                        CalculatedDamageFromDestroyers *= .30; //@ Without RADAR, enemy airfields cannot hurt us as much.
                        }
                     }

                  //@ Diminish damage according to current "jinking" strength
                  if (blackout > 0)
                     { //@ Get here if we are in a strong +G turn of some kind.
                     JinkingStrength = blackout *5;
                     if (JinkingStrength > 10.0)
                        {
                        JinkingStrength = 10.0;
                        if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                           { //@ Damage came from an airfield
                           CalculatedDamageFromAirfields = 0.0; //@ They missed us due to strong jinking
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                           { //@ Damage came from an artillery battery
                           CalculatedDamageFromBatteries = 0.0; //@ They missed us due to strong jinking
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                           { //@ Damage came from a battleship
                           CalculatedDamageFromBattleships = 0.0; //@ They missed us due to strong jinking
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                           { //@ Damage came from a destroyer
                           CalculatedDamageFromDestroyers = 0.0; //@ They missed us due to strong jinking
                           }
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() +Jinking helped.", LOG_MOST);
                        }
                     if (JinkingStrength > 1.0)
                        {
                        if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                           { //@ Damage came from an airfield
                           CalculatedDamageFromAirfields /= JinkingStrength;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                           { //@ Damage came from an artillery battery
                           CalculatedDamageFromBatteries /= JinkingStrength;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                           { //@ Damage came from a battleship
                           CalculatedDamageFromBattleships /= JinkingStrength;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                           { //@ Damage came from a destroyer
                           CalculatedDamageFromDestroyers /= JinkingStrength;
                           }
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() +Jinking helped.", LOG_MOST);
                        }
                     }
                  else if (redout > 0)
                     { //@ Get here if we are in a strong -G turn of some kind.
                     JinkingStrength = redout * 6;
                     if (JinkingStrength > 1.0)
                        {
                        if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                           { //@ Damage came from an airfield
                           CalculatedDamageFromAirfields /= JinkingStrength;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                           { //@ Damage came from an artillery battery
                           CalculatedDamageFromBatteries /= JinkingStrength;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                           { //@ Damage came from a battleship
                           CalculatedDamageFromBattleships /= JinkingStrength;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                           { //@ Damage came from a destroyer
                           CalculatedDamageFromDestroyers /= JinkingStrength;
                           }
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() -Jinking helped.", LOG_MOST);
                        }
                     if (JinkingStrength > 10.0)
                        {
                        JinkingStrength = 10.0;
                        if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                           { //@ Damage came from an airfield
                           CalculatedDamageFromAirfields = 0.0; //@ They missed us due to strong jinking
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                           { //@ Damage came from an artillery battery
                           CalculatedDamageFromBatteries = 0.0; //@ They missed us due to strong jinking
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                           { //@ Damage came from a battleship
                           CalculatedDamageFromBattleships = 0.0; //@ They missed us due to strong jinking
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                           { //@ Damage came from a destroyer
                           CalculatedDamageFromDestroyers = 0.0; //@ They missed us due to strong jinking
                           }
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() -Jinking helped.", LOG_MOST);
                        }
                     }
                  //@ Diminish damage according to random chance
                  if (myrandom(100) > 50)
                     { //@ They missed us due to random chance
                     if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                        { //@ Damage came from an airfield
                        CalculatedDamageFromAirfields = 0.0;
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                        { //@ Damage came from an artillery battery
                        CalculatedDamageFromBatteries = 0.0;
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                        { //@ Damage came from a battleship
                        CalculatedDamageFromBattleships = 0.0;
                        }
                     else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                        { //@ Damage came from a destroyer
                        CalculatedDamageFromDestroyers = 0.0;
                        }
                     display ((char *)"CalcDamageRiskFromNearbyOpposition() myrandom() helped.", LOG_MOST);
                     }
                  //@ Diminish damage if we are traveling at high speed
                  if (fplayer->realspeed > .32)
                     {
                     if (myrandom(100) > 20)
                        { //@ randomly spared due to our high speed
                        if (ThreeDObjects[Mission3dObject]->id == STATIC_AIRFIELD00)
                           {
                           CalculatedDamageFromAirfields = 0;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTERY)
                           {
                           CalculatedDamageFromBatteries = 0;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_BATTLESHIP)
                           {
                           CalculatedDamageFromBattleships = 0;
                           }
                        else if (ThreeDObjects[Mission3dObject]->id == STATIC_DESTROYER)
                           {
                           CalculatedDamageFromDestroyers = 0;
                           }
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() Airfield guns missed due to our high speed.", LOG_MOST);
                        }
                     }
                  } //@ End of logic handling nearby, hostile airfields, warships, and artillery batteries.
               //@
               //@ Now check to see if there are hostile bombers
               //@ (or fighters with rear gunners) that might shoot at us:
               //@
               if (
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_B17)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_B24)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_JU87)      ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_G5M)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_B25)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_B26)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_LANCASTER) ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_B29)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_B5N)       ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_DAUNTLESS) ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_DORNIER)   ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_HE111)     ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_JU88)      ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_SB2C)      ||
                   (ThreeDObjects[Mission3dObject]->id == BOMBER_TBF)       ||
                   (ThreeDObjects[Mission3dObject]->id == FIGHTER_D3A)      ||
                   (ThreeDObjects[Mission3dObject]->id == FIGHTER_ME110)    ||
                   (ThreeDObjects[Mission3dObject]->id == FIGHTER_IL2)
                  )
                  { //@ Get here if we are close enough to a hostile bomber to risk damage
                  sound->setVolume (SOUND_BEEP1, 40); //@ Polite little beep
                  sound->play (SOUND_BEEP1, false);
                  //@ Diminish damage according to distance:
                  if (XDisplacementTemp < 30 && YDisplacementTemp < 30 && ZDisplacementTemp < 30) //@ 40 = 4500ft
                     { //@ Range is close enough for bomber gunners to hit. Calculate potential damage and sound a beep:
                     CalculatedDamageFromAircraft[Mission3dObject] = 100/TotalXYZDisplacement; // In range
                     int volume = (int)(CalculatedDamageFromAircraft[Mission3dObject] * 36)-110;
                     if (volume > 126)
                        {
                        volume = 126;
                        }
                     sound->setVolume (SOUND_BEEP1, volume); //@ Beep volume according to distance
                     sound->play (SOUND_BEEP1, false);
                     //@
                     //@ Increase likely damage if our direction of travel is nearly the same as the target,
                     //@ but decrease likely damage if our direction of travel is radically different
                     //@ from the target's:
                     //@
                     float PhiDifferential = fabs(fplayer->phi - ThreeDObjects[Mission3dObject]->phi);
                     float GammaDifferential = fabs(fplayer->gamma - ThreeDObjects[Mission3dObject]->gamma);
                     sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Damage due to bomber proximity = %f from bomber %d", CalculatedDamageFromAircraft[Mission3dObject], Mission3dObject);
                     display (DebugBuf, LOG_MOST);
                     if (PhiDifferential < 14.0 && GammaDifferential < 6.0)
                        { //@ Get here if we are flying on essentially the same heading and climbing at same angle as target. (Probable tail chase...)
                        CalculatedDamageFromAircraft[Mission3dObject] *= 2.0; // Serious hits are far more likely in this circumstance!
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() 2x Damage Penalty!", LOG_MOST);
                        }
                     else if (PhiDifferential > 80 || GammaDifferential > 20)
                        { //@ Get here if our heading is radically different from the opposing bomber. Diminish odds of damage....
                        CalculatedDamageFromAircraft[Mission3dObject] /= 3.0;
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() Radical intercept helped.", LOG_MOST);
                        }
                     //@ Diminish damage according to hostile object's damage state:
                     HostileDamageState = ThreeDObjects[Mission3dObject]->Durability / ThreeDObjects[Mission3dObject]->maxDurability;
                     CalculatedDamageFromAircraft[Mission3dObject] *= HostileDamageState;
                     //@ Diminish damage according to current "jinking" strength
                     if (blackout > 0)
                        { //@ Get here if we are in a strong +g turn of some kind.
                        JinkingStrength = blackout * 3;
                        if (JinkingStrength > 10.0)
                           {
                           JinkingStrength = 10.0;
                           CalculatedDamageFromAircraft[Mission3dObject] = 0.0; //@ They missed us due to strong jinking
                           }
                        if (JinkingStrength > 1.0)
                           {
                           CalculatedDamageFromAircraft[Mission3dObject] /= JinkingStrength;
                           display ((char *)"CalcDamageRiskFromNearbyOpposition() +Jinking helped.", LOG_MOST);
                           }
                        }
                     else if (redout > 0)
                        { //@ Get here if we are in a strong -G turn of some kind.
                        JinkingStrength = redout * 5;
                        if (JinkingStrength > 10.0)
                           {
                           JinkingStrength = 10.0;
                           CalculatedDamageFromAircraft[Mission3dObject] = 0.0; //@ They missed us due to strong jinking
                           }
                        if (JinkingStrength > 1.0)
                           {
                           CalculatedDamageFromAircraft[Mission3dObject] /= JinkingStrength;
                           display ((char *)"CalcDamageRiskFromNearbyOpposition() -Jinking helped.", LOG_MOST);
                           }
                        }
                     //@ Diminish damage according to random chance
                     if (myrandom(100) > 50)
                        { //@ They missed us due to random chance
                        CalculatedDamageFromAircraft[Mission3dObject] = 0.0;
                        display ((char *)"CalcDamageRiskFromNearbyOpposition() myrandom() helped.", LOG_MOST);
                        }
                     //@ Diminish damage if we are traveling at high speed
                     if (fplayer->realspeed > (ThreeDObjects[Mission3dObject]->realspeed * 1.3) )
                        { //@ Get here if our speed is at least 30% higher than the bomber
                        if (myrandom(100) > 20)
                           { //@ randomly spared due to our high speed
                           CalculatedDamageFromAircraft[Mission3dObject] = 0;
                           display ((char *)"CalcDamageRiskFromNearbyOpposition() Bomber guns missed due to our high speed.", LOG_MOST);
                           }
                        }
                     //@ Diminish damage more if we are traveling at extremely high speed
                     if (fplayer->realspeed > (ThreeDObjects[Mission3dObject]->realspeed * 1.5) )
                        { //@ Get here if our speed is at least 50% higher than the bomber
                        if (myrandom(100) > 3)
                           { //@ randomly spared due to our high speed
                           CalculatedDamageFromAircraft[Mission3dObject] = 0;
                           display ((char *)"CalcDamageRiskFromNearbyOpposition() Bomber guns missed due to our high speed.", LOG_MOST);
                           }
                        }
                     } //@ end of section handling bombers within gunnery range
                  else
                     { //@ Range is too far for bomber gunners to hit
                     CalculatedDamageFromAircraft[Mission3dObject] = 0.0; // Out of range
                     }
                  //@
                  //@ Now make the damage proportional to this aircraft's DefensiveLethality, using the B17 as the "standard":
                  //@
                  float LethalityFactor = ((float)(ThreeDObjects[Mission3dObject]->DefensiveLethality));
                  CalculatedDamageFromAircraft[Mission3dObject] *= LethalityFactor;
                  } // end of section handling bombers in the general vicinity
               } // end of logic checking x, y, and z displacements
            } //@ end of logic checking x and z displacements
         } //@ end of logic checking X displacements.
      } //@ end "if (ThreeDObjects[Mission3dObject]->active == true)"
   } //@ end "for (Mission3dObject = 1; Mission3dObject<=29; Mission3dObject++)"
//@
//@ Now add damage from airfields to damage from aircraft:
//@
CalculatedDamageDueToCurrentRisk = CalculatedDamageFromAirfields +
                                   CalculatedDamageFromBattleships +
                                   CalculatedDamageFromDestroyers +
                                   CalculatedDamageFromBatteries;

if (CalculatedDamageFromAirfields > 0.0)
   {
   sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Airfield damaged us by %f", CalculatedDamageFromAirfields);
   display (DebugBuf, LOG_MOST);
   CalculatedDamageFromAirfields = 0;
   }
if (CalculatedDamageFromBatteries > 0.0)
   {
   sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Artillery batteries damaged us by %f", CalculatedDamageFromBatteries);
   display (DebugBuf, LOG_MOST);
   CalculatedDamageFromBatteries = 0;
   }
if (CalculatedDamageFromBattleships > 0.0)
   {
   sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Battleships damaged us by %f", CalculatedDamageFromBattleships);
   display (DebugBuf, LOG_MOST);
   CalculatedDamageFromBattleships = 0;
   }
if (CalculatedDamageFromDestroyers > 0.0)
   {
   sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Destroyers damaged us by %f", CalculatedDamageFromDestroyers);
   display (DebugBuf, LOG_MOST);
   CalculatedDamageFromDestroyers = 0;
   }
for (Mission3dObject = 1; Mission3dObject <=10; Mission3dObject++)
   {
   if (CalculatedDamageFromAircraft[Mission3dObject] > 0.0)
      { //@ Get here if we find an aircraft that damaged us
      CalculatedDamageDueToCurrentRisk += CalculatedDamageFromAircraft[Mission3dObject];
      //@ Display a tactical report before we reset this array element:
      sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Bomber %d damaged us by %f", Mission3dObject, CalculatedDamageFromAircraft[Mission3dObject]);
      display (DebugBuf, LOG_MOST);
      CalculatedDamageFromAircraft[Mission3dObject] = 0; //@ Clear out accumulated damage in preparation for next time.
      }
   }
//@
//@ Now for some final adjustments to "CalculatedDamageDueToCurrentRisk. Firstly,
//@ if the damage is too low to be interesting, we just zero it out:
//@
if (CalculatedDamageDueToCurrentRisk > 0 && CalculatedDamageDueToCurrentRisk < 0.22)
   { //@ Get here if the risk of damage is so low that we ignore it
   display ((char *)"CalcDamageRiskFromNearbyOpposition() Discarding negligible value of CalculatedDamageDueToCurrentRisk.", LOG_MOST);
   CalculatedDamageDueToCurrentRisk = 0;
   }
if (CalculatedDamageDueToCurrentRisk > 0.0)
   {
   //@
   //@ Next, if we have an ally nearby, we can assume that half of all enemy
   //@ firepower is aimed at him, diminishing our odds of damage by 50%.
   //@ Accordingly, we now need to examine all of the mission's aircraft
   //@ to determine whether at least one of them is a nearby ally as
   //@ follows:
   for (Mission3dObject = 1; Mission3dObject<=10; Mission3dObject++)
      { //@ Cycle through all aircraft in the mission
      if (ThreeDObjects[Mission3dObject]->active == true)
         { //@ Get here for each active, mission object
         if (Mission3dObject%2 == MyNetworkId%2)
            { //@ Get here if the object's party affiliation matches the player's
            if ((ThreeDObjects[Mission3dObject]->id >FIGHTER1) && (ThreeDObjects[Mission3dObject]->id <FIGHTER2))
               { //@ Get here if the object is an aircraft. Calculate its distance from us:
               float XDisplacementTemp1 = fabs (fplayer->tl->x - ThreeDObjects[Mission3dObject]->tl->x);
               float YDisplacementTemp1 = fabs (fplayer->tl->y - ThreeDObjects[Mission3dObject]->tl->y);
               float ZDisplacementTemp1 = fabs (fplayer->tl->z - ThreeDObjects[Mission3dObject]->tl->z);
               if (XDisplacementTemp1 < 40 && YDisplacementTemp1 < 40 && ZDisplacementTemp1 < 40)
                  { //@ Get here if we find an allied aircraft close enough to absorb half of our damage risk
                  CalculatedDamageDueToCurrentRisk *= 0.5; // A nearby ally shares our damage risk.
                  display ((char *)"CalcDamageRiskFromNearbyOpposition() Ally sharing helped.", LOG_MOST);
                  }
               else
                  { //@ Get here if no allied aircraft is close enough to share our damage risk
                  ; // Make no adjustment if this aircraft is too far away to share damage risk.
                  }
               }
            }
         }
      }
   }
if (CalculatedDamageDueToCurrentRisk > 0.0)
   {
   sprintf (DebugBuf, "CalcDamageRiskFromNearbyOpposition() Grand Total CalculatedDamageDuetoCurrentRisk = %f", CalculatedDamageDueToCurrentRisk);
   display (DebugBuf, LOG_MOST);
   }
} //@ end "CalcDamageRiskFromNearbyOpposition()"


void ConfigureOrdnanceForOnlineMissions()
{
int i2;
//@ Default to 4 missiles max (of each type) in this mission:
for (i2 = 0; i2 < missiletypes; i2 ++)
    {
    fplayer->missiles [i2] = 4; //@ Missiles for us
    }
//@ Now if our aircraft is not missile-capable, DELETE those missiles:
if (
    fplayer->id == FIGHTER_P38L      ||
    fplayer->id == FIGHTER_A6M2      ||
    fplayer->id == FIGHTER_F4U       ||
    fplayer->id == FIGHTER_F4F       ||
    fplayer->id == FIGHTER_F6F       ||
    fplayer->id == FIGHTER_P47D      ||
    fplayer->id == FIGHTER_P51D      ||
    fplayer->id == FIGHTER_FW190     ||
    fplayer->id == FIGHTER_IL16      ||
    fplayer->id == FIGHTER_FIATG55   ||
    fplayer->id == FIGHTER_ME109G    ||
    fplayer->id == FIGHTER_P39       ||
    fplayer->id == FIGHTER_P40       ||
    fplayer->id == FIGHTER_HURRICANE ||
    fplayer->id == FIGHTER_SPIT9     ||
    fplayer->id == FIGHTER_KI43      ||
    fplayer->id == FIGHTER_LA5       ||
    fplayer->id == FIGHTER_LA7       ||
    fplayer->id == FIGHTER_IL2       ||
    fplayer->id == FIGHTER_MACCIC202 ||
    fplayer->id == FIGHTER_TYPHOON   ||
    fplayer->id == FIGHTER_YAK1      ||
    fplayer->id == FIGHTER_N1K1      ||
    fplayer->id == FIGHTER_YAK9      ||
    fplayer->id == BOMBER_B29        ||
    fplayer->id == FIGHTER_DW520     ||
    fplayer->id == BOMBER_SB2C       ||
    fplayer->id == BOMBER_TBF        ||
    fplayer->id == FIGHTER_ME163     ||
    fplayer->id == FIGHTER_TEMPEST   ||
    fplayer->id == FIGHTER_D3A       ||
    fplayer->id == BOMBER_B5N        ||
    fplayer->id == BOMBER_DAUNTLESS  ||
    fplayer->id == FIGHTER_ME110     ||
    fplayer->id == BOMBER_DORNIER    ||
    fplayer->id == BOMBER_HE111      ||
    fplayer->id == BOMBER_JU88       ||
    fplayer->id == FIGHTER_KI84      ||
    fplayer->id == FIGHTER_KI61      ||
    fplayer->id == BOMBER_JU87       ||
    fplayer->id == BOMBER_B17        ||
    fplayer->id == BOMBER_B24        ||
    fplayer->id == BOMBER_G5M        ||
    fplayer->id == BOMBER_B25        ||
    fplayer->id == BOMBER_B26        ||
    fplayer->id == BOMBER_LANCASTER  ||
    fplayer->id == BOMBER_MOSQUITOB  ||
    fplayer->id == FIGHTER_GENERIC01 ||
    fplayer->id == FIGHTER_A6M5      ||
    fplayer->id == FIGHTER_SPIT5     ||
    fplayer->id == FIGHTER_P51B      ||
    fplayer->id == FIGHTER_P47B      ||
    fplayer->id == FIGHTER_ME109F    ||
    fplayer->id == FIGHTER_P38F

    )
   { //@ Get here if our aircraft is of WW2 vintage
   for (i2 = 0; i2 < missiletypes; i2 ++)
       { //@ Delete all missiles from WW2 aircraft
       fplayer->missiles [i2] = 0;
       }
   //@ Custom aircraft loadouts:
   //@ Permit WW2 aircraft to carry missiles in Racks 0 and 5 only
   for (i2 = 0; i2 < missiletypes; i2 ++)
       {
       if (i2 == 0)
          { //@ Rack0 = BOMB01
          if (fplayer->id == FIGHTER_P38L)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_A6M2)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_F4U)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_F4F)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_F6F)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_P47D)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_P51D)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_FW190)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_IL16)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_FIATG55)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_ME109G)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_P39)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_P40)
             {
             fplayer->missiles [i2] = 3;
             }
          if (fplayer->id == FIGHTER_HURRICANE)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_SPIT9)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_KI43)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_N1K1)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_YAK9)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_LA5)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_LA7)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_MACCIC202)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_TYPHOON)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_YAK1)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_DW520)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_SB2C)
             {
             fplayer->missiles [i2] = 4;
             }
          if (fplayer->id == BOMBER_TBF)
             {
             fplayer->missiles [i2] = 4;
             }
          if (fplayer->id == FIGHTER_ME163)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_TEMPEST)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_D3A)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == BOMBER_B5N)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == BOMBER_DAUNTLESS)
             {
             fplayer->missiles [i2] = 4;
             }
          if (fplayer->id == FIGHTER_ME110)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_DORNIER)
             {
             fplayer->missiles [i2] = 5;
             }
          if (fplayer->id == BOMBER_HE111)
             {
             fplayer->missiles [i2] = 12;
             }
          if (fplayer->id == BOMBER_JU88)
             {
             fplayer->missiles [i2] = 6;
             }
          if (fplayer->id == FIGHTER_KI84)
             {
             fplayer->missiles [i2] = 3;
             }
          if (fplayer->id == FIGHTER_KI61)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_GENERIC01)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_A6M5)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_SPIT5)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_P51B)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_P47B)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_ME109F)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_P38F)
             {
             fplayer->missiles [i2] = 1;
             }
          if (fplayer->id == FIGHTER_IL2)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == BOMBER_JU87)
             {
             fplayer->missiles [i2] = 4;
             }
          if (fplayer->id == BOMBER_G5M)
             {
             fplayer->missiles [i2] = 4;
             }
          if (fplayer->id == BOMBER_B25)
             {
             fplayer->missiles [i2] = 6;
             }
          if (fplayer->id == BOMBER_B26)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == BOMBER_B17)
             {
             fplayer->missiles [i2] = 15;
             }
          if (fplayer->id == BOMBER_MOSQUITOB)
             {
             fplayer->ammo = 2000;
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == BOMBER_LANCASTER)
             {
             fplayer->missiles [i2] = 22;
             }
          if (fplayer->id == BOMBER_B29)
             {
             fplayer->missiles [i2] = 30;
             }
           if (fplayer->id == BOMBER_B24)
             {
             fplayer->missiles [i2] = 16;
             }
          }
       //
       // Now degrade bombload of heavy bombers when launching
       // from forward airfields:
       //
       if (fplayer->missiles [i2] >= 6)
          { // Get here if we are flying a heavy bomber
          DetermineCurrentAirfield();
          if (AirfieldRequested == 1 && !LandedAtSafeSpeed)
             { //@ Get here when at HQ airfield. Degrade to 50%
             display ((char *)"ConfigureOrdnanceForOnlineMissions() in-flight: Degrading bomb load to 50%", LOG_MOST);
             fplayer->missiles [i2] /= 2;
             sprintf (DebugBuf, "Total bomb load now %d.", fplayer->missiles[i2]);
             display ((char *)DebugBuf, LOG_MOST);
             }
          else if (AirfieldRequested == 2 && !LandedAtSafeSpeed)
             { //@ Get here when at secondary airfield. Degrade to 75%
             display ((char *)"ConfigureOrdnamceForOnlineMissions() if-flight: Degrading bomb load to 75%", LOG_MOST);
             fplayer->missiles [i2] *= 3;
             fplayer->missiles [i2] /= 4;
             sprintf (DebugBuf, "Total bomb load now %d.", fplayer->missiles[i2]);
             display ((char *)DebugBuf, LOG_MOST);
             }
          if (AirfieldChosenForLanding == 1 && LandedAtSafeSpeed)
             { //@ Get here when at HQ airfield. Degrade to 50%
             display ((char *)"ConfigureOrdnanceForOnlineMissions() landed: Degrading bomb load to 50%", LOG_MOST);
             fplayer->missiles [i2] /= 2;
             sprintf (DebugBuf, "Total bomb load now %d.", fplayer->missiles[i2]);
             display ((char *)DebugBuf, LOG_MOST);
             }
          else if (AirfieldChosenForLanding == 2 && LandedAtSafeSpeed)
             { //@ Get here when at secondary airfield. Degrade to 75%
             display ((char *)"ConfigureOrdnamceForOnlineMissions() landed: Degrading bomb load to 75%", LOG_MOST);
             fplayer->missiles [i2] *= 3;
             fplayer->missiles [i2] /= 4;
             sprintf (DebugBuf, "Total bomb load now %d.", fplayer->missiles[i2]);
             display ((char *)DebugBuf, LOG_MOST);
             }
          }
       if (i2 == 5)
          { //@ Rack5 = DFM Rockets
          if (fplayer->id == FIGHTER_P38L)
             {
             fplayer->missiles [i2] = 10;
             }
          if (fplayer->id == FIGHTER_A6M2)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_F4U)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == FIGHTER_F4F)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_F6F)
             {
             fplayer->missiles [i2] = 6;
             }
          if (fplayer->id == FIGHTER_P47D)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == FIGHTER_P51D)
             {
             fplayer->missiles [i2] = 6;
             }
          if (fplayer->id == FIGHTER_FW190)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_IL16)
             {
             fplayer->missiles [i2] = 6;
             }
          if (fplayer->id == FIGHTER_FIATG55)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_ME109G)
             {
             fplayer->missiles [i2] = 2;
             }
          if (fplayer->id == FIGHTER_P39)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_P40)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_HURRICANE)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_SPIT9)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_KI43)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_N1K1)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_YAK9)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_LA5)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_LA7)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_IL2)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == BOMBER_JU87)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_G5M)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_B25)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == BOMBER_B26)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_B17)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_B24)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_LANCASTER)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_MOSQUITOB)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == FIGHTER_MACCIC202)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_TYPHOON)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == FIGHTER_YAK1)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_B29)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_DW520)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_SB2C)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == BOMBER_TBF)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == FIGHTER_ME163)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_TEMPEST)
             {
             fplayer->missiles [i2] = 8;
             }
          if (fplayer->id == FIGHTER_D3A)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_B5N)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_DAUNTLESS)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_ME110)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_DORNIER)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_HE111)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == BOMBER_JU88)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_KI84)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_KI61)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_GENERIC01)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_A6M5)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_SPIT5)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_P51B)
             {
             fplayer->missiles [i2] = 4;
             }
          if (fplayer->id == FIGHTER_P47B)
             {
             fplayer->missiles [i2] = 6;
             }
          if (fplayer->id == FIGHTER_ME109F)
             {
             fplayer->missiles [i2] = 0;
             }
          if (fplayer->id == FIGHTER_P38F)
             {
             fplayer->missiles [i2] = 6;
             }
          }
       }
   }
} //@ end ConfigureOrdnanceForOnlineMissions()


//@
//@ DetermineCurrentAirfield()
//@
//@ This function will populate the value of "AirfieldChosenForLanding"
//@ as follows:
//@
//@   0 = No airfield has been chosen for landing (player is in flight).
//@   1 = Landed at Blue1 (HQ)
//@   2 = Landed at Blue2activate
//@   3 = Landed at Blue3
//@   4 = Landed at Red1 (HQ)
//@   5 = Landed at Red2
//@   6 = Landed at Red3
//@   7 = Landed at undefined (Neutral) airfield
//@
void DetermineCurrentAirfield()
{
if (fplayer->tl->y > (SeaLevel + 1000))
   { //@ Get here if aircraft is still in flight
   AirfieldChosenForLanding = 0;
   return;
   }
//@ Get here if we've landed somewhere.
if (fplayer->tl->z >10.0)
   { //@ Get here if our Z position is too high for strategic line
   AirfieldChosenForLanding = 7;
   return;
   }
if (fplayer->tl->z < -10.0)
   { //@ Get here if our Z position is too low for strategic line.
   AirfieldChosenForLanding = 7;
   return;
   }
//@ Get here if Z position is inline with strategic airfields.
if (fplayer->tl->x < -1500.0)
   { //@ Get here if X position is too low for any strategic airields
   AirfieldChosenForLanding = 7;
   return;
   }
if (fplayer->tl->x > 1500.0)
   { //@ Get here if X position is too low for any strategic airields
   AirfieldChosenForLanding = 7;
   return;
   }
if (fplayer->tl->x > 1100.0)
   { //@ X position is between 1100 and 1500. Must be Red3.
   AirfieldChosenForLanding = 6;
   return;
   }
if (fplayer->tl->x > 600.0)
   { //@ X position is between 600 and 1100. Must be Red2.
   AirfieldChosenForLanding = 5;
   return;
   }
if (fplayer->tl->x > 100.0)
   { //@ X position is between 100 and 600. Must be Red1.
   AirfieldChosenForLanding = 4;
   return;
   }
if (fplayer->tl->x > -500.0)
   { //@ X position is between -500 and +100. Must be Blue1
   AirfieldChosenForLanding = 1;
   return;
   }
if (fplayer->tl->x > -1000.0)
   { //@ X position is between -1000 and -500. Must be Blue2
   AirfieldChosenForLanding = 2;
   return;
   }
else
   { //@ X position is less than -1000. Must be Blue3.
   AirfieldChosenForLanding = 3;
   return;
   }
} //@ end DetermineCurrentAirfield()


//@
//@ LoadVariablesFromNetworkApiPacket()
//@
//@ Get member values from global struct "InPacket" of type "LacUdpApiPacket"
//@ and store them into appropriate variables to represent the
//@ remote aircraft within this mission. The opponent in this mission
//@ can always be addressed as ThreeDObjects[PlayerNumber], whose individual elements
//@ can be accessed through the familiar "pointer" notation like this:
//@
//@ ThreeDObjects[PlayerNumber]->tl->x
//@
//@
void LoadVariablesFromNetworkApiPacket(int timer)
{
   //@ Local Variables:
   static unsigned char BlueTeamAirfieldDestroyedNotificationCount = 0.0;
   static unsigned char RedTeamAirfieldDestroyedNotificationCount = 0.0;
   unsigned char PlayerNumber;
   //@ Access the global, external structure of type "LacUdpApiPacket" named "InPacket"
   extern LacUdpApiPacket InPacket;
   display ((char *) "LoadVariablesFromNetworkApiPacket()", LOG_NET);
   //@ Create some handy local variables:

   if (InPacket.NetworkApiVersion != NetworkApiVersion)
      {
      //@
      //@ Get here if we ever receive an incoming UDP packet on
      //@ on the expected port, but it does not declare the same
      //@ NetworkApiVersion number.
      //@
      display ((char *)"LoadVariablesFromNetworkApiPacket() discarded a UDP packet.", LOG_ERROR);
      display ((char *)"Reason: Unexpected NetworkApiVersionNumber:", LOG_ERROR);
      sprintf (DebugBuf, "We are using NetworkApiVersion %d", NetworkApiVersion);
      display (DebugBuf, LOG_ERROR);
      sound->setVolume (SOUND_BEEP1, 80);
      sound->play (SOUND_BEEP1, false);
      if (NetworkApiVersion < InPacket.NetworkApiVersion)
         { //@ Get here if somebody on the network is using a newer protocol version than we are
         sprintf (SystemMessageBufferA, "PLAYER %d HAS NEWER LAC. YOU SHOULD UPGRADE.", InPacket.UdpObjPlayerNumber);
         NewSystemMessageNeedsScrolling = true;
         sprintf (DebugBuf, "We received an InPacket using newer NetworkApiVersion %d", InPacket.NetworkApiVersion);
         display (DebugBuf, LOG_ERROR);
         display ((char *)"This means that you probably need to download a newer version of LAC for compatibility.", LOG_ERROR);
         }
      else
         { //@ Get here if somebody on the network is using an older protocol version than we are.
         sprintf (SystemMessageBufferA, "PLAYER %d HAS OLDER LAC. URGE HIM TO UPGRADE.", InPacket.UdpObjPlayerNumber);
         NewSystemMessageNeedsScrolling = true;
         sprintf (DebugBuf, "We received an InPacket using older NetworkApiVersion %d from player %d", InPacket.NetworkApiVersion, InPacket.UdpObjPlayerNumber);
         display (DebugBuf, LOG_ERROR);
         display ((char *)"Please inform all players that you have upgraded to a newer version of LAC for compatibility.", LOG_ERROR);
         }
      return;
      }
   NetworkOpponent = 1; //@ Inform AI logic to stop AI maneuovers because we have a sentient.
   //@
   //@ Load PlayerNumber from the received InPacket
   //@ so that each incoming packet will affect the appropriate
   //@ new mission peer aircraft as predecessors are shot down:
   //@
   PlayerNumber = InPacket.UdpObjPlayerNumber;
   if (PlayerNumber > 10)
      { // If InPacket has PlayererNumber > 10 here, it is corrupt. Discard it to avoid segmentation errors.
      //@
      //@ We should never see a value of "PlayerNumber" greater than 10 here.
      //@ But from time to time, possibly due to errors in the GunCamera player,
      //@ we see numbers that are out of range. This causes segmentation
      //@ errors because we use "PlayerNumber" hereafter to index into
      //@ arrays, the smallest of which has just 11 entries. Accordingly,
      //@ this InPacket will be discarded.
      //@
      //@ Note, however, that this approach will prevent future missions
      //@ from exceeding 10 Sentient players:
      //@
      sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket() PlayerNumber out of range. Got: %d", PlayerNumber);
      display (DebugBuf, LOG_MOST);
      display ((char *)"LoadVariablesFromNetworkApiPacket(): Corrupt InPacket discarded.", LOG_MOST);
      InPacket.UdpObjPlayerNumber = 1; //@ Ensure no corrupt value is left over.
      return; // If missions are ever expanded beyond 10 players this will need to change.
      }
   //@
   //@ Get here after determining that InPacket is completely valid.
   //@
   NewestInPacketId = PlayerNumber;
   //@
   //@ Some missions may need a "Mission Commander". This block of code will help
   //@ choose the Mission Commander, defined as the player that has recently
   //@ sent an InPacket with the highest value of UdpObjPlayerNumber.
   //@
   if (NewestInPacketId > HighestRecentMyNetworkId)
      { //@ Get here whenever we receive the highest network player number since HighestRecentMyNetworkId was reset.
      HighestRecentMyNetworkId = NewestInPacketId;
      MissionCommanderCandidate = HighestRecentMyNetworkId; //@ In case this mission needs help choosing mission Commander
      }
   sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket() PlayerNumber= %d", PlayerNumber);
   display (DebugBuf, LOG_NET);
   sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket() SentientCount = %d", ThreeDObjects[PlayerNumber]->Sentient);
   display (DebugBuf, LOG_NET);
   if (ThreeDObjects[PlayerNumber]->Sentient > 0 && ThreeDObjects[PlayerNumber]->Sentient <= 10)
      { //@ Help other logic determine that this really is a Sentient sending a reasonable number of packets.
      ThreeDObjects[PlayerNumber]->Sentient++; //@ Higher counts confirm that this really is a Sentient still alive.
      if (ThreeDObjects[PlayerNumber]->Sentient == 7) //@ 7 packets in a row. Not too many, not too few....
         { //@ Get here when we're sure a new Sentient has entered the mission
         //@
         //@ This is a good place to re-initialize the corresponding player to prevent
         //@ the occasional "mismatch" of rendering model, durability, etc. that
         //@ has sometimes been left over from bot logic:
         //@
         ThreeDObjects[PlayerNumber]->newinit (ThreeDObjects[PlayerNumber]->id, 0, 1200);
         }
      }
   if (ThreeDObjects[PlayerNumber]->Sentient < 2)
      { //@ Get here if We haven't received at least 2 InPackets from this Network peer
      ThreeDObjects[PlayerNumber]->Sentient = 2; //@ Make sure this test is true only for the first packet from this peer
      return; // Discard the first packet.
      }
   //@
   //@ Preserve fundamental Aerodynamic parameters for use by this aircraft
   //@ between InPackets:
   //@
   ThreeDObjects[PlayerNumber]->AileronFromPriorInPacket =  InPacket.UdpObjAileron;
   ThreeDObjects[PlayerNumber]->ElevatorFromPriorInPacket = InPacket.UdpObjElevator;
   ThreeDObjects[PlayerNumber]->RudderFromPriorInPacket = InPacket.UdpObjRudder;
   ThreeDObjects[PlayerNumber]->ThrustFromPriorInPacket = InPacket.UdpObjThrust;

   //@ Load peer aircraft type from InPacket:
   ThreeDObjects[PlayerNumber]->id = (int)InPacket.UdpObjVehicle;
   //@ Calculate XYZ distance this object has travelled since prior packet:
   NetDeltaX[PlayerNumber] = InPacket.UdpObjXPosition - NetworkApiPriorXPosition[PlayerNumber];
   NetDeltaY[PlayerNumber] = InPacket.UdpObjYPosition - NetworkApiPriorYPosition[PlayerNumber];
   NetDeltaZ[PlayerNumber] = InPacket.UdpObjZPosition - NetworkApiPriorZPosition[PlayerNumber];


   //@ Calculate XYZ Deviation of actual position from predicted position:
   NetXErr[PlayerNumber] = InPacket.UdpObjXPosition - ThreeDObjects[PlayerNumber]->tl->x;
   NetYErr[PlayerNumber] = InPacket.UdpObjYPosition - ThreeDObjects[PlayerNumber]->tl->y;
   NetZErr[PlayerNumber] = InPacket.UdpObjZPosition - ThreeDObjects[PlayerNumber]->tl->z;
   //@
   //@ Now we break the thrust processing logic into various segments depending upon whether
   //@ the object's direction of X and Z travel are positive or negative and whether the object
   //@ went too far or not far enough in those dimensions during the prior inter-packet interval:
   //@
   if (NetDeltaX[PlayerNumber] >= 0)
      { //@ Get here if object's direction of X travel is positive
      if (NetXErr[PlayerNumber] <= 0)
         { //@ Get here if object's direction of X travel is positive AND we travelled too far in "X"
         ThrustFactor[PlayerNumber] -= fabs(NetXErr[PlayerNumber]) * 0.20;
         }
      else
         { //@ Get here if object's direction of X travel is positive AND we didn't travel far enough in "X"
         ThrustFactor[PlayerNumber] += fabs(NetXErr[PlayerNumber]) * 0.20;
         }
      }
   else
      { //@ Get here if object's direction of X travel is negative
      if (NetXErr[PlayerNumber] <= 0)
         { //@ Get here if object's direction of X travel is negative AND we travelled too far in "X"
         ThrustFactor[PlayerNumber] += fabs(NetXErr[PlayerNumber]) * 0.20;
         }
      else
         { //@ Get here if object's direction of X travel is negative AND we didn't travel far enough in "Y"
         ThrustFactor[PlayerNumber] -= fabs(NetXErr[PlayerNumber]) * 0.20;
         }
      }
   if (NetDeltaZ[PlayerNumber] >= 0)
      { //@ Get here if object's direction of Z travel is positive
      if (NetZErr[PlayerNumber] <= 0)
         { //@ Get here if object's direction of Z travel is positive AND we travelled too far in "Z"
         ThrustFactor[PlayerNumber] -= fabs(NetZErr[PlayerNumber]) * 0.20;
         }
      else
         { //@ Get here if object's direction of X travel is positive AND we didn't travel far enough in "X"
         ThrustFactor[PlayerNumber] += fabs(NetZErr[PlayerNumber]) * 0.20;
         }
      }
   else
      { //@ Get here if object's direction of Z travel is negative
      if (NetZErr[PlayerNumber] <= 0)
         { //@ Get here if object's direction of X travel is negative AND we travelled too far in "X"
         ThrustFactor[PlayerNumber] += fabs(NetZErr[PlayerNumber]) * 0.20;
         }
      else
         { //@ Get here if object's direction of X travel is negative AND we didn't travel far enough in "Y"
         ThrustFactor[PlayerNumber] -= fabs(NetZErr[PlayerNumber]) * 0.20;
         }
      }
   //@ Load Thrust of opposing aircraft from InPacket and adjust to correct for Deviation since last InPacket:
   //@ Now assert a steady, reasonable limit on "ThrustFactor":
   if (ThrustFactor[PlayerNumber] > 2.0)
      {
      ThrustFactor[PlayerNumber] = 2.0;
      }
   if (ThrustFactor[PlayerNumber] < -0.5)
      {
      ThrustFactor[PlayerNumber] = -0.5;
      }
   ThreeDObjects[PlayerNumber]->thrust = InPacket.UdpObjThrust * (1.0 + ThrustFactor[PlayerNumber]);  //@ Adjust received thrust setting according to recent thrust history errors...
   ThreeDObjects[PlayerNumber]->recthrust = InPacket.UdpObjThrust * (1.0 + ThrustFactor[PlayerNumber]);

   //@ Load XYZ position of opposing aircraft from InPacket:
   ThreeDObjects[PlayerNumber]->tl->x = InPacket.UdpObjXPosition;
   ThreeDObjects[PlayerNumber]->tl->y = InPacket.UdpObjYPosition;
   ThreeDObjects[PlayerNumber]->tl->z = InPacket.UdpObjZPosition;
   //@ Load orientation angles of opposing aircraft from InPacket:
   ThreeDObjects[PlayerNumber]->gamma = InPacket.UdpObjGamma;
   ThreeDObjects[PlayerNumber]->phi   = InPacket.UdpObjPhi;
   ThreeDObjects[PlayerNumber]->theta = InPacket.UdpObjTheta;
   //@ Load velocity of opposing aircraft from InPacket:
   ThreeDObjects[PlayerNumber]->realspeed = InPacket.UdpObjSpeed;
   ThreeDObjects[PlayerNumber]->elevatoreffect = InPacket.UdpObjElevator;
   ThreeDObjects[PlayerNumber]->recelevatoreffect = InPacket.UdpObjElevator;
   ThreeDObjects[PlayerNumber]->ruddereffect   = InPacket.UdpObjRudder;
   ThreeDObjects[PlayerNumber]->recruddereffect   = InPacket.UdpObjRudder;
   ThreeDObjects[PlayerNumber]->rolleffect     = InPacket.UdpObjAileron;
   ThreeDObjects[PlayerNumber]->recrolleffect     = InPacket.UdpObjAileron;
   ProcessUdpObjFlightDetails();
   //@ Now preserve PlayerNumber, X, Y, and Z Position and timer value of this player to serve as "prior" information next time around:
   NetworkApiPriorXPosition[PlayerNumber] = InPacket.UdpObjXPosition;
   NetworkApiPriorYPosition[PlayerNumber] = InPacket.UdpObjYPosition;
   NetworkApiPriorZPosition[PlayerNumber] = InPacket.UdpObjZPosition;
   NetworkApiPriorTimer[PlayerNumber]     = timer;
   if (InPacket.UdpObjDamageId == MyNetworkId)
      { // Get here if received damage claim addresses this human player
      ThreeDObjects[0]->Durability -= InPacket.UdpObjDamageAmount; // Damage this player
      sprintf (SystemMessageBufferA, "PLAYER %d DAMAGED YOUR AIRCRAFT.", PlayerNumber);
      NewSystemMessageNeedsScrolling = true;
      }
   else if (InPacket.UdpObjDamageAmount > 0.0)
      { // Get here if received damage claim addresses some other bot or player or mission object
      ThreeDObjects[InPacket.UdpObjDamageId]->Durability -= InPacket.UdpObjDamageAmount; // Damage addressed mission object
      if (InPacket.UdpObjDamageId > 0 && InPacket.UdpObjDamageId <=10)
         { // Get here if the damaged object was an aircraft
         if (InPacket.UdpObjDamageAmount < 1000)
            {
            sprintf (SystemMessageBufferA, "AIRCRAFT %d DAMAGED AIRCRAFT %d.", PlayerNumber, InPacket.UdpObjDamageId);
            }
         else
            {
            sprintf (SystemMessageBufferA, "AIRCRAFT %d DESTROYED AIRCRAFT %d.", PlayerNumber, InPacket.UdpObjDamageId);
            }
         NewSystemMessageNeedsScrolling = true;
         }
       else if (InPacket.UdpObjDamageId >= 11)
         { // Get here if the damaged item was NOT an aircraft
         //@
         //@ Now determine if this InPacket is claiming so much damage that it
         //@ is signalling us that it has definitely destroyed the target
         //@ object.
         //@
         if (
             (InPacket.UdpObjDamageAmount < 450000) &&
             (InPacket.UdpObjDamageAmount < ThreeDObjects[InPacket.UdpObjDamageId]->Durability)
            )
            { //@ Get here if damage did not destroy the object
            if (
                  (
                  ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_AIRFIELD00 ||
                  ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_BATTLESHIP
                  )
                &&
                  (
                  !(MyNetworkId%2)
                  )
                )
                { //@ Get here if any BlueTeam HQ airfield facility or battleship has been damaged.
                if (InPacket.UdpObjDamageAmount > 2000)
                   { //@ Get here if the damage was big enough to trigger explosion sounds
                   float XDistance = fabs(fplayer->tl->x - ThreeDObjects[InPacket.UdpObjDamageId]->tl->x);
                   float YDistance = fabs(fplayer->tl->y - ThreeDObjects[InPacket.UdpObjDamageId]->tl->y);
                   float ZDistance = fabs(fplayer->tl->z - ThreeDObjects[InPacket.UdpObjDamageId]->tl->z);
                   float Distance = XDistance + YDistance + ZDistance;
                   int Volume = 16384 / ((int)Distance * Distance);
                   if (Volume > 126)
                      {
                      Volume = 126;
                      }
                   sound->setVolume (SOUND_EXPLOSION1, Volume);
                   sound->play (SOUND_EXPLOSION1, false);
                   sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): Explosion of %f claimed vs resource %d. Remaining strength = %f", InPacket.UdpObjDamageAmount, InPacket.UdpObjDamageId, ThreeDObjects[InPacket.UdpObjDamageId]->Durability);
                   display (DebugBuf, LOG_MOST);
                   }
                }
            if (
                  (
                  ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_AIRFIELD00 ||
                  ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_BATTLESHIP
                  )
                &&
                  (
                  (MyNetworkId%2)
                  )
                )
               { //@ Get here if any RedTeam HQ airfield facility or battleship has been damaged.
               if (InPacket.UdpObjDamageAmount > 2000)
                  { //@ Get here if the damage was big enough to trigger explosion sounds
                  float XDistance = fabs(fplayer->tl->x - ThreeDObjects[InPacket.UdpObjDamageId]->tl->x);
                  float YDistance = fabs(fplayer->tl->y - ThreeDObjects[InPacket.UdpObjDamageId]->tl->y);
                  float ZDistance = fabs(fplayer->tl->z - ThreeDObjects[InPacket.UdpObjDamageId]->tl->z);
                  float Distance = XDistance + YDistance + ZDistance;
                  int Volume = 16384 / ((int)Distance * Distance);
                  if (Volume > 126)
                     {
                     Volume = 126;
                     }
                  sound->setVolume (SOUND_EXPLOSION1, Volume);
                  sound->play (SOUND_EXPLOSION1, false);
                  }
               }
            display ((char *)"Next message is from LoadVariablesFromNetworkApiPacket()", LOG_MOST);
            display (SystemMessageBufferA, LOG_MOST);
            NewSystemMessageNeedsScrolling = true;
            } //@ end "Get here if damage did not destroy the object"
         else
            { //@ Get here if damage destroyed the object. Make SURE destroyed object is NOT selected!
            if (SelectedMissionTarget == InPacket.UdpObjDamageId)
               {  //@ Get here if we just learned of an InPacket destroying the selected object.
               event_targetNextRed(); //@ Change target selection to something else to avoid segmentation errors.
               }
            sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket() InPacket compelled destruction of object %d", InPacket.UdpObjDamageId);
            display (DebugBuf, LOG_MOST);
            ThreeDObjects[InPacket.UdpObjDamageId]->Durability = -4000; //@ Standardize Durability of destroyed airfields and battleships.
            if ((ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_BATTLESHIP) && (!(InPacket.UdpObjDamageId%2)))
               { //@ Get here if the destroyed object was the BlueTeam Battleship
               display ((char *)"LoadVariablesFromNetworkApiPacket(): BlueTeam battleship destroyed.", LOG_MOST);
               //@ Inflict damage on BlueTeam HQ airfield due to loss of battleship and to trigger static update for network peers,
               //@ but only if two conditions are met: BlueTeam HQ is NOT heavily damaged, and We haven't already done this several times before:
               bool Condition1 = false; //@ will be true if BlueHQ is NOT heavily damaged.
               bool Condition2 = false; //@ will be true if we haven't already inflicted this damage several times before.
               sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): ThreeDObjects[MissionObjectHqBlue]->Durability = %f.", ThreeDObjects[MissionObjectHqBlue]->Durability);
               display (DebugBuf, LOG_MOST);
               sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): ThreeDObjects[MissionObjectHqBlue]->maxDurability = %f.", ThreeDObjects[MissionObjectHqBlue]->maxDurability);
               display (DebugBuf, LOG_MOST);
               if ((ThreeDObjects[MissionObjectHqBlue]->Durability) > ((ThreeDObjects[MissionObjectHqBlue]->maxDurability) * 0.70))
                  { //@ Get here if BlueHQ is NOT heavily damaged
                  Condition1 = true;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition1 = true.", LOG_MOST);
                  }
               else
                  { //@ Get here if BlueHq is already heavily damaged
                  Condition1 = false;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition1 = false.", LOG_MOST);
                  }
               if (BattleshipSunkAlertCountBlue <= 2)
                  { //@ Get here if we have not already inflicted this extra damage at least twice
                  Condition2 = true;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition2 = true.", LOG_MOST);
                  }
               else
                  { //@ Get here if we have already inflicted this extra damage at least twice.
                  Condition2 = false;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition2 = false.", LOG_MOST);
                  }
               if (Condition1 && Condition2)
                  {  //@ Get here if BlueTeam HQ has not already been heavily damaged and has not yet been notified a lot.
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Dropping BlueHQ durability to 69%.", LOG_MOST);
                  ThreeDObjects[MissionObjectHqBlue]->Durability = ((ThreeDObjects[MissionObjectHqBlue]->maxDurability) * 0.69);
                  sprintf (SystemMessageBufferA, "BLUE TEAM BATTLESHIP DESTROYED.");
                  NewSystemMessageNeedsScrolling = true;
                  }
               BattleshipSunkAlertCountBlue++;
               }
            if ((ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_BATTLESHIP) && (InPacket.UdpObjDamageId%2))
               { //@ Get here if the destroyed objec was the RedTeam Battleship
               display ((char *)"LoadVariablesFromNetworkApiPacket(): RedTeam battleship destroyed.", LOG_MOST);
               //@ Inflict damage on RedTeam HQ airfield due to loss of battleship and to trigger static update for network peers,
               //@ but only if two conditions are met: RedTeam HQ is NOT heavily damaged, and We haven't already done this several times before:
               bool Condition1 = false; //@ will be true if RedHQ is NOT heavily damaged.
               bool Condition2 = false; //@ will be true if we haven't already inflicted this damage several times before.
               sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): ThreeDObjects[MissionObjectHqRed]->Durability = %f.", ThreeDObjects[MissionObjectHqRed]->Durability);
               display (DebugBuf, LOG_MOST);
               sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): ThreeDObjects[MissionObjectHqRed]->maxDurability = %f.", ThreeDObjects[MissionObjectHqRed]->maxDurability);
               display (DebugBuf, LOG_MOST);
               if ((ThreeDObjects[MissionObjectHqRed]->Durability) > ((ThreeDObjects[MissionObjectHqRed]->maxDurability) * 0.70))
                  { //@ Get here if RedHQ is NOT heavily damaged
                  Condition1 = true;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition1 = true.", LOG_MOST);
                  }
               else
                  { //@ Get here if RedHq is already heavily damaged
                  Condition1 = false;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition1 = false.", LOG_MOST);
                  }
               if (BattleshipSunkAlertCountRed <= 2)
                  { //@ Get here if we have not already inflicted this extra damage at least twice
                  Condition2 = true;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition2 = true.", LOG_MOST);
                  }
               else
                  { //@ Get here if we have already inflicted this extra damage at least twice.
                  Condition2 = false;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Condition2 = false.", LOG_MOST);
                  }
               if (Condition1 && Condition2)
                  {  //@ Get here if RedTeam HQ has not already been heavily damaged and has not yet been notified a lot.
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): Dropping RedHQ durability to 69%.", LOG_MOST);
                  ThreeDObjects[MissionObjectHqRed]->Durability = ((ThreeDObjects[MissionObjectHqRed]->maxDurability) * 0.69);
                  sprintf (SystemMessageBufferA, "RED TEAM BATTLESHIP DESTROYED.");
                  NewSystemMessageNeedsScrolling = true;
                  }
               BattleshipSunkAlertCountRed++;
               }
            if (InPacket.UdpObjDamageId%2)
               { //@ The destroyed object belongs to RedTeam
               if (ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_AIRFIELD00)
                  { //@ Get here if the destroyed object is a RedTeam airfield
                  sprintf (SystemMessageBufferA, "A REDTEAM AIRFIELD HAS BEEN DESTROYED.");
                  NewSystemMessageNeedsScrolling = true;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): InPacket says A RedTeam airfield has been destroyed.", LOG_MOST);
                  if (MyNetworkId%2)
                     { //@ Get here if player is a member of RedTeam
                     IffOnOff = 0; // Temporarily disable IFF. (Player can over-ride.)
                     RadarOnOff = 0; // Temporarily disable RADAR. (Player can over-ride.)
                     }
                   RedTeamAirfieldDestroyedNotificationCount++;
                   sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): RedTeamAirfieldDestroyedNotificationCount incremented to %d", RedTeamAirfieldDestroyedNotificationCount);
                   display (DebugBuf, LOG_MOST);
                   if (RedTeamAirfieldDestroyedNotificationCount > 12)
                      { //@ Get here a minute or two after the last airfield was destroyed. Reset timer for its next use.
                      RedTeamAirfieldDestroyedNotificationCount = 0;
                      }
                   if (RedTeamAirfieldDestroyedNotificationCount < 8)
                     {
                     //@
                     //@ This is a good time to help other players, who could possibly have missed
                     //@ the news that the mission is over, to get the message. Accordingly, we
                     //@ will claim to have destroyed the RedTeam HQ ourself, causing our own
                     //@ network logic to repeatedly send packets alerting others of the destruction:
                     //@
                     ThreeDObjects[InPacket.UdpObjDamageId]->DamageInNetQueue = 300000; // Compel repetition of airfield-destroying damage
                     if (RedTeamAirfieldDestroyedNotificationCount >= 7)
                        { //@ Get here after this destruction event has been very well propogated across the network.
                        // Reset all memory of this destruction event to prevent its further propogation.
                        ThreeDObjects[InPacket.UdpObjDamageId]->DamageInNetQueue = 0.0;
                        DamageToClaim = 0.0;
                        MissionAircraftDamaged = 0;
                        }
                     }
                  }
               }
            else
               { //@ The destroyed object belongs to BlueTeam
               if (ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_AIRFIELD00)
                  { //@ Get here if the destroyed object is a BlueTeam airfield
                  sprintf (SystemMessageBufferA, "A BLUETEAM AIRFIELD HAS BEEN DESTROYED.");
                  NewSystemMessageNeedsScrolling = true;
                  display ((char *)"LoadVariablesFromNetworkApiPacket(): InPacket says A BlueTeam airfield has been destroyed.", LOG_MOST);
                  if ((MyNetworkId%2) == 0)
                     { //@ Get here if player is a member of BlueTeam
                     IffOnOff = 0; // Temporarily disable IFF (Player can over-ride.)
                     RadarOnOff = 0; // Temporarily disable RADAR (Player can over-ride.)
                     }
                   BlueTeamAirfieldDestroyedNotificationCount++;
                   sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket(): BlueTeamAirfieldDestroyedNotificationCount incremented to %d", BlueTeamAirfieldDestroyedNotificationCount);
                   display (DebugBuf, LOG_MOST);
                   if (BlueTeamAirfieldDestroyedNotificationCount > 12)
                      { //@ Get here a minute or two after the last airfield was destroyed. Reset timer for its next use.
                      BlueTeamAirfieldDestroyedNotificationCount = 0;
                      }
                   if (BlueTeamAirfieldDestroyedNotificationCount < 8)
                     {
                     //@
                     //@ This is a good time to help other players, who could possibly have missed
                     //@ the news that the mission is over, to get the message. Accordingly, we
                     //@ will claim to have destroyed the BlueTeam HQ ourself, causing our own
                     //@ network logic to repeatedly send packets alerting others of the destruction:
                     //@
                     display ((char *)"LoadVariablesFromNetworkApiPacket(): Compelling repetition of BlueTeamHQ destruction claim across network.", LOG_MOST);
                     ThreeDObjects[InPacket.UdpObjDamageId]->DamageInNetQueue = 300000; // Compel repetition of airfield-destroying damage
                     if (BlueTeamAirfieldDestroyedNotificationCount >= 7)
                        { //@ Get here after this destruction event has been very well propogated across the network.
                        // Reset all memory of this destruction event to prevent its further propogation.
                        ThreeDObjects[InPacket.UdpObjDamageId]->DamageInNetQueue = 0.0;
                        DamageToClaim = 0.0;
                        MissionAircraftDamaged = 0;
                        }
                     }
                  }
               }
            } //@ end "Get here if damage destroyed the object"
         } //@ end "Get here if the damaged item was NOT an aircraft"
      } //@ end "Get here if received damage claim addresses some other bot or player or mission object"
   if (InPacket.UdpObjDamageAmount < 0.0)
      { // Get here if received damage represents a static update
      //@ sprintf (DebugBuf, "LoadVariablesFromNetworkApiPacket() DebugRjb180530 Player %d Static Update reports Resource %d at %f.", PlayerNumber, InPacket.UdpObjDamageId, InPacket.UdpObjDamageAmount);
      //@ display (DebugBuf, LOG_MOST);
      InPacket.UdpObjDamageAmount *= -1.0; //@ The minus sign is just a flag that we don't want anymore.
      //@
      //@ Determine if this static update indicates an airfield with strength greater than 15% of max but matching a field that we
      //@ know has no battleship:
      //@
      if (ThreeDObjects[InPacket.UdpObjDamageId]->Durability > (AIRFIELDMAXDURABILITY * 0.15))
         { //@ Get here if this static update indicates any object with strength greater than 15% of max for an airfield
         if (
               (!(InPacket.UdpObjDamageId %2)) &&
               (ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_AIRFIELD00) &&
               (CurrentMissionNumber == MISSION_NETWORKBATTLE01 || CurrentMissionNumber == MISSION_NETWORKBATTLE03)
            )
            { //@ Get here if this static update indicates BlueTeam airfield has strength that cannot be maintained without a battleship
            if (!ThreeDObjects [InPacket.UdpObjDamageId]->active)
               { //@ Get here if we know that the BlueTeam battleship has been destroyed
               ThreeDObjects[InPacket.UdpObjDamageId]->DamageInNetQueue = 299000; //@ Inform everybody that BlueTeam battleship has been destroyed.
               display ((char *)"LoadVariablesFromNetworkApiPacket() Informing all that BlueTeam battleship has been destroyed. DamageInNetQueue = 299000.", LOG_MOST);
               }
            }
         else if (
                    (InPacket.UdpObjDamageId %2) &&
                    (ThreeDObjects[InPacket.UdpObjDamageId]->id == STATIC_AIRFIELD00) &&
                    (CurrentMissionNumber == MISSION_NETWORKBATTLE01 || CurrentMissionNumber == MISSION_NETWORKBATTLE03)
                 )

            { // Get here if this static update indicates RedTeam airfield has strength that cannot be maintained without a battleship
            if (!ThreeDObjects [InPacket.UdpObjDamageId]->active)
               { //@ Get here if we know that the RedTeam battleship has been destroyed
               ThreeDObjects[InPacket.UdpObjDamageId]->DamageInNetQueue = 299000; //@ Inform everybody that RedTeam battleship has been destroyed.
               display ((char *)"LoadVariablesFromNetworkApiPacket() Informing all that RedTeam battleship has been destroyed. DamageInNetQueue = 299000.", LOG_MOST);
               }
            }
         }
      if (InPacket.UdpObjDamageAmount < ThreeDObjects[InPacket.UdpObjDamageId]->Durability)
         { //@ Get here if this damage status report reveals a more damaged facility than we had already known about.
         ThreeDObjects[InPacket.UdpObjDamageId]->Durability = InPacket.UdpObjDamageAmount; // Update addressed 3d Object with lower static value.
         }
      }
} //@ end LoadVariablesFromNetworkApiPacket()




//@
//@ MilestoneCorrectionCheck()
//@
//@ This function should be invoked once each second by any mission that handles
//@ MissionChronoMilestones. It decrements and tests a global long int timer named
//@ "MilestoneCorrectionTimer". Normally that timer value has an extremely high
//@ value, so it never underflows. However, if network logic determines that an
//@ InPacket has been received with an erroneous value of MissionChronoMilestone,
//@ that timer is given a low value. When it underflows as a consequence of this
//@ function's regular invocation, a new Morse Code ChronoMilestone message is
//@ transmitted to correct the error among all players. The InPacket logic assigns
//@ unique timer values to each of the 10 mission players, so it is extremely
//@ unlikely that two of them will attempt this transmission at the same time.
//@
void MilestoneCorrectionCheck()
{
MilestoneCorrectionTimer -= (DeltaTime * 1000);
if (MilestoneCorrectionTimer <= 0)
   { //@ Get here when a new MissionCommander has just entered the mission, and we
   //@ are the first player chosen to alert everybody of the need to immediately
   //@ advance to the NEXT MissionChronoMilestone and synchronize at that point.
   MilestoneCorrectionTimer = 100000000; //@ Set it so high it is disabled for now.
   sprintf (
           DebugBuf,
           "MilestoneCorrectionCheck(): Transmitting %d as MissionChronoMilestone.",
           MissionChronoMilestone
           );
   display (DebugBuf, LOG_MOST);
   MissionChronoMilestone ++; //@ This will advance us and everybody else to lock sync.
   if (MissionChronoMilestone > 10)
      {
      MissionChronoMilestone = 10;
      }
   switch (MissionChronoMilestone)
      { //@ Advertise the correct MissionChronoMilestone via Morse Code transmission:
      case 2:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC22", 15);
         break;
         }
      case 3:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC33", 15);
         break;
         }
      case 4:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC44", 15);
         break;
         }
      case 5:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC55", 15);
         break;
         }
      case 6:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC66", 15);
         break;
         }
      case 7:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC77", 15);
         break;
         }
      case 8:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC88", 15);
         break;
         }
      case 9:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC99", 15);
         break;
         }
      case 10:
         {
         strncpy (&MorseCharacterOut[0], "CCCCCCCCCC00", 15);
         break;
         }
      default:
         {
         display ((char *)"GetNetworkApiPacket(): Attempt to advertise invalid MissionChronoMilestone failed.", LOG_MOST);
         }
      }
   }
}


//@
//@ ProcessUdpObjFlightDetails()
//@
//@ This function examines the contents of InPacket.UdpObjFlightDetails,
//@ interpreting the bit-coded values there in order to set appropriate
//@ flight variables for the aircraft that sent the InPacket.
//@
void ProcessUdpObjFlightDetails()
{
if (InPacket.UdpObjFlightDetails & 4)
   { //@ Get here if this peer has activated speed brakes
   ThreeDObjects[InPacket.UdpObjPlayerNumber]->SpeedBrake = 1;
   }
else
   {
   ThreeDObjects[InPacket.UdpObjPlayerNumber]->SpeedBrake = 0;
   }
//@ Load any available data about this aircraft's use of Flaps:
if (InPacket.UdpObjFlightDetails & 3)
   { //@ Get here if this peer has activated Flaps
   ThreeDObjects[InPacket.UdpObjPlayerNumber]->FlapsLevel = (InPacket.UdpObjFlightDetails & 3);
   }
else
   {
   ThreeDObjects[InPacket.UdpObjPlayerNumber]->FlapsLevel = 0;
   }
//@ Load any available data about this aircraft's firing of flares:
if (InPacket.UdpObjFlightDetails & 8)
   { //@ Get here once each time this peer fires a flare
   sprintf (SystemMessageBufferA, "PLAYER %d FIRED A FLARE.", InPacket.UdpObjPlayerNumber);
   NewSystemMessageNeedsScrolling = true;
   sound->setVolume (SOUND_BEEP1, 20); //@ and beep softly
   sound->play (SOUND_BEEP1, false);
   }
//@ Load any available data about this aircraft's firing of chaff packets:
if (InPacket.UdpObjFlightDetails & 16)
   { //@ Get here once each time this peer fires a chaff packet
   sprintf (SystemMessageBufferA, "PLAYER %d FIRED A CHAFF PACKET.", InPacket.UdpObjPlayerNumber);
   NewSystemMessageNeedsScrolling = true;
   sound->setVolume (SOUND_BEEP1, 20); //@ and beep softly
   sound->play (SOUND_BEEP1, false);
   }
//@ Load any available data about this aircraft's firing of rockets:
if (InPacket.UdpObjFlightDetails & 32)
   { //@ Get here once each time this peer fires a rocket
   float XDistance = fabs(InPacket.UdpObjXPosition - fplayer->tl->x);
   float YDistance = fabs (InPacket.UdpObjYPosition - fplayer->tl->y);
   float ZDistance = fabs (InPacket.UdpObjZPosition - fplayer->tl->z);
   float TotalDistance = XDistance + YDistance + ZDistance;
   //@
   //@ Prepare a "volume" variable with a vlaue from 0 to 127 in proportion to interplayer proximity.
   //@ This may be used to control acoustic volume of a Radar Warning beep if this rocket or missile
   //@ was fired by a nearby hostile peer player:
   //@
   int volume;
   if (TotalDistance > 200)
      { //@ Get here if interplayer distance is so far away we need not hear the 5 warning beeps from RWR
      volume = 0;
      }
   else
      { //@ Get here if interplayer distance is close enough that the RWR beeps should be heard at least a little bit.
      volume = (int) 126 - (int)(TotalDistance/1.8);
      }
   sprintf (SystemMessageBufferA, "PLAYER %d FIRED A ROCKET.", InPacket.UdpObjPlayerNumber);
   NewSystemMessageNeedsScrolling = true;
   sound->setVolume (SOUND_BEEP1, 20); //@ and beep softly
   sound->play (SOUND_BEEP1, false);
   if (MyNetworkId%2 != InPacket.UdpObjPlayerNumber%2)
      { //@ Get here if missile or rocket was fired by a hostile Sentient player
      //@
      //@ Play "FiveLoudBeeps" sound effect for Radar Warning, with volume proportional to proximity:
      //@
      sound->setVolume (SOUND_FIVEBEEPS00, volume);
      sound->play (SOUND_FIVEBEEPS00, false);
      }
   }
} //@ ProcessUdpObjFlightDetails()


//@
//@ RepairDamagedAirfields()
//@
//@ This function is invoked once per second by all of the online, multiplayer missions.
//@ It repairs airfield damage gradually. It also detects sudden increases in airfield
//@ damage and issues corresponding siren sound effects. It also  sets and clears
//@ "AllBlueTeamAirfieldsAreHeavilyDamaged" and "AllRedTeamAirfieldsAreHeavilyDamaged"
//@ as appropriate to the circumstances of the mission and any airfields under
//@ repair.
//@
void RepairDamagedAirfields()
{
//@
//@ Local variables
//@
static bool FoundHeavilyDamagedBlueAirfield;
static bool FoundHeavilyDamagedRedAirfield;
static bool SirenOn = false;
static bool PriorSirenState = false;
unsigned char NearestAirfieldNumber = 28; //@ Which of 32 mission objects is player's nearest airfield?
unsigned char Object; //@ Index of "for" loop examining all 32 mission objects later on.
static int SirenVolume = 64;
static int SirenOnTimer = 0;
float XDistance[32] = {10.0}; //@ Initialize to harmless values
float YDistance[32] = {10.0};
float ZDistance[32] = {10.0};
float XYZDistance[32] = {10.0};
float NearestXYZDistance = 100.0;
//@
//@ Process countdown timers and check for underflow:
//@
AirfieldRepairsAcceleratedForBlueTeamTimer --; //@ Diminish by one second.
if (AirfieldRepairsAcceleratedForBlueTeamTimer < 0)
   { //@ Time to end accelerated repairs of BlueTeam
   AirfieldRepairRateNormalForBlueTeam = true;
   AirfieldRepairsAcceleratedForBlueTeam = false;
   AirfieldRepairsStoppedForBlueTeam = false;
   AirfieldRepairsAcceleratedForBlueTeamTimer = 0;
   }
AirfieldRepairsStoppedForBlueTeamTimer --; //@ Diminish by one second.
if (AirfieldRepairsStoppedForBlueTeamTimer < 0)
   { //@ Time to resume repairs of BlueTeam
   AirfieldRepairsStoppedForBlueTeam = false;
   AirfieldRepairsAcceleratedForBlueTeam = false;
   AirfieldRepairRateNormalForBlueTeam = true;
   AirfieldRepairsStoppedForBlueTeamTimer = 0;
   }
AirfieldRepairsAcceleratedForRedTeamTimer --; //@ Diminish by one second.
if (AirfieldRepairsAcceleratedForRedTeamTimer < 0)
   { //@ Time to end accelerated repairs of RedTeam
   AirfieldRepairsAcceleratedForRedTeam = false;
   AirfieldRepairsStoppedForRedTeam = false;
   AirfieldRepairRateNormalForRedTeam = true;
   AirfieldRepairsAcceleratedForRedTeamTimer = 0;
   }
AirfieldRepairsStoppedForRedTeamTimer --; //@ Diminish by one second.
if (AirfieldRepairsStoppedForRedTeamTimer < 0)
   { //@ Time to resume repairs of RedTeam
   AirfieldRepairsStoppedForRedTeam = false;
   AirfieldRepairRateNormalForRedTeam = true;
   AirfieldRepairsAcceleratedForRedTeam = false;
   AirfieldRepairsStoppedForRedTeamTimer = 0;
   }
//@
//@ Now set some flags and then Examine all possible mission objects in entire
//@ ThreeDObjects struct to identify any that are airfields and track and
//@ make any appropriate repairs
//@
FoundHeavilyDamagedBlueAirfield = true; //@ Will be reset if ANY blue airfield is strong
FoundHeavilyDamagedRedAirfield = true; //@ Will be reset if ANY red airfield si strong
for (Object = 1; Object < 30; Object++)
   {
   if (ThreeDObjects[Object]->id == STATIC_AIRFIELD00 && ThreeDObjects[Object]->active)
      { //@ Get here if we've found an undestroyed airfield
      //@
      //@ Check for any airfield with strength less than 1%. Whenever see that situation,
      //@ it is helpful for us to simply destroy that airfield, because our Static Update
      //@ logic will set the status of an airfield down to 0.01% to inform us that an
      //@ airfield has been destroyed by some remote player but we may have missed that
      //@ network information either due to packet loss or due to our own late arrival
      //@ into an ongoing mission. In any case, it is harmless for us to destroy any
      //@ airfield whose repair status is less than 1% because it is "virtually"
      //@ destroyed anyway....
      //@
      if ((ThreeDObjects[Object]->Durability) < ((ThreeDObjects[Object]->maxDurability) *0.01))
         { //@ Get here if this object has less than 1% of its normal repair status
         ThreeDObjects[Object]->Durability = -10.0; //@ Destroy this heavily damaged airfield.
         }
      //@
      //@ In order to keep "AllBlueTeamAirfieldsAreHeavilyDamaged" and "AllRedTeamAirfieldsAreHeavilyDamaged"
      //@ updated, we examine the damage state of this airfield, setting "FoundHeavilyDamagedBlueAirfield"
      //@ and "FoundHeavilyDamagedRedAirfield" from "true" back to "false" if we ever find any strong
      //@ airfield as follows:
      //@
      if (Object%2)
         { //@ This is a damaged RedTeam airfield.
         if (ThreeDObjects[Object]->Durability >= ThreeDObjects[Object]->maxDurability * 0.20)
            { //@ Get here if RedTeam airfield is NOT heavily damaged.
            //@ Now we know at least ONE RedTeam airfield is strong enough to keep RADAR on.
            FoundHeavilyDamagedRedAirfield = false;
            }
         }
      else
         { //@ This is a damaged BlueTeam airfield.
         if (ThreeDObjects[Object]->Durability >= ThreeDObjects[Object]->maxDurability * 0.20)
            { //@ Get here if BlueTeam airfield is NOT heavily damaged.
            //@ Now we know at least ONE BlueTeam airfield is strong enough to keep RADAR on.
            FoundHeavilyDamagedBlueAirfield = false;
            }
         }
      //@
      //@ Determine if this airfield is nearer the player than any others thus far found:
      //@
      XDistance[Object] = fabs (fplayer->tl->x - ThreeDObjects[Object]->tl->x);
      YDistance[Object] = fabs (fplayer->tl->y - ThreeDObjects[Object]->tl->y);
      ZDistance[Object] = fabs (fplayer->tl->z - ThreeDObjects[Object]->tl->z);
      XYZDistance[Object] = XDistance[Object] + YDistance[Object] + ZDistance[Object]; //@ Cheap and dirty math for speed
      if (XYZDistance[Object] < NearestXYZDistance)
         { //@ Get here if this Airfield is now closer than any other yet found in this pass
         NearestXYZDistance = XYZDistance[Object]; //@ Preserve for comparison with next object
         NearestAirfieldNumber = Object; //@ Player is closer to this Airfield than any others yet found in this pass
         }
      if (ThreeDObjects[Object]->Durability < (AIRFIELDMAXDURABILITY * 0.99))
         { //@ Get here if we've found a damaged airfield
         //@
         //@ Now, for this damaged airfield, we want to determine which of the
         //@ 10 mission aircraft is the nearest, flying Sentient, since that
         //@ may accelerate repairs if he is a nearby ally, or it may halt
         //@ repairs if he is a nearby opponent.
         //@
         unsigned char aircraft;
         unsigned char NearestSentient = 0;
         float Xtemp;
         float Ytemp;
         float Ztemp;
         float SentientXYZtemp = 0.0;
         float PlayerXYZtemp;
         float NearestSentientFoundThusFar = 20000.0;
         for (aircraft =1; aircraft <=10; aircraft++)
            { //@ Examine each mission aircraft from the perspective of this damaged airfield
            if ((TestForSentience(aircraft)) && (ThreeDObjects[aircraft]->tl->y > (SeaLevel-30)))
               { //@ Get here if this aircraft is a flying Sentient
               Xtemp = ((fabs)((ThreeDObjects[Object]->tl->x) - (ThreeDObjects[aircraft]->tl->x))); //@ Sentient X Distance
               Ytemp = ((fabs)((ThreeDObjects[Object]->tl->y) - (ThreeDObjects[aircraft]->tl->y))); //@ Sentient Y Distance
               Ztemp = ((fabs)((ThreeDObjects[Object]->tl->z) - (ThreeDObjects[aircraft]->tl->z))); //@ Sentient Z Distance
               SentientXYZtemp = Xtemp + Ytemp + Ztemp;
               if (SentientXYZtemp < NearestSentientFoundThusFar)
                  { //@ Get here if this Sentient aircraft is nearer than any found thus far
                  NearestSentientFoundThusFar = SentientXYZtemp;
                  NearestSentient = aircraft; //@ So far this aircraft # seems to represent the nearest Sentient.
                  }
               }
            }
         //@ Now calculate the player's distance from this damaged airfield for comparison:
         Xtemp = ((fabs)((ThreeDObjects[Object]->tl->x) - (fplayer->tl->x))); //@ player X Distance
         Ytemp = ((fabs)((ThreeDObjects[Object]->tl->y) - (fplayer->tl->y))); //@ player Y Distance
         Ztemp = ((fabs)((ThreeDObjects[Object]->tl->x) - (fplayer->tl->x))); //@ player Z Distance
         PlayerXYZtemp = Xtemp + Ytemp + Ztemp; //@ Player XYZ Distance
         if (PlayerXYZtemp < NearestSentientFoundThusFar)
            { //@ Get here if the player is closer to this damaged airfield than any other Sentient
            NearestSentient = MyNetworkId;
            }
         // OK. At this point, NearestSentient identifies the flying Sentinent aircraft nearest this damaged airfield,
         // whether it is the current player or some other Sentient player. Make repairs to this airfield, but modify
         // the rate of repairs if any Sentient aircraft are nearby: if the nearest Sentient aircraft is an ally and
         // close enough to dominate, repairs are accelerated 5X. If the nearest Sentient aircraft is hostile and
         // close enough to dominate, repairs are stopped.
         //
         // A value of 0.0 is INVALID for SentientXYZtemp. Avoid it explicitly:
         //
         if (SentientXYZtemp == 0.0)
            {
            SentientXYZtemp = 5000.0; // Temporarily replace 0.0 with a very high value to prevent its influence.
            }
         if ((PlayerXYZtemp < 400) || (SentientXYZtemp < 400))
            { //@ A sentient is definitely near enough to this damaged airfield to affect repairs
            if (NearestSentient%2 == Object%2)
               { //@ NearestSentient is an ally. Make and Accelerate Repairs.
               //sprintf (DebugBuf, "RepairDamagedAirfields(): Nearest Sentient is %d, is friendly, and is accelerating repairs at field %d.", NearestSentient, Object);
               //display (DebugBuf, LOG_MOST);
               ThreeDObjects[Object]->Durability += (AIRFIELDREPAIRVALUE * 5.0);
               if (Object%2)
                  { //@ This is a damaged RedTeam airfield.
                  AirfieldRepairsAcceleratedForRedTeam = true;
                  AirfieldRepairsAcceleratedForRedTeamTimer = 10; //@ 10 Sec countdown then accelerated repairs end.
                  }
               else
                  { //@ This is a damaged BlueTeam airfield.
                  AirfieldRepairsAcceleratedForBlueTeam = true;
                  AirfieldRepairsAcceleratedForBlueTeamTimer = 10; //@ 10 Sec countdown then accelerated repairs end.
                  }
               }
            else
               { //@ This is an opponent. Halt Repairs.
               sprintf (DebugBuf, "RepairDamagedAirfields(): Nearest Sentient is %d, is hostile, and is halting repairs at field %d.", NearestSentient, Object);
               display (DebugBuf, LOG_MOST);
               if (Object%2)
                  { //@ This is a damaged RedTeam airfield.
                  AirfieldRepairsStoppedForRedTeam = true;
                  AirfieldRepairsStoppedForRedTeamTimer = 10; //@ 10 Sec countdown then repairs resume.
                  }
               else
                  { //@ This is a damaged BlueTeam airfield.
                  AirfieldRepairsStoppedForBlueTeam = true;
                  AirfieldRepairsStoppedForBlueTeamTimer = 10; //@ 10 Sec countdown then repairs resume.
                  }
               }
            }//@ end "A sentient is definitely near enough to this damaged airfield to affect repairs".
         else
            { //@ NOT near enough to affect repairs.
            ThreeDObjects[Object]->Durability += AIRFIELDREPAIRVALUE; //@ Make standard repairs
            if (Object%2)
               { //@ RedTeam
               AirfieldRepairRateNormalForRedTeam = true;
               }
            else
               { //@ BlueTeam
               AirfieldRepairRateNormalForBlueTeam = true;
               }
            }
         if (XYZDistance[Object] < 500)
            { //@ Player is close enough to damaged airfield to hear siren
            SirenOn = true; //@ Turn on Siren
            //@ Increase duration of Siren timer a bit, but not beyond 15 seconds:
            SirenOnTimer += 2000;
            if (SirenOnTimer > 15000)
               {
               SirenOnTimer = 15000;
               }
            } //@ end XYZDistance < 500
         } //@ End of logic handling damaged airfields
      } //@ End of logic handling airfields
   } //@ End of loop examining all mission objects
//@
//@ Now let's handle activation or de-activation of the
//@ Air-raid Siren as heard by the player.
//@
//@ Check for transition of siren. If it's been off, turn it on only if the
//@ prior pass determined the need for it, and set "SirenOn" true. If it's
//@ been on, diminish its timer by 1000 ms and if that causes the
//@ timer to underflow, turn the Siren back off.
//@
if (PriorSirenState == false)
   { //@ Get here if Siren has been off.
   if (SirenOn == true)
      { //@ Get here if Siren was off but has we just got word to activate it
      sound->play (SOUND_AIRRAIDSIREN, true); //@ Start siren.
      PriorSirenState = true;
      }
   }
else
   { //@ Get here if PriorSirenState was on (Siren has been on).
   //@ Count SirenOnTimer down by 1000 ms and check it for underflow:
   SirenOnTimer -= 1000; //@ Age SirenOnTimer by 1 second
   if (SirenOnTimer < 0 )
      { //@ Get here if SirenOnTimer has underflowed.
      SirenOnTimer = 0; //@ Don't let it go negative.
      // Siren has been on long enough with no indication of refreshing it.
      sound->stop (SOUND_AIRRAIDSIREN); //@ Stop siren
      SirenOn = false;
      PriorSirenState = false; //@ Make ready for next Siren activation cycle.
      }
   //@
   //@ Now set SirenVolume according to player's distance from nearest damaged airfield:
   //@
   if (
       (ThreeDObjects[NearestAirfieldNumber]->Durability > 0.0) &&
       (ThreeDObjects[NearestAirfieldNumber]->Durability < (AIRFIELDMAXDURABILITY * 0.99))
      )
      { //@ Get here if our nearest airfield is alive but damaged.
      SirenVolume = 16384 / (int)(XYZDistance[NearestAirfieldNumber] * XYZDistance[NearestAirfieldNumber]);
      // Keep acoustic volume low enough to avoid distortion. Absolute limit is 127, but lower is safer.
      if (SirenVolume > 80)
         {
         SirenVolume = 80;
         }
      SirenVolume -= 3;
      if (SirenVolume < 4)
         {
         SirenVolume = 0;
         }
      sound->setVolume (SOUND_AIRRAIDSIREN, SirenVolume);
      }
   else
      { //@ Get here of our nearest airfield is undamaged or completely dead.
      SirenVolume = 0; //@ No siren can be heard in these cases.
      }
   }
//@
//@ Before ending this function, we need to update "AllBlueTeamAirfieldsHeavilyDamaged"
//@ and "AllRedTeamAirfieldsHeavilyDamaged". Those variables are used in cockpit.cpp
//@ to determine if RADAR is working. We set them according to our findings as we examined
//@ all mission objects and as we set "FoundHeavilyDamagedBlueAirfield" and
//@ "FoundHeavilyDamagedRedAirfield". Here's that logic:
//@
if (FoundHeavilyDamagedBlueAirfield)
   { //@ Get here if we found no BlueTeam airfield strong enough to support RADAR
   AllBlueTeamAirfieldsAreHeavilyDamaged = true; //@ Advertise bad BlueTeam RADAR status
   }
else
   { //@ Get here if we found at least one BlueTeam airfield strong enough for RADAR
   AllBlueTeamAirfieldsAreHeavilyDamaged = false; //@ Advertise good BlueTeam RADAR status
   }
if (FoundHeavilyDamagedRedAirfield)
   { //@ Get here if we found no RedTeam airfield strong enough to support RADAR
   AllRedTeamAirfieldsAreHeavilyDamaged = true; //@ Advertise bad RedTeam RADAR status
   }
else
   { //@ Get here if we found at least one RedTeam airfield strong enough for RADAR
   AllRedTeamAirfieldsAreHeavilyDamaged = false; //@ Advertise good RedTeam RADAR status
   }
} //@ end RepairDamagedAirfields()




void Mission::draw ()
    {
    }

void Mission::init ()
    {
    }

Mission::Mission ()
    {
    int i;
    timer = 0;
    for (i = 0; i < 3; i ++)
        {
        selfighter [i] = 0;
        }
    selfighter [0] = DefaultAircraft;
    selfighter [1] = FIGHTER_HAWK;
    selfighter [2] = FIGHTER_SPIT9;
    selfighters = 2;
    wantfighter = 0;
    selweapons = 3;
    selweapon [0] = BOMB01;
    selweapon [1] = MISSILE_DF1;
    selweapon [2] = MISSILE_AIR2;
    wantweapon = 0;
    textcolor.setColor (255, 255, 0, 180);
    clouds = 0;
    heading = 180;
    state = 0;
    LandedAtSafeSpeed = false;
    }

void Mission::playerInit ()
    {
    int i;
    fplayer = ThreeDObjects [0];
    fplayer->target = NULL; //@ Player starts out with no target.
    fplayer->newinit (selfighter [wantfighter], 1, 0);
    fplayer->ai = false;
    for (i = 0; i < missiletypes; i ++)
        {
        fplayer->missiles [i] = 0;
        }
    for (i = 0; i < missileracks; i ++)
        {
        fplayer->missilerack [i] = -1;
        }
    fplayer->missileCount ();
    } //@ end Mission::playerInit()


int Mission::processtimer (Uint32 dt)
    {
    display ((char *)"Function Entry: Mission::processtimer()", LOG_MOST);
    return 0;
    }

void Mission::start ()
    {
    RadarReflectorBlueHasBeenDestroyedAtLeastOnce = false;
    RadarReflectorRedHasBeenDestroyedAtLeastOnce = false;
    AutoPilotActive = false;
    }





MissionDemo1::MissionDemo1 ()
    {
    id = MISSION_DEMO;
    strncpy (name, "DEMO", 1024);
    }

void MissionDemo1::start ()
    {
    day = 1;
    clouds = 0;
    weather = WEATHER_SUNNY;
    sungamma = 0;
    if (l != NULL)
        {
        delete l;
        }
    l = new GLLandscape (space, LANDSCAPE_SEA, NULL);
    fplayer = ThreeDObjects [0];
    ThreeDObjects [0]->tl->x = 1620;
    ThreeDObjects [0]->tl->z = 300;
    ThreeDObjects [0]->newinit (FIGHTER_GENERIC01, 1, 0);
    BotHitCone = 30.0; // Degrees width of target cone in which bots claim hits
    } //@ end MissionDemo1::start ()

int MissionDemo1::processtimer (Uint32 dt)
    {
    timer += dt;
    ThreeDObjects [0]->tl->x = 1620;
    ThreeDObjects [0]->tl->z = 300;
    ThreeDObjects [0]->tl->y = 150; //@ Keep our altitude about 2500 feet.
    fplayer->thrust = 0;
    fplayer->realspeed = 0;
    camera = 3;
    return (id);
    }

void MissionDemo1::draw ()
    {
    sunlight = 1;
    }



MissionTutorial1::MissionTutorial1 ()
    {
    id = MISSION_TUTORIAL;
    strncpy (name, "TUTORIAL1: OFFLINE FLIGHT BASICS", 1024);
    strncpy (briefing, "LEARN TO HANDLE YOUR AIRCRAFT AND THE BASIC CONTROLS.\nTHIS VERY PRIMITIVE MISSION WILL HELP GET YOU READY FOR\nREAL FUN ONLINE!", 1024);
    font1->drawTextScaled(0, 0, -4, briefing, 10);
    heading = 210;
    selfighter [0] = DefaultAircraft;
    wantfighter = 0;
    selweapons = 1;
    selweapon [0] = MISSILE_AIR2;
    wantweapon = 0;
    event_CommsMacro10();
    }

void MissionTutorial1::start ()
    {
    BotHitCone = 30.0; // Degrees width of target cone in which bots claim hits
    day = 1;
    clouds = 2;
    weather = WEATHER_SUNNY;
    camera = 0;
    sungamma = 50;
    RadarOnOff=1; //@ Initialize RADAR to on.
    RadarZoom=4; //@ Initialize RADAR to max range.
    if (!HudLadderBarsOnOff)
        {
        event_HudLadderBarsOnOff();
        }

    if (l != NULL)
        {
        delete l;
        }
    l = new GLLandscape (space, LANDSCAPE_ALPINE_SEA, NULL);
    SeaLevel = -13.0; //@ Must be adjusted for some terrains.
    l->flatten (AirfieldXMin+28.0, AirfieldYMin+4, 29.2, 5); //@ Flatten runway 29.2 units long, 6 units wide
    l->flatten (AirfieldXMin+46, AirfieldYMin+5, 7, 6); //@ Flatten adjacent tarmac area 7 units long, 6 units wide
    playerInit ();
    fplayer->tl->x = 220;
    fplayer->tl->z = -30;
    fplayer->realspeed = (fplayer->DiveSpeedLimit1 * 0.75);
    fplayer->InertiallyDampenedPlayerSpeed = (fplayer->DiveSpeedLimit1 * 0.75);
    int i;
    for (i=0; i<=9; i++)
        {
        fplayer->SpeedHistoryArray[i] = (fplayer->DiveSpeedLimit1 * 0.75);
        }
    IffOnOff=0;
    event_IffOnOff();    //@ Turn on IFF for this mission.
    }

int MissionTutorial1::processtimer (Uint32 dt)
    {
    timer += dt;
    fplayer->recelevatoreffect = 0;

    if (!fplayer->active && fplayer->explode >= 35 * timestep)
        {
        return 2; //@ 2 means we've been killed.
        sound->stop (SOUND_PLANE1);
        sound->stop (SOUND_PLANE2);
        sound->stop (SOUND_WINDNOISE);
        WindNoiseOn = false;
        }
    if (!ThreeDObjects [1]->active && !ThreeDObjects [2]->active && state == 1)
        {
        return 1;
        }
    return 0;
    }

void MissionTutorial1::draw ()
    {
    char buf [250], buf2 [10];
    int timeroff = 100 * timestep;
    int timerdelay = 300 * timestep;
    int timerlag = 20 * timestep;
    static bool BeepLatch = false;

    if (timer >= 0 && timer <= 30 * timestep)
        {
        font1->drawTextCentered (0, 6, -1, name, &textcolor);
        }
    else if (timer > 50 * timestep && timer <= 180 * timestep)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            if (!BeepLatch)
                {
                BeepLatch = true;
                sound->play (SOUND_BEEP1, false);
                }
            font1->drawTextCentered (0, 11, -2.25, (char *)"JIGGLE YOUR THROTTLE AT THE START OF", &textcolor);
            font1->drawTextCentered (0, 10, -2.25, (char *)"EVERY MISSION TO START FUEL FLOW.", &textcolor);
            }
        }
    else if (timer > 190 * timestep && timer <= 400 * timestep)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0,  9, -2.25, (char *)"LEAVE THE JOYSTICK CENTERED.", &textcolor);
            font1->drawTextCentered (0,  8, -2.25, (char *)"THE FIGHTER SHOULD FLY STRAIGHT ON.", &textcolor);
            font1->drawTextCentered (0,  7, -2.25, (char *)"IF NOT, RECALIBRATE YOUR JOYSTICK", &textcolor);
            }
        else if (controls == CONTROLS_MOUSE)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"THE MENU OPTIONS/CONTROLS LETS YOU", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"DETERMINE THE INPUT DEVICE.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"CURRENTLY, THIS IS THE MOUSE", &textcolor);
            }
        else if (controls == CONTROLS_KEYBOARD)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"THE MENU OPTIONS/CONTROLS LETS YOU", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"DETERMINE THE INPUT DEVICE.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"CURRENTLY, THIS IS THE KEYBOARD", &textcolor);
            }
        }
    else if (timer > timeroff + timerdelay && timer <= timeroff + 2 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"MOVING THE JOYSTICK LEFT OR RIGHT", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"WILL AFFECT THE AILERON.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"THUS YOU WILL ONLY ROLL", &textcolor);
            }
        else if (controls == CONTROLS_MOUSE)
            {
            if (!mouse_reverse && !mouse_relative)
                {
                font1->drawTextCentered (0, 9, -2.25, (char *)"THE MOUSE INTERFACE IS VERY EASY.", &textcolor);
                font1->drawTextCentered (0, 8, -2.25, (char *)"ALWAYS POINT TO WHERE YOU WANT TO FLY.", &textcolor);
                font1->drawTextCentered (0, 7, -2.25, (char *)"YOU'LL HAVE TO MOVE THE MOUSE PERMANENTLY", &textcolor);
                }
            else if (mouse_reverse && !mouse_relative)
                {
                font1->drawTextCentered (0, 9, -2.25, (char *)"THE REVERSE MOUSE IS FOR EXPERIENCED GAMERS.", &textcolor);
                font1->drawTextCentered (0, 8, -2.25, (char *)"THE STANDARD MOUSE INTERFACE MAY BE", &textcolor);
                font1->drawTextCentered (0, 7, -2.25, (char *)"EASIER TO LEARN", &textcolor);
                }
            else
                {
                font1->drawTextCentered (0, 9, -2.25, (char *)"MOUSE RELATIVE IS A LOT OF WORK.", &textcolor);
                font1->drawTextCentered (0, 8, -2.25, (char *)"ONLY THE RELATIVE MOUSE COORDINATES (MOVING)", &textcolor);
                font1->drawTextCentered (0, 7, -2.25, (char *)"WILL HAVE AN EFFECT", &textcolor);
                }
            }
        else if (controls == CONTROLS_KEYBOARD)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"DON'T TRY TO FLY WITH JUST THE KEYBOARD. USING A", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"JOYSTICK IS STRONLY RECOMMENDED, BUT IF NECESSARY", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"YOU CAN GET BY WITH MOUSE AND KEYBOARD.", &textcolor);
            }
        }
    else if (timer > timeroff + 2 * timerdelay && timer <= timeroff + 3 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"MOVING UP OR DOWN WILL AFFECT", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"THE ELEVATOR.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"YOU'LL START TO FLY A LOOP", &textcolor);
            }
        else if (controls == CONTROLS_MOUSE || controls == CONTROLS_KEYBOARD)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"MOVING RIGHT OR LEFT WILL AFFECT THE AILERON,", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"MOVING UP OR DOWN WILL AFFECT THE ELEVATOR.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"THUS YOU CAN FLY ROLLS AND LOOPS", &textcolor);
            }
        }
    else if (timer > timeroff + 3 * timerdelay && timer <= timeroff + 4 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"IF YOUR JOYSTICK HAS A RUDDER, YOU", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"MAY ALTER THE FIGHTER'S RUDDER.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"YOU'LL SLIGHTLY FLY TO THE LEFT OR RIGHT", &textcolor);
            }
        else if (controls == CONTROLS_MOUSE)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"MOVING THE MOUSE SLIGHTLY LEFT OR RIGHT", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"WILL AFFECT THE RUDDER.", &textcolor);
            }
        else if (controls == CONTROLS_KEYBOARD)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"TO ALTER THE RUDDER", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"USE THE KEYS PGUP AND PGDN", &textcolor);
            }
        }
    else if (timer > timeroff + 4 * timerdelay && timer <= timeroff + 5 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"YOUR JOYSTICK HAS ALSO A THROTTLE", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"TO SPEEDUP OR DECELERATE.", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"THERE IS NO WAY TO ENTIRELY STOP", &textcolor);
            }
        else
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"USE THE SQUARE BRACKET KEYS TO ALTER", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"YOUR THROTTLE (SPEED).", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"THERE IS NO WAY TO ENTIRELY STOP", &textcolor);
            }
        }
    else if (timer > timeroff + 5 * timerdelay && timer <= timeroff + 7 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"THE BUTTONS ON YOUR JOYSTICK CAN CONTROL ALL", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"OF YOUR WEAPONS AND FLIGHT SURFACES. YOU CAN MAKE", &textcolor);
            font1->drawTextCentered (0, 7,  -2.25, (char *)"ANY BUTTON ACTIVATE ANY CONTROL BY EDITING THE", &textcolor);
            font1->drawTextCentered (0, 6,  -2.25, (char *)"LACCONTROLS.TXT FILE IN THE .LAC FOLDER WITHIN", &textcolor);
            font1->drawTextCentered (0, 5,  -2.25, (char *)"YOUR HOME FOLDER.", &textcolor);
            }
        else if (controls == CONTROLS_MOUSE)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"LEFT MOUSE BUTTON: FIRE CANNON", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"RIGHT MOUSE BUTTON: FIRE MISSILE", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"BUT YOU SHOULD REALLY PREFER THE KEYBOARD", &textcolor);
            }
        else if (controls == CONTROLS_KEYBOARD)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"NOW, LETS HAVE A LOOK AT SOME IMPORTANT KEYS", &textcolor);
            }
        }
    else if (timer > timeroff + 6 * timerdelay && timer <= timeroff + 8 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"A SUMMARY OF COMMANDS CAN BE FOUND IN THE MENU.", &textcolor);
            font1->drawTextCentered (0, 8, -2.25, (char *)"\"ESC\" WILL SHOW THE MENU", &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"AND RETURN BACK TO THE ACTION", &textcolor);
            }
        else
            {
            key2string (key_PRIMARY, buf2);
            sprintf (buf, "%s: FIRE CANNON", buf2);
            font1->drawTextCentered (0, 6, -2.25, buf, &textcolor);
            key2string (key_WEAPONSELECT, buf2);
            sprintf (buf, "%s: CHOOSE MISSILE", buf2);
            font1->drawTextCentered (0, 5, -2.25, buf, &textcolor);
            key2string (key_SECONDARY, buf2);
            sprintf (buf, "%s: FIRE MISSILE", buf2);
            font1->drawTextCentered (0, 4, -2.25, buf, &textcolor);
            }
        }
    else if (timer > timeroff + 7 * timerdelay && timer <= timeroff + 9 * timerdelay - timerlag)
        {
        RadarOnOff=1; //@ Initialize RADAR to on.
        if (!RadarWasOn)
            {
            sound->setVolume (SOUND_BEEP2, 20); //@ Double beep when turning on RADAR. (Just once)
            sound->play (SOUND_BEEP2, false);
            RadarWasOn=1;
            }
        font1->drawTextCentered (0, 9, -2.25, (char *)"LOOK AT THE RADAR ON THE BOTTOM OF YOUR SCREEN.", &textcolor);
        font1->drawTextCentered (0, 8, -2.25, (char *)"THERE ARE ENEMIES REPRESENTED BY A WHITE DOT (TARGETED)", &textcolor);
        font1->drawTextCentered (0, 7, -2.25, (char *)"AND A YELLOW POINT (NOT TARGETED). ZOOM RADAR IN", &textcolor);
        font1->drawTextCentered (0, 6, -2.25, (char *)"AND OUT WITH HOME AND END KEYS OR WITH NUM+ AND NUM-.", &textcolor);
        }
    else if (timer > timeroff + 8 * timerdelay && timer <= timeroff + 10 * timerdelay - timerlag)
        {
        if (controls == CONTROLS_JOYSTICK)
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"TARGET AN ADVERSARY WITH A CONFIGURED JOYSTICK BUTTON,", &textcolor);
            key2string (key_TARGETNEXT, buf2);
            sprintf (buf, "HATSWITCH, OR BY PRESSING '%s' ON THE KEYBOARD.", buf2);
            font1->drawTextCentered (0, 8, -2.25, buf, &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"THEN APPROACH!", &textcolor);
            }
        else
            {
            font1->drawTextCentered (0, 9, -2.25, (char *)"YOU MAY TARGET AN ENEMY PRESSING", &textcolor);
            key2string (key_TARGETNEXT, buf2);
            sprintf (buf, "OR PRESSING '%s' ON THE KEYBOARD.", buf2);
            font1->drawTextCentered (0, 8, -2.25, buf, &textcolor);
            font1->drawTextCentered (0, 7, -2.25, (char *)"THEN APPROACH!", &textcolor);
            }
        }
    else if (timer > timeroff + 9 * timerdelay && timer <= timeroff + 11 * timerdelay - timerlag)
        {
        font1->drawTextCentered (0, 9, -2.25, (char *)"SHOOT THE TARGETS TO COMPLETE", &textcolor);
        font1->drawTextCentered (0, 8, -2.25, (char *)"THIS TUTORIAL SUCCESSFULLY", &textcolor);
        }
    if (timer >= timeroff + 7 * timerdelay && state == 0)
        {
        state ++;
        ThreeDObjects [1]->activate ();
        ThreeDObjects [1]->target = ThreeDObjects [0]; //@ Bot #1 targets the player
        ThreeDObjects [1]->o = &model_figu;
        ThreeDObjects [1]->newinit (FIGHTER_A6M2, 0, 200);
        ThreeDObjects [1]->tl->x = fplayer->tl->x - 30;
        ThreeDObjects [1]->tl->z = fplayer->tl->z - 30;
        ThreeDObjects [2]->activate ();
        ThreeDObjects [2]->target = ThreeDObjects [0]; //@ Bot #2 targets the player
        ThreeDObjects [2]->o = &model_figu;
        ThreeDObjects [2]->newinit (FIGHTER_A6M2, 0, 200);
        ThreeDObjects [2]->tl->x = fplayer->tl->x + 30;
        ThreeDObjects [2]->tl->z = fplayer->tl->z + 30;
        }

    if (timer > timeroff + 10 * timerdelay)
        {
        if (!ThreeDObjects [1]->active && !ThreeDObjects [2]->active)
            {
            font1->drawTextCentered (0, 11, -2.25, (char *)"MISSION COMPLETED.", &textcolor);
            font1->drawTextCentered (0,  9, -2.25, (char *)"PRESS <ESC> TO RETURN TO MAIN MENU.", &textcolor);

            }
        }
    } //@ end MissionTutorial1::draw ()



MissionTutorial2::MissionTutorial2 ()
    {
    id = MISSION_TUTORIAL2;
    strncpy (name, "TUTORIAL2: AIR-TO-GROUND", 1024);
    strncpy (briefing, "IN THIS VERY SIMPLE MISSION, YOU WILL PRACTICE USING GUNS,\nROCKETS, OR CANNONS VS GROUND TARGETS.", 1024);
    selfighter [0] = DefaultAircraft;
    wantfighter = 0;
    selweapons = 1;
    selweapon [0] = MISSILE_GROUND1;
    wantweapon = 0;
    event_CommsMacro10();
    }

void MissionTutorial2::start ()
    {
    BotHitCone = 30.0; // Degrees width of target cone in which bots claim hits
    int i;
    day = 1;
    clouds = 2;
    weather = WEATHER_SUNNY;
    camera = 0;
    sungamma = 50;
    RadarOnOff=0;        //@ Initialize RADAR to off.
    event_RadarOnOff();  //@ Activate RADAR
    IffOnOff=0;          //@ Initialize IFF to off.
    RadarZoom=3;         //@
    event_IffOnOff();    //@ Turn on IFF for this mission.
    if (!HudLadderBarsOnOff)
        {
        event_HudLadderBarsOnOff();
        }
    if (l != NULL)
        {
        delete l;
        }



    //
    //  The next line of code can urge formation of any of various styles of landscape.
    //  The original template for this mission used "LANDSCAPE_ALPINE_SEA" for this, but
    //  we subsequently changed it to "LANDSCAPE_ALPINE_EROSION" instead.
    //
    //  If you edit that keyword inside Codeblocks, it will suggest alternatives that
    //  will cause generation of desert, forest, arctic, or other landscapes.
    //
    l = new GLLandscape (space, LANDSCAPE_ALPINE_EROSION, NULL);

    //
    // Now calibrate the altimeter so it goes to "0" at sea level. If you change the
    // landscape style you will probably need to experiment with it to determine the
    // right value of "SeaLevel" according to appearances as you fly:
    SeaLevel = -280.0; //  Calibrates RADAR and altimeter to about "0" at sea level. Adjust as needed for different terrains. 400 yields about 19000ft. 200 yields about 10000ft.

    //
    //  Now use the landscape's "flatten()" function to landscape a long, flat runway, at landscape XY
    //  coordinates designated by the global floating-point variables "AirfieldXMin", "AirfieldYMin":
    //
    //  (Note that you will need to change the XY values of "AirfieldXMin" and "AirfieldYMin" in main.cpp
    //  if your landscape terrain forces relocation of your airfields.)
    //
    l->flatten (AirfieldXMin+28.0, AirfieldYMin+4, 29.2, 5); //  Flatten runway 29.2 units long, 5 units wide
    l->flatten (AirfieldXMin+46, AirfieldYMin+5, 7, 6); //  Flatten adjacent tarmac area 7 units long, 6 units wide
    //
    // Over-ride some defaults in the Mission Object Map, since this
    // mission will use a different combination of mission objects:


    int px, py;
    //@ I think the next line searches the terrain for a flat area:
    l->searchPlain (-1, -1, &px, &py);
    l->flatten (AirfieldXMin+30, AirfieldYMin+4, 30, 5); //@ Flatten runway 30 units long, 5 units wide
    playerInit ();
    //@ Now launch the player in the general area of the located flat area:
    fplayer->tl->x = px;
    fplayer->tl->z = py + 150;
    fplayer->phi = 250;
    ConfigureOrdnanceForOnlineMissions();
    //@ Place an artillery battery on the ground. This will be the mission target.
    i = 1; // Mission Object 1 will be the mission target.
    ThreeDObjects [i]->party = 0;
    ThreeDObjects [i]->target = ThreeDObjects [0]; //@ Battery targets the player
    ThreeDObjects [i]->o = &model_battery;
    ThreeDObjects [i]->tl->x = px + 250;
    ThreeDObjects [i]->tl->z = py + 350;
    ThreeDObjects [i]->newinit (STATIC_BATTERY , 0, 400);
    ThreeDObjects [i]->maxthrust = 0;
    ThreeDObjects [i]->Durability = 15000; // Make target not too hard for beginners to destroy
    ThreeDObjects [i]->activate();
    fplayer->realspeed = (fplayer->DiveSpeedLimit1 * 0.75);
    fplayer->InertiallyDampenedPlayerSpeed = (fplayer->DiveSpeedLimit1 * 0.75);
    for (i=0; i<=9; i++)
        {
        fplayer->SpeedHistoryArray[i] = (fplayer->DiveSpeedLimit1 * 0.75);
        }
    } //@ end MissionTutorial2::start ()

int MissionTutorial2::processtimer (Uint32 dt)
    {
    int i;
    timer += dt;
    fplayer->recelevatoreffect = 0;

    if (!fplayer->active && fplayer->explode >= 35 * timestep)
        { //@ Get here a short while after our own plane has exploded.
        return 2;
        }
    i = 1;
        { //@ Examine both mission target objects (tanks)
        if (ThreeDObjects [i]->active)
           { //@ Get here if the mission object being examined is alive
           ThreeDObjects [i]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 0.2; //@ Lift this mission object a little above the landscape
           }
        }
    return 1;
    } //@ end MissionTutorial2::processtimer ()

void MissionTutorial2::draw ()
    {
    int timeroff = 100 * timestep;

    if (timer >= 0 && timer <= timeroff - 20)
        {
        font1->drawTextCentered (0, 12, -2, name, &textcolor);
        }
    } //@ end MissionTutorial2::draw ()


MissionTutorial3::MissionTutorial3 ()
    {
    id = MISSION_TUTORIAL3;
    strncpy (name, "TUTORIAL3: FIGHTERS", 1024);
    strncpy (briefing, "HIGH SPEED DOGFIGHT PRACTICE. FIGHT BOTS WITH YOUR GUNS.\nNOTE THAT BOTS SOMETIMES MAKE SILLY MOVES AND ARE NOT AS SMART\nAS THE HUMAN PLAYERS YOU WILL FIND IN THE ONLINE MISSIONS.", 1024);
    selfighter [0] = DefaultAircraft;
    wantfighter = 0;
    selweapons = 1;
    selweapon [0] = MISSILE_AIR2;
    wantweapon = 0;
    event_CommsMacro10();
    } //@ end MissionTutorial3::MissionTutorial3 ()

void MissionTutorial3::start ()
    {
    int i;
    BotHitCone = 30.0; // Degrees width of target cone in which bots claim hits
    day = 1;
    clouds = 2;
    weather = WEATHER_SUNNY;
    camera = 0;
    IffOnOff = 0; //@ Initialize IFF to off.
    RadarOnOff=0; //@ Initialize RADAR to off.
    RadarZoom=1; //@ Initialize RADAR to max range.
    event_RadarOnOff(); //@ Turn on RADAR for this mission
    event_RadarZoomIn(); //@ Zoom in 4x to get 20 km search radius
    event_RadarZoomIn();
    event_RadarZoomIn();
    event_RadarZoomIn();
    if (!HudLadderBarsOnOff)
        {
        event_HudLadderBarsOnOff();
        }
    event_IffOnOff(); //@ Turn on IFF for this mission.
    sungamma = 25;
    heading = 220;
    if (l != NULL)
        {
        delete l;
        }
    l = new GLLandscape (space, LANDSCAPE_ALPINE, NULL);
    SeaLevel = 15.15; //@ Must be adjusted for some terrains.
    l->flatten (AirfieldXMin+30, AirfieldYMin+4, 30, 5); //@ Flatten runway 30 units long, 5 units wide
    playerInit ();
    fplayer->tl->x = 20;
    fplayer->tl->z = 70;
    fplayer->phi = 60;
    for (i = 1; i <= 12; i ++)
        {
        ThreeDObjects [i]->party = 0;
        ThreeDObjects [i]->target = ThreeDObjects [0]; //@ All bots target the player.
        ThreeDObjects [i]->o = &model_figAL;
        ThreeDObjects [i]->tl->x = -i * 120;
        ThreeDObjects [i]->tl->z = -i * 12;
        ThreeDObjects [i]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 45;
        ThreeDObjects [i]->newinit(BOMBER_G5M,0,400,100,800); // id, party, stupidity, precision, passivity
        ThreeDObjects [i]->deactivate ();
        ThreeDObjects [i]->MyMissionPlayerNumber = i;
        }

    //@ Opponents #3, #7, and #9 are special. Modify plane types....
    ThreeDObjects [3]->o = &model_figz;
    ThreeDObjects [3]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 45;
    ThreeDObjects [3]->newinit(FIGHTER_FW190,0,400,100,800); // id, party, stupidity, precision, passivity
    ThreeDObjects [3]->deactivate ();

    ThreeDObjects [7]->o = &model_figv;
    ThreeDObjects [7]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 45;
    ThreeDObjects [7]->newinit(FIGHTER_A6M2,0,400,100,800); // id, party, stupidity, precision, passivity
    ThreeDObjects [7]->deactivate ();

    ThreeDObjects [9]->o = &model_figv;
    ThreeDObjects [9]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 45;
    ThreeDObjects [9]->newinit(FIGHTER_A6M2,0,400,100,800); // id, party, stupidity, precision, passivity
    ThreeDObjects [9]->deactivate ();


    MyNetworkId = 2; // Force player into BlueTeam.
    ThreeDObjects [3]->activate (); // Our first Target during state 0
    ThreeDObjects [0]->target = 0; //@ Player initialized with no target
    event_targetNextRed(); //@ At first, only Player #3 is available to target, so that's it...
    state = 0;
    laststate = 0;
    texttimer = 0;
    fplayer->realspeed = (fplayer->DiveSpeedLimit1 * 0.75);
    fplayer->InertiallyDampenedPlayerSpeed = (fplayer->DiveSpeedLimit1 * 0.75);
    for (i=0; i<=9; i++)
        {
        fplayer->SpeedHistoryArray[i] = (fplayer->DiveSpeedLimit1 * 0.75);
        }
    } //@ end MissionTutorial3::start ()

int MissionTutorial3::processtimer (Uint32 dt)
    {
    bool AtLeastOneRedTeamBotIsStillAlive = false;
    int i;
    fplayer->recelevatoreffect = 0;

    if (texttimer >= 200 * timestep)
        {
        texttimer = 0;
        }
    if (texttimer > 0)
        {
        texttimer += dt;
        }
    timer += dt;
    if (!fplayer->active && fplayer->explode >= 35 * timestep)
        {
        return 2;
        }

    BattleDamageRiskTimer += DeltaTime;
    if ((BattleDamageRiskTimer > 5000) || (BattleDamageRiskTimer > (abs)(myrandom(131072))))
       { //  Get here at least every 5 seconds, or possibly sooner by random chance
       BattleDamageRiskTimer = 0;
       CalcDamageRiskFromNearbyOpposition();
       ThreeDObjects[0]->Durability -= CalculatedDamageDueToCurrentRisk; //  Admit damage for risk we took.
       if (CalculatedDamageDueToCurrentRisk > 0)
          {
          sprintf (DebugBuf, "MissionTutorial3::processtimer fplayer->Durability is now %f.", fplayer->Durability);
          display (DebugBuf, LOG_MOST);
          if (fplayer->Durability < 0)
             { //  Get here if damage from locally managed airfields or bombers killed us.
             UpdateOnlineScoreLogFileWithCalculatedRisks();
             }
          }
       CalculatedDamageDueToCurrentRisk = 0; //  After admitting that damage amount, clear it.
       }

    for (i = 1; i <= 12; i ++)
        {
        if (ThreeDObjects [i]->active)
            { //@ Get here for each bot still alive
            if ((i%2))
                { //@ Get here if this living bot is on RedTeam
                AtLeastOneRedTeamBotIsStillAlive = true;
                }
            }
        }
    if (AtLeastOneRedTeamBotIsStillAlive)
        { //@ Get here if any opposing aircraft are still alive
        return 0;
        }
    //@
    //@ Get here only after all RedTeam Bots have been destroyed in this state.
    //@
    state ++; //@ Advance to the next state
    if (state >= 3)
       {
       state = 3; //@ There are no states defined beyond "3" for this mission.
       }
    else
       {
       display ((char *)"MissionTutorial3::processtimer(): Advancing state.", LOG_MOST);
       }

    if (state == 1)
        {
        for (i = 1; i <= 5; i=(i+2))
            { // Get here for each of the first 3 RedTeam targets.
            ThreeDObjects [i]->activate (); // Activate this RedTeam target
            ThreeDObjects [i]->tl->x = fplayer->tl->x + 50 + 10 * i;
            ThreeDObjects [i]->tl->z = fplayer->tl->z + 50 + 10 * i;
            ThreeDObjects [i]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 25;
            }
        return 0;
        }
    else if (state == 2)
        {
        for (i = 7; i <= 12; i=(i+2))
            { // Get here for more RedTeam targets
            ThreeDObjects [i]->activate ();
            ThreeDObjects [i]->tl->x = fplayer->tl->x + 50 + 10 * i;
            ThreeDObjects [i]->tl->z = fplayer->tl->z + 50 + 10 * i;
            ThreeDObjects [i]->tl->y = l->getHeight (ThreeDObjects [i]->tl->x, ThreeDObjects [i]->tl->z) + 15;
            }
        return 0;
        }
    else if (state == 3)
        {
        return 0;
        }
    return 1;
    } //@ end MissionTutorial3::processtimer (Uint32 dt)

void MissionTutorial3::draw ()
    {
    char buf [250], buf2 [10];
    int timeroff = 190 * timestep, timerdelay = 400 * timestep, timerlag = 20 * timestep;

    if (laststate != state)
        {
        texttimer = 1;
        laststate = state;
        }
    if (texttimer > 0)
        {
        if (state == 1)
            {
            static bool Latch = 0;
            font1->drawTextCentered (0, 7, -2.5, (char *)"YOU DEFEATED A SINGLE OPPONENT IN AN EARLY-WAR GERMAN FIGHTER PLANE.", &textcolor);
            font1->drawTextCentered (0, 6, -2.5, (char *)"BUT CAN YOU HANDLE 2 OPPONENTS, WHERE ONE HAS A TAIL GUNNER?", &textcolor);
            if ((!(NetworkMode & 16)) && (!Latch))
               {
               popen ("espeak -p 10 -a 66  -s 160 \"YOU DEFEATED A SINGLE OPPONENT IN AN EARLY-WAR GERMAN FIGHTER PLANE. BUT CAN YOU HANDLE TWO OPPONENTS, WHERE ONE HAS A TAIL GUNNER? \"", "r");
               Latch = 1;
               }
            return;
            }
        if (state == 2)
            {
            static bool Latch = 0;
            font1->drawTextCentered (0, 6, -2.5, (char *)"OK, LET'S TRY THREE OPPONENTS. TWO HAVE TAIL GUNNERS.", &textcolor);
            if ((!(NetworkMode & 16)) && (!Latch))
               {
               popen ("espeak -p 10 -a 66  -s 160 \"OK, LET'S TRY THREE OPPONENTS. TWO HAVE TAIL GUNNERS. \"", "r");
               Latch = 1;
               }
            return;
            }
        }
    if (state == 3)
        {
        static bool Latch = 0;
        font1->drawTextCentered (0, 12, -2.5, (char *)"MISSION COMPLETE.", &textcolor);
        font1->drawTextCentered (0, 10, -2.5, (char *)"FOR A MORE SOPHISTICATED MISSION, WE RECOMMEND NETWORK BATTLE 03.", &textcolor);
        if ((!(NetworkMode & 16)) && (!Latch))
           {
           popen ("espeak -p 10 -a 66  -s 160 \"MISSION COMPLETE. FOR A MORE SOPHISTICATED MISSION, WE RECOMMEND NETWORK BATTLE 03. \"", "r");
           Latch = 1;
           }
        if (timer > 1000)
           {
           state = 4;
           }
        }
    if (timer >= 0 && timer <= timeroff - timerlag)
        {
        font1->drawTextCentered (0, 12, -2, name, &textcolor);
        }
    if (timer >= timeroff + 6 * timerdelay && timer <= timeroff + 8 * timerdelay - timerlag && state > 0)
        {
        font1->drawTextCentered (0, 15, -2.5, (char *)"SOME TARGETING HINTS FOR RED-TEAM PLAYERS LIKE YOU:", &textcolor);
        key2string (key_TARGETPREVIOUS, buf2);
        sprintf (buf, "'%s' WILL TARGET THE PREVIOUS BLUE RADAR BLIP", buf2);
        font1->drawTextCentered (0, 13, -2.5, buf, &textcolor);
        key2string (key_RadarZoomIn, buf2);
        sprintf (buf, "'%s' WILL ZOOM RADAR RANGE IN,", buf2);
        font1->drawTextCentered (0, 10, -2.5, buf, &textcolor);
        key2string (key_RadarZoomOut, buf2);
        sprintf (buf, "'%s' WILL ZOOM RADAR RANGE OUT,", buf2);
        font1->drawTextCentered (0, 9, -2.5, buf, &textcolor);
        key2string (key_TARGETNEXT, buf2);
        sprintf (buf, "('%s' WOULD TARGET THE NEXT RED RADAR BLIP,)", buf2);
        font1->drawTextCentered (0, 7, -2.5, buf, &textcolor);
        }
    } //@ end MissionTutorial3::draw ()




MissionHeadToHead00::MissionHeadToHead00()
    {
    //
    //  Set up menu system to allow the player to read a description
    //  of the mission and select appropriate aircraft and
    //  munitions. Also open the necessary UDP sockets for
    //  outgoing and incoming traffic:
    //
    display ((char *)"MissionHeadToHead::MissionHeadToHead()", LOG_MOST);
    id = MISSION_NETWORKBATTLE06;
    if ((NetworkMode & 1)== 1)
       { // Client/Server mode
       strncpy (name, "HEAD TO HEAD MISSION.", 1024);
       strncpy (briefing, " CLIENT/SERVER MODE. LAC SHOULD COMMUNICATE THRU A LAC\n SERVER BY IP ADDRESS. 10 PLAYERS MAX. BECAUSE YOU\n ARE IN CLIENT/SERVER MODE, YOU CAN ACCESS THE LAC SERVER AND\n AS MANY AS 10 PLAYERS CAN JOIN.", 1024);
       }
    else
       { // PeerToPeer mode
       strncpy (name, "HEAD TO HEAD MISSION", 1024);
       strncpy (briefing, " PEER TO PEER MODE. LAC SHOULD ADDRESS ONE OTHER LAC PEER\n BY IP ADDRESS. 2 PLAYERS MAX. NO SERVER REQUIRED.\n CONFIGURE IP ADDRESS OF THE OTHER PLAYER IN YOUR\n LACCONFIG.TXT FILE", 1024);
       }
    selfighter [0] = DefaultAircraft;
    selweapons = 0;
    //
    //  Calculate a reasonable value for NetworkReceiveTimerInterval,
    //  based on the value of NetworkTransmitTimerInterval as configured
    //  within the "LacConfig.txt" file. We ought to check for InPackets
    //  more frequently than we are sending OutPackets, by the ratio of
    //  possible players in the mission. Thus in this case, where we
    //  could have as many as ten players in the mission, we will check
    //  for InPackets about twelve times as frequently as we send
    //  OutPackets as follows:
    //
    NetworkReceiveTimerInterval =  NetworkTransmitTimerInterval/ 3;
    //
    LoadServerIpAddress(); //  Get Peer IP address from LacConfig.txt
    //
    //  Turn off the global "NetworkOpponent" flag until a remote peer connects
    //  from the network. This flag will be activated if and when
    //  incoming UDP packets are ever received from a sentient:
    //
    NetworkOpponent = 0; //  Start mission with AI Maneuovering opponent.
    //
    //  Configure the network in preparation for online work.
    //
    //  (You don't want to make any changes in this area unless you
    //  know what you are doing and are already comfortable with the
    //  UDP protocol and the DNS system.)
    //
    if((NetworkMode & 1) == 0)
      { //@ PeerToPeer network mode is configured. In this mode we must open TWO Berkeley sockets.
      display ((char *)"@Attempting MissionHeadToHead00 in PeerToPeer Network mode.", LOG_NET);
      if (OpenUdpSocketForReceiving() == 0)
        {//@ Get here if we were able to open the required UDP socket for Receiving
        display ((char *)"@MissionHeadTohead00 PeerToPeer mode succesfully opened incoming UDP socket", LOG_NET);
        ConfigureIncomingUdpSocket();
        }
      else
        { //@ Get here if we were unable to open the required UDP socket
        display ((char *)"@MissionHeadToHead00 PeerToPeer mode unable to open incoming UDP socket.", LOG_NET);
        }
      if (OpenUdpSocketForSending() == 0)
        {//@ Get here if we were able to open the required UDP socket for Sending.
        display ((char *)"@MissionHeadTohead00 PeerToPeer mode succesfully opened outgoing UDP socket", LOG_NET);
        ConfigureOutgoingUdpSocket();
        }
      else
        { //@ Get here if we were unable to open the required UDP socket
        display ((char *)"@MissionHeadToHead00 PeerToPeer mode unable to open outgoing UDP socket.", LOG_NET);
        }
      }
    else if ((NetworkMode & 1) == 1)
      { //@ ClientServer mode (thru the server) requires only a single UDP port, used both for sending and receiving
      display ((char *)"@Attempting MissionHeadToHead00 in ClientServer Network mode.", LOG_NET);
      if (OpenClientUdpSocket() == 0)
        { //@ Get here if we were able to open the required ClientServer UDP Socket
        display ((char *)"@MissionHeadTohead00 ClientServer mode succesfully opened ClientUDP socket", LOG_NET);
        ConfigureClientUdpSocket();
        }
      else
        { //@ Get here if we were unable to open the required ClientUDP socket
        display ((char *)"@MissionHeadToHead00 ClientServer mode unable to open ClientUDP socket.", LOG_NET);
        }
      }

    //
    //  Now switch the user's "Mumble" application to the appropriate MissionCast channel:
    //
    event_CommsMacro17(); // Switch Mumble to single H2H channel regardless of team affiliation
    } //@ end MissionHeadToHead00::MissionHeadToHead00 ()

void MissionHeadToHead00::start ()
    {
    BotHitCone = 30.0; // Degrees width of target cone in which bots claim hits
    //
    //  This code gets executed only once per mission, as it starts up.
    //
    //  Initialize the landscape, place the player within it, and
    //  optimize cockpit instruments. Then load armament for all
    //  peers and spawn the AI aircraft for the mission.
    //
    //
    if (! (NetworkMode & 16))
       {
       popen ("espeak -p 10 -a 66  -s 160 \"Welcome to Peabody's Mission 06! It is bigger and more sophisticated than any of our three classic multi-player missions. Victory requires destruction of two opposing airfields, and HQ airfields are defended by an additional artillery battery.\"", "r");
       }
    MissionStateNetworkBattle = 0;
    display ((char *)"MissionHeadToHead::start()", LOG_MOST);
    NetworkPlayerKilled = false;
    //
    //  Make sure the value of "MyNetworkId" is appropriate, and change
    //  it to a value between 1 and 10 if necessary:
    //
    if ((MyNetworkId == 0) || (MyNetworkId > MaxPlayersInCurrentMission))
       { //  Get here if "MyNetworkId" has not yet been initialized or if its value is too high
       MyNetworkId = myrandom(MaxPlayersInCurrentMission); //  Randomize MyNetworkId
       MyNetworkId ++;
       }

    //
    //  Now configure the weather conditions for the mission:
    //
    int i, i2;
    day = 1;
    clouds = 2; //  1, 2, or 3.
    weather = WEATHER_SUNNY; //  Other weather available. Backspace past the underscore, then replace underscore for prompts.
    camera = 0; //  Place player in cockpit, looking forward
    sungamma = 25; //  Adjust brightness of sun and subtle shading, especially water textures. 25 is nice.
    heading = 220; //  Initial direction of travel

    //
    //  Now generate the landscape, hereafter named simply "l":
    //
    if (l != NULL)
        { //  If we already have landscape "l", delete it
        delete l;
        }
    //
    //  The next line of code can urge formation of any of various styles of landscape.
    //  The original template for this mission uses "LANDSCAPE_ALPINE_SEA" for this, but
    //  if you edit that keyword inside Codeblocks, it will suggest alternatives that
    //  will cause generation of desert, forest, arctic, or other landscapes.
    //
    l = new GLLandscape (space, LANDSCAPE_LOW_ALPINE, NULL);
    SeaLevel = 45.0; //  Calibrates altimeter to about "0" at sea level. Adjust as needed for different terrains. Was -12.915

    //
    //  Now use the landscape's "flatten()" function to landscape a long, flat runway, at landscape XY
    //  coordinates designated by the global floating-point variables "AirfieldXMin", "AirfieldYMin":
    //
    //  (Note that you will need to change the XY values of "AirfieldXMin" and "AirfieldYMin" in main.cpp
    //  if your landscape terrain forces relocation of your airfields.)
    //
    l->flatten (AirfieldXMin+28.0, AirfieldYMin+4, 29.2, 5); //  Flatten runway 29.2 units long, 5 units wide
    l->flatten (AirfieldXMin+46, AirfieldYMin+5, 7, 6); //  Flatten adjacent tarmac area 7 units long, 6 units wide
    l->flatten (AirfieldXMin + 40.0, AirfieldYMin + 25.0, 9, 5); //  RedHQ area.  Flatten artillery battery area 10 units long, 9 units wide. Was 10, 10.
    l->flatten (AirfieldXMin -470.0, AirfieldYMin + 25.0, 10, 4); // BlueHQ area. Flatten artillery battery area 10 units long, 9 units wide. Was 10, 5.
    //
    // Over-ride some defaults in the Mission Object Map, since this
    // mission will use more objects than any prior mission and therefore
    // will re-purpose some of the "Legacy" mission map objects:
    //
    MissionObjectBunkerRed1 = 0;
    MissionObjectBunkerBlue1 = 0;
    MissionObjectBatteryBlue1 = 0;
    MissionObjectBatteryRed1 = 0;
    MissionObjectHqBlue = 0;
    MissionObjectHqRed = 0;
    MissionObjectAirfieldBlue2 = 0;
    MissionObjectAirfieldRed2 = 0;
    MissionObjectRadarHqBlue = 0;
    MissionObjectRadarHqRed =0;
    MissionObjectRadarBlue2 = 0;
    MissionObjectRadarRed2 = 0;

    //
    //  Now insert RedTeam "Airfield00" structures onto the landscape near the runway, treating those structures as if
    //  they were any other mission object so they can be damaged and/or destroyed. This will be the HQ
    //  airfield for the RedTeam, followed by other RedTeam objects:
    //
    MissionObjectHqRed = 29; // Update Mission Object Map
    int n = MissionObjectHqRed; //  RedTeam HQ airfield facilities
    //  Note that the Airfield is special in that logic in other source code files makes provisions to
    //  periodically transmit its status to the server.
    ThreeDObjects [n]->tl->x = AirfieldXMin + 46.5;
    ThreeDObjects [n]->tl->z = AirfieldYMin + 8;
    //  Airfield X and Z positions have been set, but we must wait until later before we can set Y (altitude)...
    ThreeDObjects [n]->target = ThreeDObjects [0]; //  Airfields don't need a "target".
    ThreeDObjects [n]->o = &model_Airfield00; //  Load the 3d model for generation of its appearance
    ThreeDObjects [n]->newinit (STATIC_AIRFIELD00, 0, 400);
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability; //  Set initial airfield Durability
    ThreeDObjects [n]->zoom = 6.0; //  Scale airfield to a nice, prominent size.

    MissionObjectRadarHqRed = 27; // Update Mission Object Map
    n = MissionObjectRadarHqRed; //  RedTeam Rectangular RADAR Reflector
    ThreeDObjects [n]->tl->x = AirfieldXMin + 41.0;
    ThreeDObjects [n]->tl->z = AirfieldYMin + 6.2;
    ThreeDObjects [n]->target = ThreeDObjects [0];
    ThreeDObjects [n]->o = &model_RadarReflector;
    ThreeDObjects [n]->newinit (STATIC_RADARREFLECTOR, 0, 400);
    ThreeDObjects [n]->impact = 0.0;
    ThreeDObjects [n]->party = 1;
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 0.66;

    MissionObjectBatteryRed1 = 25; // Update Mission Object Map
    n = MissionObjectBatteryRed1; //  Artillery Battery Red1
    ThreeDObjects [n]->tl->x = AirfieldXMin + 39.0;
    ThreeDObjects [n]->tl->z = AirfieldYMin + 25.0;
    //  Battery X and Z positions have been set, but we must wait until later before we can set Y (altitude)...
    ThreeDObjects [n]->target = ThreeDObjects [0]; //  Batteries don't need a target.
    ThreeDObjects [n]->phi = 90;
    ThreeDObjects [n]->o = &model_battery;
    ThreeDObjects [n]->newinit (STATIC_BATTERY, 0, 400);
    ThreeDObjects [n]->impact = 1.0; //  Determines damage battleships inflict when they collide with something.
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability; //  Makes the carriers hard to damage.
    ThreeDObjects [n]->zoom = 6.0; //  Scale carrier to a nice, prominent size.

    MissionObjectAirfieldRed2 = 23; // Update Mission Object Map
    n = MissionObjectAirfieldRed2; //  RedTeam airfield #2 facilities
    ThreeDObjects [n]->tl->x = 720;
    ThreeDObjects [n]->tl->z = AirfieldYMin + 8;
    //  Airfield X and Z positions have been set, but we must wait until later before we can set Y (altitude)...
    ThreeDObjects [n]->target = ThreeDObjects [0]; //  Airfields don't need a "target".
    ThreeDObjects [n]->o = &model_Airfield00; //  Load the 3d model for generation of its appearance
    ThreeDObjects [n]->newinit (STATIC_AIRFIELD00, 0, 400);
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability; //  Set initial airfield Durability
    ThreeDObjects [n]->zoom = 6.0; //  Scale airfield to a nice, prominent size.

    MissionObjectRadarRed2 = 21; // Update Mission Object Map
    n = MissionObjectRadarRed2;  // Radar at field Red2
    ThreeDObjects [n]->tl->x = AirfieldXMin + 553.5;
    ThreeDObjects [n]->tl->z = AirfieldYMin + 6.2;
    ThreeDObjects [n]->target = ThreeDObjects [0];
    ThreeDObjects [n]->o = &model_RadarReflector;
    ThreeDObjects [n]->newinit (STATIC_RADARREFLECTOR, 0, 400);
    ThreeDObjects [n]->impact = 0.0;
    ThreeDObjects [n]->party = 1;
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 0.66;


    //
    //  Now insert BlueTeam "Airfield00" structures onto the landscape near the runway, treating those structures as if
    //  they were a single fighter aircraft so they can be damaged and/or destroyed. This will be the HQ
    //  airfield for the BlueTeam, followed by other BlueTeam objects:
    //
    MissionObjectHqBlue = 28;  // Update Mission Object Map
    n = MissionObjectHqBlue; //  BlueTeam HQ airfield Facilities
    //  Note that the Airfield is special in that logic in other source code files makes provisions to
    //  periodically transmit its status to the server.
    ThreeDObjects [n]->tl->x = -304;
    ThreeDObjects [n]->tl->z = 11.0;
    //  Airfield X and Z positions have been set, but we must wait until later before we can set Y (altitude)...
    ThreeDObjects [n]->target = ThreeDObjects [0]; //  Airfields don't need a "target".
    ThreeDObjects [n]->o = &model_Airfield00;
    ThreeDObjects [n]->newinit (STATIC_AIRFIELD00, 0, 400);
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 6.0;

    MissionObjectRadarHqBlue = 26; // Update Mission Object Map
    n = MissionObjectRadarHqBlue; //  BlueTeam Rectangular RADAR Reflector. Carefully place its xz directly atop the airfield tower.
    ThreeDObjects [n]->tl->x = AirfieldXMin -470.58; //  -470.5 ends up with the tower just barely within the convex reflector.
    ThreeDObjects [n]->tl->z = AirfieldYMin + 6.25;
    ThreeDObjects [n]->target = ThreeDObjects [0];
    ThreeDObjects [n]->o = &model_RadarReflector;
    ThreeDObjects [n]->newinit (STATIC_RADARREFLECTOR, 0, 400);
    ThreeDObjects [n]->impact = 0.0;
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 0.66;

    MissionObjectBatteryBlue1 = 24; // Update Mission Object Map
    n = MissionObjectBatteryBlue1; //  Artillery Battery Blue1
    ThreeDObjects [n]->tl->x = AirfieldXMin - 471.0;
    ThreeDObjects [n]->tl->z = AirfieldYMin + 26.0;
    ThreeDObjects [n]->target = ThreeDObjects [0];
    ThreeDObjects [n]->o = &model_battery;
    ThreeDObjects [n]->phi = 90;
    ThreeDObjects [n]->newinit (STATIC_BATTERY, 0, 400);
    ThreeDObjects [n]->impact = 1.0;
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 6.0;

    MissionObjectAirfieldBlue2 = 22;  // Update Mission Object Map
    n = MissionObjectAirfieldBlue2; //  BlueTeam airfield #2 Facilities
    ThreeDObjects [n]->tl->x = -815.5;
    ThreeDObjects [n]->tl->z = 11.0;
    //  Airfield X and Z positions have been set, but we must wait until later before we can set Y (altitude)...
    ThreeDObjects [n]->target = ThreeDObjects [0]; //  Airfields don't need a "target".
    ThreeDObjects [n]->o = &model_Airfield00;
    ThreeDObjects [n]->newinit (STATIC_AIRFIELD00, 0, 400);
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 6.0;

    MissionObjectRadarBlue2 = 20; // Update Mission Object Map
    n = MissionObjectRadarBlue2;  // Radar at field Red2
    ThreeDObjects [n]->tl->x = AirfieldXMin -982.08; //  -470.5 ends up with the tower just barely within the convex reflector.
    ThreeDObjects [n]->tl->z = AirfieldYMin + 6.25;
    ThreeDObjects [n]->target = ThreeDObjects [0];
    ThreeDObjects [n]->o = &model_RadarReflector;
    ThreeDObjects [n]->newinit (STATIC_RADARREFLECTOR, 0, 400);
    ThreeDObjects [n]->impact = 0.0;
    ThreeDObjects [n]->party = 1;
    ThreeDObjects [n]->Durability = ThreeDObjects [n]->maxDurability;
    ThreeDObjects [n]->zoom = 0.66;

    //
    //  Just a few "housekeeping details now, in preparation for running the mission:
    //
    playerInit ();
    PlayerAircraftType = fplayer->id;
    MissionRunning = false; //  Semaphore. Set on first pass through mission processtimer().
    fplayer->phi = 270; //  Player's initial direction of travel. (270 = straight West.)

    //
    //  This is a handy place to update our log file and generate a run-time status update:
    //
    display ((char *)"MissionHeadToHead::start setting PlayerAircraftType to: ", LOG_MOST);
    sprintf (DebugBuf, "%d", PlayerAircraftType);
    display (DebugBuf, LOG_MOST);

    //  Initialize all cockpit instruments to a stable starting point
    HudOnOff = 1;               //  Start out with HUD on.
    IffOnOff=0;                 //  Initialize IFF to off.
    MapViewOnOff = 0;           //  Make sure we have MapView off at start.
    RadarOnOff=0;               //  Initialize RADAR to off.
    RadarZoom = 1;              //  Set RADAR Range to 50 miles for this mission.
    ScreenFOVx = 1.0;           //  Reset view zoom to normal
    ScreenFOVy = 1.0;           //  Reset view zoom to normal
    //  Now optimize all cockpit instruments for this mission
    event_IffOnOff();           //  Turn on IFF for this mission.
#ifndef STEAMDECK
    event_RadarOnOff();         //  Turn on RADAR for this mission
#endif
    if (!HudLadderBarsOnOff)
        { //  Turn on HUD Ladder bars for this mission
        event_HudLadderBarsOnOff();
        }
    event_ZoomFovOut();         //  Start with wide field of view.
    event_ZoomFovOut();
    MaxPlayersInCurrentMission = 10;
    //
    //   Spawn ten shiny new AI aircraft, Defaulting to A6M2 "Zeroes".
    //   Throughout this mission, arriving UDP InPackets representing
    //   flight by remote, network-accessible peer client copies of LAC
    //   are accepted and examined, and the activities they
    //   describe are applied to the active AI aircraft designated
    //   within each received InPacket.
    //
    for (i = 1; i <= 10; i ++)
        {
        //  Initialize opponents. Last argument to newinit(),
        //   although it is named "intelligence" in the code,
        //   determines their effectivness. Lower means more
        //   effective. 400 is a pretty good value. 1200 makes
        //   them quite dumb.
        //
        ThreeDObjects [i]->newinit (FIGHTER_F4F, 0, 400);
        // Preserve aircraft type for later comparison to detect changes.
        MissionHeadToHeadPriorAircraft[i] = FIGHTER_F4F;
        //
        //  The "ThreeDObjects[]" array manages all of the active
        //  mission objects, and it contains an entry for each of
        //  the ten mission aircraft. Each of the ten entries is
        //  associated with a multitude of "attributes", each of
        //  which is accessed through a syntax like this: "->".
        //
        //  For example, the "Sentient" attribute counts upward
        //  when an aircraft has received a lot of network packets
        //  influencing its position and indicating that it is
        //  being flown by a living human connected via the
        //  Internet. On the other hand, the "Sentient" attribute
        //  counts downward with the routine passage of time.
        //  Accordingly, a "Sentient" value of "0" indicates that
        //  the corresponding aircraft is a "bot" that is not
        //  influenced by a network-connected human.
        //
        //  Choose appropriate starting values for the most important
        //  attributes of all 10 mission aircraft:
        //
        ThreeDObjects [i]->target = NULL; //  Best if bots don't have a target...
        ThreeDObjects [i]->o = &model_figAO; //  Load the appropriate 3d model for appearance of bot
        //  Position fighters in scattered xz locations:
        ThreeDObjects [i]->tl->x = -200 + (myrandom(400) - 200) + (150 * SIN(i * 360 / 11));
        ThreeDObjects [i]->tl->z =  200 + (myrandom(400) - 200) + (150 * COS(i * 360 / 11));
        ThreeDObjects [i]->ammo = 1600; //  Bots start out with 1600 machine gun bullets
        ThreeDObjects [i]->Sentient = 0; //  All fighters are bots until a stream of InPackets reveals them to be Sentient.
        ThreeDObjects [i]->MyMissionPlayerNumber = i; //  Assign all 10 players their "MyMissionPlayerNumber" (used elsewhere)
        //
        //  This is another good place to update our diagnostic reporting and log with details about our bots:
        //
        sprintf (DebugBuf, "MissionHeadToHead::start() initializing Bot #%d", i);
        display (DebugBuf, LOG_MOST);
        sprintf (
                DebugBuf,
                "MissionHeadToHead::start() ThreeDObjects [i]->MyMissionPlayerNumber = %d",
                ThreeDObjects [i]->MyMissionPlayerNumber
                );
        display (DebugBuf, LOG_MOST);
        //
        //  Now make sure none of the mission aircraft is lugging missiles or bombs:
        //
        for (i2 = 0; i2 < missiletypes; i2 ++)
            { //  examine every "hardpoint" on each aircraft
            ThreeDObjects [i]->missiles [i2] = 0; //  Start out lugging no ordnance anywhere.
            }
        } //  End of loop that spawns and configures all 10 mission bots.
    //
    //  Just a few more "housekeeping" items to make sure this mission always starts out
    //  in the same way with stable counters, timers, ordnance, etc.:
    //
    texttimer = 0;
    MissionOutPacketCount = 0;
    MissionIdNegotiationCount = 0;
    NetworkTransmitTimer = -1000; //  Don't send any OutPackets for the first 1 second of the mission.
    ConfigureOrdnanceForOnlineMissions();
    UpdateOnlineScoreLogFileWithNewSorties();
    ArmPlayerAtRequestedField();
    //
    //  Now give the player a "target" based on his team affiliation: Note that
    //  the logic can always refer to the player as "fplayer" and associated
    //  attributes can be accessed through syntax like "fplayer->" etc.
    //
    if (MyNetworkId%2)
       { //  Get here if player is a member of RedTeam
       fplayer->target = ThreeDObjects[MissionObjectHqBlue]; //  Target BlueTeam HQ
       }
    else
       { //  Get here if player is a member of BlueTeam
       fplayer->target = ThreeDObjects[MissionObjectHqRed]; //  Target RedTeam HQ
       }

    // Ensure aircraft is ready for combat
    //
    //  Do not try to understand or change this "ThrustReadiness" logic. It is
    //  purposely undocumented and is used by the server for some secret, anti-
    //  cheating logic:
    //
    ThrustReadiness = (
                   (float)fplayer->DefensiveLethality +
                   fplayer->maxthrust +
                   fplayer->RollRate +
                   fplayer->manoeverability +
                   fplayer->maxDurability +
                   fplayer->maxgamma +
                   (float)fplayer->statLethality +
                   fplayer->StaticDrag +
                   fplayer->SpeedBrakePower +
                   fplayer->MaxFullPowerAltRatio +
                   fplayer->inertia +
                   fplayer->deadweight +
                   fplayer->CompressibilitySpeed +
                   fplayer->CompressibilitySpeedWithSpeedBrakes +
                   fplayer->StallSpeed +
                   fplayer->ServiceCeilingAltitude
                );
    if (fplayer->WepCapable)
       {
       ThrustReadiness += 200;
       }
    if (ThrustReadiness < 1000)
       {
       display ((char *)"Error. Selected Aircraft ThrustReadiness is insufficient.", LOG_MOST);
       game_quit(); // Airplane performance parameters didn't load properly.
       }
    } //@ end MissionHeadToHead00::start ()

int MissionHeadToHead00::processtimer (Uint32 dt)
    {
    //  Get here every few milliseconds during this mission.
    //  Update all timers and initiate timer-dependent
    //  logic as necessary. This big function controls all of the
    //  action and dynamic elements of the mission. Everything
    //  that is animated or dynamic is controlled here, as the
    //  logic processes this function over and over again, as
    //  fast as it can go.
    //
    //  Local Variables:
    //
    int i;
    int MissionAircraftNumber;
    int BytesReceived = 0;
    //
    // Recommend an initial elevator effect of "0" do avoid a lot of redouts:
    //
    fplayer->recelevatoreffect = 0;
    //
    //  Now advance a few of the timers that will be used throughout
    //  this mission:
    //
    MissionHeadToHeadTimer += DeltaTime; //  Advance by milliseconds
    MissionNetworkBattleRadarTimer += DeltaTime; //  Advance by milliseconds
    MumbleTimeRemainingBeforeChannelReset -= DeltaTime; //  This one counts down.
    if (!MissionRunning)
       { //  Get here if this is the FIRST pass through processtimer().
       //
       //  This block of code is executed only ONCE, at the beginning of the mission.
       //
       //  Set up player details that cannot be set up in mission start().
       DegradeFlightModelDueToOrdnanceLoad(); //  If lugging heavy weapons, diminish climb rate
       fplayer->FuelLevel = 96.0; //  Start the player out with just 6% fuel as this mission commences.
       if (fplayer->missiles [0] >= 4)
          { //  Get here if this is a medium or heavy bomber. Cut fuel enough to prevent reaching next airfield.
          fplayer->FuelLevel = 1.0;
          }
       if (fplayer->missiles [0] >= 12)
          { //  Get here if this is a heavy bomber. Cut fuel enough to prevent reaching next airfield.
          fplayer->FuelLevel = 0.5;
          }
       if (fplayer->party == 1)
          { //  Red team. Need to reverse compass direction to fly toward action.
          fplayer->phi -= 180;
          }
       /*
       *
       * The following block of code attempts to cause the player to
       * spawn with zero airspeed. It works, but it isn't sufficient
       * because something else causes airspeed to build back to
       * about 160 MPH within about one second after spawning.
       *
       * However, it may be useful in the future, so it ought to
       * be preserved.
       */
       fplayer->realspeed = 0.0;
       fplayer->InertiallyDampenedPlayerSpeed = 0.0;
       ClearSpeedHistoryArrayFlag = true;
       fplayer->accx = 0.0;
       fplayer->accy = 0.0;
       fplayer->accz = 0.0;

       //
       //  Due to the quirky way objects are positioned as a mission commences, this
       //  is the first reasonable opportunity to adjust the altitude of mission
       //  objects populating our landscape. Adjust them all according to the
       //  terrain upon which they are located. This logic is assisted by two
       //  handy terrain functions, named "getHeight()" and "getExactHeight()".
       //  Each expects two input parameters designating a specific terrain
       //  location in XZ coordinates, and each returns the altitude of the
       //  terrain at that point, which equates to the associated Y coordinate.
       //

       //  Player aircraft altitude at startup should be very low above ground.
       fplayer->tl->y = l->getHeight(AirfieldXMin, AirfieldYMin);
       fplayer->tl->y += 60.0; //  Raise player aircraft 60 units in "y"

       //  BlueTeam Artillery Battery #1
       ThreeDObjects[MissionObjectBatteryBlue1]->tl->y = l->getExactHeight(AirfieldXMin - 471.0, AirfieldYMin + 24.0);
       ThreeDObjects[MissionObjectBatteryBlue1]->tl->y += 1.0; //  Raise Battery 0.66 units in "y"

       //  RedTeam Artillery Battery #1
       ThreeDObjects[MissionObjectBatteryRed1]->tl->y = l->getExactHeight(AirfieldXMin + 39.0, AirfieldYMin + 23.0);
       ThreeDObjects[MissionObjectBatteryRed1]->tl->y += 1.0; //  Raise Battery 2.00 units in "y"

       //  Airfield BlueHQ facilities altitude
       ThreeDObjects[MissionObjectRadarHqBlue]->tl->y = l->getExactHeight(AirfieldXMin -470.58, AirfieldYMin + 6.25); //  BlueTeam Radar Reflector
       ThreeDObjects[MissionObjectRadarHqBlue]->tl->y += 3.2; // Was 3.1, but I suspect it was colliding with the airfield sometimes.
       ThreeDObjects[MissionObjectHqBlue]->tl->y = l->getHeight(-304, 11);
       ThreeDObjects[MissionObjectHqBlue]->tl->y += 0.90; //  BlueTeam airfield facilities get raised 0.90 units

       ThreeDObjects[MissionObjectAirfieldBlue2]->tl->y = l->getExactHeight(-815.5, 11.0);
       ThreeDObjects[MissionObjectAirfieldBlue2]->tl->y += 0.90;
       ThreeDObjects[MissionObjectRadarBlue2]->tl->y = l->getExactHeight(AirfieldXMin -470.58, AirfieldYMin + 6.25); //  BlueTeam Radar Reflector
       ThreeDObjects[MissionObjectRadarBlue2]->tl->y += 3.2; // Was 3.1, but I suspect it was colliding with the airfield sometimes.


       //  Airfield RedHQ facilities altitude
       ThreeDObjects[MissionObjectRadarHqRed]->tl->y = l->getExactHeight(AirfieldXMin + 41.0, AirfieldXMin + 6.2); //  RedTeam Radar Reflector
       ThreeDObjects[MissionObjectRadarHqRed]->tl->y += 12.3;
       ThreeDObjects[MissionObjectHqRed]->tl->y = l->getHeight(AirfieldXMin + 46.5, AirfieldYMin+8);
       ThreeDObjects[MissionObjectHqRed]->tl->y +=0.90; //  RedTeam airfield facilities get raised 0.90 units.

       ThreeDObjects[MissionObjectAirfieldRed2]->tl->y = l->getHeight(720, AirfieldYMin + 8);
       ThreeDObjects[MissionObjectAirfieldRed2]->tl->y +=0.90; //  BlueTeam airfield facilities get raised 0.90 units
       ThreeDObjects[MissionObjectRadarRed2]->tl->y = l->getExactHeight(AirfieldXMin -470.58, AirfieldYMin + 6.25); //  BlueTeam Radar Reflector
       ThreeDObjects[MissionObjectRadarRed2]->tl->y += 3.2; // Was 3.1, but I suspect it was colliding with the airfield sometimes.

       if (fplayer->missiles [0] >= 4 || fplayer->id == FIGHTER_D3A || fplayer->id == BOMBER_B5N)
          { //  Heavy bombers need more initial altitude and distance to avoid stalling and crashing...
          fplayer->tl->y += 60;
          sprintf (DebugBuf, "MissionHeadToHead::processtimer() Heavy bomber launching. AirfieldRequested = %d", AirfieldRequested);
          display (DebugBuf, LOG_MOST);
          if (AirfieldRequested >= 3)
             { //  Get here if launching from the most remote airfield (in a heavy bomber).
             display ((char *)"MissionHeadToHead::processtimer() Increasing heavy bomber spawn altitude from Field 4", LOG_MOST);
             fplayer->tl->y += 320; // This is a bomber airfield. Give them extra altitude at start. 160 yields 9400 ft.
             fplayer->FuelLevel = 99; // Full fuel when willing to take off from most remote airfield.
             }
          }
       //  Make sure player starts out with landing gear and flaps retracted in any aircraft that permits retraction
       fplayer->UndercarriageLevel = 0;
       fplayer->FlapsLevel = 0;
       //fplayer->FlapsLevel = 1;
       for (i=1; i<=10; i++)
          { // Start bots at medium altitude
          ThreeDObjects[i]->tl->y += 150;
          }
       MissionRunning = true; //  For next pass, Signal that this startup loop has already been done.
       } //  End block of code used only ONCE, at very beginning of mission    //
    //
    //  Continue main line of processtimer() code. This gets executed  many times per second while Mission runs.
    //
    timer += dt; //  Advance mission timer.
    //
    //  The next few blocks of code will play various audio messages
    //  at the beginning of the mission to help the player become
    //  oriented. Individual events are repeated during each of several
    //  values of "MissionStateNetworkBattle". Those "states", in turn,
    //  are advanced step-by-step as "timer" advances beyond various
    //  boundary values.
    //
    //  Mission designers should avoid creating any additional audio
    //  sound files because they use up a lot of RAM and their
    //  creation is beyond the scope of simple mission design,
    //  requiring a lot of complicated steps.
    //
    //  However, Mission designers can easily skip some of the
    //  following audio messages or change the timing alloted
    //  for each.
    //
    //  All of this logic is dominated by the value of "timer",
    //  which triggers transitions among important values of
    //  "MissionStateNetworkBattle", which was just advanced
    //  by the prior line of code. It accumulates the time
    //  duration of the mission in milliseconds.
    //
    if (timer > 10000 && MissionStateNetworkBattle == 0 && NetworkTransmitTimer >= NetworkTransmitTimerInterval)
       { //  Only get here once, 10 seconds into the mission, as we've just begun transmitting OutPackets
       //  with an available setting for MyNetworkId. Vocalize "Red" or "Blue" according to player's
       //  team affiliation:
       if (MyNetworkId % 2)
          { //  Get here if MyNetworkId is an odd number
          //  Vocalize "RED"
          sound->setVolume (SOUND_RED, 126);
          sound->play (SOUND_RED, false);
          }
       else
          {
          //  Vocalize "BLUE"
          sound->setVolume (SOUND_BLUE, 126);
          sound->play (SOUND_BLUE, false);
          }
       MissionStateNetworkBattle = 1; //  This MissionState is done. Advance to next.
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 1 && (timer > PriorStateEndTimer +600))
       { //  Only get here once, 600 ms after MissionStateNetworkBattle
       //  advances to "1":
       //
       if (!RadarOnOff)
          {
          // If player has not already activated RADAR, to it for him:
          event_RadarOnOff();
          }
       //  Now vocalize the player's "MyNetworkId" value, a single
       //  digit between "1" and "10". This is part of the mission's
       //  audio greeting for the player during the first few seconds:
       switch (MyNetworkId)
          {
          case 1:
              {
              sound->setVolume (SOUND_DIGIT001, 126);
              sound->play (SOUND_DIGIT001, false);
              break;
              }
          case 2:
              {
              sound->setVolume (SOUND_DIGIT002, 126);
              sound->play (SOUND_DIGIT002, false);
              break;
              }
          case 3:
              {
              sound->setVolume (SOUND_DIGIT003, 126);
              sound->play (SOUND_DIGIT003, false);
              break;
              }
          case 4:
              {
              sound->setVolume (SOUND_DIGIT004, 126);
              sound->play (SOUND_DIGIT004, false);
              break;
              }
          case 5:
              {
              sound->setVolume (SOUND_DIGIT005, 126);
              sound->play (SOUND_DIGIT005, false);
              break;
              }
          case 6:
              {
              sound->setVolume (SOUND_DIGIT006, 126);
              sound->play (SOUND_DIGIT006, false);
              break;
              }
          case 7:
              {
              sound->setVolume (SOUND_DIGIT007, 126);
              sound->play (SOUND_DIGIT007, false);
              break;
              }
          case 8:
              {
              sound->setVolume (SOUND_DIGIT008, 126);
              sound->play (SOUND_DIGIT008, false);
              break;
              }
          case 9:
              {
              sound->setVolume (SOUND_DIGIT009, 126);
              sound->play (SOUND_DIGIT009, false);
              break;
              }
          case 10:
              {
              sound->setVolume (SOUND_DIGIT010, 126);
              sound->play (SOUND_DIGIT010, false);
              break;
              }
          default:
              {
              break;
              }
          }
        MissionStateNetworkBattle = 2; //  This MissionState is done. Advance to next.
        PriorStateEndTimer = timer;
        }
    if (MissionStateNetworkBattle == 2 && (timer > PriorStateEndTimer +1100))
       { //  Only get here once, 1100 sec after MissionStateNetworkBattle
       //  advances to "2":
       //
       //  This is a good place to degrade fuel, ammo, and ordnance according to
       //  the repair state of our HQ airfield, so that new players, just entering
       //  the battle in a late-war aircraft, will suffer degredation, but
       //  if they enter the battle in an early-war aircraft, no such degredation
       //  is asserted: Update cockpit "SystemMessagePanel" accordingly:
       //
       if (MyNetworkId%2)
          { //  RedTeam MissionHeadToHead
          if (ThreeDObjects[MissionObjectHqRed]->Durability < ThreeDObjects[MissionObjectHqRed]->maxDurability * 0.4)
             { //  Get here if player's RedTeam HQ is heavily damaged. Diminish fuel/armament for late-war aircraft.
             display ((char *)"MissionHeadToHead state 2: Player's RedTeam HQ is heavily damaged.", LOG_MOST);
             if (fplayer->HistoricPeriod > 1)
                { //  Get here if the player is flying a late-war or postwar aircraft in this MissionHeadToHead
                fplayer->FuelLevel *= 0.2;
                fplayer->ammo /= 5;
                //
                //  Now diminish late-war aircraft bomb and rocket ordnance due to heavy HQ airfield damage:
                //
                int i2;
                for (i2 = 0; i2 < missiletypes; i2 ++)
                    {
                    if (i2 == 0)
                       { //  Rack0 = BOMB01
                       fplayer->missiles [i2] /= 3;
                       display ((char *)"MissionHeadToHead::processtimer() diminishing RedTeam late-war bomb load due to heavy HQ airfield damage", LOG_MOST);
                       }
                    if (i2 == 5)
                       { //  Rack5 = DFM Rockets
                       fplayer->missiles [i2] /=3;
                       display ((char *)"MissionHeadToHead::processtimer() diminishing RedTeam late-war rocket load due to heavy HQ airfield damage", LOG_MOST);
                       }
                    }
                }
             else
                { //  Get here if flying an early-war aircraft
                sprintf (SystemMessageBufferA, "WE HAVE FUEL/ORDNANCE FOR THAT AIRCRAFT.");
                NewSystemMessageNeedsScrolling = true;
                }
             }
          else
             { //  Get here if player's RedTeam HQ is NOT heavily damaged.
             display ((char *)"MissionHeadToHead state 1: Player's RedTeam HQ is NOT heavily damaged.", LOG_MOST);
             sprintf (SystemMessageBufferA, "OUR HQ FACILITIES PERMIT FULL FUEL/ORDNANCE.");
             NewSystemMessageNeedsScrolling = true;
             }
          }
       else
          { //  BlueTeam MissionHeadToHead
          if (ThreeDObjects[MissionObjectHqBlue]->Durability < ThreeDObjects[MissionObjectHqBlue]->maxDurability * 0.4)
             { //  Get here if player's BlueTeam HQ is heavily damaged. Diminish fuel/armament for late-war aircraft.
             if (fplayer->HistoricPeriod > 1)
                { //  Get here if the player is flying a late-war or postwar aircraft in this MissionHeadToHead
                fplayer->FuelLevel *= 0.2;
                fplayer->ammo /= 5;
                //
                //  Now diminish late-war aircraft bomb and rocket ordnance due to heavy HQ airfield damage
                //
                int i2;
                for (i2 = 0; i2 < missiletypes; i2 ++)
                    {
                    if (i2 == 0)
                       { //  Rack0 = BOMB01
                       fplayer->missiles [i2] /= 3;
                       display ((char *)"MissionHeadToHead::processtimer() diminishing BlueTeam late-war bomb load due to heavy HQ airfield damage", LOG_MOST);
                       }
                    if (i2 == 5)
                       { //  Rack5 = DFM Rockets
                       fplayer->missiles [i2] /=3;
                       display ((char *)"MissionHeadToHead::processtimer() diminishing BlueTeam late-war rocket load due to heavy HQ airfield damage", LOG_MOST);
                       }
                    }
                }
             else
                { //  Get here if flying an early-war aircraft.
                sprintf (SystemMessageBufferA, "WE HAVE FUEL/ORDNANCE FOR THAT AIRCRAFT.");
                NewSystemMessageNeedsScrolling = true;
                }
             }
          else
             { //  Get here if player's BlueTeam HQ is NOT heavily damaged.
             sprintf (SystemMessageBufferA, "OUR HQ FACILITIES PERMIT FULL FUEL/ORDNANCE.");
             NewSystemMessageNeedsScrolling = true;
             }
          }
       sound->setVolume (SOUND_YOUHAVEAUTHORITYTOPROCEED, 126);
       sound->play (SOUND_YOUHAVEAUTHORITYTOPROCEED, false);
       MissionStateNetworkBattle = 3;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 3 && (timer > PriorStateEndTimer +2700))
       { //  Only get here once, 2700 ms after MissionStateNetworkBattle
       //  advances to "3":
       //  Vocalize "Weapons Free"
       sound->setVolume (SOUND_WEAPONSFREE, 126);
       sound->play (SOUND_WEAPONSFREE, false);
       MissionStateNetworkBattle = 4;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 4 && (timer > PriorStateEndTimer +3000))
       { //  Only get here once, 3000 ms after MissionStateNetworkBattle
       //  advances to "4":
       //
       //  Vocalize "Mission telemetry available from LAC server at"
       sound->setVolume (SOUND_BEEP1, 20);
       sound->play (SOUND_BEEP1, false);
       sprintf (SystemMessageBufferA, "LAC SERVER IS AT LACSERVER2.LINUXAIRCOMBAT.COM");
       NewSystemMessageNeedsScrolling = true;
       sound->setVolume (SOUND_MISSIONTELEMETRYAVAILABLEFROMLACSERVERAT, 126);
       sound->play (SOUND_MISSIONTELEMETRYAVAILABLEFROMLACSERVERAT, false);
       MissionStateNetworkBattle = 5;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 5 && (timer > PriorStateEndTimer +3300))
       { //  Only get here once, 3300 sec after MissionStateNetworkBattle
       //  advances to "5":
       //  Vocalize "Linux Air Combat dot com"
       sound->setVolume (SOUND_BOSENETDOTNODASHIPDOTBIZ, 126);
       sound->play (SOUND_BOSENETDOTNODASHIPDOTBIZ, false);
       MissionStateNetworkBattle = 6;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 6 && (timer > PriorStateEndTimer +3700))
       { //  Only get here once, 3700 ms after MissionStateNetworkBattle
       //  advances to "6":
       //
       //  Vocalize "Global assignment audio at"
       sound->setVolume (SOUND_BEEP1, 20);
       sound->play (SOUND_BEEP1, false);
       sprintf (SystemMessageBufferA, "TUNE MUMBLE RADIO: LACSERVER2.LINUXAIRCOMBAT.COM");
       NewSystemMessageNeedsScrolling = true;
       sound->setVolume (SOUND_GLOBALASSIGNMENTAUDIOATMUMBLE, 126);
       sound->play (SOUND_GLOBALASSIGNMENTAUDIOATMUMBLE, false);
       MissionStateNetworkBattle = 7;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 7 && (timer > PriorStateEndTimer +2500))
       { //  Only get here once, 2500 ms after MissionStateNetworkBattle
       //  advances to "7":
       //
       //  Vocalize "Linux Air Combat.com"
       sound->setVolume (SOUND_BOSENETDOTNODASHIPDOTBIZ, 126);
       sound->play (SOUND_BOSENETDOTNODASHIPDOTBIZ, false);
       MissionStateNetworkBattle = 8;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 8 && (timer > PriorStateEndTimer +3500))
       { //  Only get here once, 3500 ms after MissionStateNetworkBattle
       //  advances to "8":
       //
       //  Vocalize "Mission comms on channel"
       sound->setVolume (SOUND_MISSIONCOMMSONCHANNEL, 126);
       sound->play (SOUND_MISSIONCOMMSONCHANNEL, false);
       MissionStateNetworkBattle = 9;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 9 && (timer > PriorStateEndTimer +2000))
       { //  Only get here once, 2000 ms after MissionStateNetworkBattle
       //  advances to "9":
       //
       //  Vocalize "Linux Air Combat"
       sound->setVolume (SOUND_LINUXAIRCOMBAT, 126);
       sound->play (SOUND_LINUXAIRCOMBAT, false);
       MissionStateNetworkBattle = 10;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 10 && (timer > PriorStateEndTimer +1500))
       { //  Only get here once, 1500 ms after MissionStateNetworkBattle
       //  advances to "10":
       //
       //  Vocalize "MissionNetworkBattle01"
       sound->setVolume (SOUND_MISSIONNETWORKBATTLE01, 126);
       sound->play (SOUND_MISSIONNETWORKBATTLE01, false);
       MissionStateNetworkBattle = 11;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 11 && (timer > PriorStateEndTimer +2500))
       { //  Only get here once, 2500 ms after MissionStateNetworkBattle
       //  advances to "11":
       //
       //  Vocalize "Squad comms on subchannel"
       sound->setVolume (SOUND_SQUADCOMMSONSUBCHANNEL, 126);
       sound->play (SOUND_SQUADCOMMSONSUBCHANNEL, false);
       MissionStateNetworkBattle = 12;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 12 && (timer > PriorStateEndTimer +2500))
       { //  Only get here once, 2500 ms after MissionStateNetworkBattle
       //  advances to "12":
       //
       //  Vocalize "Red" or "Blue" according to player's team affiliation:
       sound->setVolume (SOUND_RED, 126);
       if(MyNetworkId % 2)
          {
          sound->setVolume (SOUND_RED, 126);
          sound->play (SOUND_RED, false);
          }
       else
          {
          sound->setVolume (SOUND_BLUE, 126);
          sound->play (SOUND_BLUE, false);
          }
       //
       // Disable or remove the following five lines unless you are testing
       // mission-ending conditions and need to assert some automated airfield damage.
       //
       //sprintf (DebugBuf, "MissionNetworkBattle03::processtimer(): BlueHQ Strength = %f. MissionEndingTimer = %d. MissionEndingTimer2 = %d.\n", ThreeDObjects[MissionObjectHqBlue]->Durability, MissionEndingTimer, MissionEndingTimer2);
       //display (DebugBuf, LOG_MOST);
       //display ((char *)"MissionNetworkBattle03::processtimer(): Invoking TestDamageMissionObjectHqRed().", LOG_MOST);
       //TestDamageMissionObjectHqBlue(); // DebugRJB
       //TestDamageMissionObjectAirfieldBlue2(); // DebugRJB
       //
       // Also modify the following line depending on whether testing automated damage or not:
       //
       MissionStateNetworkBattle = 13; // Normally 13. Change to 11 to repeat TestDamage calls.
       //
       //
       PriorStateEndTimer = timer;
       }

    //
    //  Mission Designers: If you want to insert additional, timed, one-time steps
    //  into your mission, you can continue the pattern of the 12 prior
    //  "MissionStateNetworkBattle" blocks with additional, similar blocks here.
    //
    //  You could create as many new code blocks, each activated according to
    //  the pattern of the above 12 blocks as time and "MissionStateNetworkBattle"
    //  advance, as you want. Within each block you have a lot of freedom
    //  to handle any one-time event you can imagine.
    //
    //  You could easily put new messages into the SystemMessagePanel and/or
    //  play or replay additional sound files or beeps, or you could change
    //  the direction of travel of ships, destroy or repair objects, change
    //  Mumble channels, etc.
    //
    if (MissionStateNetworkBattle == 13 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "13":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 14.\"", "r");
          }
       MissionStateNetworkBattle = 14;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 14 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "14":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 15.\"", "r");
          }
       MissionStateNetworkBattle = 15;
       PriorStateEndTimer = timer;
       }
    if (MissionStateNetworkBattle == 15 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "15":
       //
       if (MissionCommander == MyNetworkId)
          { // Get here if the current player is the MissionCommander
          //
          // Now, since we are the MissionCommander, we transmit
          // the current position and status of mobile or changing
          // objects to other players.
          //
          // This is done by sending the following Morse Radio
          // command string referencing "1" as our mission
          // state, implying "ChronoMilestone 1".
          //
          // strncpy (&MorseCharacterOut[0], "CCCCCCCCCC11", 15);
          MissionChronoMilestone = 1;
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 16 and I am the MissionCommander. Transmitting Milestone 1.\"", "r");
             }
          }
        else
          {
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 16 and I am Not the MissionCommander.\"", "r");
             }
          }
       MissionStateNetworkBattle = 16;
       PriorStateEndTimer = timer;
       } // End MissionState 15 logic
    if (MissionStateNetworkBattle == 16 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "16":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 17.\"", "r");
          }
       MissionStateNetworkBattle = 17;
       PriorStateEndTimer = timer;
       } // End MissionState 16 logic
    if (MissionStateNetworkBattle == 17 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "17":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 18.\"", "r");
          }
       MissionStateNetworkBattle = 18;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 18 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "18":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 19.\"", "r");
          }
       MissionStateNetworkBattle = 19;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 19 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "19":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66  -s 140 \"Mission State = 20.\"", "r");
          }
       MissionStateNetworkBattle = 20;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 20 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "20":
       //
       if (MissionCommander == MyNetworkId)
          { // Get here if the current player is the MissionCommander
          //
          // Now, since we are the MissionCommander, we transmit
          // the current position and status of mobile or changing
          // objects to other players.
          //
          // This is done by sending the following Morse Radio
          // command string referencing "2" as our mission
          // state, implying "ChronoMilestone 2".
          //
          // strncpy (&MorseCharacterOut[0], "CCCCCCCCCC22", 16);
          MissionChronoMilestone = 2;
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 21 and I am the MissionCommander. Transmitting Milestone 2.\"", "r");
             }
          }
        else
          {
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 21 and I am Not the MissionCommander.\"", "r");
             }
          }
       MissionStateNetworkBattle = 21;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 21 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "21":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 22.\"", "r");
          }
       MissionStateNetworkBattle = 22;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 22 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "22":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 23.\"", "r");
          }
       MissionStateNetworkBattle = 23;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 23 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "23":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 24.\"", "r");
          }
       MissionStateNetworkBattle = 24;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 24 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "24":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 25.\"", "r");
          }
       MissionStateNetworkBattle = 25;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 25 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "25":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 26.\"", "r");
          }
       MissionStateNetworkBattle = 26;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 26 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "26":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 27.\"", "r");
          }
       MissionStateNetworkBattle = 27;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 27 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "27":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 28.\"", "r");
          }
       MissionStateNetworkBattle =28;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 28 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "28":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 29.\"", "r");
          }
       MissionStateNetworkBattle = 29;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 29 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "29":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 30.\"", "r");
          }
       MissionStateNetworkBattle = 30;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 30 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "30":
       //
       if (MissionCommander == MyNetworkId)
          { // Get here if the current player is the MissionCommander
          //
          // Now, since we are the MissionCommander, we transmit
          // the current position and status of mobile or changing
          // objects to other players.
          //
          // This is done by sending the following Morse Radio
          // command string referencing "2" as our mission
          // state, implying "ChronoMilestone 2".
          //
          // strncpy (&MorseCharacterOut[0], "CCCCCCCCCC33", 16);
          MissionChronoMilestone = 3;
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 31 and I am the MissionCommander. Transmitting Milestone 3.\"", "r");
             }
          }
        else
          {
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 31 and I am Not the MissionCommander.\"", "r");
             }
          }
       MissionStateNetworkBattle = 31;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 31 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "31":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 32.\"", "r");
          }
       MissionStateNetworkBattle = 32;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectHqBlue();
       }

    if (MissionStateNetworkBattle == 32 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "32":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 33.\"", "r");
          }
       MissionStateNetworkBattle = 33;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 33 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "33":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 34.\"", "r");
          }
       MissionStateNetworkBattle = 34;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 34 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "34":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 35.\"", "r");
          }
       MissionStateNetworkBattle = 35;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 35 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "35":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 36.\"", "r");
          }
       MissionStateNetworkBattle = 36;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 36 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "36":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 37.\"", "r");
          }
       MissionStateNetworkBattle = 37;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 37 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "37":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 38.\"", "r");
          }
       MissionStateNetworkBattle = 38;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 38 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "38":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 39.\"", "r");
          }
       MissionStateNetworkBattle = 39;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 39 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "39":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 40.\"", "r");
          }
       MissionStateNetworkBattle = 40;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 40 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "40":
       //
       if (MissionCommander == MyNetworkId)
          { // Get here if the current player is the MissionCommander
          //
          // Now, since we are the MissionCommander, we transmit
          // the current position and status of mobile or changing
          // objects to other players.
          //
          // This is done by sending the following Morse Radio
          // command string referencing "2" as our mission
          // state, implying "ChronoMilestone 2".
          //
          // strncpy (&MorseCharacterOut[0], "CCCCCCCCCC44", 16);
          MissionChronoMilestone = 4;
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 41 and I am the MissionCommander. Transmitting Milestone 4.\"", "r");
             }
          }
        else
          {
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 41 and I am Not the MissionCommander.\"", "r");
             }
          }
       MissionStateNetworkBattle = 41;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 41 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "41":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 42.\"", "r");
          }
       MissionStateNetworkBattle = 42;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 42 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "42":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 43.\"", "r");
          }
       MissionStateNetworkBattle = 43;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 43 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "43":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 44.\"", "r");
          }
       MissionStateNetworkBattle = 44;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 44 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "44":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 45.\"", "r");
          }
       MissionStateNetworkBattle = 45;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 45 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "45":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 46.\"", "r");
          }
       MissionStateNetworkBattle = 46;
       PriorStateEndTimer = timer;
       // TestDamageMissionObjectAirfieldBlue2();
       }

    if (MissionStateNetworkBattle == 46 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "46":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 47.\"", "r");
          }
       MissionStateNetworkBattle = 47;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 47 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "47":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 48.\"", "r");
          }
       MissionStateNetworkBattle = 48;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 48 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "48":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 49.\"", "r");
          }
       MissionStateNetworkBattle = 49;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 49 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "49":
       //
       if (! (NetworkMode & 16))
          {
          // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 50.\"", "r");
          }
       MissionStateNetworkBattle = 50;
       PriorStateEndTimer = timer;
       }

    if (MissionStateNetworkBattle == 50 && (timer > PriorStateEndTimer +10000))
       { //  Only get here once, 10000 ms after MissionStateNetworkBattle
       //  advances to "50":
       //
       if (MissionCommander == MyNetworkId)
          { // Get here if the current player is the MissionCommander
          //
          // Now, since we are the MissionCommander, we transmit
          // the current position and status of mobile or changing
          // objects to other players.
          //
          // This is done by sending the following Morse Radio
          // command string referencing "2" as our mission
          // state, implying "ChronoMilestone 2".
          //
          // strncpy (&MorseCharacterOut[0], "CCCCCCCCCC55", 16);
          MissionChronoMilestone = 5;
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 51 and I am the MissionCommander. Transmitting Milestone 5.\"", "r");
             }
          }
        else
          {
          if (! (NetworkMode & 16))
             {
             // popen ("espeak -p 10 -a 66 -s 140 \"Mission State = 51 and I am Not the MissionCommander.\"", "r");
             }
          }
       MissionStateNetworkBattle = 51;
       PriorStateEndTimer = timer;
       }


    //
    //  Now, after checking to see if we need to process any one-time "MissionState"
    //  events, we need to loop through all Mission aircraft and determine whether
    //  we should re-spawn any that have been destroyed. Also, preserve each aircraft
    //  type prior to arrival of the next InPacket.
    //
    for (MissionAircraftNumber=1; MissionAircraftNumber <= 10; MissionAircraftNumber ++)
        {
        //  Examine all 10 aircraft and consider replacing any that have exploded.
        if (ThreeDObjects [0]->explode > 500 * timestep)
           {
           //  Player's aircraft exploded more than 500 ms ago but has not been re-spawned and
           //  player hasn't pressed <ESC>.
           game_quit (); // Player plane is dead and player has waited for program to exit.
           }
        if (ThreeDObjects [0]->explode > 450 * timestep)
           { //  Player's aircraft exploded recently and he is almost out of time to press <ESC> before program exits.
           sound->setVolume (SOUND_BEEP1, 20); //  beep softly
           sound->play (SOUND_BEEP1, false);
           }
        if (!ThreeDObjects[MissionAircraftNumber]->active && (myrandom(10000)>9990))
            { //  Get here 0.5% of the time after any other plane explodes or crashes. Re-spawn destroyed aircraft.
            //
            //  This is a handy place to log some run-time diagnostics:
            //
            sprintf (DebugBuf, "MissionHeadToHead::ProcessTimer() re-spawning aircraft #%d.", MissionAircraftNumber);
            display (DebugBuf, LOG_MOST);
            //
            //  We may need some extra steps if this aircraft was flown
            //  by a "Sentient" player.
            //
            //  At this point we may want to wait for one or two packet
            //  periods since, due to network latency and the normal time
            //  between our OutPackets, the remote peer won't learn of
            //  his death instantly. Although the remote peer will stop
            //  sending packets once he knows he's dead, during the
            //  interim we must expect him to send one or two more
            //  packets as if he's still alive. If we generate and
            //  position our new bot before the remote peer stops
            //  sending packets, then the arrival of just one of those
            //  packets will cause our bot to instantly leap to the
            //  XYZ position last occupied by the remote peer and
            //  continue from there. That's NOT what we want because
            //  it would make it look like our Victim didn't really die!
            //  Accordingly, we want to set the global "NetworkReceiveTimer"
            //  back to -400 to make it wait awhile, and we want to force
            //  the location of the re-spawned aircraft away from the
            //  prior position as follows:
            //
            if (ThreeDObjects[MissionAircraftNumber]->Sentient > 3)
               {//  Get here if the destroyed aircraft was piloted by a Sentient. Some extra steps are needed.
               GetNetworkApiPacket(); //  Throw away any InPacket that has already sneaked in....
               DiscardAnyInPacketsInQueue(); //  Remove any stale inpackets that might otherwise corrupt our respawning parameters
               InPacket.UdpObjXPosition -=300; //  Make SURE no InPacket places replacement bot nearby.
               InPacket.UdpObjZPosition -=300; //  Make SURE no InPacket places replacement bot nearby.
               NetworkReceiveTimer= -400; // Wait awhile before getting next InPacket
               // Preserve this aircraft type for later comparison to detect future changes:
               MissionHeadToHeadPriorAircraft[MissionAircraftNumber] = ThreeDObjects[MissionAircraftNumber]->id;
               } //  End of special, additional timing and position logic for respawning a formerly "Sentient" player
            //
            //  Now take all steps necessary to re-spawn a new aircraft to replace
            //  the one that was destroyed:
            //
            ThreeDObjects [MissionAircraftNumber]->newinit (FIGHTER_A6M2, i + 1, 400); //  For this mission, bots are always in A6M2 "Zeroes".
            ThreeDObjects [MissionAircraftNumber]->id = FIGHTER_A6M2;
            ThreeDObjects [MissionAircraftNumber]->Durability = ThreeDObjects [MissionAircraftNumber]->maxDurability; //  Repair the new aircraft
            ThreeDObjects [MissionAircraftNumber]->immunity = 50 * timestep; //  Make this new aircraft invulnerable for the first few seconds
            ThreeDObjects [MissionAircraftNumber]->activate (); //  Activate that new aircraft
            ThreeDObjects [MissionAircraftNumber]->killed = false; //  Advertise that he is alive.
            ThreeDObjects [MissionAircraftNumber]->ammo = 1600; //  Bots get 1600 bullets each.
            ThreeDObjects [MissionAircraftNumber]->MyMissionPlayerNumber = MissionAircraftNumber; //  Make my player number globally visible
            //
            //  Move this new aircraft to a new, random position in the neighborhood.
            //
            ThreeDObjects [MissionAircraftNumber]->tl->x = 200 + (myrandom(20) - 10);
            ThreeDObjects [MissionAircraftNumber]->tl->z = 200 + (myrandom(20) - 10);
            ThreeDObjects[MissionAircraftNumber]->tl->y = l->getHeight(ThreeDObjects[MissionAircraftNumber]->tl->x, ThreeDObjects[MissionAircraftNumber]->tl->z);
            ThreeDObjects[MissionAircraftNumber]->tl->y += 260 + (myrandom(80) - 40);
            ThreeDObjects [MissionAircraftNumber]->Sentient = 0; //  Reset the "Sentient" attribute of this new aircraft (all start out as bots)
            ThreeDObjects [MissionAircraftNumber]->thrustUp(); //  Give this bot some thrust
            ThreeDObjects [MissionAircraftNumber]->thrustUp(); //  And even a bit MORE thrust....
            //
            //  This is a good point to generate some run-time diagnostic reporting and update our logfile about this new aircraft:
            //
            sprintf (
                    DebugBuf,
                    "MissionHeadToHead::processTimer() respawning plane %d @ ThreeDObjects[MissionAircraftNumber]->tl->x = %f ThreeDObjects[MissionAircraftNumber]->tl->y = %f ThreeDObjects[MissionAircraftNumber]->tl->z = %f",
                    MissionAircraftNumber,
                    ThreeDObjects[MissionAircraftNumber]->tl->x,
                    ThreeDObjects[MissionAircraftNumber]->tl->y,
                    ThreeDObjects[MissionAircraftNumber]->tl->z
                    );
            display (DebugBuf, LOG_MOST);

            //  Now make sure our new aircraft is NOT lugging any missiles or bombs:
            for (i = 0; i < missiletypes; i ++)
                {
                ThreeDObjects [MissionAircraftNumber]->missiles [i] = 0;
                }
            //  This aircraft may still be in the process of exploding. We should stop that:
            ThreeDObjects [MissionAircraftNumber]->explode = 0; //  Stop the explosion.
            //  Bots behave best if they do NOT have a target:
            ThreeDObjects [MissionAircraftNumber]->target = NULL;
            } //  End of logic that replaces destroyed aircraft to keep the mission running for awhile.
        } //  End of loop that examines each mission aircraft to preserve their type and respawn those destroyed.
    // Check to see if the player's aircraft has been destroyed:
    if (!ThreeDObjects[0]->active)
       { //  Get here whenever the player's aircraft has been destroyed.
       NetworkPlayerKilled = true;
       //  Stop this aircraft from generating any sounds:
       sound->stop (SOUND_PLANE1);
       sound->stop (SOUND_PLANE2);
       sound->stop (SOUND_WINDNOISE);
       WindNoiseOn = false;
       }
    if (MumbleTimeRemainingBeforeChannelReset < 1000)
       { //  Get here if it's been too long since our last Mumble command
       if (MumbleManagement)
          {
          event_CommsMacro18(); //  Reset player to proper Mumble MissionCast channel
          //  Now format a message to be displayed on the Cockpit's "SystemMessage Panel":
          sprintf (SystemMessageBufferA, "MUMBLE RESET TO MISSIONCAST CHANNEL.");
          //  And inform cockpit.cpp to scroll our new message into view:
          NewSystemMessageNeedsScrolling = true;
          sound->setVolume (SOUND_BEEP1, 60); //@ Medium-volume beep
          sound->play (SOUND_BEEP1, false);
          }
       else
          { // Get here if user disabled LAC's management of Mumble channel changes.
          MumbleChannelPresumed = 95; //@ Signal cockpit Mumble Panel
          if (! (NetworkMode & 16))
             { // Get here if Mumble vocalization is NOT disabled.
             popen ("espeak -p 10 -a 66  -s 160 \"Team is switching back to the MissionCast Channel.\"", "r");
             }
          sprintf (SystemMessageBufferA, "TEAM SWITCHING TO MISSIONCAST CHANNEL.");
          //  And inform cockpit.cpp to scroll our new message into view:
          NewSystemMessageNeedsScrolling = true;
          }
       //  Now make sure we will do this again after a LONG time, to force
       //  everybody to monitor the appropriate Mumble channel periodically:
       MumbleTimeRemainingBeforeChannelReset = 10000000; //  10,000 seconds
       }
    if (MissionNetworkBattleRadarTimer > 100)
       { //  Get here 10 times /second.
       MissionNetworkBattleRadarTimer = 0; //  Reset this timer in preparation for next time...
       //
       //  This loop is a handy place for any special code that needs to
       //  be activated periodically for smooth motion, like moving
       //  carriers or testing to see if the operator has activated
       //  "Autopilot", etc:
       //
       // Rotate the four RADAR antennas:
       //
       if (ThreeDObjects[MissionObjectRadarHqBlue]->Durability > 200)
          { //  Get here if the BlueTeam HQ airfield is not too damaged for RADAR Antenna Rotation.
          ThreeDObjects[MissionObjectRadarHqBlue]->phi += 10; //  Rotate the BlueTeam Radar Reflector antenna 10 degrees.
          }
       if (ThreeDObjects[MissionObjectRadarHqBlue]->phi >= 360)
          { //  If it's rotated beyond 360 degrees, reset it.
          ThreeDObjects[MissionObjectRadarHqBlue]->phi = 0;
          }
       if (ThreeDObjects[MissionObjectRadarHqRed]->Durability > 200)
          { //  Get here if the RedTeam HQ airfield is not too damaged for RADAR Antenna Rotation.
          ThreeDObjects[MissionObjectRadarHqRed]->phi += 10; //  Rotate the RedTeam Radar Reflector antenna 10 degrees.
          }
       if (ThreeDObjects[MissionObjectRadarHqRed]->phi >= 360)
          { //  If it's rotated beyond 360 degrees, reset it.
          ThreeDObjects[MissionObjectRadarHqRed]->phi = 0;
          }
       if (ThreeDObjects[MissionObjectRadarBlue2]->Durability > 200)
          { //  Get here if the BlueTeam HQ airfield is not too damaged for RADAR Antenna Rotation.
          ThreeDObjects[MissionObjectRadarBlue2]->phi += 10; //  Rotate the BlueTeam Radar Reflector antenna 10 degrees.
          }
       if (ThreeDObjects[MissionObjectRadarBlue2]->phi >= 360)
          { //  If it's rotated beyond 360 degrees, reset it.
          ThreeDObjects[MissionObjectRadarBlue2]->phi = 0;
          }
       if (ThreeDObjects[MissionObjectRadarRed2]->Durability > 200)
          { //  Get here if the RedTeam HQ airfield is not too damaged for RADAR Antenna Rotation.
          ThreeDObjects[MissionObjectRadarRed2]->phi += 10; //  Rotate the BlueTeam Radar Reflector antenna 10 degrees.
          }
       if (ThreeDObjects[MissionObjectRadarRed2]->phi >= 360)
          { //  If it's rotated beyond 360 degrees, reset it.
          ThreeDObjects[MissionObjectRadarRed2]->phi = 0;
          }
       AutoPilot(); //  If player has requested "AutoPilot", hold this altitude.
       //
       // Now we will check to determine whether the value of "MissionChronoMilestone" has advanced
       // since the last time we checked 100 milliseconds ago. To do this, we will compare
       // "MissionChronoMilestone" with "PriorChronoMilestone" as follows:
       //
       if (MissionChronoMilestone != PriorChronoMilestone)
          { // Get here within 100 milliseconds of receipt of a new Chrono Milestone message
          sprintf (SystemMessageBufferA, "NEW MISSIONCHRONOMILESTONE = %d", MissionChronoMilestone);
          NewSystemMessageNeedsScrolling = true;
          PriorChronoMilestone = MissionChronoMilestone; // Prevent repeating this change detection.
          //
          // At this point, a more sophisticated mission would move, orient, and configure
          // as many as 10 mobile mission objects according to hard-coded data associated
          // with the received ChronoMilestone value in order to keep them synchronized
          // with the corresponding objects of the MissionCommander. It's as if the
          // MissionCommander's message means: "Everybody listen up! I am the MissionCommander.
          // I am about to send a reference to a hard-coded table of the positions of every
          // object that I have been moving according to my timers, because on my system
          // all of those objects have reached the referenced positions and orientations
          // according to plan. You are ordered to immediately move the corresponding objects
          // on your local maps accordingly, so everybody sees them in matching locations,
          // orientations, etc."
          //
          switch (MissionChronoMilestone)
             {
             case 1:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 1.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 1 sync command.\"", "r");
                   }
                MissionStateNetworkBattle = 16;
                break;
                }
             case 2:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 2.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 2 sync command.\"", "r");
                   }
                 MissionStateNetworkBattle = 21;
                break;
                }
             case 3:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 3.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 3 sync command.\"", "r");
                   }
                MissionStateNetworkBattle = 31;
                break;
                }
             case 4:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 4.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 4 sync command.\"", "r");
                   }
                MissionStateNetworkBattle = 41;
                break;
                }
             case 5:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 5.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 5 sync command.\"", "r");
                   }
                MissionStateNetworkBattle = 51;
                break;
                }
             case 6:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 6.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 6 sync command.\"", "r");
                   }
                break;
                }
             case 7:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 7.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 7 sync command.\"", "r");
                   }
                break;
                }
             case 8:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 8.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 8 sync command.\"", "r");
                   }
                break;
                }
             case 9:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 9.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 9 sync command.\"", "r");
                   }
                break;
                }
             case 10:
                {
                //
                // Get here within 100 ms of receipt of a Morse Code message alerting us
                // of the need to immediately update the position, orientation, velocity,
                // durability, or any other attributes of any and all mission objects that
                // change as a result of the mission's design upon reaching
                // MissionChronoMilestone 10.
                //
                if (!(NetworkMode & 16))
                   { // Get here if the user has not blocked use of espeak
                   // popen ("espeak -p 10 -a 66 \"Received Mission Chrono Milestone 10 sync command.\"", "r");
                   }
                break;
                }
             default:
                { // Only get here if the received value of MissionChronoMilestone is > 9.
                display ((char *)"Received invalid value for MissionChronoMilestone.", LOG_MOST);
                }
             }
          }
       } //  End loop that gets executed 10 times per second.
    if (MissionHeadToHeadTimer > 1000)
       { //  Get here once every second.
       MissionHeadToHeadTimer = 0;
       //
       //  This loop is a handy place to process events that don't need
       //  attention very often, like checking for "Fratricide" and gradually
       //  "aging" slow processes like "GoodMenuBehavior" and "Sentient"
       //  level.
       //
       // Correct any recent incoming errors in MissionChronoMilestone:
       //
       MilestoneCorrectionCheck();
       //
       // Check for recent Fratricide infractions:
       //
       if (FratricideShameFactor < 60000.0)
          { //  Get here if repentence is still possible
          FratricideShameFactor *= 0.80; //  Shame doesn't last forever...
          if (FratricideShameFactor <= 50)
             { //  Get here if it's been a long time since shameful activity
             FratricideShameFactor = 0; //  Erase any remaining shame....
             }
          }
       if (FratricideShameFactor > 50)
          { //  Get here if we should be ashamed of ourselves for fratricide
          IffOnOff = 0; // Punishment for recent, possibly innocent, fratricide attempt(s)
          //  Format a message for display on cockpit SystemMessagePanel:
          sprintf (SystemMessageBufferA, "IFF DEACTIVATED");
          //  Now set a flag to inform cockpit.cpp to scroll that message into view:
          NewSystemMessageNeedsScrolling = true;
          }
       if (FratricideShameFactor > 40000)
          { //  Get here if we should be ashamed of ourselves for fratricide
          IffOnOff = 0; // Punishment for recent, very serious fratricide attempt(s)
          RadarOnOff = 0; // More punishment
          HudOnOff = 0; // More punishment
          //  Format a message for display on cockpit SystemMessagePanel:
          sprintf (SystemMessageBufferA, "IFF, RADAR, & TACTICAL STATUS DEACTIVATED");
          //  Now set a flag to inform cockpit.cpp to scroll that message into view:
          NewSystemMessageNeedsScrolling = true;
          }
       //
       //  LAC's online missions use the value of "Sentient" to determine whether
       //  a mission aircraft is being flown by a human or if it is a bot. Higher
       //  numbers of "Sentient" mean, with increasing probability, that the
       //  corresponding aircraft has recently been flown by a human. Lower
       //  values of "Sentient" mean that it has been a long time since a human
       //  controlled the corresponding aircraft, so its recent movements have
       //  been driven by local "bot" logic". This is a handy place to diminish
       //  the value of "Sentient" for all aircraft so that it will eventually
       //  "expire" down toward zero. (Note that every aircraft in the mission is
       //  assigned a "Sentient" attribute, and that the value of "Sentient" is
       //  incremented by mission.cpp's "LoadVariablesFromNetworkApiPacket()"
       //  function every time a network InPacket is received for each aircraft.
       //  Those InPackets arrive 5 times per second from every nearby aircraft
       //  flown by a real, live human opponent, so this value of "Sentient" will
       //  generally be quite high. It only gets down below zero after the logic
       //  in this "once-per-second" loop slowly counts it down or "expires" it:
       //
       int AircraftCount;
       for (AircraftCount =0; AircraftCount<=10; AircraftCount++)
          { //  Examine every aircraft in the mission
          if (ThreeDObjects[AircraftCount]->Sentient >1)
             { //  If this aircraft was flown by a Sentient recently
             ThreeDObjects [AircraftCount]->Sentient --; //  "Age" the Sentient value so it expires if not refreshed by more InPackets
             }
          }
       if (GoodMenuBehavior > 1)
         { //  GoodMenuBehavior dosen't last forever.
         GoodMenuBehavior--;
         if (GoodMenuBehavior <2)
            {
            ReturnedToCombat = false; //  "ReturnedToCombat" signals other logic, possibly to guard against cheating.
            }
         }
       if (ReturnedToCombat && GoodMenuBehavior < 2)
          { //  Get here if the player previously pressed <ESC> then returned to flight, but has not yet been fully punished
          sound->play (SOUND_BEEP1, false);
          fplayer->Durability *= 0.05; //  Punish player with a lot of new damage
          fplayer->Durability--;
          sprintf (SystemMessageBufferA, "ABUSE OF <ESC> DETECTED.");
          NewSystemMessageNeedsScrolling = true;
          if (! (NetworkMode & 16))
             { // Get here if the user has not disabled espeak
             popen ("espeak -p 130 -a 127 -s 165 \"Escape abuse detected.\"", "r");
             }
          }
       if (MissionIdNegotiationCount > 32)
          { //  Get here if we've been unable to negotiate unique value for "MyNetworkId" after 32 attempts
          sound->setVolume (SOUND_BEEP1, 20); //  and beep softly
          sound->play (SOUND_BEEP1, false);
          sprintf (SystemMessageBufferA, "THIS MISSION IS FULL. TRY ANOTHER.");
          NewSystemMessageNeedsScrolling = true;
          }
       RepairDamagedAirfields(); //  Good to do this once each second.
       // sprintf (SystemMessageBufferA, "MISSIONCHRONOMILESTONE = %d", MissionChronoMilestone);
       // NewSystemMessageNeedsScrolling = true;
       } //  end of (MissionHeadToHeadTimer > 1000)
    BattleDamageRiskTimer += DeltaTime;
    if ((BattleDamageRiskTimer > 5000) || (BattleDamageRiskTimer > (abs)(myrandom(131072))))
       { //  Get here at least every 5 seconds, or possibly sooner by random chance
       BattleDamageRiskTimer = 0;
       CalcDamageRiskFromNearbyOpposition(); //  Determine if we suffer damage from enemy bombers or airfield
       ThreeDObjects[0]->Durability -= CalculatedDamageDueToCurrentRisk; //  Admit damage for risk we took.
       if (CalculatedDamageDueToCurrentRisk > 0)
          { //  Get here once every time we suffer new damage. Log it...
          sprintf (DebugBuf, "MissionHeadToHead::processTimer() fplayer->Durability is now %f.", fplayer->Durability);
          display (DebugBuf, LOG_MOST);
          if (fplayer->Durability < 0)
             { //  Get here if damage from locally managed airfields or bombers killed us.
             UpdateOnlineScoreLogFileWithCalculatedRisks(); //  Log it...
             }
          }
       CalculatedDamageDueToCurrentRisk = 0; //  After admitting that damage amount, clear it.
       }
    MissionTenSecondTimer += DeltaTime;
    if (MissionTenSecondTimer > 10000)
       { // Get here once every 10 seconds
       MissionTenSecondTimer = 0; // Will expire again in 10 more seconds
       HighestRecentMyNetworkId = 0; // Reset records of recent player numbers
       if (MissionCommanderCandidate > MyNetworkId)
          { // If any Inpacket of prior 10 seconds came from a player with higher ID than me
          MissionCommander = MissionCommanderCandidate; // Then THAT player is MissionCommander
          }
       else
          { // Otherwise, I am the MissionCommander
          MissionCommander = MyNetworkId;
          }
       // sprintf (SystemMessageBufferA, "MISSIONCOMMANDER = %d", MissionCommander);
       // NewSystemMessageNeedsScrolling = true;
       MissionCommanderCandidate = 0; // Erase stale values from prior 10 seconds
       }
    StaticObjectUpdateTimer += DeltaTime;
    if (StaticObjectUpdateTimer > 2000)
       { //  Get here when it's time to update network peers regarding any damaged airfields, etc.
       float TempFloat1;
       StaticObjectUpdateTimer = 0; //  Reset this timer for overflow in 2 more seconds.
       //
       //  Get here about once every 2 seconds.
       //
       //  Now check the "Durability" attribute of static 3d objects (like airfield facilities)
       //  to see if one can be found that has sustained battle damage. If so, invert the value
       //  of that Durability attribute (resulting in a negative number) so that other logic will
       //  transmit and interpret it as an absolute value instead of a relative damage value.
       //
       //  This is because LAC's "classic" missions use negative "Durability" numbers as a special
       //  signal to one another. A negative "Durability" indicates broadcast or reception of
       //  the true, current maintenance state of one of the mission resource facilities. Positive
       //  values, on the other hand, indicate a CHANGE in durability instead of the actual,
       //  correct, current value. From time to time, each LAC client transmits these negative
       //  numbers as "static updates" so that others can know if a mission object is more damaged
       //  than they thought. This block of logic, invoked about once in four seconds, checks all
       //  important mission resources to see if one is damaged. If so, once in 4 seconds, its value
       //  is converted into a negative number and transmitted to the server, which relays it out to
       //  all other nearby players. Other logic receives these negative numbers and, if a mission
       //  resource (like an airfield, battleship, artillery battery, aircraft carrier, or naval
       //  destroyer) was more damaged than previously known, the new value over-writes the old
       //  value. This is one of TWO means by which damage is propogated. The other means comes
       //  about more frequently: At least 5 times per second, every player sends an "OutPacket"
       //  to the server advertising his position, orientation, speed, and other details. Those
       //  packets can also "claim" to have damaged other players or mission objects. That's how
       //  you take and receive most battle damage.
       //
       //  Airfield damage is complicated, because you can "claim" to have damaged an airfield,
       //  but you are also making repairs to your own airfield at various rates. Accordingly,
       //  the exchange of network packets implements kind of an online "debate" about the
       //  true airfield strength. The ultimate strength results from a kind of a compromise
       //  among all of these claims and static updates. During all of these updates and
       //  exchanges, the recipient of any new airfield status information is always required
       //  to accept the WORST status, so if anybody knows of any NEW damage, not previously
       //  known to others, it prevails over any stale information.
       //
       StaticUpdateSwitcher ++;
       if (StaticUpdateSwitcher == 1)
          { //  Get here if it's time to handle MissionObjectHqBlue
          if (ThreeDObjects[MissionObjectHqBlue]->active)
             { // Get here if this object has NOT been destroyed. Issue Static update of its status.
             TempFloat1 = ThreeDObjects[MissionObjectHqBlue]->Durability;
             TempFloat1 *= -1.0; //  Make it a negative number to trigger static transmission logic
             ThreeDObjects[MissionObjectHqBlue]->DamageInNetQueue = TempFloat1;
             }
          else
             { //@ Get here if this MissionObject has been destroyed.
             // Inform all other players to drain its repair state down to 0.01:
             ThreeDObjects[MissionObjectHqBlue]->DamageInNetQueue = -0.01;
             }
          }
       else if (StaticUpdateSwitcher == 2)
          { //  Get here if it's time to handle MissionObjectHqRed
          if (ThreeDObjects[MissionObjectHqRed]->active)
             { // Get here if this object has NOT been destroyed. Issue Static update of its status.
             TempFloat1 = ThreeDObjects[MissionObjectHqRed]->Durability;
             TempFloat1 *= -1.0; //  Make it a negative number to trigger static transmission logic
             ThreeDObjects[MissionObjectHqRed]->DamageInNetQueue = TempFloat1;
             }
          else
             { //@ Get here if this MissionObject has been destroyed.
             // Inform all other players to drain its repair state down to 0.01:
             ThreeDObjects[MissionObjectHqRed]->DamageInNetQueue = -0.01;
             }
          }
       else if (StaticUpdateSwitcher == 3)
          { //  Get here if it's time to handle MissionObjectAirfieldBlue2
          if (ThreeDObjects[MissionObjectAirfieldBlue2]->active)
             { // Get here if this object has NOT been destroyed. Issue Static update of its status.
             TempFloat1 = ThreeDObjects[MissionObjectAirfieldBlue2]->Durability;
             TempFloat1 *= -1.0; //  Make it a negative number to trigger static transmission logic
             ThreeDObjects[MissionObjectAirfieldBlue2]->DamageInNetQueue = TempFloat1;
             }
          else
             { //@ Get here if this MissionObject has been destroyed.
             // Inform all other players to drain its repair state down to 0.01:
             ThreeDObjects[MissionObjectAirfieldBlue2]->DamageInNetQueue = -0.01;
             }
          }
       else if (StaticUpdateSwitcher == 4)
          { //  Get here if it's time to handle MissionObjectAirfieldRed2
          if (ThreeDObjects[MissionObjectAirfieldRed2]->active)
             { // Get here if this object has NOT been destroyed. Issue Static update of its status.
             TempFloat1 = ThreeDObjects[MissionObjectAirfieldRed2]->Durability;
             TempFloat1 *= -1.0; //  Make it a negative number to trigger static transmission logic
             ThreeDObjects[MissionObjectAirfieldRed2]->DamageInNetQueue = TempFloat1;
             }
          else
             { //@ Get here if this MissionObject has been destroyed.
             // Inform all other players to drain its repair state down to 0.01:
             ThreeDObjects[MissionObjectAirfieldRed2]->DamageInNetQueue = -0.01;
             }
          }
       else if (StaticUpdateSwitcher == 5)
          { //  Get here if it's time to handle MissionObjectBatteryBlue1
          if (ThreeDObjects[MissionObjectBatteryBlue1]->active)
             { // Get here if this object has NOT been destroyed. Issue Static update of its status.
             TempFloat1 = ThreeDObjects[MissionObjectBatteryBlue1]->Durability;
             TempFloat1 *= -1.0; //  Make it a negative number to trigger static transmission logic
             ThreeDObjects[MissionObjectBatteryBlue1]->DamageInNetQueue = TempFloat1;
             }
          else
             { //@ Get here if this MissionObject has been destroyed.
             // Inform all other players to drain its repair state down to 0.01:
             ThreeDObjects[MissionObjectBatteryBlue1]->DamageInNetQueue = -0.01;
             }
          }
       else if (StaticUpdateSwitcher == 6)
          { //  Get here if it's time to handle MissionObjectBatteryRed1
          if (ThreeDObjects[MissionObjectBatteryRed1]->active)
             { // Get here if this object has NOT been destroyed. Issue Static update of its status.
             TempFloat1 = ThreeDObjects[MissionObjectBatteryRed1]->Durability;
             TempFloat1 *= -1.0; //  Make it a negative number to trigger static transmission logic
             ThreeDObjects[MissionObjectBatteryRed1]->DamageInNetQueue = TempFloat1;
             }
          else
             { //@ Get here if this MissionObject has been destroyed.
             // Inform all other players to drain its repair state down to 0.01:
             ThreeDObjects[MissionObjectBatteryRed1]->DamageInNetQueue = -0.01;
             }
          }
       if (StaticUpdateSwitcher >  6)
          { // Get here if we've exausted all of this mission's use instances of "StaticUpdateSwitcher". Reset it:
          StaticUpdateSwitcher = 0;
          }
       }

    //
    //  Update NetworkReceiveTimer and determine if it's now time
    //  to check for arrival of a new NetworkApi UDP packet:
    //
    NetworkReceiveTimer += dt;
    if (NetworkReceiveTimer > NetworkReceiveTimerInterval )
       { //  Get here every time NetworkReceiveTimer expires. Check for new InPacket:
       NetworkReceiveTimer = 0; //  Reset timer in preparation for next expiration.
       BytesReceived = GetNetworkApiPacket();
       if (BytesReceived == sizeof (LacUdpApiPacket))
          { //  Get here if a new InPacket has arrived.
          //  Report this for run-time debugging and log it in log file:
          display ((char *)"MissionHeadToHead BytesReceived=", LOG_NET);
          sprintf (DebugBuf, "%i", BytesReceived);
          display (DebugBuf, LOG_NET);
          //  Now process that InPacket, extracting everything of value from it:
          LoadVariablesFromNetworkApiPacket(timer);
          if (MissionHeadToHeadPriorAircraft[InPacket.UdpObjPlayerNumber] != InPacket.UdpObjVehicle)
             { //  Get here if this network peer is in a different type of aircraft
              //
              //  Now we must tell higher-level logic about the new aircraft type. This is
              //  associated as the "id" attribute of each mission object, and is
              //  tracked within the "ThreeDObjects[]" array as follows:
              //
              ThreeDObjects[InPacket.UdpObjPlayerNumber]->id = (int)InPacket.UdpObjVehicle;
              //
              //  And since this remote player is now in a different type of aircraft, we
              //  now need to reinitialize him as follows:
              //
              ThreeDObjects[InPacket.UdpObjPlayerNumber]->newinit (ThreeDObjects[InPacket.UdpObjPlayerNumber]->id, 0, 400);
             }
          //  Now preserve this InPacket's aircraft type for comparison with the next InPacket for this player:
          MissionHeadToHeadPriorAircraft[InPacket.UdpObjPlayerNumber] = InPacket.UdpObjVehicle;
          } //  end "Get here if a new InPacket has arrived".
       } //  End of logic that handles expiration of NetworkReceiveTimer.
    //
    //  Update NetworkTransmitTimer and determine if it's now time
    //  to send a new NetworkApi UDP packet:
    //
    NetworkTransmitTimer += dt;
    if (NetworkTransmitTimer > NetworkTransmitTimerInterval && !NetworkPlayerKilled)
       { //  Get here if we're alive and it's time to send a new network API packet.
       NetworkTransmitTimer=0;
       //  Find out if we've damaged anything since our last OutPacket:
       MissionHeadToHead00RetrieveFirstDamageDescription();
       //  OK, now our OutPacket is ready. Transmit it:
       SendNetworkApiPacket();
       }
    //
    //  Check for mission-ending conditions. This mission ends when either RedTeam or BlueTeam
    //  destroys the opposing HQ airfield and the opposing Airfield #1:
    //
    static bool BlueHqAlive = true;
    static bool RedHqAlive = true;
    static bool BlueAirfield2Alive = true;
    static bool RedAirfield2Alive = true;
    static bool BlueTeamHasWonTheBattle = false;
    static bool RedTeamHasWonTheBattle = false;

    if (ThreeDObjects[MissionObjectHqBlue]->active)
       {
       BlueHqAlive = true;
       }
    else
       {
       BlueHqAlive = false;
       }

    if (ThreeDObjects[MissionObjectHqRed]->active)
       {
       RedHqAlive = true;
       }
    else
       {
       RedHqAlive = false;
       }

    if (ThreeDObjects[MissionObjectAirfieldBlue2]->active)
       {
       BlueAirfield2Alive = true;
       }
    else
       {
       BlueAirfield2Alive = false;
       }

    if (ThreeDObjects[MissionObjectAirfieldRed2]->active)
       {
       RedAirfield2Alive = true;
       }
    else
       {
       RedAirfield2Alive = false;
       }

    if (BlueHqAlive == false && BlueAirfield2Alive == false)
       {
       RedTeamHasWonTheBattle = true;
       }

    if (RedHqAlive == false && RedAirfield2Alive == false)
       {
       BlueTeamHasWonTheBattle = true;
       }

    // For a brief period after any single airfield is destroyed, check to see
    // if its associated RADAR antenna is still alive. If so, destroy it:
    if (MissionEndingTimer > 12500)
       {
       if (!BlueHqAlive)
          { // Destroy associated RADAR antenna:
          ThreeDObjects[MissionObjectRadarHqBlue]->Durability = 0.0; // Destroy RADAR antenna
          }
       if (!RedHqAlive)
          { // Destroy associated RADAR antenna:
          ThreeDObjects[MissionObjectRadarHqRed]->Durability = 0.0; // Destroy RADAR antenna
          }
       if (!BlueAirfield2Alive)
          { // Destroy associated RADAR antenna:
          ThreeDObjects[MissionObjectRadarBlue2]->Durability = 0.0; // Destroy RADAR antenna
          }
       if (!RedAirfield2Alive)
          { // Destroy associated RADAR antenna:
          ThreeDObjects[MissionObjectRadarRed2]->Durability = 0.0; // Destroy RADAR antenna
          }
       }

    if (BlueTeamHasWonTheBattle || RedTeamHasWonTheBattle)
       { //  Get here if one of the two teams has destroyed BOTH of its opposing airfields
       static bool CountdownLatch1 = false;
       static bool CountdownLatch2 = false;
       MissionEndingTimer -= dt; //  Diminish by milliseconds
       if (MissionEndingTimer < 12000 && CountdownLatch1 == false)
          { //  Get here 5 seconds after either HQ airfield is destroyed.
          display ((char *)"MissionHeadToHead::processtimer(): Mission ended.", LOG_MOST);
          if (MyNetworkId % 2)
             { // Player is on RedTeam
             display ((char *)"MissionHeadToHead::processtimer(): Mission ended and player is on RedTeam.", LOG_MOST);
             if (RedTeamHasWonTheBattle)
                { // Player's team has a victory
                display ((char *)"MissionHeadToHead::processtimer(): Player is on RedTeam and RedTeam has won the battle.", LOG_MOST);
                ThreeDObjects[MissionObjectRadarHqBlue]->Durability = 0.0; // Destroy RADAR antenna
                ThreeDObjects[MissionObjectRadarBlue1]->Durability = 0.0; // Destroy RADAR antenna
                sprintf (SystemMessageBufferA, "THE REDTEAM HAS WON THE BATTLE!");
                NewSystemMessageNeedsScrolling = true;
                display ((char *)"MissionHeadToHead::processtimer() Playing audio file MissionEndingInstrumental.wav", LOG_MOST);
                sound->play (SOUND_MISSIONENDINGINSTRUMENTAL, false);
                }
             else
                { // Player's team was defeated
                display ((char *)"MissionHeadToHead::processtimer(): Player is on RedTeam but BlueTeam has won the battle.", LOG_MOST);
                ThreeDObjects[MissionObjectRadarHqRed]->Durability = 0.0; // Destroy RADAR antenna
                ThreeDObjects[MissionObjectRadarRed1]->Durability = 0.0; // Destroy RADAR antenna
                sprintf (SystemMessageBufferA, "THE BLUETEAM HAS WON THE BATTLE!");
                NewSystemMessageNeedsScrolling = true;
                display ((char *)"MissionHeadToHead::processtimer() Playing audio file Defeat.wav", LOG_MOST);
                sound->play (SOUND_DEFEAT00, false);
                }
             }
          else
             { // Player is on BlueTeam
             display ((char *)"MissionHeadToHead::processtimer(): Mission ended and player is on BlueTeam.", LOG_MOST);
             if (BlueTeamHasWonTheBattle)
                { // Player's team has a victory
                display ((char *)"MissionHeadToHead::processtimer(): Player is on BlueTeam and BlueTeam has won the battle.", LOG_MOST);
                ThreeDObjects[MissionObjectRadarHqRed]->Durability = 0.0; // Destroy RADAR antenna
                ThreeDObjects[MissionObjectRadarRed1]->Durability = 0.0; // Destroy RADAR antenna
                sprintf (SystemMessageBufferA, "THE BLUETEAM HAS WON THE BATTLE!");
                NewSystemMessageNeedsScrolling = true;
                display ((char *)"MissionHeadToHead::processtimer() Playing audio file MissionEndingInstrumental.wav", LOG_MOST);
                sound->play (SOUND_MISSIONENDINGINSTRUMENTAL, false);
                }
             else
                { // Player's team was defeated
                display ((char *)"MissionHeadToHead::processtimer(): Player is on BlueTeam but RedTeam has won the battle.", LOG_MOST);
                ThreeDObjects[MissionObjectRadarHqBlue]->Durability = 0.0; // Destroy RADAR antenna
                ThreeDObjects[MissionObjectRadarBlue1]->Durability = 0.0; // Destroy RADAR antenna
                sprintf (SystemMessageBufferA, "THE REDTEAM HAS WON THE BATTLE!");
                NewSystemMessageNeedsScrolling = true;
                display ((char *)"MissionHeadToHead::processtimer() Playing audio file Defeat.wav", LOG_MOST);
                sound->play (SOUND_DEFEAT00, false);
                }
             }
          CountdownLatch1 = true; //  Prevent immediate restart of that audio file.
          }
       if (MissionEndingTimer < 4000 && CountdownLatch2 == false)
          { //  Get here 5 seconds after either HQ airfield is destroyed.
          display ((char *)"MissionHeadToHead::processtimer() Playing audio file MissionEndingIn15SecCountdown.wav", LOG_MOST);
          sound->play (SOUND_MISSIONENDINGIN15SECCOUNTDOWN, false);
          if (! (NetworkMode & 16))
             {
             popen ("espeak -p 10 -a 66 -s 140 \"Mission ending in 15 seconds.\"", "r");
             }
          CountdownLatch2 = true; //  Prevent immediate restart of that audio file.
          MissionEndingTimer2 = 17000; //  Allow 17 seconds for next phase.
          }
       }
    if (MissionEndingTimer2)
       { //  Get here many times, but only after the "countdown warning audio" has begun playing.
       MissionEndingTimer2 -= dt; //  Diminish by milliseconds
       if (MissionEndingTimer2 < 1000)
          { //  Get here 16 seconds after "Countdown warning audio" started.
          //  All conditions to forcibly end mission are satisfied
          display ((char *)"MissionHeadToHead::processtimer(): Mission ending now.", LOG_MOST);
          fplayer->Durability = -1.0; //  Signal Destruction of player and end the mission.
          }
       }
    return 0;
    } //@ end MissionHeadToHead00::processtimer (Uint32 dt)



void MissionHeadToHead00::draw ()
    {
    if (timer >= 0 && timer <= 50 * timestep)
        {
        font1->drawTextCentered (0, 12, -2, name, &textcolor);
        }
    } //@ end MissionHeadToHead00::draw()


//
//  MissionHeadToHead00RetrieveFirstDamageDescription()
//
//  This function will search the "DamageInNetQueue" member among all mission objects.
//  If none of them have sustained any damage, it will set the new global integer
//  "MissionAircraftDamaged" to 0 and it will also set the new global float variable
//  "DamageToClaim" to  0.0 and return false. On the other hand, as soon as it finds
//  any object with damage, it copies the floating-point damage value into "DamageToClaim",
//  clears out the associated "DamageInNetQueue", stores the associated mission aircraft
//  number in "MissionAircraftDamaged", and returns true.
//
//  Mission designers: You probably don't want to change any of this logic!
//
bool MissionHeadToHead00RetrieveFirstDamageDescription()
{
int Mission3dObject;
display ((char *)"MissionHeadToHeadRetrieveFirstDamageDescription()", LOG_NET);

for (Mission3dObject=1; Mission3dObject<=29; Mission3dObject++)
   { //  Loop through all mission aircraft EXCEPT ThreeDObjects[0], which represents the human player.
   if (ThreeDObjects[Mission3dObject]->DamageInNetQueue > 0.0)
      { //  Get here as soon as we find any damage to claim. Clients will subtract the damage amount they receive.
      DamageToClaim =  ThreeDObjects[Mission3dObject]->DamageInNetQueue; //  Positive value signals new damage
      ThreeDObjects[Mission3dObject]->DamageInNetQueue = 0.0;
      MissionAircraftDamaged = Mission3dObject;
      return true;
      }
   if (ThreeDObjects[Mission3dObject]->DamageInNetQueue < 0.0)
      { //  Get here if it's time to transmit a static damage value. Clients will update damage to received value.
      DamageToClaim =  ThreeDObjects[Mission3dObject]->DamageInNetQueue; //  Negative value signals static update
      ThreeDObjects[Mission3dObject]->DamageInNetQueue = 0.0;
      MissionAircraftDamaged = Mission3dObject;
      return true;
      }
   }
//  Get here if we have no damage to claim
MissionAircraftDamaged = 0;
DamageToClaim = 0.0;
return (false);
} //  MissionHeadTohead00RetrieveFirstDamageDescription()






MissionFreeFlightWW2::MissionFreeFlightWW2 ()
    {
    id = MISSION_FREEFLIGHTWW2;
    strncpy (name, "FREE FLIGHT", 1024);
    strncpy (briefing, "FREE FLIGHT OVER THE BLUE OCEAN, WITH NO OPPOSITION", 1024);
    selweapons = 1;
    wantfighter = 0;
    selweapons = 1;
    selweapon [0] = MISSILE_AIR2;
    wantweapon = 0;
    event_CommsMacro10();
    } //@ end FreeFlightWW2::FreeFlightWW2 ()

void MissionFreeFlightWW2::start ()
    {
    int i;
    day = 1;
    clouds = 2;
    weather = WEATHER_SUNNY;
    camera = 0;
    sungamma = 25;
    RadarOnOff=1;        //@ Initialize RADAR to off.
    RadarZoom=1;         //@ Initialize RADAR range to max.
    IffOnOff=1;          //@ Initialize IFF to on.
    event_RadarOnOff();  //@ Turn on RADAR for this mission
    event_IffOnOff();    //@ Turn off IFF for this mission.
    heading = 220;

    if (l != NULL)
        {
        delete l;
        }
    l = new GLLandscape (space, LANDSCAPE_ALPINE_SEA, NULL);
    SeaLevel = -12.915; //@ Must be adjusted for some terrains.
    l->flatten (AirfieldXMin+28.0, AirfieldYMin+4, 29.2, 5); //@ Flatten runway 29.2 units long, 6 units wide
    l->flatten (AirfieldXMin+46, AirfieldYMin+5, 7, 6); //@ Flatten adjacent tarmac area 7 units long, 6 units wide
    playerInit ();
    fplayer->tl->x = 0;
    fplayer->tl->y = 200;
    fplayer->tl->z = 50;
    state = 0;
    laststate = 0;
    texttimer = 0;
    if (fplayer->id == FIGHTER_HAWK)
       {
       if (HudLadderBarsOnOff == 0)
           {
           event_HudLadderBarsOnOff(); // Turn on Hud Ladder Bars if in a jet
           }
       event_IffOnOff();    //@ Turn on IFF if in a jet
       }
    if (fplayer->id == FIGHTER_HAWK)
        {
        fplayer->missiles [0] = 0; //@ Hardpoint 0 = Bombs
        fplayer->missiles [1] = 4; //@ Hardpoint 1 = AAM HS MK2
        fplayer->missiles [2] = 2; //@ Hardpoint 2 = AAM HS MK3
        fplayer->missiles [3] = 0; //@ Hardpoint 3 = AGM MK1
        fplayer->missiles [4] = 0; //@ Hardpoint 4 = AGM MK2
        fplayer->chaffs = 10;
        fplayer->flares = 10;
        }
    else
        {
        fplayer->missiles [0] = 0; //@ Hardpoint 0 = Bombs
        fplayer->missiles [1] = 0; //@ Hardpoint 1 = AAM HS MK2
        fplayer->missiles [2] = 0; //@ Hardpoint 2 = AAM HS MK3
        fplayer->missiles [3] = 0; //@ Hardpoint 3 = AGM MK1
        fplayer->missiles [4] = 0; //@ Hardpoint 4 = AGM MK2
        fplayer->chaffs = 0;
        fplayer->flares = 0;
        }
    fplayer->realspeed = (fplayer->DiveSpeedLimit1 * 0.75);
    fplayer->InertiallyDampenedPlayerSpeed = (fplayer->DiveSpeedLimit1 * 0.75);
    for (i=0; i<=9; i++)
        {
        fplayer->SpeedHistoryArray[i] = (fplayer->DiveSpeedLimit1 * 0.75);
        }
    } //@ end FreeFlightWW2::start ()

int MissionFreeFlightWW2::processtimer (Uint32 dt)
    {
    fplayer->recelevatoreffect = 0;
    if (texttimer >= 200 * timestep)
        {
        texttimer = 0;
        }
    if (texttimer > 0)
        {
        texttimer += dt;
        }
    timer += dt;
    return 0;
    } //@ end FreeFlightWW2::processtimer (Uint32 dt)

void MissionFreeFlightWW2::draw ()
    {
    if (timer >= 0 && timer <= 50 * timestep)
        {
        font1->drawTextCentered (0, 12, -2, name, &textcolor);
        }
    } //@ end FreeFlightWW2::draw ()


//@
//@ TestDamageMissionObjectHqBlue()
//@
//@ This function is used only during mission development and testing.
//@
//@ It can be invoked at any time during any online mission.
//@ It invokes heavy damage upon the BlueTeam HQ airfield,
//@ claiming that damage across the network on behalf of
//@ the current player.
//@
//@ Use this function to test damage management and reporting
//@ functions and battle-ending conditions.
//@
void TestDamageMissionObjectHqBlue()
{
display ((char *)"TestDamageMissionObjectHqBlue():  Function Entry.", LOG_MOST);
sprintf (DebugBuf, "TestDamageMissionHqBlue():  BlueHq Strength at function entry = %f. fplayer->Durability = %f.", ThreeDObjects[MissionObjectHqBlue]->Durability, fplayer->Durability);
display (DebugBuf, LOG_MOST);
if (ThreeDObjects[MissionObjectHqBlue]->Durability > ((ThreeDObjects[MissionObjectHqBlue]->maxDurability)/5.0))
   {
   display ((char *)"TestDamageMissionObjectHqBlue():  BlueHq strength is higher than TestDamage threshold.", LOG_MOST);
   display ((char *)"TestDamageMissionObjectHqBlue():  Inflicting heavy damage on MissionObjectHqBlue.", LOG_MOST);
   ThreeDObjects[MissionObjectHqBlue]->Durability -= AIRFIELDMAXDURABILITY/10.0;
   ThreeDObjects[MissionObjectHqBlue]->DamageInNetQueue = AIRFIELDMAXDURABILITY/10.0;
   sprintf (DebugBuf, "TestDamageMissionHqBlue(): Strength after new damage = %f. MissionEndingTimer = %d. MissionEndingTimer2 = %d.", ThreeDObjects[MissionObjectHqBlue]->Durability, MissionEndingTimer, MissionEndingTimer2);
   display (DebugBuf, LOG_MOST);
   }
else
   {
   display ((char *)"TestDamageMissionObjectHqBlue():  BlueHq strength is lower than TestDamage threshold. NOT inflicting more damage.", LOG_MOST);
   sprintf (DebugBuf, "TestDamageMissionHqBlue(): Strength now = %f. MissionEndingTimer = %d. MissionEndingTimer2 = %d.", ThreeDObjects[MissionObjectHqBlue]->Durability, MissionEndingTimer, MissionEndingTimer2);
   display (DebugBuf, LOG_MOST);
   }
sprintf (DebugBuf, "TestDamageMissionHqBlue(): At function exit, fplayer->Durability = %f.\n", fplayer->Durability);
display (DebugBuf, LOG_MOST);
}

//@
//@ TestDamageMissionObjectHqRed()
//@
//@ This function is used only during mission development and testing.
//@
//@ It can be invoked at any time during any online mission.
//@ It invokes heavy damage upon the RedTeam HQ airfield,
//@ claiming that damage across the network on behalf of
//@ the current player.
//@
//@ Use this function to test damage management and reporting
//@ functions and battle-ending conditions.
//@
void TestDamageMissionObjectHqRed()
{
display ((char *)"TestDamageMissionObjectHqRed():  Function Entry.", LOG_MOST);
sprintf (DebugBuf, "TestDamageMissionHqRed():  RedHq Strength at function entry = %f. fplayer->Durability = %f.", ThreeDObjects[MissionObjectHqRed]->Durability, fplayer->Durability);
display (DebugBuf, LOG_MOST);
if (ThreeDObjects[MissionObjectHqRed]->Durability > ((ThreeDObjects[MissionObjectHqRed]->maxDurability)/5.0))
   {
   display ((char *)"TestDamageMissionObjectHqRed():  RedHq strength is higher than TestDamage threshold.", LOG_MOST);
   display ((char *)"TestDamageMissionObjectHqRed():  Inflicting heavy damage on MissionObjectHqRed.", LOG_MOST);
   ThreeDObjects[MissionObjectHqRed]->Durability -= AIRFIELDMAXDURABILITY/10.0;
   ThreeDObjects[MissionObjectHqRed]->DamageInNetQueue = AIRFIELDMAXDURABILITY/10.0;
   sprintf (DebugBuf, "TestDamageMissionHqRed(): Strength after new damage = %f. MissionEndingTimer = %d. MissionEndingTimer2 = %d.", ThreeDObjects[MissionObjectHqRed]->Durability, MissionEndingTimer, MissionEndingTimer2);
   display (DebugBuf, LOG_MOST);
   }
else
   {
   display ((char *)"TestDamageMissionObjectHqRed():  RedHq strength is lower than TestDamage threshold. NOT inflicting more damage.", LOG_MOST);
   sprintf (DebugBuf, "TestDamageMissionHqRed(): Strength now = %f. MissionEndingTimer = %d. MissionEndingTimer2 = %d.", ThreeDObjects[MissionObjectHqRed]->Durability, MissionEndingTimer, MissionEndingTimer2);
   display (DebugBuf, LOG_MOST);
   }
sprintf (DebugBuf, "TestDamageMissionHqRed(): At function exit, fplayer->Durability = %f.\n", fplayer->Durability);
display (DebugBuf, LOG_MOST);
}

//@
//@ TestDamageMissionObjectAirfieldBlue2()
//@
//@ This function is used only during mission development and testing.
//@
//@ It can be invoked at any time during any online mission.
//@ It invokes heavy damage upon the BlueTeam HQ airfield,
//@ claiming that damage across the network on behalf of
//@ the current player.
//@
//@ Use this function to test damage management and reporting
//@ functions and battle-ending conditions.
//@
void TestDamageMissionObjectAirfieldBlue2()
{
if (ThreeDObjects[MissionObjectAirfieldBlue2]->Durability > ((ThreeDObjects[MissionObjectAirfieldBlue2]->maxDurability)/7.0))
   {
   display ((char *)"TestDamageMissionObjectAirfieldBlue2(): Inflicting heavy damage on MissionObjectAirfieldBlue2.", LOG_MOST);
   ThreeDObjects[MissionObjectAirfieldBlue2]->Durability -= AIRFIELDMAXDURABILITY/10.2;
   ThreeDObjects[MissionObjectAirfieldBlue2]->DamageInNetQueue = AIRFIELDMAXDURABILITY/10.0;
   sprintf (DebugBuf, "TestDamageMissionObjectAirfieldBlue2(): Strength now = %f", ThreeDObjects[MissionObjectAirfieldBlue2]->Durability);
   display (DebugBuf, LOG_MOST);
   }
}

//@
//@ TestDamageMissionObjectAirfieldRed2()
//@
//@ This function is used only during mission development and testing.
//@
//@ It can be invoked at any time during any online mission.
//@ It invokes heavy damage upon the BlueTeam HQ airfield,
//@ claiming that damage across the network on behalf of
//@ the current player.
//@
//@ Use this function to test damage management and reporting
//@ functions and battle-ending conditions.
//@
void TestDamageMissionObjectAirfieldRed2()
{
if (ThreeDObjects[MissionObjectAirfieldRed2]->Durability > ((ThreeDObjects[MissionObjectAirfieldRed2]->maxDurability)/7.0))
   {
   display ((char *)"TestDamageMissionObjectAirfieldRed2(): Inflicting heavy damage on MissionObjectAirfieldRed2.", LOG_MOST);
   ThreeDObjects[MissionObjectAirfieldRed2]->Durability -= AIRFIELDMAXDURABILITY/10.2;
   ThreeDObjects[MissionObjectAirfieldRed2]->DamageInNetQueue = AIRFIELDMAXDURABILITY/10.0;
   sprintf (DebugBuf, "TestDamageMissionObjectAirfieldRed2(): Strength now = %f", ThreeDObjects[MissionObjectAirfieldRed2]->Durability);
   display (DebugBuf, LOG_MOST);
   }
}


//@
//@ TestDamageMissionObjectCarrierBlue1()
//@
//@ This function is used only during mission development and testing.
//@
//@ It can be invoked at any time during any online mission.
//@ It invokes heavy damage upon MissionObjectCarrierBlue1,
//@ claiming that damage across the network on behalf of
//@ the current player.
//@
//@ Use this function to test damage management and reporting
//@ functions and battle-ending conditions.
//@
void TestDamageMissionObjectCarrierBlue1()
{
if (ThreeDObjects[MissionObjectCarrierBlue1]->Durability > ((ThreeDObjects[MissionObjectCarrierBlue1]->maxDurability)/7.0))
   {
   display ((char *)"TestDamageMissionObjectCarrierBlue1(): Inflicting heavy damage on MissionObjectCarrierBlue1.", LOG_MOST);
   ThreeDObjects[MissionObjectCarrierBlue1]->Durability -= ThreeDObjects[MissionObjectCarrierBlue1]->maxDurability/10.0;
   ThreeDObjects[MissionObjectCarrierBlue1]->DamageInNetQueue = ThreeDObjects[MissionObjectCarrierBlue1]->maxDurability/10.0;
   sprintf (DebugBuf, "TestDamageMissionObjectCarrierBlue1(): Strength now = %f", ThreeDObjects[MissionObjectCarrierBlue1]->Durability);
   display (DebugBuf, LOG_MOST);
   }
}


//@
//@ TestDamageMissionObjectCarrierRed1()
//@
//@ This function is used only during mission development and testing.
//@
//@ It can be invoked at any time during any online mission.
//@ It invokes heavy damage upon MissionObjectCarrierRed1,
//@ claiming that damage across the network on behalf of
//@ the current player.
//@
//@ Use this function to test damage management and reporting
//@ functions and battle-ending conditions.
//@
void TestDamageMissionObjectCarrierRed1()
{
if (ThreeDObjects[MissionObjectCarrierRed1]->Durability > ((ThreeDObjects[MissionObjectCarrierRed1]->maxDurability)/7.0))
   {
   display ((char *)"TestDamageMissionObjectCarrierRed1(): Inflicting heavy damage on MissionObjectCarrierRed1.", LOG_MOST);
   ThreeDObjects[MissionObjectCarrierRed1]->Durability -= ThreeDObjects[MissionObjectCarrierRed1]->maxDurability/10.0;
   ThreeDObjects[MissionObjectCarrierRed1]->DamageInNetQueue = ThreeDObjects[MissionObjectCarrierRed1]->maxDurability/10.0;
   sprintf (DebugBuf, "TestDamageMissionObjectCarrierRed1(): Strength now = %f", ThreeDObjects[MissionObjectCarrierRed1]->Durability);
   display (DebugBuf, LOG_MOST);
   }
}


#include "MissionNetworkBattle01.cpp"

#include "MissionNetworkBattle02.cpp"

#include "MissionNetworkBattle03.cpp"

#include "MissionNetworkBattle04.cpp"

#include "MissionNetworkBattle05.cpp"

#include "MissionNetworkBattle06.cpp"

#include "MissionNetworkBattle07.cpp"

#include "MissionNetworkBattle08.cpp"

#include "MissionNetworkBattle09.cpp"

#include "MissionNetworkBattle10.cpp"


//@
//@ RearmRefuelRepair()
//@
//@ This function will rearm, refuel, and repair aircraft if they have landed at an appropriate
//@ airfield. The effectiveness of the rearm, refuel, and repair operation depends upon the
//@ repair state of the airfield.
//@
void RearmRefuelRepair()
{
char TerrainTypeHere;

TerrainTypeHere = l->GLLandscape::getTerrainType (fplayer->tl->x, fplayer->tl->z);

if (TerrainTypeHere == 0)
   { //@ Get here if we are NOT landed on a runway
   if (fplayer->tl->y < 13 || fplayer->tl->y > 25)
      { //@ Get here if altitude indicates we have not landed on an aircraft carrier
      //display ("RearmRefuelRepair() aborting because player has not landed on a runway or an aircraft carrier.", LOG_MOST);
      return;
      }
   }
#ifndef RASPBIAN
else if (TerrainTypeHere != -1)
   {
   //display ("RearmRefuelRepair() aborting because player has not landed on a runway.", LOG_MOST);
   return;
   }
#else
else if (TerrainTypeHere != 255)
   {
   display ((char *)"RearmRefuelRepair() aborting because player has not landed on a runway.", LOG_MOST);
   return;
   }
#endif
if (FratricideShameFactor > 60000.0)
   { //@ Get here of the player is guilty of very serious fratricide
   sprintf (SystemMessageBufferA, "YOU ARE ORDERED TO THE BRIG AWATING COURT-MARTIAL FOR TREASON!");
   NewSystemMessageNeedsScrolling = true;
   return;
   }
if (MyNetworkId % 2)
   { //@ Get here if we are on RedTeam
   if (fplayer->tl->x < 0.0)
      { //@ Get here when RedTeam player lands on a BlueTeam airfield
      sprintf (SystemMessageBufferA, "THIS IS A HOSTILE AIRFIELD!");
      NewSystemMessageNeedsScrolling = true;
      //@ Penalyze Fuel and ammo levels:
      if (fplayer->FuelLevel > 6)
         {
         fplayer->FuelLevel = 6;
         }
      if (fplayer->ammo > 30)
         {
         fplayer->ammo = 30;
         }
      return;
      }
   }
else
   { //@ Get here if we are on BlueTeam
   if (fplayer->tl->x > 0.0)
      { //@ Get here when BlueTeam player lands on a RedTeam airfield
      sprintf (SystemMessageBufferA, "THIS IS A HOSTILE AIRFIELD!");
      NewSystemMessageNeedsScrolling = true;
      //@ Penalyze Fuel and ammo levels:
      if (fplayer->FuelLevel > 6)
         {
         fplayer->FuelLevel = 6;
         }
      if (fplayer->ammo > 30)
         {
         fplayer->ammo = 30;
         }
      return;
      }
   }
FuelLevelAtLastLanding = fplayer->FuelLevel; //@ Preserve this fuel as our minimum after refueling.
LandingTimer += DeltaTime;
if (fplayer->id != FIGHTER_ME163)
   { //@ Get here if player is in a "normal" aircraft and has landed safely. Refuel and Rearm.
   if (fplayer->FuelLevel >= 99 && fplayer->Durability >= fplayer->maxDurability)
      { //@ Get here if our refueling is complete.
      fplayer->FuelLevel = 100;
      if (RefuelRearmRepairDurationTimer < 76)
         { //@ Get here if we haven't already updated SystemPanel refueled message.
         sprintf (SystemMessageBufferA, "REARMED, REFUELED, REPAIRED.");
         NewSystemMessageNeedsScrolling = true;
         ConfigureOrdnanceForOnlineMissions();
         }
      }
   if (LandingTimer > 1000 && fplayer->realspeed < 0.05)
      { //@ This code block is executed exactly once every second
      LandingTimer = 0;
      //@ Try to stop completely:
      fplayer->InertiallyDampenedPlayerSpeed = 0.0;
      ClearSpeedHistoryArrayFlag = true;
      fplayer->accx = 0.0;
      fplayer->accy = 0.0;
      fplayer->accz = 0.0;
      fplayer->realspeed = 0.0;
      RefuelRearmRepairDurationTimer ++; //@ Update duration of this refuel in seconds.
      //@ Gradually repair any damage
      fplayer->Durability *=1.02;
      if (fplayer->Durability > fplayer->maxDurability)
         { //@ Get here after fully repaired.
         fplayer->Durability = fplayer->maxDurability;
         //@
         //@ Now re-arm.
         //@
         ConfigureOrdnanceForOnlineMissions();
         IffOnOff = true;
         }
      if (CurrentMissionNumber == MISSION_NETWORKBATTLE03)
         { //@ Mission3 is not as realistic. Refuel very quickly.
         if (fplayer->FuelLevel < 25)
            {
            fplayer->FuelLevel += 10;
            }
         else if (fplayer->FuelLevel < 50)
            {
            fplayer->FuelLevel += 20;
            }
         else if (fplayer->FuelLevel < 75)
            {
            fplayer->FuelLevel += 30;
            }
         else
            {
            fplayer->FuelLevel += 40;
            //@ and repair any old damage too.
            fplayer->maxthrust = PlayersOriginalMaxThrust;
            fplayer->RollRate = PlayersOriginalRollRate;
            }
         }
      else
         { //@ Other missions are more realistic. Refuel at more realistic rate.
         //@ We will use "RefuelRearmRepairDurationTimer" to sequence several
         //@ visual and acoustic events to prevent the pilot getting too bored
         //@ as time ticks away on the runway during refuel operations....
         if (RefuelRearmRepairDurationTimer == 1)
           {
           if (MyNetworkId & 1)
              { //@ Get here if I'm on Red team
              VocalizeBlueHqStatus();
              }
            else
              { //@ Get here if I'm on Blue team
              VocalizeRedHqStatus();
              }
           //@
           //@ Temporarily switch off Hud, Ladder Bars, IFF, and RADAR:
           HudLadderBarsOnOff = 0;
           RadarOnOff = 0;
           HudOnOff = 0;
           IffOnOff = 0;
           }
         if (RefuelRearmRepairDurationTimer == 1)
           { //@
           sprintf (SystemMessageBufferA, "WELCOME BACK. REQUESTING AIRCRAFT SERVICE...");
           NewSystemMessageNeedsScrolling = true;
           }
         if (RefuelRearmRepairDurationTimer == 2)
           { //@ Restore HUD after 2 seconcs
           HudOnOff = 1;
           }
         if (RefuelRearmRepairDurationTimer == 3)
           { //@ Restore LadderBars after 3 seconds
           HudLadderBarsOnOff = 1;
           }
         if (RefuelRearmRepairDurationTimer == 4)
           { //@ Restore RADAR after 4 seconds
           RadarOnOff = 1;
           }
         if (RefuelRearmRepairDurationTimer == 5)
           { //@ Restore IFF after 5 seconds
           IffOnOff = 1;
           event_UnMuteMorseAll();
           }
         if (fplayer->FuelLevel < 25)
            { //@ If the player didn't bring home much fuel, make him wait as an incentive to do better next time.
            fplayer->FuelLevel += 0.5;
            }
         else if (fplayer->FuelLevel < 50)
            { //@ The second quarter of fuel load fills a little faster
            fplayer->FuelLevel += 2;
            }
         else if (fplayer->FuelLevel < 75)
            { //@ The third quarter of fuel load fills still faster
            fplayer->FuelLevel += 3;
            }
         else
            { //@ The final quarter of fuel load fills very quickly
            fplayer->FuelLevel += 4;
            //@ And the player has now waited long enough to restore any damaged engines and roll rate:
            fplayer->maxthrust = PlayersOriginalMaxThrust;
            fplayer->RollRate = PlayersOriginalRollRate;
            }
         }
      } //@ end block that is executed exactly once per second
   lastDurability = PlayersOriginalDurability;
   if (fplayer->ammo < 1600)
      { //@ Get here if the player has landed safely, qualifies for re-fuel, and needs ammo
      fplayer->ammo = 1600; //@  Quickly replenish with 1600 rounds of ammo
      }
   }
else
   { //@ Get here if safely landed in an Me163 Rocket plane. Refuel and rearm much more slowly.
   if (fplayer->realspeed < 0.03)
      {
      Me163LandingTimer -= DeltaTime; //@ Count down Me163LandingTimer while stopped on the ground
      }
   if (LandingTimer > 1000 && fplayer->realspeed < 0.02)
   { //@ Get here exactly once each second while player aircraft is stopped
   if (Me163LandingTimer < 60000 && Me163LandingTimer >= 25000)
      { //@ For 35 seconds, fairly early on in maintenance cycle, pump remaining fuel OUT of tanks...
      fplayer->FuelLevel -= 3; //@ Remove fuel at 3% per second
      if (fplayer->FuelLevel <= 0)
         {
         fplayer->FuelLevel = 0;
         }
      }
   if (Me163LandingTimer < 17000 && Me163LandingTimer >= 1100)
      { //@ For about 15 seconds, at end of maintenance cycle, pump fuel INTO tanks...
      fplayer->FuelLevel += 6; //@ Add fuel at 6% per second
      if (fplayer->FuelLevel >= 100)
         {
         fplayer->FuelLevel = 100;
         }
      }
   LandingTimer = 0; //@ Reset 1-second timer
   }

   if (Me163LandingTimer < 87000 && Me163LandingTimer >= 40000)
      {
      if (fplayer->FuelLevel != 100)
         {
         sprintf (SystemMessageBufferA, "CYCLING ME163 REFUEL CREW....");
         NewSystemMessageNeedsScrolling = true;
         }
      }
   else if (Me163LandingTimer < 40000 && Me163LandingTimer >= 20000)
      {
      if (fplayer->FuelLevel != 100)
         {
         sprintf (SystemMessageBufferA, "MOUNTING TAKEOFF WHEELS....");
         NewSystemMessageNeedsScrolling = true;
         }
      }
   else if (Me163LandingTimer < 20000 && Me163LandingTimer >= 10000)
      {
      fplayer->FuelLevel = FuelLevelAtLastLanding;
      if (fplayer->FuelLevel != 100)
         {
         sprintf (SystemMessageBufferA, "PUMPING FUEL FROM TRUCK #1....");
         NewSystemMessageNeedsScrolling = true;
         }
      }
   else if (Me163LandingTimer < 10000 && Me163LandingTimer >= 1100)
      {
      if (fplayer->FuelLevel != 100)
         {
         sprintf (SystemMessageBufferA, "PUMPING FUEL FROM TRUCK #2....");
         NewSystemMessageNeedsScrolling = true;
         }
      }
   else if (Me163LandingTimer < 1100)
      { //@ Get here after Me163 pilots have waited long enough to be chosen for rearm/refuel
      if (fplayer->FuelLevel >= 100)
         {
         sprintf (SystemMessageBufferA, "REARMED, REFUELED, REPAIRED");
         NewSystemMessageNeedsScrolling = true;
         }
      fplayer->FuelLevel = 100;
      fplayer->maxthrust = PlayersOriginalMaxThrust;
      fplayer->RollRate = PlayersOriginalRollRate;
      lastDurability = PlayersOriginalDurability;
      fplayer->Durability = fplayer->maxDurability;
      fplayer->ammo = 120;
      }
   } //@ End special refueling sequence for Me163
  //@
  //@ Now degrade fuel, ammo, and ordnance according to any heavy damage
  //@ sustained by the player's HQ airfield:
  //@
  if (MyNetworkId%2)
     { //@ RedTeam
     if (ThreeDObjects[MissionObjectHqRed]->Durability < ThreeDObjects[MissionObjectHqRed]->maxDurability * 0.4)
        { //@ Get here if player's RedTeam HQ is heavily damaged. Diminish fuel/armament for late-war aircraft.
        DetermineCurrentAirfield();
        if (fplayer->HistoricPeriod > 1 && AirfieldChosenForLanding == 1)
           { //@ Get here if the player is flying a late-war or postwar aircraft
           if (RefuelRearmRepairDurationTimer < 5)
              { //@ Get here only during the first 5 seconds of a refuel operation while HQ airfield is heavily damaged.
              sprintf (SystemMessageBufferA, "LOW AMMO & FUEL FOR LATE-WAR PLANES DUE TO HQ DAMAGE.");
              NewSystemMessageNeedsScrolling = true;
              }
           fplayer->FuelLevel *= 0.2;
           //@ Now, if this degraded fuel level is less than we had when we landed, restore
           //@ the amount with which we landed:
           if (fplayer->FuelLevel < FuelLevelAtLastLanding)
              {
              fplayer->FuelLevel = FuelLevelAtLastLanding;
              }
           fplayer->ammo /= 5;
           //@
           //@ Now diminish late-war aircraft bomb and rocket ordnance due to heavy HQ airfield damage
           //@
           int i2;
           for (i2 = 0; i2 < missiletypes; i2 ++)
               {
               if (i2 == 0)
                  { //@ Rack0 = BOMB01
                  fplayer->missiles [i2] /= 3;
                  }
               if (i2 == 5)
                  { //@ Rack5 = DFM Rockets
                  fplayer->missiles [i2] /=3;
                  }
               }
           }
        else
           {
           //@ display ((char *)"Early-war aircraft refuel attempt permitted in spite of HQ damage.", LOG_MOST);
           }
        }
     else
        { //@ Get here if player's RedTeam HQ is NOT heavily damaged.
        }
     }
  else
     { //@ BlueTeam
     if (ThreeDObjects[MissionObjectHqBlue]->Durability < ThreeDObjects[MissionObjectHqBlue]->maxDurability * 0.4)
        { //@ Get here if player's BlueTeam HQ is heavily damaged. Diminish fuel/armament for late-war aircraft.
        DetermineCurrentAirfield();
        if (fplayer->HistoricPeriod > 1 && AirfieldChosenForLanding == 1)
           { //@ Get here if the player is flying a late-war or postwar aircraft
           if (RefuelRearmRepairDurationTimer < 5)
              { //@ Get here only during the first 5 seconds of a refuel operation while HQ airfield is heavily damaged.
              sprintf (SystemMessageBufferA, "LOW AMMO & FUEL FOR LATE-WAR PLANES DUE TO HQ DAMAGE.");
              NewSystemMessageNeedsScrolling = true;
              }
           fplayer->FuelLevel *= 0.2;
           //@ Now, if this degraded fuel level is less than we had when we landed, restore
           //@ the amount with which we landed:
           if (fplayer->FuelLevel < FuelLevelAtLastLanding)
              {
              fplayer->FuelLevel = FuelLevelAtLastLanding;
              }
           fplayer->ammo /= 5;
           //@
           //@ Now diminish late-war aircraft bomb and rocket ordnance due to heavy HQ airfield damage
           //@
           int i2;
           for (i2 = 0; i2 < missiletypes; i2 ++)
               {
               if (i2 == 0)
                  { //@ Rack0 = BOMB01
                  fplayer->missiles [i2] /= 3;
                  display ((char *)"RearmRefuelRepair() diminishing BlueTeam late-war bomb load due to heavy HQ airfield damage", LOG_MOST);
                  }
               if (i2 == 5)
                  { //@ Rack5 = DFM Rockets
                  fplayer->missiles [i2] /=3;
                  display ((char *)"RearmRefuelRepair() diminishing BlueTeam late-war rocket load due to heavy HQ airfield damage", LOG_MOST);
                  }
               }
           }
        else
           {
           //@ display ((char *)"Early-war aircraft refuel attempt permitted in spite of HQ damage.", LOG_MOST);
           }
        }
     else
        { //@ Get here if player's BlueTeam HQ is NOT heavily damaged.
        }
     }
} //@ end RearmRefuelRepair()
