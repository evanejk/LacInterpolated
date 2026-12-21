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

#include <ctype.h>
#include <unistd.h>
#include <math.h>

#include "cockpit.h"
#include "common.h"
#include "conf.h"
#include "dirs.h"
#include "gl.h"
#include "glland.h"
#include "land.h"
#include "main.h"
#include "mathtab.h"
#include "menu.h"
#include "mission.h"

// External Variables, alphabetically within increasingly complex data type groups:
//

extern bool ClimbAngleExceedsMaxSustainable;
extern bool LandedAtSafeSpeed;
extern bool OnTheGround;
extern bool RecoveredFromStall;
extern bool SpeedBrakeRequested;
extern bool WindNoiseOn;

extern char CurrentMissionNumber;
extern char DebugBuf[];

extern unsigned char DefaultAircraft;

extern unsigned int DisplayedAirSpeed;
extern unsigned int OnTheGroundTimer;

extern int FlapsLevelElevatorEffectNow;
extern int JustLandedTimer;
extern int NetworkMode;
extern int PlayerAircraftType;
extern int PlayerEngineType;
extern int SkipCount;
extern int ThrottleReference;
extern int TrimElevatorSetting;
extern int TrimRudderSetting;
extern int WindNoiseLevel;

extern Uint32 DeltaTime;
extern Uint32 SpeedBrakeTimer;
extern Uint32 StallTimer;
extern Uint32 MissionNetworkBattle01Timer;

extern float AirDensityAtThisAltitude;
extern float AirspeedManeuverabilityFactor;
extern float CompressibilityElevatorFactor;
extern float CompressibilityRollFactor;
extern float DamageRatio;
extern float DegreesToRadiansFactor;
extern float MaxFullPowerAltitude;
extern float MaxGammaPenaltyPerWeapon;
extern float PlayerAltitude;
extern float PlayersOriginalMaxGamma;
extern float redout;
extern float RegulatedForceX;
extern float RegulatedForceY;
extern float RegulatedForceZ;
extern float SeaLevel;
extern float StallRatio;
extern float TrueAirSpeed;
extern float Turbulence;
extern float YJitter;

extern void CalcLandedPlayerGamma();
extern void CalcLandedPlayerTheta();
extern void event_FlapsUP();
extern void setPlaneVolume();

///////////////////////////////////////////
//
// Functions related to Flight Model tuning,
// Alphabetically by name:
//
///////////////////////////////////////////

//
// AileronSettings()
//
void AileronSettings (int x, int y)
{
float TorqueOffset = 0.0;
float SpeedEffect;
float FinalTorqueOffset;
float aileron = x / 32768.0;
if (difficulty <= 2)
   { // Get here if ignoring Torque roll
   aileron *= fabs (aileron);
   }
else
   { // Get here if the player has configured us to consider Torque roll
   aileron *= fabs (aileron); //@ No adjustment yet.
   // Adjust TorqueOffset in proportion to direction of prop rotation and thrust:
   //@ sprintf (DebugBuf, "AileronSettings(): thrust = %f.", fplayer->thrust);
   //@ display (DebugBuf, LOG_MOST);
   TorqueOffset += 0.1 * (fplayer->thrust / 0.856137);
   TorqueOffset -= 0.1;
   TorqueOffset *= 2.1;
   if(TorqueOffset < 0.0)
      {
      TorqueOffset = 0.0;
      }
   //@ sprintf (DebugBuf, "AileronSettings(): TorqueOffset = %f.", TorqueOffset);
   //@ display (DebugBuf, LOG_MOST);
   //
   // OK. TorqueOffset now ranges from 0.0 at idle to 0.2 at full throttle.
   //
   // Now adjust SpeedEffect in inverse proportion to speed:
   //
   SpeedEffect = 1.0 - (((float)DisplayedAirSpeed) / 160.0);
   if (SpeedEffect < 0.0)
      {
      SpeedEffect = 0.0;
      }
   SpeedEffect *= 3.0;
   //
   // OK. SpeedEffect is 0.0 at any speed above 100MPH. As we slow down below 100 MPH
   // SpeedEffect gradually increases until it is about 1.0 when stopped.
   //
   //@ sprintf (DebugBuf, "AileronSettings(): SpeedEffect = %f.", SpeedEffect);
   //@ display (DebugBuf, LOG_MOST);
   //
   // Now calculate FinalTorqueOffset by combining TorqueOffset and SpeedEffect:
   FinalTorqueOffset = TorqueOffset * SpeedEffect;
   // Now compensate for different aircraft and engine configurations through
   // an aircraft-specifific "TorqueMultiplier" as configured in aiotject.cpp:
   FinalTorqueOffset *= fplayer->TorqueMultiplier;
   //@ sprintf (DebugBuf, "AileronSettings(): FinalTorqueOffset = %f.", FinalTorqueOffset);
   //@ display (DebugBuf, LOG_MOST);
   //
   // Now adjust aileron according to accumulated TorqueOffset and SpeedEffect:
   //
   aileron -= FinalTorqueOffset;
   //@ sprintf (DebugBuf, "AileronSettings(): final aileron = %f.", aileron);
   //@ display (DebugBuf, LOG_MOST);
   }

//@
//@ At this point, the range of "aileron" ranges between -1.0 (Full CCW) and +1.0 (Full CW).
//@ When centered, the value of "aileron" is 0.0.
//@
//@ At this point, the range ot fplayer-"thrust is between 0.856137 (min thrust)
//@ and 1.649548 (max thrust).
//@
//@ At this point, fplayer->inertiallyDampenedPlayerSpeed ranges from 0.000 when stopped on
//@ the ground up to about 0.100 at 100MPH. Now we will compensate for turbulence,
//@ compressibility, and airspeed maneuverability:
//@
fplayer->rolleffect = (float) -aileron + Turbulence;
fplayer->rolleffect *= CompressibilityRollFactor;
//@ AirseedManeuverabilityFactor will be 1.0 if we are flying more than 15% faster than
//@ StallSpeed. Otherwise, it is proportionately less than 1.0 according to realspeed:
AirspeedManeuverabilityFactor = ((fplayer->realspeed) / ((fplayer->StallSpeed) * 1.15));
if (AirspeedManeuverabilityFactor > 1.0 || difficulty < 4)
   { //@ Enforce full maneuverability if speed is adequate or if configured for relaxed realism
   AirspeedManeuverabilityFactor = 1.0;
   }
fplayer->rolleffect *= AirspeedManeuverabilityFactor;
} //@ End AileronSettings()

void CalculateTrueAirspeed()
{
//@ Local Variables:
static int SpeedInstrumentTimer = 1;
float CurrentClimbSpeed;
float CurrentGroundSpeed;
float CurrentXPosition;
float CurrentYPosition;
float CurrentZPosition;
float DeltaXPosition;
float DeltaYPosition;
float DeltaZPosition;
static float PriorXPosition;
static float PriorYPosition;
static float PriorZPosition;
SpeedInstrumentTimer -= DeltaTime;
if (SpeedInstrumentTimer <=0)
   { //@ Get here once every second
   SpeedInstrumentTimer = 120000;
   CurrentXPosition = fplayer->tl->x;
   CurrentYPosition = fplayer->tl->y;
   CurrentZPosition = fplayer->tl->z;
   DeltaXPosition = CurrentXPosition - PriorXPosition;
   DeltaYPosition = CurrentYPosition - PriorYPosition;
   DeltaZPosition = CurrentZPosition - PriorZPosition;
   CurrentGroundSpeed = sqrt((DeltaXPosition * DeltaXPosition) + (DeltaZPosition *DeltaZPosition));
   CurrentGroundSpeed *= 35.00;
   CurrentClimbSpeed = fabs(DeltaYPosition) * 15.00;
   if (!OnTheGround)
      { //@ Optimize calibration factor for operation when airborne
      TrueAirSpeed = (CurrentGroundSpeed + CurrentClimbSpeed) * 1.75;
      }
   else
      { //@ Optimize calibration factor for operation when landed
      TrueAirSpeed = CurrentGroundSpeed;
      }
   if (TrueAirSpeed > 500)
      {
      TrueAirSpeed = 500;
      }
   PriorXPosition = CurrentXPosition;
   PriorYPosition = CurrentYPosition;
   PriorZPosition = CurrentZPosition;
   }
} //@ End CalculateTrueAirSpeed

//
// CompressibilityEffects()
//
void CompressibilityEffects()
{
if (fplayer->InertiallyDampenedPlayerSpeed > fplayer->CompressibilitySpeed)
   { //@ Get here if our airspeed is beyond CompressibilitySpeed
   //@ sound->setVolume (SOUND_BEEP1, 10); //@ 191012
   //@ sound->play (SOUND_BEEP1, false);
   float CompressibilityFactor0;
   float CompressibilityFactor1;
   float CompressibilityFactor2;
   float CompressibilityFactor3;
   CompressibilityFactor0 =  (fplayer->InertiallyDampenedPlayerSpeed / fplayer->CompressibilitySpeed);
   if (difficulty >=4)
      { //@ Get here if operator has configured difficulty for increased compressibility realism
      CompressibilityFactor1 =  1.03 * CompressibilityFactor0 * CompressibilityFactor0; //@ Modest increase as speed builds
      CompressibilityFactor2 =  CompressibilityFactor1 * CompressibilityFactor1; //@ Very very steep increase as speed builds
      CompressibilityFactor3 =  CompressibilityFactor2 * CompressibilityFactor2; //@ Extremely steep increase as speed builds
      }
   else
      { //@ Get here if operator has NOT configured difficulty for increased realism
      CompressibilityFactor1 = CompressibilityFactor0 * CompressibilityFactor0; //@ Slight steep increase as speed builds
      CompressibilityFactor2 = CompressibilityFactor1 * CompressibilityFactor0; //@ Very steep increase as speed builds
      CompressibilityFactor3 = CompressibilityFactor2 * CompressibilityFactor2 * CompressibilityFactor2; //@ Extremely steep increase as speed builds
      }
   switch (DefaultAircraft)
      {
      case FIGHTER_P38L:
          {
          if (fplayer->SpeedBrake)
             { //@ With SpeedBrakes, P38 compressibility response is normal
             CompressibilityElevatorFactor = 1.0/CompressibilityFactor2; //@ Degrade elevator response as speed builds beyond compressibility
             CompressibilityRollFactor = 1.2/CompressibilityFactor2; //@ Degrade roll response as speed builds beyond compressibility
             }
          else
             { //@ Without SpeedBrake, P38 compressibility response is very heavy.
             CompressibilityElevatorFactor = 1/(CompressibilityFactor3);
             CompressibilityRollFactor = 0.5/(CompressibilityFactor3);
            }
          break;
          }
      case FIGHTER_P38F:
          { //@ Without SpeedBrake, P38F compressibility response is very heavy.
             CompressibilityElevatorFactor = 1/(CompressibilityFactor3);
             CompressibilityRollFactor = 0.66/(CompressibilityFactor3);
          break;
          }
      case FIGHTER_A6M2:
          { //@ Zeke suffers from very heavy controls at high speed
          CompressibilityElevatorFactor = 1.0/(CompressibilityFactor2 * CompressibilityFactor1 * 1.2); //@ Degrade elevator response as speed builds beyond compressibility
          CompressibilityRollFactor = 1.0/(CompressibilityFactor2 * CompressibilityFactor1 * 1.2); //@ Degrade roll response as speed builds beyond compressibility
          break;
          }
      case FIGHTER_A6M5:
          { //@ Zeke suffers from very heavy controls at high speed
          CompressibilityElevatorFactor = 1.0/(CompressibilityFactor2 * CompressibilityFactor1 * 1.2); //@ Degrade elevator response as speed builds beyond compressibility
          CompressibilityRollFactor = 1.0/(CompressibilityFactor2 * CompressibilityFactor1 * 1.2); //@ Degrade roll response as speed builds beyond compressibility
          break;
          }
      case BOMBER_B17:
          { //@ B17 suffers from very heavy controls at high speed
          CompressibilityElevatorFactor = 1.0/(CompressibilityFactor2 * CompressibilityFactor1); //@ Degrade elevator response as speed builds beyond compressibility
          CompressibilityRollFactor = 1.0/(CompressibilityFactor3); //@ Degrade roll response as speed builds beyond compressibility
          break;
          }
      case FIGHTER_ME163:
          { //@ B17 suffers from very heavy controls at high speed
          CompressibilityElevatorFactor = 1.0/(CompressibilityFactor2 * CompressibilityFactor1); //@ Degrade elevator response as speed builds beyond compressibility
          CompressibilityRollFactor = 1.0/(CompressibilityFactor3); //@ Degrade roll response as speed builds beyond compressibility
          break;
          }
      default:
          {
          CompressibilityElevatorFactor = 1.0/(CompressibilityFactor2); //@ Degrade elevator response as speed builds beyond compressibility
          CompressibilityRollFactor = 1.0/(CompressibilityFactor2); //@ Degrade roll response as speed builds beyond compressibility
          }
      }
   }
else
   { //@ Get here if our speed is NOT beyond CompressibilitySpeed. Control response is NOT degraded.
   CompressibilityElevatorFactor += DeltaTime;
   if (CompressibilityElevatorFactor > 1.0)
      {
      CompressibilityElevatorFactor = 1.0;
      }
   CompressibilityRollFactor += DeltaTime;
   if (CompressibilityRollFactor > 1.0)
      {
      CompressibilityRollFactor = 1.0;
      }
   }
} //@ end CompressibilityEffects()

//
//  CompressibilityTurbulenceEffects()
//
//@ This little subroutine calculates an appropriate value for any
//@ turbulence that ought to result when the player's aircraft
//@ tries to fly faster than its specified CompressibilitySpeed,
//@ storing the result in the global floating-point variable
//@ named "Turbulence" so it can be used as input into subsequent
//@ calculations:
//
void CompressibilityTurbulenceEffects()
{
if (fplayer->InertiallyDampenedPlayerSpeed > fplayer->DiveSpeedLimit1)
   { //@ Get here if we are going REALLY fast for this airframe.
   //@ sound->setVolume (SOUND_BEEP1, 10); //@ 191012
   //@ sound->play (SOUND_BEEP1, false);
   Turbulence *=1.2;
   }
else if (fplayer->InertiallyDampenedPlayerSpeed > fplayer->CompressibilitySpeed)
   {
   Turbulence *=1.1;
   }
} //@ End CompressibilityTurbulenceEffects

//@
//@ DegradeFlightModelDueToOrdnanceLoad()
//@
//@ Diminish the player's maxgamma according to the amount of extra ordnance being hauled. Also calculate an appropriate maxgamma
//@ (sustained climb rate)  and maxthrust penalty for every missile or bomb hauled by the player's aircraft:
//@
void DegradeFlightModelDueToOrdnanceLoad()
{
PlayersOriginalMaxGamma = fplayer->maxgamma;
//@sprintf (DebugBuf, "DegradeFlightModelDueToOrdnanceLoad() 001 PlayersOriginalMaxGamma = %f", PlayersOriginalMaxGamma);
//@display (DebugBuf, LOG_MOST);
unsigned int TotalMissileLoad = 0;
int HardPoint;
for (HardPoint =0; HardPoint < missiletypes; HardPoint++)
   { //@ Get here for every possible missile rack on the player's aircraft
   TotalMissileLoad += fplayer->missiles [HardPoint];
   }
//@display ((char *)"DegradeFlightModelDueToOrdnanceLoad() TotalMissileLoad =", LOG_MOST);
//@sprintf (DebugBuf, "%d", TotalMissileLoad);
//@display (DebugBuf, LOG_MOST);
if (TotalMissileLoad > 22)
   { //@ Don't penalyze for more than 28 or some aircraft can't fly at all....
   TotalMissileLoad = 22;
   }
//@sprintf (DebugBuf, "DegradeFlightModelDueToOrdnanceLoad() (float)TotalMissileLoad = %f", (float)TotalMissileLoad);
//@display (DebugBuf, LOG_MOST);
//@sprintf (DebugBuf, "DegradeFlightModelDueToOrdnanceLoad() PlayersOriginalMaxGamma = %f", PlayersOriginalMaxGamma);
//@display (DebugBuf, LOG_MOST);
//@sprintf (DebugBuf, "DegradeFlightModelDueToOrdnanceLoad() (float)TotalMissileLoad / 7.0 = %f", (TotalMissileLoad / 7.0));
//@display (DebugBuf, LOG_MOST);
fplayer->maxgamma -= (float)(TotalMissileLoad / 7.0); //@ Each missile or bomb costs us 0.15 degree of maxgamma
//@sprintf (DebugBuf, "DegradeFlightModelDueToOrdnanceLoad() adjusted maxgamma = %f", fplayer->maxgamma);
//@display (DebugBuf, LOG_MOST);
MaxGammaPenaltyPerWeapon = (PlayersOriginalMaxGamma - fplayer->maxgamma);
if (TotalMissileLoad != 0)
   { //@ Get here if we are lugging at least 1 bomb or missile.
   MaxGammaPenaltyPerWeapon /= TotalMissileLoad; //@ Calculate maxgamma penalty per bomb or missile
   }
if (MaxGammaPenaltyPerWeapon < 0)
   { //@ Don't allow negative penalties.
   MaxGammaPenaltyPerWeapon *= -1.0;
   }
//@sprintf (DebugBuf, "DegradeFlightModelDueToOrdnanceLoad() MaxGammaPenaltyPerWeapon = %f", MaxGammaPenaltyPerWeapon);
//@display (DebugBuf, LOG_MOST);
//@
//@ Also degrade the player's maxthrust a bit for each piece of ordnance being hauled:
//@
unsigned int i;
for (i=0; i<TotalMissileLoad; i++)
   {
   fplayer->maxthrust -= 0.002;
   }
//@display ((char *)"DegradeFlightModelDueToOrdnanceLoad() has completed.", LOG_MOST);
} //@ end DegradeFlightModelDueToOrdnanceLoad()

//
// DragEffects()
//
void DragEffects()
{
fplayer->DragEffect = fplayer->StaticDrag;
float SpeedRatio = fplayer->InertiallyDampenedPlayerSpeed * fplayer->InertiallyDampenedPlayerSpeed / fplayer->SeaLevelSpeedLimitThreshold * fplayer->SeaLevelSpeedLimitThreshold;
SpeedRatio *= 0.4;
fplayer->forcex *= (1.0 - SpeedRatio);
fplayer->forcey *= (1.0 - SpeedRatio);
fplayer->forcez *= (1.0 - SpeedRatio);
} //@ End DragEffects()

//
// ElevatorSettings()
//
void ElevatorSettings(int x, int y)
{
if (SkipCount > 5 )
    {
    //@ Half of the time we ADD Turbulence to elevatoreffect
    fplayer->elevatoreffect = ((float) (y + TrimElevatorSetting  + FlapsLevelElevatorEffectNow) / 30000) + 2.0*Turbulence;
    }
else
    {
    //@ The other half of the time we SUBTRACT Turbulence from elevatoreffect
    fplayer->elevatoreffect = ((float) (y + TrimElevatorSetting + FlapsLevelElevatorEffectNow) / 30000) - 2.0*Turbulence;
    }
//@
//@ Now compensate for compressibility and airspeed:
//@
fplayer->elevatoreffect *= CompressibilityElevatorFactor;
fplayer->elevatoreffect *= AirspeedManeuverabilityFactor;
}//@ End ElevatorSettings()

//
// RegulateGamma();
//
void RegulateGamma ()
{
float GammaRegulation = SIN(fplayer->theta) * (float)DeltaTime * 0.0004;
fplayer->gamma -= fabs(GammaRegulation);
}

//
// RegulateXYZForces();
//
// This function helps tweak regulation of flight velocity by considering the effects of
// gravity when climbing or diving, and by dramatically multiplying those effects
// whenever the player's aircraft is flying in an "OverSpeed" condition (when, as a
// consequence of diving down, speed exceeds the maximum velocity that the airframe can
// sustain as a consequene of aerodymanic shock waves, resistance, and stress damage.
//
void RegulateXYZForces(float forcex, float forcey, float forcez)
{
//
// Begin by creating some handy variables with descriptive names:
//
static int OverSpeedTimer = 0;
static float ForceXRegulator = 0.0; // Higher values diminish X velocity.
static float ForceYRegulator = 0.0; // Higher values diminisy Y velocity.
static float ForceZRegulator = 0.0; // Higher values diminish Z velocity.
//
// Note that as our altitude increases, our absolute maximum speed also increases, due to decreased
// air resistance. This trend continues on up to about 25,000 feet. At that point, even powerfully
// turbocharged engines are unable to aspirate enough air to deliver full power, so our absolute top
// speed begins to diminish after that. Engine power is regulated elsewhere, so we ignore that
// here, but we DO consider altitude as a component of our calculation of absolute maximum speed.
// The following conditional test determines if we are going faster than our aircraft should be able
// to sustain at the current altitide:
//
if (fplayer->InertiallyDampenedPlayerSpeed > (fplayer->SeaLevelSpeedLimitThreshold + (PlayerAltitude/1018000)))
   { //@ Get here if our player's speed is extremely high.
   //@ Accumulate time spent in this overspeed condition (up to a practical maximum):
   OverSpeedTimer += DeltaTime; // How much time has accumulated since we entered overspeed condition?
   if (OverSpeedTimer > 80000)
      {
      OverSpeedTimer = 80000;
      }
   }
else
   { //@ Get here when NOT in high overspeed condition. Diminish OverSpeedTimer to zero:
   OverSpeedTimer -= DeltaTime; // Reverse accumulation of time in OverSpeed condition.
   if (OverSpeedTimer < 0)
      {
      OverSpeedTimer = 0;
      }
   }
//
// OK. At this point, when "OverSpeedTimer" is non-zero, it is a useful indicator of how much time
// our aircraft has been in an overspeed situation. We will use this to determine the strength of
// the three "ForceRegulators" for X, Y, and Z as a consequence of overspeed. Longer time in
// an overspeed condition will result in increased values of the three "ForceRegulators". The value
// is in milliseconds, but we never let it go higher than 80000.

//
// Now create a handy floating-point variable derived from "OverSpeedTimer" for use in subsequent calculations.
// We will name it "TimerFloat". At first we scale it to range between 0.0 (No OverSpeed is relevant to the
// current situation) and 1.0 (OverSpeed has lasted so long we must assert maximum control). Most of the time
// its value will bat 0.0 because most of the time we are not travelling at excessive speeds.
//
float TimerFloat = (float)OverSpeedTimer / 80000.0;
//
// As we use "TimerFloat", it's handy to avoid values of exactly 0.0. We prefer to keep it at 1.0 most
// of the time, only letting it increase while in an overspeed condition. Accordingly, we will add 1.0
// as follows:
//
TimerFloat += 1.0;
//
// As a consequence of the calculation and scaling of "TimerFloat" asserted above, it will heareafter
// range between 1.0 (The usual value, indicating that OverSpeed is not relevant to our current
// situation) and 2.0 (When we've been in an OverSpeed for a long, long time).
//
// Tune Gravity effects:
//
// This is a good time to tweak our speed calculations for the effect of gravity.
//
// Now, keeping in mind that when the player's gamma is 180 degrees he is flying level, and
// that when gamma is less than 180 degrees he is descending and gravity is accelerating him. On the
// other hand, when gamma is greater than 180 degrees, he is climbing, and gravity will try to
// decelerate him. Now we will adjust ForceXRegulator accordingly.

// Commence by calculating the Sine of the player's gamma angle, storing it in a new, local
// floating-point variable that we will name "SinGamma". When flying level, SinGamma is 0.0.
// Because aircraft aren't usually climbing or diving steeply, SinGamma is usually near 0.0.
// As the player angle descends below 180 degrees in a dive, SinGamma increases until it gets to
// 1.0 when the player is diving straight down. On the other hand, as the player's climb angle
// increases beyond 180 in a climb, SinGamma DECREASES until it reaches -1 when flying straight
// up. Here's the calculation of SinGamma:
//
float SinGamma = sin((fplayer->gamma / 57.3));
/*
sprintf (DebugBuf, "RegulateXYZForces(): fplayer->gamma = %f,     SinGamma = %f,     TimerFloat = %f.", fplayer->gamma, SinGamma, TimerFloat);
display (DebugBuf, LOG_MOST);
*/
if (fplayer->gamma > 180)
   {
   // Get here when player is level or climbing. Speed regulation is asserted as a consequence.
   // SinGamma decreases from 0.0 (flying flat), down toward -1.0 as our climb gets steeper.
   // Usually TimerFloat is 1.0 unless we've recently been in an overspeed condition. In those cases
   // it could be as high as 2.0 for awhile. (2.25 is a fudge factor learned from experiene.)
   ForceXRegulator = TimerFloat * (1.0 - (SinGamma/2.25)); // increase speed regulation (to slow down) according to climb angle. Increase effect if OverSpeed is active.
   }
else
   {
   // Get here when player is descending. Speed regulation is opposed by gravity.
   // SinGamma increases from 0.0 (flying flat), up toward 1.0 as our dive gets steeper.
   // Diminish speed regulation (so speed can increase) according to dive angle. Inrease effect if OverSpeed is active.
   ForceXRegulator = TimerFloat * (1.0 - (SinGamma/5.0)); // 3.00 didn't regulate enough
   }
//
// OK. Having calculated the effects of Gravity and time in and out of "OverSpeed" conditions on ForceXRegulator, duplicate those effects
// on the other two "ForceRegulators and then upon "forcex", "forcey", and "forcez", each of which dominate calculation of speed and
// "InertiallyDampenedPlayerSpeed" elsewhere:
//
ForceZRegulator = ForceYRegulator = ForceXRegulator;
//@ Regulate forcex, forcy, and forcz. Divide by the respective Force Regulators:
forcex = forcex / ForceXRegulator;
forcey = forcey / ForceYRegulator;
forcez = forcez / ForceZRegulator;
// Now export our regulated forces for external use:
RegulatedForceX = forcex;
RegulatedForceY = forcey;
RegulatedForceZ = forcez;
} //@ End RegulateXYZForces()

//
// Rudder Settings()
//
void RudderSettings(int rudder)
{
fplayer->ruddereffect = (float) (rudder + TrimRudderSetting) / 30000;
if (fplayer->ruddereffect > 1.0)
    {
    fplayer->ruddereffect = 1.0;
    }
else if (fplayer->ruddereffect < -1.0)
    {
    fplayer->ruddereffect = -1.0;
    }
   //@
   //@ Impose a small aileron affect according to ruddereffect:
   //@
   fplayer->rolleffect += ((fplayer->ruddereffect)/30);
   if (LandedAtSafeSpeed)
      { // Get here only if the player is safely landed on the ground.
      fplayer->ruddereffect *= 3.0; // It's nice to let the player turn left/right faster in this case.
      }
} //@ End RudderSettings

//
// SpeedBrakeEffects()
//
void SpeedBrakeEffects()
{
if (fplayer->SpeedBrakePower == 1.0)
   { //@ Get here if this aircraft is not equipped with SpeedBrakes.
   fplayer->SpeedBrake = 0;
   return;
   }
if (SpeedBrakeRequested)
   {
   SpeedBrakeTimer += DeltaTime;
   if (SpeedBrakeTimer > 2000)
      { //@ Get here if Speed Brakes have had time to deploy
      fplayer->SpeedBrake=1;
      }
   }
else
   {
   SpeedBrakeTimer = 0;
   fplayer->SpeedBrake = 0;
   }
} //@ End SpeedBrakeEffects()

//
// StallEffects()
//
void StallEffects()
{
//@ Now evaluate trim and flaps, and calculate resultant fplayer->elevatoreffect:
if (fplayer->InertiallyDampenedPlayerSpeed  < (fplayer->StallSpeed - (float)(fplayer->FlapsLevel/80.0)))
   { //@ Get here if we are flying slower than stall speed.
   StallRatio = (fplayer->InertiallyDampenedPlayerSpeed/fplayer->StallSpeed);
   fplayer->elevatoreffect *= 0.25;     //@ Subdue effect of elevators
   fplayer->elevatoreffect *=StallRatio; //@ Effect is larger if stall is worse
   fplayer->rolleffect *=0.25;
   fplayer->rolleffect *=StallRatio;
   if (fplayer->gamma > 167)
      { //@ Get here if we are in a nose-high stall
      StallTimer += DeltaTime;
      if (StallTimer > 25) //@ was 15
         { //@ Get here if it's time to drop the nose [again]...
         float height = fplayer->tl->y - l->getExactHeight (fplayer->tl->x+1, fplayer->tl->z);
         if (height > 0.9)
            { //@ Get here if we are NOT already on the ground
            fplayer->gamma -= 0.7; // Drop the nose..... Was 1.5
            }
         StallTimer = 0;
         }
      }
   else
      {//@ Get here if we are no longer in a nose-high stall.
      StallTimer = 0;
      //@ Now signal clear SpeedHistoryArray[]
      RecoveredFromStall = true;
      }
   }
//@ Now enforce reasonable boundary checking on fplayer->elevatoreffect
if (fplayer->elevatoreffect > 1.0)
   {
   fplayer->elevatoreffect = 1.0;
   }
else if (fplayer->elevatoreffect < -0.5)
   {
   fplayer->elevatoreffect = -0.5;
   }
} //@ End StallEffects()

//
//   TestAltitudeAirDensity()
//
//@  This little subroutine adjusts the value of "AirDensityDrag"
//@  which is used as an input to braking calculations. This adjustment
//@  ensures that air resistance will diminish as altitude increases.
//@
//@  Two local floating-point variables have proven very useful within
//@  this function to tweak the flight models of aircraft. They are:
//@
//@  1 of 2: "LowAltitudeDragFactor" can be used to retard the
//@          speed of an airplane at or near sea level.
//@
//@  2 of 2: "DragDissipationAsAltitudeIncreases" can be used to
//@          advance the speed of an airplane at its maximum
//@          performance altitude.
//@
//@  By adjusting these two variables for each specific aircraft,
//@  a pretty good balance of flight model performance can be
//@  achieved.
//
void TestAltitudeAirDensity()
{
//@ AirDensityDrag ranges from 1.0 at Sea Level to 0.8125 at MAXALTITUDE
float LowAltitudeDragFactor = 1.0;  //@ Bigger values increase air resistance at low altitudes.
float DragDissipationAsAltitudeIncreases = 0.137;  //@ Bigger values dissipate air resistance at high altitudes.
switch (DefaultAircraft)
   {
   case BOMBER_B17:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.15; //@ 0.15 yields 291@22400FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_B24:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.15; //@ 0.15 yields 280MPH@22300FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_B25:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.139; //@ 0.139 yields 271@22000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_B26:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.16; //@ 0.16 yields 304@22000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_B29:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.30; //@ 0.15 yields 296@21000FT.    0.19 yields 303MPH@21000ft.    0.30 yields 358MPH@21000FT    0.33 yields 370MPH@21000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_B5N:
      {
      LowAltitudeDragFactor = 1.0;
      DragDissipationAsAltitudeIncreases = 0.002;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_DORNIER:
      {
      LowAltitudeDragFactor = 1.2;
      DragDissipationAsAltitudeIncreases = 0.750;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_HE111:
      {
      LowAltitudeDragFactor = 1.3;
      DragDissipationAsAltitudeIncreases = 0.550;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_JU87:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.22; //@ 0.22 yields 256MPH@17000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_JU88:
      {
      LowAltitudeDragFactor = 1.4;
      DragDissipationAsAltitudeIncreases = 0.550;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_LANCASTER:
      {
      LowAltitudeDragFactor = 1.3;
      DragDissipationAsAltitudeIncreases = 0.880;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_MOSQUITOB:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.550;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_SB2C:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.170;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case BOMBER_TBF:
      {
      LowAltitudeDragFactor = 1.2;
      DragDissipationAsAltitudeIncreases = 0.170;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_A6M2:
      {
      LowAltitudeDragFactor = 1.07;
      DragDissipationAsAltitudeIncreases = 0.130; //@ 0.130 yields 346@19000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_A6M5:
      {
      LowAltitudeDragFactor = 1.07;
      DragDissipationAsAltitudeIncreases = 0.130;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_MACCIC202:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.16; //@ 0.16 yields 381MPH@23000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_D3A:
      {
      LowAltitudeDragFactor = 1.0;
      DragDissipationAsAltitudeIncreases = 0.1; //@ D3A: 0.1 yields 275MPH@10000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_F4U:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.210; //@ 0.210 yields 436MPH@25000FT.
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_F4F:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.10; //@ 0.10 yields 332MPH@24000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_F6F:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.18; //@ 0.18 yields 393MPH@25000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_FW190:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.18; //@ 0.18 yields 391MPH@24300ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_LA5:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.185; //@ 0.185 yields 411MPH@25400ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_LA7:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.185; //@ 0.185 yields 411MPH@25400ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_ME109F:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.21;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_ME109G:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.21; //@ 0.21 yields 399MPH@24500FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_N1K1:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.16; //@ 0.16 yields 403MPH@22000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P38F:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.190;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P38L:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.192; //@ 0.192 yields 415MPH@24500FT.
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P39:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.095; //@ 0.09 yields 371@16000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P40:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.25; //@ 0.25 yields 360MPH@24500FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P47D:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.20; //@ 0.16 yields 400MPH@25000ft. 0.19 yields 420MPH@25000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P51B:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.188; //@ 0.188 yields 436MPH@25000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_P51D:
      {
      LowAltitudeDragFactor = 1.1;
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.210; //@ 0.210 yields 445MPH@25000FT.
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_SPIT5:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.135; //@ 0.15 yields 390MPH@24000ft
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_SPIT9:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.16; //@ 0.16 yields 423MPH@24000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_TEMPEST:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.16;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      break;
      }
   case FIGHTER_YAK1:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.130; //@YAK1: 0.130 yields 365MPH@19000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      }
   case FIGHTER_YAK9:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.137; //@ 0.137 yields 419MPH@23000FT
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      }
   default:
      {
      LowAltitudeDragFactor = 1.1;
      DragDissipationAsAltitudeIncreases = 0.16;
      fplayer->AirDensityDrag = LowAltitudeDragFactor - ((fplayer->tl->y / MAXALTITUDE) * DragDissipationAsAltitudeIncreases);
      }
   }
} //@ End TestAltitudeAirDensity()

//
// TestDiveSpeedStructuralLimit()
//
void TestDiveSpeedStructuralLimit()
{
if (fplayer->InertiallyDampenedPlayerSpeed > fplayer->DiveSpeedStructuralLimit)
   { //@ Get here every pass while our speed exceeds structural limits
   fplayer->SpeedBeyondStructuralLimitsTimer += DeltaTime; //@ increases by 1000 every second during this condition.
   fplayer->SpeedBeyondStructuralLimitsDrag = 1.0 + ((float)fplayer->SpeedBeyondStructuralLimitsTimer / 1000.0);
   if (fplayer->SpeedBeyondStructuralLimitsTimer > 3000)
      { //@ Get here if player speed has been beyond structural limits for more than 3 seconds
      if (fplayer->SpeedBeyondStructuralLimitsTimer > 9000)
         { //@ Get here if player speed has been beyond structural limits for more than 9 seconds
         fplayer->Durability -= 15; //@ Inflict heavy damage
         fplayer->SpeedBeyondStructuralLimitsTimer = 0;
         }
      }
   }
else
   { //@ Get here every pass while our speed is within safe limits
   fplayer->SpeedBeyondStructuralLimitsTimer = 0;
   fplayer->SpeedBeyondStructuralLimitsDrag = 1.0;
   }
} // End TestDiveSpeedStructuralLimit()

//
//  TestForExcessGamma()
//@ Prevent acceleration if fplayer->gamma is greater than fplayer->maxgamma:
//@
//@ Also degrade maximum climb angle as player altitude increases.
//@
//
void TestForExcessGamma()
{
float ExcessGamma1 = (fplayer->gamma - 180) - fplayer->maxgamma; // How much steeper is our climb angle than our maxgamma?
//@
//@ Now increase ExcessGamma as player altitude increases. At low/medium altitudes, this
//@ effect is inconsequential. But at higher altitudes, the player will no longer be able
//@ to sustain climbs as steep as those that can be sustained down lower. This is
//@ done by adding a component of fplayer->tl->y, (the player's altitude) into the
//@ calculation of "ExcessGamma" as follows:
//@
float ExcessGamma;
if (fplayer->maxDurability < 17000)
   { //@ Get here for aircraft smaller than B29 and similar massive bombers.
   ExcessGamma = ExcessGamma1 + (fplayer->tl->y/150); //@ Degrade high altitude performance appropriately
   }
else
   { //@ Get here for the most massive aircraft (like B29) that carry too many bombs to survive such altitude performance degradation.
   ExcessGamma = ExcessGamma1 + (fplayer->tl->y/600); //@ Degrade high altitude performance only a little bit
   }
if (ExcessGamma > 0.0)
   { //@ Get here if our climb angle is steeper than our aircraft's "maxgamma".
   ClimbAngleExceedsMaxSustainable = true;
   if(fplayer->id == FIGHTER_P38L || fplayer->id == FIGHTER_P38F)
      { //@ Fine-tune P38 climb performance here
      fplayer->GammaDrag += (ExcessGamma * DeltaTime / 240000.0); //@ accumulate more drag for every pass while our climb angle remains above our maxgamma.
      }
   else if(fplayer->id == FIGHTER_P51D)
      { //@ Fine-tune P51 climb performance here
      fplayer->GammaDrag += (ExcessGamma * DeltaTime / 220000.0); //@ accumulate more drag for every pass while our climb angle remains above our maxgamma.
      }
   else if(fplayer->id == FIGHTER_A6M2)
      { //@ Fine-tune Zeke climb performance here
      fplayer->GammaDrag += (ExcessGamma * DeltaTime / 200000.0); //@ accumulate more drag for every pass while our climb angle remains above our maxgamma.
      }
   //@
   //@ Add fine-tuning logic for other aircraft here as they become important to missions, following the above pattern....
   //@
   else
      { // Fine-tune default aircraft performance here
      fplayer->GammaDrag += (ExcessGamma * DeltaTime / 210000.0 ); //@ accumulate more drag for every pass while our climb angle remains above our maxgamma.
      }
   }
else
   { //@ Get here if our climb angle is NOT beyond our aircraft's maxgamma.
   ClimbAngleExceedsMaxSustainable = false;
   if (fplayer->GammaDrag > 5.0)
      {
      fplayer->GammaDrag = 5.0;
      }
   fplayer->GammaDrag -= DeltaTime * .0002; //@ Dissipate ExcessGamma toward 0 while this climb angle situation prevails
   if (fplayer->GammaDrag < 1.0)
      { //@ Get here if we ever go too far dissipating GammaDrag.
      fplayer->GammaDrag = 1.0;
      }
   }
//@ DebugRJB sprintf (DebugBuf, "TestForExcessGamma GammaDrag = %f", fplayer->GammaDrag);
//@ DebugRJB display (DebugBuf, LOG_MOST);
}//@ end TestForExcessGamma()

//
// TestForFlapEffects()
//
void TestForFlapEffects()
{
if (fplayer->FlapsLevel >0)
   { //@ Get here if player has lowered flaps to any degree. Assert corresponding drag.
   fplayer->FlapDrag = 1.0 + (float)FlapsLevelElevatorEffectNow/16000.0;
   }
else
   { //@ Get here if player has NOT lowered flaps.
   fplayer->FlapDrag = 1.0;
   }
} //@ end TestForFlapEffects()

//
// TestForLoopBeyondVertical()
//
void TestForLoopBeyondVertical()
{
//@
//@ The following block of code helps to fix a bug. Without
//@ this, the player's aircraft can accelerate infinitely
//@ after cresting a vertical loop. This logic calculates a
//@ correcting value for the global floating-point variable
//@ "LoopedBeyondVerticalDrag", which is used thereafter
//@ in aiobject.cpp's "DynamicObj::move()" to diminish forcex,
//@ forcey, and forcez, forcing a corresponding decrease in
//@ aircraft velocity:
//@
if (fplayer->checkLooping ())
   { //Get here Once every time we loop beyond the vertical.
   // Set "LoopedBeyondVertical" flag:
   fplayer->LoopedBeyondVertical = true;
   }
if (fplayer->LoopedBeyondVertical)
   { //@ Get here each pass after the crest of every vertical loop until our climb angle drops back below 30.
   if ((((fplayer->gamma-180) > 30) || (fplayer->theta > 35)) && (fplayer->LoopedBeyondVerticalTime < 3000))
      { //@ Get here if we are still in a very steep climb.
      //@ Gradually accumulate extra braking to counter "Steep Climb Acceleration Bug".
      fplayer->LoopedBeyondVerticalTime += DeltaTime; //@ increases by 1000 every second during this condition.
      fplayer->LoopedBeyondVerticalDrag = 1.0 + ((float)fplayer->LoopedBeyondVerticalTime / 10000.0);
      }
   else
      { //@ Get here once each vertical loop drops below 40 degree climb angle.
      fplayer->LoopedBeyondVertical = false;   //@ Turn off the flag that has kept us in this code block.
      fplayer->LoopedBeyondVerticalTime = 0;   //@ Expire the timer for this situation
      fplayer->LoopedBeyondVerticalDrag = 1.0; //@ Reset associated drag in preparation for next time this situation occurs.
      }
   }
} // End TestForLoopBeyondVertical()

//
// TestForSpeedBrakeDrag
//
void TestForSpeedBrakeDrag()
{
if (fplayer->SpeedBrake)
   {//@ Get here if player aircraft SpeedBrake is on
   fplayer->SpeedBrakeDrag = fplayer->SpeedBrakePower;
   }
else
   { //@ Get here if player aircraft SpeedBrake is off
   fplayer->SpeedBrakeDrag = 1.0;
   }
}

//
// TestForUndercarriageEffects()
//
void TestForUndercarriageEffects()
{
if (fplayer->UndercarriageLevel > 0)
   { //@ Get here if player has lowered landing ge/ar.
   fplayer->UndercarriageDrag = 1.30;
   }
else
   { //@ Get here if player has retracted landing gear.
   fplayer->UndercarriageDrag = 1.0;
   }
} // End TestForUndercarriageEffects()

//@
//@ TestForWindNoise()
//@
void TestForWindNoise()
{
static int PriorWindNoiseLevel;
static int YJitterTimer; // Accumulate the time duration of violent cockpit bounce due to accelerated stalls
float WindNoiseLevel1 = 0;
float WindNoiseLevel2 = 0;
WindNoiseLevel1 = (128.0 * (fplayer->thrust / fplayer->maxthrust)) - 80.0; //@ thrust component of WindNoise
WindNoiseLevel2 = (128.0 * (fplayer->InertiallyDampenedPlayerSpeed / fplayer->DiveSpeedStructuralLimit)); //@ realspeed component of WindNoise
//@
//@ Now average the two components of windnoise:
WindNoiseLevel = (int)(WindNoiseLevel1 + WindNoiseLevel2)/2.0;
if (WindNoiseLevel > 126)
   {
   WindNoiseLevel = 126;
   }
//@ sprintf (DebugBuf, "TestForWindNoise(): fplayer->InertiallyDampenedPlayerSpeed = %f, fplayer->DiveSpeedStructuralLimit %f, WindNoiseLevel = %d.", fplayer->InertiallyDampenedPlayerSpeed, fplayer->DiveSpeedStructuralLimit, WindNoiseLevel);
//@ display (DebugBuf, LOG_MOST);

if (YJitter > 0.06 && fabs(fplayer->elevatoreffect > 0.4))
   { // Get here whenever the cockpit is being bounced around by turbulence from accelerated stalls.
   YJitterTimer =+ DeltaTime;
   WindNoiseLevel -= YJitterTimer; // Adjust WindNoiseLevel according to the duration of this turbulence cycle
   if (myrandom(100) < 85)
      {
      sound->setVolume (SOUND_CHAFF1, (int)(YJitter * 700));
      sound->play (SOUND_CHAFF1, false);
      }
   if (WindNoiseLevel < 0)
      {
      WindNoiseLevel = 0;
      }
   }
else
   {
   YJitterTimer = 0;
   }

if (WindNoiseLevel != PriorWindNoiseLevel)
   {
   sound->setVolume (SOUND_WINDNOISE, WindNoiseLevel);
   PriorWindNoiseLevel = WindNoiseLevel;
   }
if ((WindNoiseOn == false) && (CurrentMissionNumber != MISSION_DEMO) && (game == GAME_PLAY))
   { //@ Get here if we are flying in any mission other than the initial, dummy "MISSION_DEMO" pseudomission
   WindNoiseOn = true;
   sound->playLoop (SOUND_WINDNOISE);
   }
}


//
// ThrottleSettings()
//@
//@ This function handles all fancy throttle and thrust situations, such
//@ as degredation of engine performance as altitude changes. It even makes
//@ provisions for quirky engine behavior, plane-by-plane, as altitude
//@ changes (such as mechanical superchargers that change their gear
//@ ratios. Separate sections of this function handle situations for
//@ flight either below or above each aircraft's MaxFullPowerAltitude.
//@
//
void ThrottleSettings(int throttleinput)
{
static short int PriorThrottleReference = 0;
static short int ThrottleTemp = 0;
float AirDensityPowerOffset = 1.0;
ThrottleReference = (throttleinput-32768); //@ A negative number between -1 (min throttle) and -65536 (max)
fplayer->FuelLevel += ((float) ThrottleReference/100000000.0 ) * fplayer->FuelBurnRate;

// Note that "throttle" ranges from about -32768 (max throttle) to about +32768 (min throttle)
// and that when the throttle is exactly half-way between min and max then the value of
// "throttle" is about 0.
//
// Now determine whether the user has configured the throttle for the usual "absolute mode"
// (best for traditional joysticks with a dedicated throttle lever) or for "relative mode"
// (best for game-console controllers whose throttle lever has a spring that always
// returns it to the center point). We use the "32" bit of "NetworkMode" for that
// as follows:
//
if (NetworkMode & 32)
   { // Get here if our throttle level is configured for "relative mode"
   if (throttleinput == PriorThrottleReference)
      { // Get here if, due to some mysterious quirk, throttleinput gets corrupted by PriorThrottleReference.
      throttleinput = 0; // Discard this quirky little problem.
      }
   if ((throttleinput > -4000) && (throttleinput < 4000))
      { // Get here when throttle is at or near spring-loaded center position. Ignore it.
      ThrottleTemp = PriorThrottleReference;
      } // End logic for centered joystick
    else
      { // Get here if throttle is NOT centered.
      if (throttleinput < -4000)
         { // Get here when throttle lever is higher than center.
         ThrottleTemp -= 400;
         if (ThrottleTemp < -32000)
            { // Prevent it from asserting too much throttle
            ThrottleTemp = -32000;
            }
         PriorThrottleReference = ThrottleTemp;
         }
      if (throttleinput > 4000)
         { // Get here when throttle lever is lower than center.
         ThrottleTemp += 400;
         if (ThrottleTemp > 32000)
            { // Prevent it from diminishing throttle too far.
            ThrottleTemp = 32000;
            }
         PriorThrottleReference = ThrottleTemp;
         }
      } // End logic for UnCentered joystick
   ThrottleReference = ThrottleTemp - 32768;
   }// End relative-mode throttle processing.

if (DefaultAircraft == FIGHTER_ME163)
   {
   if (fplayer->Durability < fplayer->maxDurability)
      { //@ Get here if in damaged Me163 Komet. Assume a serious fuel leak. Increase burn rate.
      fplayer->FuelLevel += ((float) (ThrottleReference-25000)/5000000.0 ) * fplayer->FuelBurnRate;
      }
   }
if (fplayer->WEPLevel)
    { // Burn additional fuel
    fplayer->FuelLevel += ((float) ThrottleReference/39000000.0 );
    }
if (fplayer->FuelLevel < 0)
    { //@ Don't permit FuelLevel to go below zero...
    fplayer->FuelLevel = 0;
    }
if (fplayer->FuelLevel > 0)
    {
    //@ Get here if our engines are still burning fuel.
    //@
    //@ Handle Spit5 and Spit9 as special cases:
    if (DefaultAircraft == FIGHTER_SPIT5 || DefaultAircraft == FIGHTER_SPIT9)
       {
       if ((redout > 60.0) || (blackout == 0.0 && (fplayer->theta < -140 || fplayer->theta > 140)))
          { //@ Get here if flying a Spitfire and pulling negative G forces or flying upside down and NOT pulling positive G.
          //Cut throttle due to Spitfire's well-known carburator flow problems
          ThrottleReference = 0;
          }
       }
    MaxFullPowerAltitude = fplayer->MaxFullPowerAltRatio * MAXALTITUDE;
    //@ Calculate thrust based on throttle setting, altitude, gamma,
    //@ and fplayer->WEPLevel.
    fplayer->recthrust = fplayer->maxthrust * ThrottleReference/65536 * -1;
    if (ThrottleReference > -32)
       {
       fplayer->recthrust = 0.0; //@ Try extra hard to stop thrust when throttle is minimal
       fplayer->thrustDown ();
       }
    //@
    //@ Increase recthrust if gamma indicates we are pointed downward, and
    //@ decrease it if we are climbing.
    //@
    float DescentAngle = fplayer->gamma - 180.0;
    float SinOfDescentAngle = sin(DescentAngle * DegreesToRadiansFactor);
    if (difficulty > 3)
       {
         if (fplayer->gamma < 180)
         { //@ Get here if player is descending (Note "sin" is positive, so addition increases.)
         fplayer->recthrust += (2.0 * SinOfDescentAngle); // increase thrust per steepness
          }
       else
          {//@ Get here if player is ascending. (Note "sin" is negative, so addition diminishes.)
          fplayer->recthrust += (1.0 * SinOfDescentAngle); // decrease thrust per steepness
          }
       }
    //@
    //@ Degrade engine thrust in proportion to damage:
    //@
    DamageRatio = fplayer->Durability / fplayer->maxDurability;
    if (DamageRatio < 0.6)
       { //@ Damage is bad. Degrade engine power.
       fplayer->recthrust *= DamageRatio;
       fplayer->recthrust *=1.3; //@ Give some back...
       }
    if (fplayer->tl->y > MaxFullPowerAltitude)
        {
        //@ Get here if our altitude is high enough to degrade engine power.
        //@ First, manage AirDensityAtThisAltitude so that it begins to
        //@ decrease when pilot climbs beyond his MaxFullPowerAltitude,
        //@ approaching zero as the pilot approaches MAXALTITUDE:
        AirDensityAtThisAltitude = (MaxFullPowerAltitude / fplayer->tl->y);
        //@ Next, manage fplayer->recthrust for each type of aircraft so that it diminishes appropriately as AirDensityAtThisAltitude diminishes.
        //@
        //@ Aircraft-specific tweaks for high altitude situations can be inserted here.
        switch (DefaultAircraft)
           {
           case FIGHTER_HAWK:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           case FIGHTER_P47D:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case FIGHTER_P38L:
              {
              AirDensityPowerOffset = 1.1;
              break;
              }
           case FIGHTER_P38F:
              {
              AirDensityPowerOffset = 1.1;
              break;
              }
           case FIGHTER_P51D:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case FIGHTER_FIATG55:
              {
              AirDensityPowerOffset = 0.81;
              break;
              }
           case FIGHTER_F4F:
              {
              AirDensityPowerOffset = 1.1;
              break;
              }
           case FIGHTER_F6F:
              {
              AirDensityPowerOffset = 1.2;
              break;
              }
           case FIGHTER_F4U:
              {
              AirDensityPowerOffset = 1.21;
              break;
              }
           case FIGHTER_FW190:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case BOMBER_B17:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           case FIGHTER_P39:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           case FIGHTER_P40:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           case BOMBER_B24:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           case FIGHTER_A6M2:
              {
              AirDensityPowerOffset = 1.2; //@ 1.00 yields 34,414ft   1.05 yields 36,015ft
              break;
              }
           case FIGHTER_IL16:
              {
              AirDensityPowerOffset = 1.2; //@ 1.00 yields 22,465ft. 1.2 yields 27,851ft
              break;
              }
           case FIGHTER_KI43:
              {
              AirDensityPowerOffset = 1.22; //@ 1.2 yields 37,125ft
              break;
              }
           case BOMBER_JU87:
              {
              AirDensityPowerOffset = 1.2;
              break;
              }
           case BOMBER_G5M:
              {
              AirDensityPowerOffset = 1.2;
              break;
              }
           case BOMBER_B25:
              {
              AirDensityPowerOffset = 1.2;
              break;
              }
           case BOMBER_B26:
              {
              AirDensityPowerOffset = 1.2;
              break;
              }
           case FIGHTER_SPIT5:
              {
              AirDensityPowerOffset = 1.25;
              break;
              }
           case FIGHTER_SPIT9:
              {
              AirDensityPowerOffset = 1.25;
              break;
              }
           case FIGHTER_ME109G:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case FIGHTER_LA5:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case FIGHTER_LA7:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case FIGHTER_IL2:
              {
              AirDensityPowerOffset = 1.15;
              break;
              }
           case FIGHTER_TEMPEST:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           default:
              {
              AirDensityPowerOffset = 1.0;
              }
           }
        fplayer->recthrust *= AirDensityAtThisAltitude * AirDensityPowerOffset;
        if (fplayer->tl->y > fplayer->ServiceCeilingAltitude)
           {
           fplayer->tl->y = fplayer->ServiceCeilingAltitude;
           }
        } //@ end if (fplayer->tl->y > MaxFullPowerAltitude)
    else
        { //@ Get here whenever player's altitude is lower than his aircraft's MaxFullPowerAltitude
        //@
        //@ The following "switch" statement is intended to handle aircraft engine-specific
        //@ quirks for low and medium altitude situations, such as mechanical superchargers
        //@ that change their gear ratios. At present it doesn't really do anything....
        //@
        //@ Future logic can detect different altitude bands and modify engine variables
        //@ according to historic records.
        //@
        switch (DefaultAircraft)
           {
           case FIGHTER_P51D:
              {
              AirDensityPowerOffset = 1.0;
              break;
              }
           case FIGHTER_ME163:
              { //@ This rocket-powered aircraft burns fuel at a prodigious rate.
              fplayer->FuelLevel += 5.0*((float) ThrottleReference/100000000.0 );  //@ was 5.0
              }
           default:
              {
              AirDensityPowerOffset = 1.0;
              }
           }
        AirDensityAtThisAltitude = 1.0;
        if (!OnTheGround)
           { //@ Get here when in normal flight
           if (fplayer->recthrust < 0.55) //@ was 0.85
              { //@ Get here if thrust is too low for any kind of normal flight
              fplayer->recthrust = 0.55; //@ Keep minimal thrust on at all times when in flight
              }
           }
        }
    if (fplayer->WEPLevel)
        {
        //@ Get here if WEP is active (Afterburners).
        fplayer->recthrust *= 1.2;
        }
    if (OnTheGround)
       { //@ Get here if OnTheGround
       //@
       //@ Now adjust gamma and theta according to the terrain beneath our wheels:
       //@
       if (myrandom(100) < 10)
          { //@ Get here 10X/sec whenever OnTheGround
          CalcLandedPlayerGamma();
          CalcLandedPlayerTheta();
          }
       if (fplayer->recthrust < 0.33)
          {//@ Get here after landing with engines on, until player asserts high throttle.
          fplayer->thrust = fplayer->recthrust * -3.0; //@ Temporarily increase thrust to extend rollout
          OnTheGroundTimer += DeltaTime; //@ Accumulate time while on the ground (to manage rollout)
          float ThrottleDownAmount = (float)OnTheGroundTimer/1000000.0;
          float ThrottleMultiplier = 1.0 - ThrottleDownAmount/2;
          fplayer->thrust *= ThrottleMultiplier;
          if (fplayer->thrust < 0.0)
             {
             fplayer->thrust = 0.0;
             }
          if (TrueAirSpeed < 45 && fplayer->FlapsLevel > 0)
             { // Autoretract flaps after slowing below 25MPH (makes for longer & better rollout)
             event_FlapsUP();
             fplayer->FlapsLevel = 0; //@ Eliminate FlapDrag to extend rolloutmore realistically
             }
          sprintf (DebugBuf, "ThrottleSettings() OnTheGroundWithEnginesIdling: fplayer->thrust = %f fplayer->recthrust = %f", fplayer->thrust, fplayer->recthrust);
          display (DebugBuf, LOG_MOST);
          }
       }
    else
       {
       //@sprintf (DebugBuf, "ThrottleSettings(): No longer stopped on runway. fplayer->thrust = %f", fplayer->thrust);
       //@display (DebugBuf, LOG_MOST);
       OnTheGroundTimer = 0;
       }
    } //@ End "if (fplayer->FuelLevel > 0)"
else
    { //@ get here when we run out of fuel.
    if (!LandedAtSafeSpeed)
       { //@ Get here if the player's aircraft is still in flight but out of fuel
       fplayer->recthrust = (fplayer->maxthrust * 0.16 - 0.154696) * 2.5; //@ Out of fuel = just enough thrust to glide...
       }
    if (OnTheGround)
       { //@ Get here if player's aircraft is on the ground and out of fuel
       fplayer->recthrust = -0;
       }
    if (PlayerEngineType == 0)
        {
        sound->stop (SOUND_PLANE1);
        }
    else if (PlayerEngineType == 1)
        {
        sound->stop (SOUND_PLANE2);
        }
    }
if (PriorThrottleReference != ThrottleReference)
   {
   setPlaneVolume();
   }
} //@ End ThrottleSettings()

//
//   ZeroSpeedCorrection()
//
//@  This little subroutine prevents realspeed from going to zero,
//@  because that can trigger a divide by zero error:
//@
void ZeroSpeedCorrection()
{
// Prevent extremely low speed because it triggers graphical errors somehow.
if (fplayer->realspeed < 0.01)
   {
   fplayer->realspeed =0.0001;
   }
} //@ End ZeroSpeedCorrection()
