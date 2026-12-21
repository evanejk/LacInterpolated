/*
    LAC (Linux Air combat)
    Copyright 2015 by Robert J. Bosen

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
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307
    USA
*/

//
// NetworkApi.cpp
//
// Background:
//
// This network API facilitates communication and cooperative or
// adversarial flight across an IP LAN or across the worldwide
// Internet as follows:
//
// 1- Within the existing, open-source, free LAC flight simulator, we
// use UDP datagrams as the basis for an extremely simple, free,
// published, network API.
//
// 2- In the beginning as we tested this approach, we created a new
// mission, named "Head2Head00", in which the pilot flies a single P38
// against a single opponent, who will be simulated in a B17, and
// who will be hereinafter named the "Bandit".
//
// The Bandit plane will default to a bot pilot of minimal skill.
// The terrain for this mission is absolutely bare-bones in the
// beginning so that both players always see the same geographic
// features.
//
// 3- Every few frames within the Head2Head mission, LAC will
// create a single UDP datagram containing all relevant data about
// the current pilot, and the logic will send that datagram to some
// designated, outgoing UDP port on the local machine hosting
// LAC. (No response is required. Even without any response, the pilot
// can just continue to fly against the low-performing, weak, slow
// bandit aircraft emulated by LAC's bot logic.)
//
// 4- Every few frames within the Head2Head mission, LAC will
// check for a new incoming UDP datagram on a designated incoming port.
// If a datagram of the appropriate format is received, (indicating that
// it somehow originated in another, network-accessible, similar copy of
// LAC being flown by a different pilot), we will copy all of the
// associated data into this pilot's copy of the sim, where it will
// over-write corresponding data of the Bandit plane serving as the
// presumed opponent in the Head2Head mission.
//
// Accordingly, the location, orientation, momentum, flight surface
// settings, engine settings, etc. of the Bandit plane will then
// immediately jump to duplicate the current state of the opposing
// aircraft in the remote copy of LAC that sent the datagram to the
// pilot of this copy of LAC. Because the remote copy of LAC should do
// the same, the network-connected opponent will see the pilot of this
// copy of LAC as his "Bandit".
//
// However, until additional software tools are written to take advantage
// of this API, no new UDP datagrams will ever arrive to update the
// Bandit plane. All combat will be versus the simulated bandit emulated
// and limited by LAC's bot logic.
//
// OutgoingUdpSocketHandle
//
// This API should allow and support creation of pairs of external,
// proprietary, TCP-based network interface programs that connect the
// outgoing UDP socket of one copy of LAC to the incoming UDP socket of
// another copy of LAC and vice versa. With such software operating, each
// pilot should see his Bandit opponent instantly replaced by the other
// pilot's aircraft. Thereafter, as long as new UDP packets continue to
// arrive frequently as described above, the Bandit's movements will
// duplicate the actions of the remote pilot.
//
// Of course, it will always be necessary to have at least two copies of
// these TCP-based network interface programs running: one in each
// computer participating in the Head2Head session. In the beginning, we
// expect these to operate in "peer-to-peer" mode, with each end using
// identical programs configured to find one another by explicitly
// designating the associated endpoint addresses and ports.
//
// Later on we expect these TCP-based network interface programs to
// evolve into a client-server architecture, where the clients would
// operate in the same computers that host LAC and one or more servers
// reside on the Internet to assist clients in finding one another,
// after which pairs (or larger groups) of clients would act as
// bidirectional peers.
//
// Later versions will also include more sophisticated types of
// Head2Head missions allowing different types of aircraft on each end,
// etc.)
//
// Configuration of IP addresses and UDP ports will come from an
// expanded version of the existing configuration file named
// "LacConfig.txt", which is always located within the user's
// ".LAC" directory.
//

// Include the usual setup files for LAC:
#include "common.h"
#include "glland.h"
#include "NetworkApi.h"
#include "mission.h"


//
// Include the usual, well-known "header files" for general-purpose
// access to the "Berkeley Sockets network API" and command-line tools:
//
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>


// Define external references to variables defined elsewhere in LAC:
extern bool ChaffPacketFired;
extern bool FlareFired;
extern bool GunCameraActive;
extern bool GunCameraStartSegmentFlag;
extern bool GunCameraStopSegmentFlag;
extern bool InPacketContainsMumbleBroadcast;
extern bool InPacketContainsMumbleNarrowcast;
extern bool LandedAtSafeSpeed;
extern bool MissileFired;
extern bool MumbleBroadcastRequested; // Set in event_MumbleWhisper(), cleared in SendNetworkApiPacket
extern bool MumbleChannelExitRequested;
extern bool MumbleCurrentMissionChannelRequested;
extern bool MumbleCurrentMissionBlueSubChannelRequested;
extern bool MumbleCurrentMissionRedSubChannelRequested;
extern bool MumbleChannelMainRequested;
extern bool MumbleIsAccessible;
extern bool MumbleManagement;
extern bool MumbleTransmissionRequested; // Set in event_MumblePtt(), cleared in SendNetworkApiPacket()
extern bool NetPeerNotAssertingEngineThrust[10];
extern bool NetworkMissionIsActiveWithDataFlow;
extern bool NewSystemMessageNeedsScrolling;
extern bool Promoted;
extern bool UdpSetupCompleted;

extern bool MorseSquelches[10];

extern char CurrentMissionNumber;

extern char CommunityHandle[20];
extern char DebugBuf[];
extern char MorseCharacterOut[48];
extern char MorseRadioMessageBuffer [];
extern char NetworkPlayerMumbleChannel[];
extern char SystemMessageBufferA[];
extern char NetworkPassword[];
extern char RemoteDnsIpAddress[];
extern char ServerIpAddressAscii[]; // ASCII representation of our own IP Address
extern char ServerMessageBuffer[81];

extern char PlayerIdStrings[10][9];

extern float DamageToClaim;

extern unsigned char MissionObjectHqBlue;
extern unsigned char MissionObjectHqRed;
extern unsigned char MaxPlayersInCurrentMission;
extern unsigned char MissionChronoMilestone;
extern unsigned char MissionCommander;
extern unsigned char MissionHeadToHead00State;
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
extern unsigned char MissionOutPacketCount;
extern unsigned char MorseCharacterIn;
extern unsigned char MumbleChannelPresumed;
extern unsigned char MyNetworkId;
extern unsigned char NetworkApiVersion;
extern unsigned char NewestInPacketId;
extern unsigned char NewestMumblePacketId;
extern unsigned char PreviousMorseInCharacter;
extern unsigned char PreviousMorseSender;
extern unsigned char Realm;
extern unsigned char RepeatedMorseInCharCount;
extern unsigned char ServerIpByte1of4; //ServerIpAddress
extern unsigned char ServerIpByte2of4;
extern unsigned char ServerIpByte3of4;
extern unsigned char ServerIpByte4of4;
extern unsigned char ServerMessageRecipient;

extern int IffOnOff;
extern int MissionAircraftDamaged;
extern int MissionMumbleTimer[32];    // One timer for each of 32 Mumble VOIP indicator lights within the Telemetry Panel.
extern int MissionPacketTimer[32];    // One timer for each of 32 Packet indicator lights within the Telemetry Panel.
extern int MorsePanelHighlightTimer;  // Timer set when Morse characters are sent or received.
extern int NetworkMode; // Mode 0 = PeerToPeer. Mode 1 = ClientServer.
extern int NetworkReceiveTimer;
extern int NetworkTransmitTimer;
extern int PlayerAircraftType;
extern int ServerMessageTimer;

extern unsigned int MyInPortNumber;
extern unsigned int PeerInPortNumber;

extern Uint16 OutGoingPacketSignature;

extern long MilestoneCorrectionTimer;
extern long int MorsePanelActiveTimer;


extern float FratricideShameFactor;
extern float ThrustReadiness;

extern void SwitchMumbleToSecretChannel(unsigned char);
extern void CleanPlayerIdStrings();
extern void event_CommsMacro10();
extern void event_CommsMacro17();
extern void event_CommsMacro18();
extern void event_ToggleMumbleManagement();
extern void VocalizeMorseCharacter(unsigned char);

/* Function Prototypes: */
void AdjustHeightAboveRunwayIfLanded();
int  AuthenticateInPacket();
void ConvertStringToUpperCase(char *Pointer);
int  DiscardAnyInPacketsInQueue();
bool MissionNetworkBattle01RetrieveFirstDamageDescription();
void SendAdmin012Packet();
void SendAdmin013Packet();
void SignOutPacket();
void ShiftServerIpAddressAsciiLeft(char);
void UpdateOnlineScoreLogFileWithDefeats();
void UpdateOnlineScoreLogFileWithVictories();



//
//
// Global Variables related to our Network API (note that
// many of these make use of a new struct of type "LacUdpApiPacket"
// that is defined in NetworkApi.h and that others use "well-known"
// structures that are referenced by the #include files at the
// top of this file.)
//
//
char ServerIpAddressDottedDecimal[16]; // A new character array to contain the server's numeric IP address after DNS lookup
int ClientSocketHandle; // Used to reference a UDP socket for both sending and receiving when in ClientServer network mode
int RemoteSenderSocketHandle; // Used to reference a UDP socket for incoming datagrams from Remote Senders in PeerToPeer mode.
int OutSocketHandle; // Used to reference a UDP socket for outgoing datagrams in PeerToPeer mode.
unsigned long int AdminOutPacketCount = 0;
struct hostent *hostlist;         // pointer to new structure pf well-known type "hostent" to be named "*hostlist".
struct sockaddr_in ClientDestinationAddress; // A new struct of well-known type "soccaddr_in", addressing the remote server's IP and listening port. Used in Client/Server mode only.
struct sockaddr_in ClientSourceAddress; // A new struct of well-known type "sockaddr_in", addressing our own local IP and our listening port. Used in Client/Server mode only.
struct sockaddr_in RemoteSenderSocketAddress; // A new struct of well-known type "sockaddr_in", to be named "RemoteSenderSocketAddress", used in our PeerToPeer listening logic only.
struct sockaddr_in OutSocketAddress; // A new struct of well-known type "sockaddr_in", to be named "OutSocketAddress", addressing our PeerToPeer sending logic only.
socklen_t ClientDestinationAddressLength = sizeof (ClientDestinationAddress);
socklen_t ClientSourceAddressLength = sizeof (ClientSourceAddress);
socklen_t RemoteSenderSocketAddressLength = sizeof (RemoteSenderSocketAddress);
socklen_t OutSocketAddressLength = sizeof(OutSocketAddress); // A new structure of well-known type "socklen_t" to contain the length of "OutSocketAddress".
LacUdpApiPacket OutPacket;        // A new structure of type "LacUdpApiPacket" to be named "OutPacket"
LacUdpApiPacket InPacket;         // A new structure of type "LacUdpApiPacket" to be named "OutPacket"
Admin012Packet Admin012OutPacket; // A new structure of type "Admin012Packet" to be named "Admin012OutPacket"
Admin013Packet Admin013InPacket;  // A new structure of type "Admin013Packet" to be named "Admin013InPacket"
Admin013Packet Admin013OutPacket; // A new structure of type "Admin013Packet" to be named "Admin013OutPacket"
Admin014Packet Admin014InPacket;  // A new structure of type "Admin014Packet" to be named "Admin014InPacket"

LacUdpApiPacket PriorInPacket[10];    // To hold an extra copy of each InPacket for each network player as and when received.


 /* Low-Level Network Functions: */


 //
 // AdjustHeightAboveRunwayIfLanded()
 //
 // Determine whether the player has landed safely on a runway or on the ground.
 // If not, do nothing. Otherwise, make a small adjustment to OutPacket's
 // description of our height above the ground in an attempt to match the
 // corresponding small cosmetic height adjustment that peers will make as they
 // render my visual height. Without this little adjustment, peers visual
 // rendering of my height will show me nicely parked just a few feet above the
 // ground most of the time, until they receive each packet from me, but each of
 // ny packets would cause a brief visual "glitch" to an altitude a few feet
 // which would last only a few millisceconds, until the peer's graphic logic
 // higher,once again asserts its cosmetic adjustment. This cycle would repeat
 // each time each peer receives a UDP telemetry packet from me.
 //
 void AdjustHeightAboveRunwayIfLanded()
    {
    if (!LandedAtSafeSpeed)
       { // Get here most of the time, unless we have landed
       return; // No cosmetic adjustment of our height above ground is needed.
       }
    //
    // Get here if we are on the ground and slow enough to avoid collision damage
    //
    OutPacket.UdpObjYPosition -= (fplayer->zoom * 0.7);
    }


 //
 // AuthenticateInPacket()
 //
 // This function will use a home-grown crc to authenticate the contents
 // of InPacket and the global string variable "NetworkPassword[]".
 // Return 0 if the InPacket is authentic. Return -1 if
 // the InPacket cannot be authenticated.
 int AuthenticateInPacket()
   {
   display ((char *)"AuthenticateInPacket(): Function Entry.", LOG_NET);
   // Local Variables:
   unsigned int PayloadSize = sizeof(InPacket);              // How big is InPacket payload?
   unsigned int NetworkPasswordSize = 32;                    // How big is NetworkPassword?
   unsigned char CrcByte1of2 = 0;                            // Accumulate first half of the ultimate CRC
   unsigned char CrcByte2of2 = 0;                            // Accumulate second half of the ultimate CRC
   unsigned char InPacketBuffer[PayloadSize];                // Holds an extra copy of InPacket payload
   unsigned char InPacketPositionPointer=0;                  // Marks processing position within InPacketBuffer
   unsigned char PasswordPositionPointer = 0;                // Marks processing position within NetworkPassword
   Uint16 CalculatedHash = 0;
   memcpy (InPacketBuffer, &InPacket, PayloadSize );         // Copy InPacket payload into InPacketBuffer
   for (PasswordPositionPointer=0; PasswordPositionPointer<NetworkPasswordSize; PasswordPositionPointer++)
      { // Loop for every character in NetworkPassword
      CrcByte1of2 ^= NetworkPassword[PasswordPositionPointer];   // XOR with each byte of NetworkPassword
      }
   CrcByte2of2 = CrcByte1of2;                                    // Start same as CrcByte1of2
   // At this point we have an 8-bit hash of NetwordkPassword in CrcByte1of2 and also in CrcByte2of2
   for (InPacketPositionPointer = 0; InPacketPositionPointer < PayloadSize; InPacketPositionPointer++)
      { // Loop for every character in InPacket
      CrcByte1of2 ^= InPacketBuffer[InPacketPositionPointer]; // XOR each byte with its predecessor
      CrcByte2of2 = (CrcByte1of2 ^ InPacketPositionPointer);                  // Then XOR with position count
      }
   //
   // Now copy CrcByte1of2 and CrcByte2of2 into CalculatedHash:
   CalculatedHash  = (Uint16)CrcByte1of2 * 256;             // First Byte shifted left 8 bits
   CalculatedHash += (Uint16)CrcByte2of2;                   // Second Byte ORRed in unshifted
   if (CalculatedHash == InPacket.UdpObjHash)
      { // Get here if packet is authentic
      return(0);
      }
   else
      { // Get here if packet is NOT authentic
      display ((char *)"AuthenticateInPacket(): Authentication failed. Check NetworkPassword.", LOG_NET);
      display ((char *)"AuthenticateInPacket(): Authentication failed. Check NetworkPassword.", LOG_MOST);
      return (-1); // return -1 to signal unauthenticated
      }
   } // end AuthenticateInPacket()

//
// LoadServerIpAddress()
//
// Copy the Server IP address bytes as loaded from the configuration file
// "LacConfig.txt" into ServerIpAddress by way of gethostbyname() and
// hostlist, converting the ASCII value to an unsigned, 32-bit integer as
// appropriate:
//
void LoadServerIpAddress()
{
display ((char *)"LoadServerIpAddress(): Function Entry.", LOG_NET);
   if ( strcmp(RemoteDnsIpAddress, "void.void.void") == 0)
   { // Get here if not configured with a valid textual DNS name for remote peer
   display ((char *)"LoadServerIpAddress() did not find a configured DNS name in LacConfig.txt", LOG_NET);
   // Copy 3 printable integer characters and a decimal point into each 4-digit setment of "ServerIpAddressAscii[]
   sprintf (&ServerIpAddressAscii[0], "%03i", ServerIpByte1of4);  // First 3 characters of Server Address
   sprintf (&ServerIpAddressAscii[3], "."); // Decimal Point
   sprintf (&ServerIpAddressAscii[4], "%03i", ServerIpByte2of4);  // Second 3 chars of Server Address
   sprintf (&ServerIpAddressAscii[7], "."); // Decimal Point
   sprintf (&ServerIpAddressAscii[8], "%03i", ServerIpByte3of4);  //Third 3 chars of Server Address
   sprintf (&ServerIpAddressAscii[11], ".");// Decimal Point
   sprintf (&ServerIpAddressAscii[12], "%03i", ServerIpByte4of4); //Fourth 3 chars of Server Address
   ServerIpAddressAscii[15] = 0; // Null Terminate
   }
else
   { //Get here if RemoteDnsAddress is configured in what ought to be a printable Server IP Address.
   display ((char *)"LoadServerAddress() found text in LacConfig.txt that might be a valid DNS name.", LOG_NET);
   strcpy(ServerIpAddressAscii, RemoteDnsIpAddress);
   }

//
// I have learned from experience that it is now necessary to
// remove any leading zeroes from each of the four decimal
// numbers comprising the IPV4 address within "ServerIpAddressAscii"
// or well-known functions like "gethostbyname()" will become
// confused and might interpret the value as octal. Accordingly,
// we will scan "ServerIpAddressAscii[]" to eliminate any zeroes
// that follow dots before any non-zero characters:
//
unsigned char Index1 = 0; // This points into ServerIpAddressAscii
if (ServerIpAddressAscii[Index1]== '0')
   {// Get here if the very first character is a leading zero
   ShiftServerIpAddressAsciiLeft(--Index1);
   }
for (Index1=0; Index1 < 15; Index1++)
   {
   if (ServerIpAddressAscii[Index1] == '.')
      { // Get here if Index1 points at a dot
       if (ServerIpAddressAscii[(Index1 + 1)] == '0')
          {// Get here if we found a leading zero
          ShiftServerIpAddressAsciiLeft(Index1);
          }
       if (ServerIpAddressAscii[(Index1 + 1)] == '0')
          {// Get here if we found another leading zero
          ShiftServerIpAddressAsciiLeft(Index1);
          }
      }
   }
if (NetworkMode & 1)
   { // Client/Server mode
   sprintf (DebugBuf, "LoadServerIpAddress() (Client/Server mode): ServerIpAddressAscii = %s", ServerIpAddressAscii);
   }
else
   { // PeerToPeer mode
   sprintf (DebugBuf, "LoadServerIpAddress() (P2P mode): ServerIpAddressAscii = %s (peer client in this case.)", ServerIpAddressAscii);
   }
display ((char *)"LoadServerIpAddress(): Looking up Hostname:", LOG_MOST);
hostlist = gethostbyname (ServerIpAddressAscii);
if (hostlist == NULL)
   { // Get here if DNS Services cannot access gethostbyname()
   if (!(NetworkMode & 16))
         {
         popen ("espeak -p 70 \"LAC IS UNABLE TO RESOLVE THE HOST NAME. THIS MEANS YOU HAVE NO INTERNET ACCESS OR ELSE YOUR DNS SERVER IS TEMPORARILY DOWN. NONE OF LAC'S ONLINE MISSIONS WILL WORK.\"", "r");
         }
   display ((char *)"\n", LOG_MOST);
   display ((char *)"LoadServerIpAddress() UNABLE TO RESOLVE HOST NAME.", LOG_MOST);
   display ((char *)"THIS MEANS YOU HAVE NO INTERNET ACCESS, OR ELSE YOUR", LOG_MOST);
   display ((char *)"DNS SERVER IS TEMPORARILY DOWN. IF YOUR COMPUTER CANNOT", LOG_MOST);
   display ((char *)"GET INTERNET ACCESS, NONE OF LAC'S ONLINE MISSIONS", LOG_MOST);
   display ((char *)"WILL WORK AND LAC MAY EXIT IF YOU ATTEMPT TO START ANY", LOG_MOST);
   display ((char *)"OF THOSE ONLINE MISSIONS.", LOG_MOST);
   if ( strcmp(RemoteDnsIpAddress, "void.void.void") != 0)
      {
      // Get here if we are configured for DNS servername resolution but
      // cannot resolve the configured DNS name. This is a fatal error.
      display ((char *)"\n", LOG_MOST);
      display ((char *)"UNFORTUNATELY, LAC IS CONFIGURED TO USE DNS TO FIND THE", LOG_MOST);
      display ((char *)"LAC SERVER, BUT DNS SERVICES CANNOT BE ACCESSED. THIS MAY",LOG_MOST);
      display ((char *)"BE ONLY A TEMPORARY SITUATION, BUT FOR NOW THIS IS A FATAL", LOG_MOST);
      display ((char *)"ERROR. LAC IS TERMINATING.", LOG_MOST);
      exit(0);
      }
   }
else
   { // Get here if gethostbyname was happy
   display ((char *)"LoadServerIpAddress() resolved to valid hostlist.", LOG_NET);
   if (hostlist->h_addrtype != AF_INET)
      { // Get here if Host Address is not IPV4 compatible
      display ((char *)"Server IP Address is not properly formatted for IPV4.", LOG_NET);
      }
   //
   //  Now that gethostbyname is happy with the configured IP address of
   //  our remote LAC host, let's examine the numeric IP address value
   //  that it intends to access. We will use the well-known function
   //  "inet_ntop()" to convert the 32-bit value from the "hostlist"
   //  into a 15-character ASCII string in "ServerIpAddressDottedDecimal"
   //  as follows:
   inet_ntop (AF_INET, hostlist->h_addr_list[0], ServerIpAddressDottedDecimal, 15);
   if (NetworkMode & 1)
      { // Client/Server mode
      sprintf (DebugBuf, "LoadServerIpAddress() (Client/Server mode): Resolved ServerIP to: %s", ServerIpAddressDottedDecimal);
      }
   else
      { // PeerToPeer mode
      sprintf (DebugBuf, "LoadServerIpAddress() (P2P mode): Resolved ServerIP to: %s. (Really represents your P2P client.)", ServerIpAddressDottedDecimal);
      }
   display (DebugBuf, LOG_NET);
   }
} // End LoadServerIpAddress()

//
// ShiftServerIpAddressAsciiLeft()
//
// This little function was broken out from "LoadServerIpAddress()" just
// for the sake of clarity. It looks into the character array named
// "ServerIpAddressAscii[]" at the position indexed by the single
// input parameter, and then shifts all subsequent characters of
// that array left one position, over-writing the indexed charcter.
// This is part of the logic that cleans out leading zeroes from
// ServerIpAddressAscii[] so that gehhostbyname() won't become
// confused.
void ShiftServerIpAddressAsciiLeft(char Index1)
{
unsigned char NewIndex = Index1;
while (NewIndex++ < 15)
   {
   ServerIpAddressAscii[NewIndex] = ServerIpAddressAscii[NewIndex+1];
   }
}







//
// OpenClientUdpSocket
//
// Ask the operating system to open a random UDP socket for general-purpose
// use supporting incoming and outgoing client UDP datagrams. If there are no
// errors, return 0 and store the socket handle number in the "ClientSocketHandle"
// global variable. Otherwise, return 1: This function is used only in
// client/server mode.
//
short int OpenClientUdpSocket()
{
if (NetworkMode & 1)
   { // Get here if LAC is configured for Client/Server mode
   display ((char *)"OpenClientUdpSocket(): Function Entry. Client/Serer mode.", LOG_NET);
   }
else
   { // Get here if LAC is configured for PeerToPeer mode
   display ((char *)"OpenClientUdpSocket(): Function Entry. PeerToPeer mode. This function doesn't normally use PeerToPeer mode. Error?", LOG_NET);
   }
ClientSocketHandle = socket (PF_INET, SOCK_DGRAM, IPPROTO_IP);
if (ClientSocketHandle < 0)
   {
   display ((char *)"OpenClientUdpSocket() unable to open requested Datagram Socket", LOG_NET);
   return (1);
   }
   else
   {
   display ((char *)"OpenClientUdpSocket() Successfully opened requested Datagram Socket", LOG_NET);
   return (0);
   }
} // end OpenUdpSocketForSending()




//
// OpenUdpSocketForSending
//
// Create an unbound UDP socket to be used for sending datagrms to a peer.
// Store the socket descriptor in the global int variable named "OutSocketHandle".
// Return 0 on success, or 1 on failure.
//
short int OpenUdpSocketForSending()
{
if (NetworkMode & 1)
   { // Get here if LAC is configured for Client/Server mode
   display ((char *)"OpenUdpSocketForSending(): Function Entry. Client/Serer mode.", LOG_NET);
   }
else
   { // Get here if LAC is configured for PeerToPeer mode
   display ((char *)"OpenUdpSocketForSending(): Function Entry. PeerToPeer mode.", LOG_NET);
   }
OutSocketHandle = socket (AF_INET, SOCK_DGRAM, IPPROTO_IP);
if (OutSocketHandle < 0)
   {
   sprintf (DebugBuf, "NetworkApi.cpp OpenUdpSocketForSending() unable to open requested Datagram Socket. errno = %s", strerror(errno));
   display (DebugBuf, LOG_NET);
   return (1);
   }
   else
   {
   sprintf (DebugBuf, "OpenUdpSocketForSending() returned 0 indicating success. OutSocketHandle = %i", OutSocketHandle);
   display (DebugBuf, LOG_NET);
   return (0);
   }
} // end OpenUdpSocketForSending()


//
// OpenUdpSocketForReceiving
//
// Ask the operating system to create an unbound UDP socket for general-purpose
// use supporting incoming UDP datagrams. If there are no errors, return 0 and
// store the socket handle number in the "RemoteSenderSocketHandle" global variable.
// Otherwise, return 1:
short int OpenUdpSocketForReceiving()
{
if (NetworkMode & 1)
   { // Get here if LAC is configured for Client/Server mode
   display ((char *)"OpenUdpSocketForReceiving(): Function Entry. Client/Serer mode.", LOG_NET);
   }
else
   { // Get here if LAC is configured for PeerToPeer mode
   display ((char *)"OpenUdpSocketForReceiving(): Function Entry. PeerToPeer mode.", LOG_NET);
   }
if (UdpSetupCompleted)
   {
   display ((char *)"OpenUdpSocketForReceiving(): UpdSetupCompleted is already true. Nothing to do here. Returning", LOG_NET);
   return 0; // Success because we didn't need to do anything.
   }
RemoteSenderSocketHandle = socket (AF_INET, SOCK_DGRAM, IPPROTO_IP);
if (RemoteSenderSocketHandle < 0)
   {
    sprintf (DebugBuf, "OpenUdpSocketForReceiving() unable to open requested Datagram Socket. errno = %s", strerror(errno));
    display (DebugBuf, LOG_NET);
    return (1);
   }
   else
   {
   sprintf (DebugBuf, "OpenUdpSocketForReceiving() returned 0 indicating success. RemoteSenderSocketHandle = %i", RemoteSenderSocketHandle);
   display (DebugBuf, LOG_NET);
   return (0);
   }
} // end OpenUdpSocketForReceiving()

//
// ConfigureClientUdpSocket
//
// Configure structure "ClientSocketAddress" of type "sockaddr_in" for our use:
// This function is only used in Client/Server Network Mode. NOT USED IN
// PEER TO PEER MODE. It is invoked from all of our online, multiplayer missions
// including the HeadToHead mission when operating in Client/Server mode.
//
void ConfigureClientUdpSocket()
{
/* Local Variables: */
short unsigned int EphemeralClientPort; // We transmit and listen on this UDP port when in ClientServer mode
if (NetworkMode & 1)
   { // Get here if LAC is configured for Client/Server mode
   display ((char *)"ConfigureClientUdpSocket(): Function Entry. Client/Server mode. Configured for Client/Serer mode.", LOG_NET);
   }
else
   { // Get here if LAC is configured for PeerToPeer mode
   display ((char *)"ConfigureClientUdpSocket(): Function Entry. P2P mode. This is unusual for this function. Something wrong?", LOG_NET);
   }
int BindStatus = 1; // Initialize to 1 to see if it changes to 0 as expected

// Fill in ClientDestinationAddress to address our remote server according to the structure of sockaddr_in:
memset (&ClientDestinationAddress, 0, ClientDestinationAddressLength); // Clean ClientDestinationAddress before using it.
display ((char *)"ConfigureClientUdpSocket(): ClientDestinationAddress cleared.", LOG_NET);
ClientDestinationAddress.sin_family = AF_INET;
memcpy (&ClientDestinationAddress.sin_addr, hostlist->h_addr_list[0], hostlist->h_length); // Copy Server IP address from hostlist
display ((char *)"ConfigureClientUdpSocket(): ClientDestinationAddress.sin_addr configured from hostlist.", LOG_NET);
// Allocate a temporary buffer to store Dotted Decimal representation of ClientDestinationAddress.sin_addr
char DottedDecimalClientAddress[INET_ADDRSTRLEN]; // We'll store the dotted decimal representation of Client Address here
// Now build up a dotted decimal IP address string into "DottedDecimalClientAddress[]" buffer from ClientDestinationAddress.sin_addr
inet_ntop(AF_INET, &ClientDestinationAddress.sin_addr, DottedDecimalClientAddress, sizeof(DottedDecimalClientAddress));
// Log and display DottedDecimalClientAddress[] string on debug console
sprintf (DebugBuf, "ConfigureClientUdpSocket(): ClientDestinationAddress.sin_addr = %s. This should address a LAC Server.", DottedDecimalClientAddress);
display (DebugBuf, LOG_NET);
sprintf (DebugBuf, "ConfigureClientUdpSocket(): LacConfig.txt has configured PeerInPortNumber as %d.", PeerInPortNumber);
display (DebugBuf, LOG_NET);
ClientDestinationAddress.sin_port = htons(PeerInPortNumber); // get server's listening port number from config file.
display ((char *)"ConfigureClientUdpSocket(): ClientDestinationAddress.sin_port (Server's listening port) configured from LacConfig.txt's PeerInPortNumber.", LOG_NET);
sprintf (DebugBuf, "ClientDestinationAddress.sin_port = %d", ntohs(ClientDestinationAddress.sin_port));
display (DebugBuf, LOG_NET);
// Fill in ClientSourceAddress to use an ephemeral UDP port to communicate with any IP address, organizing data per sockaddr_in struct.
ClientSourceAddressLength = sizeof (ClientSourceAddress); // Make SURE ClientSourceAddressLength has not been corrupted.
memset (&ClientSourceAddress, 0, ClientSourceAddressLength); // Clean ClientSocketAddress before using it.
ClientSourceAddress.sin_family = AF_INET;
ClientSourceAddress.sin_addr.s_addr = htonl(INADDR_ANY); // Send/Accept packets to/from any IP4 address
ClientSourceAddress.sin_port = 0; // Tell Linux we want ephemeral local UDP source port:
display ((char *)"ConfigureClientUdpSocket(): All set up. We will transmit to the server from an ephemeral UDP port number", LOG_NET);
//
// Now use the well-known "bind()" function to configure
// our UDP source socket as a listener on the desired UDP Port:
//
display ((char *)"ConfigureClientUdpSocket(): bind() function attempting to configure ClientSocketHandle to ClientSourceAddress.", LOG_NET);
BindStatus = bind  (
                   ClientSocketHandle,
                   (struct sockaddr *)&ClientSourceAddress,
                   sizeof(ClientSourceAddress)
                   );
if (BindStatus <0)
   { // Get here if bind() failed
   sprintf (DebugBuf, "ConfigureClientUdpSocket() cannot bind to an ephemeral UDP port. errno = %s", strerror(errno));
   display (DebugBuf, LOG_NET);
   }
   else
   { // Get here if bind() succeeded
   sprintf (DebugBuf, "ConfigureClientUdpSocket(): bind() succeeded for ClientSourceAddress. BindStatus = %i", BindStatus);
   display (DebugBuf, LOG_NET);
   // Now query LINUX for the Ephemeral UDP port number to be used. Display it for diagnostic use:
   if((getsockname(ClientSocketHandle, (struct sockaddr *)&ClientSourceAddress, &ClientSourceAddressLength))!=-1)
      { // Get here if getsockname() succeeded.
      EphemeralClientPort = ntohs(ClientSourceAddress.sin_port);
      display ((char *)"ConfigureClientUdpSocket() ClientServer mode getsockname() succeeded for ClientSourceAddress.", LOG_NET);
      sprintf (DebugBuf, "ConfigureClientUdpSocket(): EphemeralClientPort = %d.", EphemeralClientPort);
      display (DebugBuf, LOG_NET);
      }
   else
      { // Get here if getsockname() failed.
      display ((char *)"ConfigureClientUdpSocket() ClientServer mode getsockname() failed for ClientSourceAddress.", LOG_NET);
      return;
      }
   }
//
// This completes all reqired logic for "ConfigureClientUdpSocket()".
// Display a run-time diagnostic summary and return....
//
if((NetworkMode & 1) == 1)
   { // ClientServer NetworkMode.
   display ((char *)"ConfigureClientUdpSocket() ClientServer mode transmitting socket is using ephemeral UDP port.", LOG_NET);
   display ((char *)"Client/Server EphemeralClientPort = ", LOG_NET);
   sprintf (DebugBuf, "%d", EphemeralClientPort);
   display (DebugBuf, LOG_NET);
   }
else
   { // PeerToPeer NetworkMode
   display ((char *)"ConfigureClientUdpSocket() PeerToPeer mode transmitting socket is using ephemeral UDP port.", LOG_NET);
   display ((char *)"PeerToPeer EphemeralClientPort = ", LOG_NET);
   sprintf (DebugBuf, "%d", EphemeralClientPort);
   display (DebugBuf, LOG_NET);
   }
} // End ConfigureClientUdpSocket()


//
// ConfigureIncomingUdpSocket (PeerToPeer mode only)
//
// Initialize and bind the socket used for receiving UDP packets in
// PeerToPeer mode.
//
// Configure a new structure of type "sockaddr_in" for our use. It will
// be named "RemoteSenderSocketAddress".
//
// Bind "RemoteSenderSocketHandle" to the global unsigned int variable "MyInPortNumber".
//
// This function is invoked for the HeadToHead mission, and is used only in
// PeerToPeer Network mode. NOT USED IN CLIENT/SERVER MODE. Uses
// "RemoteSenderSocketAddress" for incoming  PeerToPeer UDP.
//
void ConfigureIncomingUdpSocket()
{
if (NetworkMode & 1)
   { // Get here if LAC is configured for Client/Server mode
   display ((char *)"ConfigureIncomingUdpSocket(): Function Entry. Client/Serer mode is active. This is unusual. Error?", LOG_NET);
   }
else
   { // Get here if LAC is configured for PeerToPeer mode
   display ((char *)"ConfigureIncomingUdpSocket(): Function Entry. PeerToPeer mode.", LOG_NET);
   }
if (UdpSetupCompleted)
   {
   display ((char *)"ConfigureIncomingUdpSocket(): Already configured. Nothing to do here. Returning....", LOG_NET);
   return; // Success because we didn't need to do anything.
   }
//  Local Variables:
//
//  We will be needing two structures of type sockaddr_in. We have
//  already allocated space for the second of these, named
//  "RemoteSenderSocketAddress". Begin by filling in RemoteSenderSocketAddress according
//  to the structure of sockaddr_in:
int BindStatus = 1; // Initialize to 1 to see if it changes to 0 as expected
RemoteSenderSocketAddressLength = sizeof (RemoteSenderSocketAddress); // Make SURE Length has not been corrumpted.
memset (&RemoteSenderSocketAddress, 0, RemoteSenderSocketAddressLength); // Clean it before using it.e
display ((char *) "ConfigureIncomingUdpSocket(): cleared RemoteSenderSocketAddress.", LOG_NET);
RemoteSenderSocketAddress.sin_family = AF_INET; // Configure for IPV4
RemoteSenderSocketAddress.sin_addr.s_addr = htonl(INADDR_ANY); // Accept packets from anywhere
display ((char *)"ConfigureIncomingUdpSocket(): Configured RemoteSenderSocketAddress.sin_addr.s_addr = htonl(INADDR_ANY)) so we can expect InPackets from ANY IP4 RemoteSender address.", LOG_MOST);
if ((NetworkMode & 1) == 0)
   { // PeerToPeer mode. Our static Incoming Port Number is configured from LacConfig.txt.
   display ((char *)"ConfigureIncomingUdpSocket() PeerToPeer mode. Configuring incoming UDP Port from MyInportNumber (LacConfig.txt). We will listen on this port.", LOG_NET);
   RemoteSenderSocketAddress.sin_port = htons(MyInPortNumber); // Copy listening port # into RemoteSenderSocketAddress
   sprintf (DebugBuf, "ConfigureIncomingUdpSocket(): PeerToPeer RemoteSenderSocketAddress.sin.port = %d.", ntohs(RemoteSenderSocketAddress.sin_port));
   display (DebugBuf, LOG_NET);
   }
else if ((NetworkMode & 1) == 1)
   { // ClientServer mode. Our Incoming Port Number is dynamic. No need to change it.
   display ((char *)"ConfigureIncomingUdpSocket() ClientServer mode. Using this function in Client/Server mode is unusual and probably wrong.", LOG_NET);
   }
if ((NetworkMode & 1) == 0)
   { // PeerToPeer mode. Bind a static listening port as if we were a server:
   //
   // Now use the well-known "bind()" function to configure ths UDP socket
   // "RemoteSenderSocketHandle" as a listener on the UDP Port previously
   //  designated by "MyInPortNumber" thru "RemoteSenderSocketAddress":
   //
   BindStatus = bind  (
                      RemoteSenderSocketHandle,
                      (struct sockaddr *)&RemoteSenderSocketAddress,
                      sizeof(RemoteSenderSocketAddress)
                      );
   if (BindStatus <0)
      { // Get here if bind() failed
       sprintf (DebugBuf, "ConfigureIncomingUdpSocket() cannot bind to requested UDP port. MyInportNumber = %i. eerrno = %s.", MyInPortNumber, strerror(errno));
       display (DebugBuf, LOG_NET);
      }
      else
      { // Get here if bind() succeeded
      sprintf (DebugBuf, "ConfigureIncomingUdpSocket() PeerToPeer mode bind() succeeded. BindStatus = %i", BindStatus);
      display (DebugBuf, LOG_NET);
      }
   } // end PeerToPeer logic
} // End ConfigureIncomingUdpSocket()


//
// ConfigureOutgoingUdpSocket
//
// Configure the destination address (OutSocketAddress) to which OutSocketHandle will send
// UDP packets in PeerToPeer mode.
//
// Configure structure "sa" of type "sockaddr_in" for our use:
//
void ConfigureOutgoingUdpSocket()
{
/* Local Variables: */
display ((char *)"ConfigureOutgoingUdpSocket(): Function Entry.", LOG_NET);
// We will be needing two structures of type sockaddr_in. For the first
// of these, we have already allocated space for one named
// "OutSocketAddress". Begin by filling in OutSocketAddress according to
// the structure of sockaddr_in:
if ((NetworkMode & 1) == 0)
   { // Get here if LAC is configured for PeerToPeer network mode
   display ((char *)"ConfigureOutgoingUdpSocket(): LAC is configured for Peer2Peer mode as expected for this function.",LOG_NET);
   memset (&OutSocketAddress, 0, sizeof (struct sockaddr_in)); // Clean before using.
   display ((char *)"ConfigureOutgoingUdpSocket() Using LacConfig.txt PeerInPortNumber for Destination port. This is the port on which the remote peer should be listening.", LOG_NET);
   OutSocketAddress.sin_port = htons(PeerInPortNumber); // Copy PeerInportNumber into OutSocketAddress
   sprintf (DebugBuf, "ConfigureOutgoingUdpSocket() PeerToPeer mode: OutSocketAddress.sin_port = PeerInportNumber = %d.", ntohs(OutSocketAddress.sin_port));
   display (DebugBuf, LOG_NET);
   OutSocketAddress.sin_family = AF_INET; // Configure for IPV4
   memcpy (&OutSocketAddress.sin_addr, hostlist->h_addr_list[0], hostlist->h_length); // Copy Server IP address from hostlist
   // Allocate a temporary buffer to store Dotted Decimal representation of OutSocketAddress.sin_addr
   char DottedDecimalOutSocketAddress[INET_ADDRSTRLEN]; // We'll store the dotted decimal representation of OutSocketAddress here
   // Now build up a dotted decimal IP address string into "DottedDecimalOutSocketAddress[]" buffer from OutSocketAddress.sin_addr
   inet_ntop(AF_INET, &OutSocketAddress.sin_addr, DottedDecimalOutSocketAddress, sizeof(DottedDecimalOutSocketAddress));
   // Log and display DottedDecimalClientAddress[] string on debug console
   sprintf (DebugBuf, "ConfigureOutgoingUdpSocket(): OutSocketAddress.sin_addr (and port) = %s:%d. This should address a LAC client peer.", DottedDecimalOutSocketAddress,  ntohs(OutSocketAddress.sin_port));
   display (DebugBuf, LOG_NET);
   }
else
   { // Get here if LAC is configured for Client/Server mode. Something is wrong here....
   display ((char *)"ConfigureOutgoingUdpSocket(): Error. This function should not be used in Client/Server mode.",LOG_NET);
   }
} // End ConfigureOutgoingUdpSocket()

//
// ConvertStringToUpperCase()
//
// This little function expects a pointer to a string variable,
// and it converts any lower-case text in that string to
// upper case.
//
void ConvertStringToUpperCase(char *Pointer)
{
while (*Pointer != '\0')
   { // Pointer points at a printable character in the string
   *Pointer = toupper((unsigned char)*Pointer);
   ++Pointer;
   }
}

//
// DiscardAnyInPacketsInQueue()
//
// Like GetNetworkApiPacket, this function checks for arrival of a new,
// incoming UDP packet. If none is available, it displays an
// appropriate status message and then returns -1. If a packet IS available,
// it issimply discarded. It receives from either of two different Berkeley
// sockets, depending on NetworkMode (Client/Server or PeerToPeer).
//
// This function is invoked several times from "GetNetworkApiPacket()", regardless
// of NetworkMode. Accordingly, it is invoked in both Client/Server and PeerToPeer
// network modes. It is also invoked once from the "HeadToHead" processTimer
// function, and also from each of the other online, Multi-Player missions,
// regardless of NetworkMode (Client/Server or PeerToPeer).
//
int DiscardAnyInPacketsInQueue()
{
   display ((char *)"DiscardAnyInPacketsInQueue(): Function Entry.", LOG_NET);
   char ReceiveBuffer [sizeof(InPacket)]; // Temporoary storage for incoming packet
   int RecFromStatus = 0;
   bool PacketIsAvailable = true; // Assume at least one packet is available
   RemoteSenderSocketAddressLength = sizeof (RemoteSenderSocketAddress); // Make SURE Length has not been corrumpted.
   ClientSourceAddressLength = sizeof (ClientSourceAddress); // Make SURE Length has not been corrupted.
   while (PacketIsAvailable)
      { // Loop here until no InPacket is available
      if ((NetworkMode & 1) == 0)
         { // Peer to peer mode. Receive from "RemoteSenderSocketAddress".
         RecFromStatus = recvfrom (
                               RemoteSenderSocketHandle,
                               ReceiveBuffer,
                               sizeof(ReceiveBuffer),
                               MSG_DONTWAIT, // specify non-blocking mode
                               (struct sockaddr *)&RemoteSenderSocketAddress,
                               &RemoteSenderSocketAddressLength
                               );
         }
      else if ((NetworkMode & 1) == 1)
         { // Client/Server mode. Receive from "ClientSourceAddress".
         RecFromStatus = recvfrom (
                               RemoteSenderSocketHandle,
                               ReceiveBuffer,
                               sizeof(ReceiveBuffer),
                               MSG_DONTWAIT, // specify non-blocking mode
                               (struct sockaddr *)&ClientSourceAddress,
                               &ClientSourceAddressLength
                               );
         }
      if (RecFromStatus == -1)
         { // Get here if no Packet was received. Find out why...
         PacketIsAvailable = false;
         display ((char *)"DiscardAnyInPacketsInQueue(): No packet received because:", LOG_NET);
         sprintf (DebugBuf, "%s", strerror(errno));
         display (DebugBuf, LOG_NET);
         return -1; // We've finished discarding InPackets
         }
      else
         { // Get here if a Packet WAS received. Don't copy its data. Discard it!
         PacketIsAvailable=true;
         display ((char *)"DiscardAnyInPacketsInQueue(). Packet discarded.", LOG_NET);
         return 0;
         }
      }
return -1;
} // end DiscardAnyInPacketsInQueue()




//
// GetNetworkApiPacket()
//
// This function checks for arrival of a new, incoming UDP packet. If none
// is available, it displays an appropriate status message and then
// returns -1. If a packet IS available, it returns the number of bytes
// received in the payload of the packet, and then it copies those bytes
// into "InPacket" for global access:
//
// This function receives InPackets through either of 2 sockets according
// to the configured value of NetworkMode. In PeerToPeer mode it receives
// through "RemoteSenderSocketAddress" and "RemoteSenderSocketHandle. In Client/Server mode
// it receives through "ClientSourceAddress" and "ClientSockHandle".
//
int GetNetworkApiPacket()
{
/* Local Variables: */
short unsigned int EphemeralPort; // We transmit and listen on this UDP port when in ClientServer mode
display ((char *)"GetNetworkApiPacket(): Function Entry.", LOG_NET);
char ReceiveBuffer [1024]; // Temporary storage for incoming packet
int RecFromStatus = 0;
RemoteSenderSocketAddressLength = sizeof (RemoteSenderSocketAddress); // PeerToPeer mode. Make SURE Length has not been corrumpted.
ClientSourceAddressLength = sizeof (ClientSourceAddress); // Client/Server mode. Make SURE Length has not been corrupted.
if ((NetworkMode & 1) == 0)
   { // Peer to Peer mode Receive from "RemoteSenderSocketAddress". Display extra diagnostic information:
   // Allocate temporary buffers to store InsocketAddress.sin_addr and RemoteSenderSocketAddress.sin_port:
   char DottedDecimalRemoteSenderSocketAddress[INET_ADDRSTRLEN]; // We'll store the dotted decimal representation of RemoteSenderSocketAddress.sin_addr here
   unsigned short ReceivePort = ntohs(RemoteSenderSocketAddress.sin_port); // Now store integer value of RemoteSenderSocketAddress.sin_port here.
   //
   // Now build up the dotted decimal IP address string into "DottedDecimalRemoteSenderSocketAddress[]" buffer from InSockAddress.sin_addr
   //
   inet_ntop(AF_INET, &RemoteSenderSocketAddress.sin_addr, DottedDecimalRemoteSenderSocketAddress, sizeof(DottedDecimalRemoteSenderSocketAddress));
   // Log and display DottedDecimalRemoteSenderSocketAddress[] string  and ReceivePort number (separated by a colon) on debug console
   display ((char *)"GetNetworkApiPacket(): Before receiving the InPacket, the expected value of RemoteSenderSocketAddress.sin_addr was:", LOG_NET);
   sprintf (DebugBuf, "GetNetworkApiPacket(): %s:%u.", DottedDecimalRemoteSenderSocketAddress, ReceivePort);
   display (DebugBuf, LOG_NET);
   display ((char *)"GetNetworkApiPacket() PeerToPeer mode: Receiving thru RemoteSenderSocketHandle.", LOG_NET);
   //
   // OK. With all of that prep behind us, we're ready to receive a UDP InPacket:
   //
   RecFromStatus = recvfrom (
                            RemoteSenderSocketHandle,
                            ReceiveBuffer,
                            sizeof(ReceiveBuffer),
                            MSG_DONTWAIT, // specify non-blocking mode
                            (struct sockaddr *)&RemoteSenderSocketAddress,
                            &RemoteSenderSocketAddressLength
                            );
   }
else if ((NetworkMode & 1) == 1)
   { // Client/Server mode. Receive from "ClientSourceAddress".
   display ((char *)"GetNetworkApiPacket() ClientServer mode: Receiving thru ClientSocketHandle.", LOG_NET);
   RecFromStatus = recvfrom (
                            ClientSocketHandle,
                            ReceiveBuffer,
                            sizeof(ReceiveBuffer),
                            MSG_DONTWAIT, // specify non-blocking mode
                            (struct sockaddr *)&ClientSourceAddress,
                            &ClientSourceAddressLength
                            );
   }
if (RecFromStatus == -1)
   { // Get here if no Packet was received. Find out why...
   display ((char *)"No packet received because:", LOG_NET);
   sprintf (DebugBuf, "%s", strerror(errno));
   display (DebugBuf, LOG_NET);
   if ((NetworkMode & 1) == 0)
      { // Peer to peer mode
      if((getsockname(RemoteSenderSocketHandle, (struct sockaddr *)&RemoteSenderSocketAddress, &RemoteSenderSocketAddressLength))!=-1)
         { // Get here if getsockname() succeeded.
         EphemeralPort = ntohs(RemoteSenderSocketAddress.sin_port);
         sprintf (DebugBuf, "GetNetworkApiPacket(): P2P RemoteSenderSocketAddress.sin_port = EphemeralPort = %d", EphemeralPort);
         display (DebugBuf, LOG_NET);
         }
      else
         { // Get here if getsockname() failed.
         display ((char *)"GetNetworkApiPacket() getsockname() failed.", LOG_NET);
         }
      }
   else if ((NetworkMode & 1) == 1)
      { // Client/Server mode
      if((getsockname(ClientSocketHandle, (struct sockaddr *)&ClientSourceAddress, &ClientSourceAddressLength))!=-1)
         {
         EphemeralPort = ntohs(ClientSourceAddress.sin_port);
         sprintf (DebugBuf, "GetNetworkApiPacket(): Client/Server ClientSourceAddress.sin_port = EphemeralPort = %d", EphemeralPort);
         display (DebugBuf, LOG_NET);
         }
      else
         { // Get here if getsockname() failed.
         display ((char *)"GetNetworkApiPacket() getsockname() failed.", LOG_NET);
         }
      }
   return -1;
   }
// Get here if an InPacket was received.
display ((char *)"GetNetworkApiPacket(): an InPacket was received.", LOG_NET);
if ((NetworkMode & 1) == 0)
   { // PeerToPeer mode is configured.
   char* SenderIP = inet_ntoa(RemoteSenderSocketAddress.sin_addr);
   unsigned short SenderPort = ntohs(RemoteSenderSocketAddress.sin_port); // SenderPort now contains the port # actually used by remote sender.
   sprintf (DebugBuf, "GetNetworkApiPacket() PeerToPeer Mode: Received InPacket of %d bytes from %s:%u", RecFromStatus, SenderIP, SenderPort);
   display (DebugBuf, LOG_NET);
   display ((char *)"GetNetworkApiPacket() PeerToPeer Mode: Prior line numbers represent the remote end (transmitting) UDP peer or server.", LOG_NET);
   }
if (RecFromStatus <= (int)sizeof(InPacket))
   { // Get here if received data will only fit into our small "InPacket" buffer.
   memcpy (&InPacket, ReceiveBuffer, sizeof(InPacket) );
   }
else
   { // Get here if we received too much data to fit into our small "InPacket" buffer.
   memcpy (&Admin013InPacket, ReceiveBuffer, sizeof (Admin013InPacket)); // Copy into larger Admin013InPacket buffer
   memcpy (&InPacket, ReceiveBuffer, sizeof(InPacket)); // And only copy the first few bytes into InPacket buffer
   display ((char *)"GetNetworkApiPacket(): Packet too big for InPacket buffer.", LOG_NET);
   }
if (InPacket.UdpObjCommand == 0)
   { // Get here if this is a routine telemetry packet of the usual type
   // Telemetry packets must be authenticated.
   if (AuthenticateInPacket() == 0)
      { // Get here if a Packet WAS received and authenticated.
      display ((char *)"GetNetworkApiPacket() InPacket authenticated.", LOG_NET);
      if (InPacket.UdpObjPlayerNumber == MyNetworkId)
        { // Get here if we ever receive an InPacket claiming a MissionId that conflicts with my configured Network ID
        display ((char *)"GetNetworkApiPacket() detected a conflict with the value of MyNetworkId.", LOG_MOST);
        if (MissionOutPacketCount < 252)
           { // Get here if we are the likely newcomer to this mission and value of MyNetworkId
           display ((char *)"GetNetworkApiPacket() I think I am the newcomer in this situation.", LOG_MOST);
           MissionIdNegotiationCount++;
           NetworkTransmitTimer -= 1000; //Wait another full second before transmitting again.
           display ((char *)"GetNetworkApiPacket() NetworkTransmitTimer waiting an additional 1000 ms.", LOG_MOST);
           if (MissionIdNegotiationCount>32)
              { // Get here if 32 attempts cannot find an available value for MyNetworkID.
              MissionIdNegotiationCount = 33; // Establish a stable "ceiling" value.
              display ((char *)"GetNetworkApiPacket() failed to find an unused value for MyNetworkID for your team.", LOG_MOST);
              display ((char *)"This probably means that the mission is full. Try another mission or edit your", LOG_MOST);
              display ((char *)"LacConfig.txt file to change your MyNetworkId value to the other team.", LOG_MOST);
              sound->setVolume (SOUND_BEEP1, 126); // Alert user of error condition
              sound->play (SOUND_BEEP1, false);
              }
           else
              { // Get here if we have not exhausted our attempts to find an available value for MyNetworkId
              switch (MyNetworkId)
                 { // Choose a new value for MyNetworkId that preserves team affiliation:
                 case 1:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 1
                    MyNetworkId = 3;
                    break;
                    }
                 case 2:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 2
                    MyNetworkId = 4;
                    break;
                    }
                 case 3:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 3
                    MyNetworkId = 5;
                    break;
                    }
                 case 4:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 4
                    MyNetworkId = 6;
                    break;
                    }
                 case 5:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 5
                    MyNetworkId = 7;
                    break;
                    }
                 case 6:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 6
                    MyNetworkId = 8;
                    break;
                    }
                 case 7:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 7
                    MyNetworkId = 9;
                    break;
                    }
                 case 8:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 8
                    MyNetworkId = 10;
                    break;
                    }
                 case 9:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 9
                    MyNetworkId = 1;
                    break;
                    }
                 case 10:
                    { // Get here if we are a member of RedTeam and had a problem with MyNetworkId 10
                    MyNetworkId = 2;
                    break;
                    }
                 default:
                    { // Get here if the value of MynetworkId was misconfigured
                    MyNetworkId = 1; // Make it reasonable
                    }
                 }
              if (MyNetworkId > MaxPlayersInCurrentMission)
                 { // Get here if we've incremented MyNetworkId too far.
                 MyNetworkId = 1; // Reset it.
                 }
              MissionOutPacketCount = 0;
              display ((char *)"GetNetworkApiPacket() Reset MissionOutPacketCount.", LOG_MOST);
              display ((char *)"GetNetworkApiPacket() is trying to find an available value for MyNetworkID. Now trying", LOG_MOST);
              sprintf (DebugBuf, "%d", MyNetworkId);
              display (DebugBuf, LOG_MOST);
              }
           }
        if (MissionOutPacketCount >= 252)
           { // Get here only if we detect a MyNetworkId collision on the network long after we thought we had a stable claim on it.
           sprintf (
                   DebugBuf,
                   "GetNetworkApiPacket() MyNetworkId collision vs my established number. MyNetworkId=%d, InPacket.UdpObjPlayerNumber=%d. MissionOutPacketCount=%d",
                   MyNetworkId,
                   InPacket.UdpObjPlayerNumber,
                   MissionOutPacketCount
                   );
           display (DebugBuf, LOG_MOST);
           sound->setVolume (SOUND_BEEP1, 126); // Alert user of error condition
           sound->play (SOUND_BEEP1, false);
           sprintf (SystemMessageBufferA, "NEW PLAYER ID COLLISION VS MYNETWORKID.");
           NewSystemMessageNeedsScrolling = true;
           return 0; // Discard this InPacket.
           }
        } // end if (InPacket.UdpObjPlayerNumber == MyNetworkId)
     //
     // OK. InPacket has been received and authenticated and it does NOT conflict with our own MissionId.
     //
     NetworkMissionIsActiveWithDataFlow = true;
     //
     // Check the "UdpObjTerrainOrMorse" field to determine whether this InPacket contains a character of
     // incoming information from the "Morse Code" radio:
     //
     if (InPacket.UdpObjTerrainOrMorse > LANDSCAPE_ALPINE_SEA)
        { // Get here if this InPacket's "UdpObjTerrainOrMorse" field contains a character of incoming Morse data
        static bool ExpectingChronoMilestone = false;
        static bool ExpectingTeamPlayerNumber4Demote = false;
        static bool ExpectingTeamPlayerNumber4Promo = false;
        sprintf (DebugBuf, "GetNetworkApiPacket(): Received Morse character: %c", InPacket.UdpObjTerrainOrMorse);
        display (DebugBuf, LOG_MOST);
        if (!MorseSquelches[InPacket.UdpObjPlayerNumber -1])
           { // Get here if this packet's sender has not been Squelched
           MorseCharacterIn = InPacket.UdpObjTerrainOrMorse; // Store that incoming Morse character in a handy place
           VocalizeMorseCharacter(MorseCharacterIn);
           sprintf (DebugBuf, "GetNetworkApiPacket(): MorseCharacterIn = %c", MorseCharacterIn);
           display (DebugBuf, LOG_MOST);
           //
           // Determine if this is a new user that might need help responding to a Morse Radio message:
           //
           if (strncmp(CommunityHandle, "NEW", 3) == 0 )
              { // Get here if this looks like a brand new user.
              //
              display ((char *)"GetNetworkApiPacket(): New Player received incoming Morse Character.", LOG_MOST);
              if (MorsePanelActiveTimer <= 0)
                 {  // Get here unless the user has recently activated his Morse Code Radio
                 sprintf (SystemMessageBufferA, "USE CAPS LOCK TO TRANSMIT MORSE RADIO TEXT.");
                 NewSystemMessageNeedsScrolling = true;
                 }
              }
           MorsePanelHighlightTimer = 472;
           unsigned char ScrollPointer = 0;
           if (strlen(MorseRadioMessageBuffer) >= 19)
              { // Get here if our MorseRadioMessageBuffer is getting too long. Scroll it horizontally.
              // display ((char *)"TransmitCharacterViaMorseRadio scrolling 19 chars left.", LOG_MOST);
              for (ScrollPointer = 0; ScrollPointer < 19; ScrollPointer++)
                  {
                  // sprintf (DebugBuf, "ScrollPointer = %d", ScrollPointer);
                  // display (DebugBuf, LOG_MOST);
                  MorseRadioMessageBuffer[ScrollPointer] = MorseRadioMessageBuffer[ScrollPointer+1];
                  }
               }
           sprintf (DebugBuf, "%c", MorseCharacterIn);
           strncat (MorseRadioMessageBuffer, DebugBuf, 1);
           if (ExpectingChronoMilestone)
              { // Get here if a "ChronoMilestone" command is in process and we now expect a single digit to identify the milestone:
              ExpectingChronoMilestone = false; // Already had 8 "C" characters in a row. This character terminates expectation.
              int InputNumber = MorseCharacterIn - '0';
              sprintf (DebugBuf, "GetNetworkApiPacket(): While ExpectingChronoMilestone, InputNumber representing MorseCharacterIn digit = %d", InputNumber);
              display (DebugBuf, LOG_MOST);
              if (InputNumber > 9)
                 { // If we ever get here, Morse ChronoMilestone command is invalid.
                 display ((char *)"GetNetworkApiPacket() received invalid value for MissionChronoMilestone.", LOG_MOST);
                 }
              else
                 { // Get here after receiving 1 of 10 appropriate values for MissionChronoMilestone
                 RepeatedMorseInCharCount = 0; // We need not expect more Morse input for this command.
                 display ((char *)"GetNetworkApi(): Received valid MissionChronoMilestone command from somebody.", LOG_MOST);
                 if (InputNumber == 1)
                    { // Get here if a new MissionCommander needs to know the mission has advanced beyond "1".
                    //
                    // In this case, we do NOT accept MissionChronoMilestone #1. Instead, we activate a timer
                    // that will transmit our correct MissionChronoMilestone to everybody, via the
                    // Morse Code Radio, when it expires. The timed delay is different for each distinct
                    // player according to his/her "MyNetworkId" so that no two players start their
                    // transmissions simultaneously, thus minimizing interference. As soon as ONE player
                    // transmits the proper value, all other players (including the MissionCommander)
                    // will accept and use it, preventing them from further propogating errors or
                    // duplicating this step. (The timer is downcounted and checked for expiration in
                    // mission.cpp.)
                    //
                    MilestoneCorrectionTimer = (MyNetworkId * 60000); // Different delay for each distinct user
                    sprintf (
                            DebugBuf,
                            "GetNetworkApiPacket(): ChronoMilestone command 1 discarded. MilestoneCorrectionTimer set to %ld.",
                            MilestoneCorrectionTimer
                            );
                    display (DebugBuf, LOG_MOST);
                    }
                 else
                    { // Get here for any valid MissionChronoMilestone EXCEPT "1".
                    if ((InputNumber == 0) || (InputNumber > MissionChronoMilestone))
                       { // Get here when anybody commands us to advance to a higher MissionChronoMilestone.
                       MissionChronoMilestone = InputNumber; // Accept and store incoming MissionChronoMilestone.
                       if (InputNumber == 0)
                          { // "0" is a special case representing "10". It's always valid:
                          MissionChronoMilestone = 10;
                          }
                       // Now set MilestoneCorrectionTimer VERY high to de-activate and prevent it interfering
                       // with other milestone logic under normal circumstances:
                       MilestoneCorrectionTimer = 100000000;
                       sprintf (
                               DebugBuf,
                               "GetNetworkApiPacket() Accepted MissionChronoMilestone %d. MilestoneCorrectionTimer set to 10000000.",
                               MissionChronoMilestone
                               );
                       display (DebugBuf, LOG_MOST);
                       }
                    else
                       { // Get here when anybody urges a MissionChronoMilestone that does NOT advance us.
                       if (InPacket.UdpObjPlayerNumber == MissionCommander)
                          { // Get here if MissionChronoMilestone from MissionCommander would NOT advance us.
                          MissionChronoMilestone = InputNumber; // Accept and store incoming MissionChronoMilestone.
                          // Now set MilestoneCorrectionTimer VERY high to de-activate and prevent it interfering
                          // with other milestone logic under normal circumstances:
                          MilestoneCorrectionTimer = 100000000;
                          sprintf (
                                  DebugBuf,
                                  "GetNetworkApiPacket() accepted non-advancing ChronoMilestone %d. MilestoneCorrectionTimer set to 10000000.",
                                  MissionChronoMilestone
                                  );
                          display (DebugBuf, LOG_MOST);
                          }
                       else
                          { // Non-advancing ChronoMilestone command came in from NON-MissionCommander. Discard it.
                          // Just set MilestoneCorrectionTimer VERY high to de-activate and prevent it interfering
                          // with other milestone logic under normal circumstances:
                          MilestoneCorrectionTimer = 100000000;
                          sprintf (
                                  DebugBuf,
                                  "GetNetworkApiPacket() Discarded non-advancing ChronoMilestone %d from NON-MissionCommander. MilestoneCorrectionTimer set to 10000000.",
                                  MissionChronoMilestone
                                  );
                          display (DebugBuf, LOG_MOST);
                          } // End "Regressive ChronoMilestone command came in from NON-MissionCommander."
                       } // end logic processing incoming MissionChronoMilestone that does NOT advance us.
                    } // End "Get here for any valid MissionChronoMilestone EXCEPT 1."
                 } // End processing of 1 of 10 valid incoming MissionChronoMilestone commands.
              } // end ExpectingChronoMilestone code.

           if (ExpectingTeamPlayerNumber4Promo)
              { // Get here if a "Promote" command is in process and we now expect a single digit to identify promoted player
              ExpectingTeamPlayerNumber4Promo = false;
              int InputNumber = MorseCharacterIn - '0';
              sprintf (
                      DebugBuf,
                      "GetNetworkApiPacket(): While ExpectingTeamPlayerNumber4Promo, Got InputNumber = %d",
                      InputNumber
                      );
              display (DebugBuf, LOG_MOST);
              if (((unsigned char) InputNumber == MyNetworkId))
                 { // Get here if we have just been promoted by a member of our own team. This works for players 1 thru 9
                 display ((char *)"GetNetworkApiPacket(): Incoming Morse Message just promoted us!", LOG_MOST);
                 Promoted = true;
                 sprintf (SystemMessageBufferA, "YOU HAVE BEEN PROMOTED.");
                 NewSystemMessageNeedsScrolling = true;
                 RepeatedMorseInCharCount = 0; // We've completed enough of this command to reset RepeatedMorseInCharCount.
                 }
              if (((unsigned char) InputNumber == 0))
                 { // Get here if this Morse Character intends to promote Player #10. (Special case)
                 if (MyNetworkId == 10)
                    { // Get here if we have just been promoted as Player #10
                    display ((char *)"GetNetworkApiPacket(): Incoming Morse Message just promoted us!", LOG_MOST);
                    Promoted = true;
                    sprintf (SystemMessageBufferA, "YOU HAVE BEEN PROMOTED.");
                    NewSystemMessageNeedsScrolling = true;
                    RepeatedMorseInCharCount = 0; // We've completed enough of this command to reset RepeatedMorseInCharCount.
                    }
                 }
              } // end ExpectingTeamPlayerNumber4Promo code.

           if (ExpectingTeamPlayerNumber4Demote)
              { // Get here if a "Demote" command is in process and we now expect a single digit to identify promoted player
              ExpectingTeamPlayerNumber4Demote = false;
              int InputNumber = MorseCharacterIn - '0';
              sprintf (
                      DebugBuf,
                      "GetNetworkApiPacket(): While ExpectingTeamPlayerNumber4Promo, Got InputNumber = %d",
                      InputNumber
                      );
              display (DebugBuf, LOG_MOST);
              if (((unsigned char) InputNumber == MyNetworkId))
                 { // Get here if we have just been demoted by a member of our own team. This works for players 1 thru 9
                 display ((char *)"GetNetworkApiPacket(): Incoming Morse Message just demoted us!", LOG_MOST);
                 Promoted = false;
                 sprintf (SystemMessageBufferA, "YOU HAVE BEEN DEMOTED.");
                 NewSystemMessageNeedsScrolling = true;
                 RepeatedMorseInCharCount = 0; // We've completed enough of this command to reset RepeatedMorseInCharCount.
                 }
              if (((unsigned char) InputNumber == 0))
                 { // Get here if this Morse Character intends to demote Player #10. (Special case)
                 if (MyNetworkId == 10)
                    { // Get here if we have just been demoted as Player #10
                    display ((char *)"GetNetworkApiPacket(): Incoming Morse Message just demoted us!", LOG_MOST);
                    Promoted = false;
                    sprintf (SystemMessageBufferA, "YOU HAVE BEEN DEMOTED.");
                    NewSystemMessageNeedsScrolling = true;
                    RepeatedMorseInCharCount = 0; // We've completed enough of this command to reset RepeatedMorseInCharCount.
                    }
                 }
              } // end ExpectingTeamPlayerNumber4Demote code.

           if ((MorseCharacterIn == PreviousMorseInCharacter) && (PreviousMorseSender == InPacket.UdpObjPlayerNumber))
              { // Get here whenever a new incoming Morse character from the same sender duplicates the prior one.
              RepeatedMorseInCharCount++;
              sprintf (DebugBuf, "GetNetworkApiPacket() got a duplicated Morse InCharacter. RepeatedMorseInCharCount = %d.", RepeatedMorseInCharCount);
              display (DebugBuf, LOG_MOST);
              }
           else
              { // Get here when an incoming Morse character does NOT duplicate the prior one
              RepeatedMorseInCharCount = 0;
              }
           PreviousMorseSender = InPacket.UdpObjPlayerNumber; // Always ranges between 1 thru 10 when valid
           PreviousMorseInCharacter = MorseCharacterIn; // Preserve this character for comparison with tne next one.
           if (RepeatedMorseInCharCount >= 7)
              { // Get here if an incoming Morse sequence is formatted as a potential command
              display ((char *)"GetNetworkApiPacket(): Parsing an incoming Morse command sequence.", LOG_MOST);
              if (MorseCharacterIn == 'M')
                 { // Switch to MissionCast channel
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command M.", LOG_MOST);
                 event_CommsMacro18(); // Command Mumble to switch to current MissionCast Channel
                 RepeatedMorseInCharCount = 0;
                 if ((NetworkMode & 4))
                    { // Get here if user disabled LAC's management of Mumble channel changes.
                    //MumbleChannelPresumed = 94; // Signal cockpit Mumble Panel
                    sprintf (SystemMessageBufferA, "TEAM SWITCHING TO MISSIONCAST CHANNEL.");
                    NewSystemMessageNeedsScrolling = true;
                    sound->setVolume (SOUND_BEEP1, 60); // Medium-volume beep
                    sound->play (SOUND_BEEP1, false);
                    if (! (NetworkMode & 16))
                       { // Get here if Mumble vocalization is NOT disabled.
                       popen ("espeak -p 10 -a 33  -s 160 \"Team is switching to the MissionCast Channel.\"", "r");
                       }
                    }
                 }
              else if (MorseCharacterIn == 'P')
                 { // Promote a team player
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command P.", LOG_MOST);
                 ExpectingTeamPlayerNumber4Promo = true;
                 // Don't reset RepeatedMorseInCharCount yet because this command is not yet done....
                 }
              else if (MorseCharacterIn == 'D')
                 { // Demote a team player
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command D.", LOG_MOST);
                 ExpectingTeamPlayerNumber4Demote = true;
                 // Don't reset RepeatedMorseInCharCount yet because this command is not yet done....
                 }
              else if (MorseCharacterIn == 'A')
                 { // Activate Mumble Management Authority
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command A.", LOG_MOST);
                 if (!MumbleManagement)
                    { // Get here if MumbleManagement is OFF
                    event_ToggleMumbleManagement(); // Toggle MumbleManagement ON
                    }
                 RepeatedMorseInCharCount = 0;
                 // Alert pilot of this incoming request (even if Mumble Management is disabled).
                 sprintf (SystemMessageBufferA, "PLAYER %d REQUESTS ACTIVATION OF AUTO MUMBLE MANAGEMENT.", PreviousMorseSender);
                 NewSystemMessageNeedsScrolling = true;
                 }
              else if (MorseCharacterIn == 'R')
                 { // Switch to Root channel
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command R.", LOG_MOST);
                 event_CommsMacro10(); // Command Mumble to switch to Root Channel
                 RepeatedMorseInCharCount = 0;
                 if ((NetworkMode & 4))
                    { // Get here if user disabled LAC's management of Mumble channel changes.
                    //MumbleChannelPresumed = 10; // Signal cockpit Mumble Panel
                    sprintf (SystemMessageBufferA, "TEAM SWITCHING TO ROOT CHANNEL.");
                    NewSystemMessageNeedsScrolling = true;
                    sound->setVolume (SOUND_BEEP1, 60); // Medium-volume beep
                    sound->play (SOUND_BEEP1, false);
                    if (! (NetworkMode & 16))
                       { // Get here if Mumble vocalization is NOT disabled.
                       popen ("espeak -p 10 -a 33  -s 160 \"Team is switching to the Root Channel.\"", "r");
                       }
                    }
                 }
              else if (MorseCharacterIn == 'S')
                 { // Switch to random channel for Secrecy
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command S.", LOG_MOST);
                 if ((MyNetworkId & 1) == (PreviousMorseSender & 1))
                    { // Get here only if PreviousMorseSender was on our Team
                    SwitchMumbleToSecretChannel(InPacket.UdpObjPlayerNumber);
                    }
                 RepeatedMorseInCharCount = 0;
                 }
              else if (MorseCharacterIn == 'T')
                 { // Switch to TeamCast channel
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command T.", LOG_MOST);
                 event_CommsMacro17(); // Command Mumble to switch to current MissionCast Channel
                 RepeatedMorseInCharCount = 0;
                 if ((NetworkMode & 4))
                    { // Get here if user disabled LAC's management of Mumble channel changes.
                    //MumbleChannelPresumed = 95; // Signal cockpit Mumble Panel
                    sprintf (SystemMessageBufferA, "TEAM SWITCHING TO TEAMCAST CHANNEL.");
                    NewSystemMessageNeedsScrolling = true;
                    sound->setVolume (SOUND_BEEP1, 60); // Medium-volume beep
                    sound->play (SOUND_BEEP1, false);
                    if (! (NetworkMode & 16))
                       { // Get here if Mumble vocalization is NOT disabled.
                       popen ("espeak -p 10 -a 33  -s 160 \"Team is switching to the TeamCast Channel.\"", "r");
                       }
                    }
                 }
              }
           if (RepeatedMorseInCharCount >= 7)
              { // Get here if an incoming Morse character is formatted as a potential command from anybody
              display ((char *)"GetNetworkApiPacket(): Parsing an incoming Morse command sequence from anybody.", LOG_MOST);
              if (MorseCharacterIn == 'C')
                 { // Chrono command is almost complete.
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command C.", LOG_MOST);
                 ExpectingChronoMilestone = true; // Next character should be a digit.
                 // Don't reset RepeatedMorseInCharCount yet because this command is not yet done....
                 }
              else if (MorseCharacterIn == 'X')
                 { // Destruct command is almost complete.
                 display ((char *)"GetNetworkApiPacket() detected Morse In Command X.", LOG_MOST);
                 // Don't reset RepeatedMorseInCharCount yet because this command is not yet done....
                 // This X command could alert mission nodes that a mission component has exploded.
                 // In that case it would be followed by a single character to identify the
                 // object, which should subsequently be destroyed by each network client.
                 }
              }
           }
        }
      //
      // Handle Mumble status indicator. This extra bit of information is coded
      // into the three MSB (Most Significant Bits) of InPacket.UdpobjPlayerNumber.
      //
      // Begin by stripping off the MSBs, testing that bit in the process:
      //
      if (InPacket.UdpObjPlayerNumber & 224)
         { // Get here if any of the three Most Significant Bits have been set.
         unsigned char MumbleCommand = 0;
         MumbleCommand = InPacket.UdpObjPlayerNumber & 224;
         MumbleCommand /=32;
         // sprintf (DebugBuf, "GetNetworkApiPacket() detected Mumble data encoded within InPacket. Value= %d", MumbleCommand);
         // display (DebugBuf, LOG_MOST);
         InPacket.UdpObjPlayerNumber &= 31; // Shear off all three upper bits.
         NewestMumblePacketId = InPacket.UdpObjPlayerNumber;  // Help the cockpit Mission Router Panel illuminate the proper LED.
         switch (MumbleCommand)
            {
            case 1:
               { // Get here if InPacket signals remote player asked Mumble to switch to the root channel.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  {
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               sprintf (SystemMessageBufferA, "%s SWITCHED TO ROOT CHANNEL.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
               NewSystemMessageNeedsScrolling = true;
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               NetworkPlayerMumbleChannel[NewestMumblePacketId] = MUMBLEROOTCHANNEL;
               break;
               }
            case 2:
               { // Get here if InPacket signals incoming Mumble PTT Broadcast.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  { // Get here if remote player has only very recently begun holding down his Mumble PTT Broadcast key.
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               if (MumbleIsAccessible)
                  { // Get here if the user has installed mumble on this machine. Inform him of incoming Mumble Narrowcast
                  sprintf (SystemMessageBufferA, "MUMBLE BROADCAST COMMS FROM %s.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
                  NewSystemMessageNeedsScrolling = true;
                  }
               else
                  { // Get here if we cannot manage Mumble on this machine.
                  MumbleChannelPresumed = 93; // Signal Mumble panel that a voice broadcast has been missed.
                  }
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               InPacketContainsMumbleNarrowcast = false;
               InPacketContainsMumbleBroadcast = true;
               break;
               }
            case 3:
               { // Get here if InPacket signals remote player asked Mumble to switch to the current mission channel.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  {
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               sprintf (SystemMessageBufferA, "%s SWITCHED TO OUR MISSION CHANNEL.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
               NewSystemMessageNeedsScrolling = true;
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               NetworkPlayerMumbleChannel[NewestMumblePacketId] = MUMBLECURRENTMISSIONCHANNEL;
               break;
               }
            case 4:
               { // Get here if InPacket signals incoming Mumble PTT Narrowcast.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  { // Get here if remote player has only very recently begun holding down his MumblePtt Narrowcast key.
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               if (MumbleIsAccessible)
                  { // Get here if the user has installed mumble on this machine. Inform him of incoming Mumble Narrowcast
                  sprintf (SystemMessageBufferA, "MUMBLE NARROWCAST COMMS FROM %s.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
                  NewSystemMessageNeedsScrolling = true;
                  }
               else
                  {
                  // Get here if we cannot manage mumble on this machine.
                  // Inform the player that he has likely missed important voice comms and that
                  // he really ought to install mumble.
                  MumbleChannelPresumed = 92; // Signal Mumble panel that a voice narrowcast has been missed.
                  }
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               InPacketContainsMumbleNarrowcast = true;
               InPacketContainsMumbleBroadcast = false;
               break;
               }
            case 5:
               { // Get here if InPacket signals remote player asked Mumble to switch to Blue subchannel of our current mission.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  {
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               sprintf (SystemMessageBufferA, "%s SWITCHED TO BLUE TEAM SUBCHANNEL.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
               NewSystemMessageNeedsScrolling = true;
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               NetworkPlayerMumbleChannel[NewestMumblePacketId] = MUMBLECURRENTMISSIONBLUESUBCHANNEL;
               break;
               }
            case 6:
               { // Get here if InPacket signals remote player asked Mumble to switch to Red subchannel of our current mission.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  {
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               sprintf (SystemMessageBufferA, "%s SWITCHED TO RED TEAM SUBCHANNEL.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
               NewSystemMessageNeedsScrolling = true;
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               NetworkPlayerMumbleChannel[NewestMumblePacketId] = MUMBLECURRENTMISSIONREDSUBCHANNEL;
               break;
               }
            case 7:
               { // Get here if InPacket signals remote player switched to some other channel of no interest to the current mission.
               if (MissionMumbleTimer[NewestMumblePacketId] < 10)
                  {
                  sound->setVolume (SOUND_BEEP1, 20);
                  sound->play (SOUND_BEEP1, false);
                  }
               sprintf (SystemMessageBufferA, "%s SWITCHED OUT OF OUR MISSION CHANNELS.", PlayerIdStrings[(NewestMumblePacketId - 1)]);
               NewSystemMessageNeedsScrolling = true;
               MissionMumbleTimer[NewestMumblePacketId] = 1000; // Set a 1000 millisecond Mumble timer for this PlayerNumber.
               NetworkPlayerMumbleChannel[NewestMumblePacketId] = MUMBLENONMISSIONCHANNEL;
               break;
               }
            default:
               {
               break;
               }
            }
         }

      memcpy (&PriorInPacket[InPacket.UdpObjPlayerNumber], ReceiveBuffer, sizeof(InPacket));
      MissionPacketTimer[InPacket.UdpObjPlayerNumber] = 80; // preset the MissionPacketTimer for this player so it can be aged down by other logic. Was 80.
      //
      // Filter out any Administrative data that may have been inserted into
      // this InPacket by the transmitting entity:
      //
      if (InPacket.UdpObjSpeed < 0.0)
         { // Aircraft velocity should never be negative, since airplanes don't fly backwards.
         //
         // Get here only if this InPacket's sender inverted the value of UdpObjSpeed
         // in order to overload it with some administrative information of no
         // consequence to us, but which may be useful to some entity monitoring
         // the network or analyzing GunCamera films that might also contain this
         // packet. Since we are not concerned with any of that administrivia, we
         // can just invert that negative number to get back the real speed data:
         //
         InPacket.UdpObjSpeed *= -1.0;
         //
         // Now strip off any administrative info that might have been encoded into
         // the UdpObjFlightDetails field by the sender of this InPacket. (As a
         // result, we might miss out on a few tiny flight details, but they ought
         // to be restored upon arrival of the next InPacket.)
         //
         InPacket.UdpObjFlightDetails &= 127;
         }
      //
      // Check to see if this InPacket claims enough damage against us to
      // compel our destruction. In that case, make sure a description of the
      // event is logged in "OnlineScoreLogFile.LAC":
      //
      if (InPacket.UdpObjDamageAmount > fplayer->Durability && InPacket.UdpObjDamageId == MyNetworkId)
         {
         UpdateOnlineScoreLogFileWithDefeats();
         }
      if (InPacket.UdpObjThrust < 0.25)
         { // Get here if the aircraft sending this InPacket is not asserting any engine thrust
         // sprintf (DebugBuf, "GetNetworkApiPacket(): Aircraft %d thrust = 0.\n", InPacket.UdpObjPlayerNumber);
         // display (DebugBuf, LOG_MOST);
         NetPeerNotAssertingEngineThrust[InPacket.UdpObjPlayerNumber - 1] = true;
         }
      else
         {
         NetPeerNotAssertingEngineThrust[InPacket.UdpObjPlayerNumber - 1] = false;
         }
      DiscardAnyInPacketsInQueue(); // If we're falling behind the network queue, catch up now!
      //
      // OK. At this point, InPacket is absolutely current so that peer position can be
      // immediately updated. Furthermore, handy global variables contain the DeltaX,
      // DeltaY, and DeltaZ positions for external reference by smoothing logic.
      // We're done here....
      return RecFromStatus; // Return number of authenticated bytes received.
      } // end if (AuthenticateInPacket() == 0)
else
      { // Get here if a received InPacket could not be authenticated.
      display ((char *)"GetNetworkApiPacket() Packet NOT authenticated. Check NetworkPassword at both ends.", LOG_MOST);
      return (-1); // Indicate that NO valid InPacket has been received.
      }
   } // end if (InPacket.UdpObjCommand == 0)
else
   { // Get here if InPacket.UdpObjCommand indicates this is an administrative InPacket
   sprintf (DebugBuf, "Administrative InPacket Command %d received.\n", InPacket.UdpObjCommand);
   display (DebugBuf, LOG_NET);
   if (InPacket.UdpObjCommand == 12)
      { // Get here if this is a request for LAC administrative details.
      display ((char *)"GetNetworkApiPacket() Processing request for administrative details.", LOG_NET);
      Admin012OutPacket.NetworkApiVersion = NetworkApiVersion;
      Admin012OutPacket.UdpObjCommand = 12;
      Admin012OutPacket.UdpObjMissionOutPacketCount = MissionOutPacketCount;
      Admin012OutPacket.UdpObjMyNetworkId = MyNetworkId;
      Admin012OutPacket.UdpObjRealm = Realm;
      Admin012OutPacket.UdpObjCurrentMissionNumber = CurrentMissionNumber;
      sprintf (Admin012OutPacket.UdpObjLacVersion, VERSIONSTRING);
      //
      // Make doubly sure the following block of code cannot overflow the length of the UdpObjCommunityHandle field.
      // The length of the formatted CommunityHandle string will be tested and replaced if too long:
      //
      sprintf (DebugBuf, "%s", CommunityHandle);
      if (strlen(DebugBuf) < 16)
         { // Get here normally, since the CommunityHandle should be less than 16 characters in length.
         // Due to this length check, we can ignore compiler warnings about possibly writing more than 16 chars here.
         sprintf (Admin012OutPacket.UdpObjCommunityHandle, "%s", CommunityHandle);
         }
      else
         { // Get here if the CommunityHandle is misconfigured with a length exceeding 16 characters.
         sprintf (Admin012OutPacket.UdpObjCommunityHandle, "NAMETOOLONG");
         }
      SendAdmin012Packet();
      //
      // Now empty any InPackets in our network queue to prevent confusion of telemetry logic:
      //
      GetNetworkApiPacket();
      DiscardAnyInPacketsInQueue();
      }
   if (InPacket.UdpObjCommand == 13)
      { // Get here if this is a request for LAC administrative details.
      //
      // Local Variables:
      //
      display ((char *)"GetNetworkApiPacket() Processing Admin013InPacket.", LOG_NET);
      //
      // Now extract all 10 "CommmunityHandle" strings for all of the addressed
      // arena players from that Admin013InPacket and store them for future
      // display on the cockpit within our "PlayerIdStrings[]" array:
      //
      // (Although we TRANSMIT as many as 16 characters in that field to the LAC Server,
      // the LAC Server should someday be enhanced so as to never send us more than the first
      // 8 characters. However, even if a LAC Server DOES send more than 8 characters,
      // each of these ten blocks deliberately truncates them at 8 characters.
      // In all ten of the little code blocks below, we can safely ignore compiler warnings
      // about possibly truncated output, since we are DELIBERATELY limiting copy lengths
      // to avoid ever receiving more than the first 8 characters of CommunityHandles.)
      //
      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle01 = %s", Admin013InPacket.UdpObjCommunityHandle01);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[0], Admin013InPacket.UdpObjCommunityHandle01, (sizeof(PlayerIdStrings[0])-1));
      ConvertStringToUpperCase(PlayerIdStrings[0]);
      sprintf (DebugBuf, "PlayerIdStrings[0] = %s\n", PlayerIdStrings[0]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle02 = %s", Admin013InPacket.UdpObjCommunityHandle02);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[1], Admin013InPacket.UdpObjCommunityHandle02, (sizeof(PlayerIdStrings[1])-1));
      ConvertStringToUpperCase(PlayerIdStrings[1]);
      sprintf (DebugBuf, "PlayerIdStrings[1] = %s\n", PlayerIdStrings[1]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle03 = %s", Admin013InPacket.UdpObjCommunityHandle03);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[2], Admin013InPacket.UdpObjCommunityHandle03, (sizeof(PlayerIdStrings[2])-1));
      ConvertStringToUpperCase(PlayerIdStrings[2]);
      sprintf (DebugBuf, "PlayerIdStrings[2] = %s\n", PlayerIdStrings[2]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle04 = %s", Admin013InPacket.UdpObjCommunityHandle04);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[3], Admin013InPacket.UdpObjCommunityHandle04, (sizeof(PlayerIdStrings[3])-1));
      ConvertStringToUpperCase(PlayerIdStrings[3]);
      sprintf (DebugBuf, "PlayerIdStrings[3] = %s\n", PlayerIdStrings[3]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle05 = %s", Admin013InPacket.UdpObjCommunityHandle05);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[4], Admin013InPacket.UdpObjCommunityHandle05, (sizeof(PlayerIdStrings[4])-1));
      ConvertStringToUpperCase(PlayerIdStrings[4]);
      sprintf (DebugBuf, "PlayerIdStrings[4] = %s\n", PlayerIdStrings[4]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle06 = %s", Admin013InPacket.UdpObjCommunityHandle06);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[5], Admin013InPacket.UdpObjCommunityHandle06, (sizeof(PlayerIdStrings[5])-1));
      ConvertStringToUpperCase(PlayerIdStrings[5]);
      sprintf (DebugBuf, "PlayerIdStrings[5] = %s\n", PlayerIdStrings[5]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle07 = %s", Admin013InPacket.UdpObjCommunityHandle07);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[6], Admin013InPacket.UdpObjCommunityHandle07, (sizeof(PlayerIdStrings[6])-1));
      ConvertStringToUpperCase(PlayerIdStrings[6]);
      sprintf (DebugBuf, "PlayerIdStrings[6] = %s\n", PlayerIdStrings[6]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle08 = %s", Admin013InPacket.UdpObjCommunityHandle08);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[7], Admin013InPacket.UdpObjCommunityHandle08, (sizeof(PlayerIdStrings[7])-1));
      ConvertStringToUpperCase(PlayerIdStrings[7]);
      sprintf (DebugBuf, "PlayerIdStrings[7] = %s\n", PlayerIdStrings[7]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle09 = %s", Admin013InPacket.UdpObjCommunityHandle09);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[8], Admin013InPacket.UdpObjCommunityHandle09, (sizeof(PlayerIdStrings[8])-1));
      ConvertStringToUpperCase(PlayerIdStrings[8]);
      sprintf (DebugBuf, "PlayerIdStrings[8] = %s\n", PlayerIdStrings[8]);
      display (DebugBuf, LOG_NET);

      sprintf (DebugBuf, "Admin013InPacket.UdpObjCommunityHandle10 = %s", Admin013InPacket.UdpObjCommunityHandle10);
      display (DebugBuf, LOG_NET);
      strncpy (PlayerIdStrings[9], Admin013InPacket.UdpObjCommunityHandle10, (sizeof(PlayerIdStrings[9])-1));
      ConvertStringToUpperCase(PlayerIdStrings[9]);
      sprintf (DebugBuf, "PlayerIdStrings[9] = %s\n", PlayerIdStrings[9]);
      display (DebugBuf, LOG_NET);
      DiscardAnyInPacketsInQueue();
      CleanPlayerIdStrings(); // Erase every entry in PlayerIdStrings[] array that starts with "00"
      }
   if (InPacket.UdpObjCommand == 14)
      { // Get here if the LAC Server ever sends us an InPacket containing command "14".
      static unsigned int Admin14InPacketCount = 0;
      Admin14InPacketCount++;
      //
      // Copy the ReceiveBuffer into our "Admin014InPacket" for proper interpretation
      // of its content according to the definition of the Admin014Packet struct:
      //
      memcpy (&Admin014InPacket, ReceiveBuffer, sizeof (Admin014InPacket));
      //
      // Discard any invalid Admin014InPackets:
      //
      if (Admin014InPacket.UdpObjRealm == 0 && Admin014InPacket.UdpObjMissionId == 0 && Admin014InPacket.DestinationPlayerNumber == 0)
         { // Get here if we ever get a null Admin014InPacket
         return (0); // Discard it
         }
      //
      // Discard any Amin014InPackets not addressing our Realm unless they
      // address EVERYBODY as a "broadcast" (designated by DestinationPlayerNumber of 13).
      //
      if ((Admin014InPacket.UdpObjRealm != Realm) && (Admin014InPacket.DestinationPlayerNumber !=13))
         { // Get here if this InPacket does not address our Realm and is not addressed as a broadcast to "Everybody"
         return (0); // Discard it
         }
      // The payload of this InPacket will be displayed across the top of the player's display screen
      // by logic withiin cockpit.cpp. In support of that, we just copy the payload data into
      // the associated global "ServerMessageBuffer[]" array and "ServerMessageRecipient",
      // and reset the associated "ServerMessageTimer", if it is addressed appropriately
      // compared with our current realm and mission, as follows:
      ServerMessageTimer = 0;
      strncpy (ServerMessageBuffer, Admin014InPacket.MessageText, sizeof(ServerMessageBuffer));
      ServerMessageRecipient = Admin014InPacket.DestinationPlayerNumber;
      }
   }  // end "Get here if InPacket.UdpObjCommand indicates this is an administrative InPacket"
return (0);
} // end GetNetworkApiPacket()






//
// SendAdmin012Packet()
//
// This function sends an administrative UDP datagram of type
// 12, according to the format specified in the "Admin012OutPacket"
// struct, to the LAC Server.
//
// Appropriate run-time diagnostic messages are also displayed, indicating
// the number of bytes actually transmitted. Note that all of the fields
// within "Admin012OutPacket" must be set, including the appropriate hash
// value, by the invoking logic, prior to use of this function.
//
void SendAdmin012Packet()
{
display ((char *)"SendAdmin012Packet(): Function Entry.", LOG_NET);
int Admin012BytesSent = 0;
// Begin by defining some clear symbolic names for convenient variables
//  to be used in this function:
Admin012Packet* Admin012OutPacketPointer = &Admin012OutPacket;   // Pointer points at Admin012OutPacket
unsigned int Admin012OutPacketSize = sizeof (Admin012OutPacket); // Size of Admin012OutPacket
unsigned int SockAddrInSize = sizeof (struct sockaddr_in);       // Size of sockaddr_in struct
// Now transmit that Admin012OutPacket to the LAC Server, through the previously opened UDP socket:
Admin012BytesSent = sendto (
                           ClientSocketHandle,       // sendto arg 1 of 6 = sock descriptor
                           Admin012OutPacketPointer, // sendto arg 2 of 6 = packet payload
                           Admin012OutPacketSize,    // sendto arg 3 of 6 = payload length
                           0,                        // sendto arg 4 of 6 = well known flags
                           (struct sockaddr *)&ClientDestinationAddress, // sendto arg 5 of 6 = Destination IP address
                           SockAddrInSize                                // sendto arg 6 of 6 = Length of IP address
                           );
// Now figure out how many bytes were actually transmitted, if any:
if (Admin012BytesSent > 0)
   { // Get here if some data was actually sent out the UDP port
   AdminOutPacketCount++;
   sprintf (DebugBuf, "SendAdmin012Packet() AdminOutPacketCount = %d, Admin012BytesSent = %d", (int)AdminOutPacketCount, Admin012BytesSent);
   display (DebugBuf, LOG_NET);
   }
else
   {
   display ((char *)"SendAdmin012Packet() Couldn't send anything to server.", LOG_MOST);
   }
} // end SendAdmin012Packet()




//
// SendAdmin013Packet()
//
// This function sends an administrative UDP datagram of type
// 13, according to the format specified in the "Admin013Packet"
// struct, to the LAC Server.
//
// Appropriate run-time diagnostic messages are also displayed, indicating
// the number of bytes actually transmitted. Note that all of the fields
// within "Admin013OutPacket" must be set by the invoking logic, prior
// to use of this function.
//
void SendAdmin013Packet()
{
display ((char *)"SendAdmin013Packet(): Function Entry.", LOG_NET);
display ((char *)"SendAdmin013Packet(): Function Entry.", LOG_MOST); // DebugRJB210714f
int Admin013BytesSent = 0;
// Begin by defining some clear symbolic names for convenient variables
//  to be used in this function:
Admin013Packet* Admin013OutPacketPointer = &Admin013OutPacket;   // Pointer points at Admin013OutPacket
unsigned int Admin013OutPacketSize = sizeof (Admin013OutPacket); // Size of Admin013OutPacket
unsigned int SockAddrInSize = sizeof (struct sockaddr_in);       // Size of sockaddr_in struct
// Now transmit that Admin013OutPacket to the LAC Server, through the previously opened UDP socket:
Admin013BytesSent = sendto (
                           ClientSocketHandle,       // sendto arg 1 of 6 = sock descriptor
                           Admin013OutPacketPointer, // sendto arg 2 of 6 = packet payload
                           Admin013OutPacketSize,    // sendto arg 3 of 6 = payload length
                           0,                        // sendto arg 4 of 6 = well known flags
                           (struct sockaddr *)&ClientDestinationAddress, // sendto arg 5 of 6 = Destination IP address
                           SockAddrInSize                                // sendto arg 6 of 6 = Length of IP address
                           );
// Now figure out how many bytes were actually transmitted, if any:
if (Admin013BytesSent > 0)
   { // Get here if some data was actually sent out the UDP port
   AdminOutPacketCount++;
   sprintf (DebugBuf, "SendAdmin013Packet() AdminOutPacketCount = %d, Admin013BytesSent = %d", (int)AdminOutPacketCount, Admin013BytesSent);
   display (DebugBuf, LOG_NET);
   }
else
   {
   display ((char *)"SendAdmin013Packet() Couldn't send anything to server.", LOG_MOST);
   }
} // end SendAdmin012Packet()








//
// SendNetworkApiPacket()
//
// This function builds up a local copy of "OutPacket" from current
// flight data describing our aircraft and then sends a UDP datagram
// to the remote LAC peer. (I really ought to explicitly convert all
// of these to Network Byte Order.) Appropriate status messages are
// also displayed, indicating the number of bytes actually transmitted:
//
// This function sends OutPackets through either of two separate
// Berkeley sockets according to "NetworkMode" as follows:
//
// In Client/Server mode, it uses "ClientSocket".
// In PeerToPeer mode, it uses "OutSocket".
//
void SendNetworkApiPacket()
{
   if (NetworkMode & 1)
      { // Get here if LAC is configured for Client/Server networking
      display ((char *)"SendNetworkApiPacket(): Function entry. Will use Client/Server logic.", LOG_NET);
      }
   else
      { // Get here if LAC is configured for PeerToPeer networking
      display ((char *)"SendNetworkApiPacket(): Function entry. Will use PeerToPeer logic.", LOG_NET);
      }
   // Begin by defining some clear symbolic names for convenient variables
   //  to be used in this function:
   int BytesSent = 0;                                             // Number of bytes transmitted
   LacUdpApiPacket* OutPacketPointer = &OutPacket;                // Pointer points at OutPacket
   unsigned int OutPacketSize = sizeof (OutPacket);               // Size of OutPacket
   unsigned int SockAddrInSize = sizeof (struct sockaddr_in);     // Size of sockaddr_in struct
   // Now load up the fields of OutPacket with information about our aircraft:
   OutPacket.NetworkApiVersion =    NetworkApiVersion;
   OutPacket.UdpObjMissionId =      CurrentMissionNumber;           // Retrieve current mission number from global value set when mission began
   OutPacket.UdpObjCommand =        0;                              // Command 0 is a routine status update. This is the default.
   OutPacket.UdpObjRealm =          Realm;                          // Realm (Defaults to 0. Servers will eventually separate users into Realms.)
   //
   // Now examine each cell of the "MorseCharacterOut[]" array, one at a time, commencing at cell 0 and
   // continuing up to cell 15. If cell 0 contains a printable character, transmit it and then rotate the
   // remaining 15 cells left to repopulate cell 0 if any more characters are present in the buffer.
   //
   if (MorseCharacterOut[0])
      { // Get here if operator has activated Morse Radio and pressed a keystroke that should be transmitted. use this field for character.
      OutPacket.UdpObjTerrainOrMorse = MorseCharacterOut[0];
      VocalizeMorseCharacter(MorseCharacterOut[0]);
      MorsePanelHighlightTimer = 472;
      unsigned char ScrollPointer = 0;
      // sprintf (DebugBuf, "strlen(MorseRadioMessageBuffer = %d", strlen(MorseRadioMessageBuffer));
      // display (DebugBuf, LOG_MOST);
      if (strlen(MorseRadioMessageBuffer) >= 19)
         { // Get here if our MorseRadioMessageBuffer is getting too long. Scroll it horizontally.
         // display ((char *)"TransmitCharacterViaMorseRadio scrolling 19 chars left.", LOG_MOST);
         for (ScrollPointer = 0; ScrollPointer < 19; ScrollPointer++)
             {
             // sprintf (DebugBuf, "ScrollPointer = %d", ScrollPointer);
             // display (DebugBuf, LOG_MOST);
             MorseRadioMessageBuffer[ScrollPointer] = MorseRadioMessageBuffer[ScrollPointer+1];
             }
         }
      sprintf (DebugBuf, "%c", MorseCharacterOut[0]);
      strncat (MorseRadioMessageBuffer, DebugBuf, 1);
      MorseCharacterOut[0] = 0; // Signal completed transmission of this character.
      PreviousMorseSender = MyNetworkId;
      unsigned char ArrayIndex;
      for (ArrayIndex = 0; ArrayIndex <47; ArrayIndex++)
         { // Loop through cells of the MorseCharacterOut[] array
         //sprintf (DebugBuf, "SendNetworkApiPacket() Moving MorseCharacterOut[%d] into MorseCharacterOut[%d]", ArrayIndex+1, ArrayIndex);
         //display (DebugBuf, LOG_MOST);
         MorseCharacterOut[ArrayIndex] = MorseCharacterOut[(ArrayIndex+1)]; // Copy the next array member left one position
         }
      MorseCharacterOut[47] = 0; // Ensure that a blank character populates the empty end of the array.
      }
   else
      { // Get here if we are using this field to transmit terrain.
      OutPacket.UdpObjTerrainOrMorse = LANDSCAPE_ALPINE_SEA;        // Terrain number as defined in glland.h
      }
   OutPacket.UdpObjPlayerNumber =   MyNetworkId;                    // From LacConfig.txt file. Missions can over-ride this in InPackets.
   OutPacket.UdpObjDamageId =       0;                              // Identifies mission opponet on which I claim per UdpobjDamageAmount
   OutPacket.UdpObjFlightDetails =  0;                              // Default these flight details to zero.
   //
   // Now bit-code various flight status details into OutPacket.UdpObjFlightDetails:
   //
   if (GunCameraActive)
      { // Set Most Significant Bit:
      OutPacket.UdpObjFlightDetails =  OutPacket.UdpObjFlightDetails | 128;
      }
   else
      { // Clear Most Significant Bit:
      OutPacket.UdpObjFlightDetails =  OutPacket.UdpObjFlightDetails & 127;
      }
   // Set the two least significant bits as an approximation of our FlapsLevel:
   if (fplayer->FlapsLevel == 3 || fplayer->FlapsLevel == 4)
      { // Get here if flaps are extended all the way or almost all the way.
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 3; // Can't transmit more than 3....
      }
   else if (fplayer->FlapsLevel == 2)
      {
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 2;
      }
   else if (fplayer->FlapsLevel == 1)
      {
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 1;
      }
   // Set bit "4" if our SpeedBrake is on:
   if (fplayer->SpeedBrake)
      { // Get here if our SpeedBrakes are on
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 4;
      }
   // Set bit "8" if we have dropped a flare:
   if (FlareFired)
      { // Get here if we just fired a flare.
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 8;
      FlareFired = false;
      }
   // Set bit "16" if we have dropped a Chaff packet:
   if (ChaffPacketFired)
      { // Get here if we just fired a chaff packet.
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 16;
      ChaffPacketFired = false;
      }
   // Set bit "32" if we have fired a guided missile:
   if (MissileFired)
      { // Get here if we just fired a guided missile
      OutPacket.UdpObjFlightDetails = OutPacket.UdpObjFlightDetails | 32;
      MissileFired = false;
      }
   sprintf (DebugBuf, "SendNetworkApiPacket() OutPacket.UdpObjFlightDetails = %d", OutPacket.UdpObjFlightDetails);
   display (DebugBuf, LOG_NET);
   OutPacket.UdpObjVehicle =      (Uint16)PlayerAircraftType;     // Indicates the type of aircraft flown by UdpObj
   OutPacket.UdpObjXPosition =    fplayer->tl->x;                 // x position in xyz space within Terrain
   OutPacket.UdpObjYPosition =    fplayer->tl->y;                 // y position in xyz xpace within Terrain
   OutPacket.UdpObjZPosition =    fplayer->tl->z;                 // z position in xyz space within Terrain
   AdjustHeightAboveRunwayIfLanded();                             // Help peers render my appearance better when I'm on runway
   OutPacket.UdpObjGamma =        fplayer->gamma;                 // Climb/Descend angle of aircraft flown by UdpObj
   OutPacket.UdpObjPhi   =        fplayer->phi;                   // Compass heading of aircraft flown by UdpObj
   OutPacket.UdpObjTheta =        fplayer->theta;                 // Roll angle of aircraft flown by UdpObj
   OutPacket.UdpObjSpeed =        fplayer->realspeed;             // Velocity of aircraft flown by UdpObj
   OutPacket.UdpObjThrust =       fplayer->thrust;                // Throttle setting of aircraft flown by UdpObj
   OutPacket.UdpObjElevator =     fplayer->elevatoreffect;        // Elevator setting of aircraft flown by UdpObj
   OutPacket.UdpObjAileron =      fplayer->rolleffect;            // Aileron setting of aircraft flown by UdpObj
   OutPacket.UdpObjRudder =       fplayer->ruddereffect;          // Rudder setting of aircraft flown by UdpObj
   OutPacket.UdpObjDamageId =     MissionAircraftDamaged;
   OutPacket.UdpObjDamageAmount = DamageToClaim;                  // If we need to claim damage against any mission aircraft, direct this amount against "MissionAircraftDamaged".
   ThreeDObjects[MissionAircraftDamaged]->DamageInNetQueue = 0;   // Reset damage accumulator between packets.
   if (DamageToClaim > 0.0)
      { // Get here if this OutPacket will claim any damage against any other mission object
      sprintf (DebugBuf, "SendNetworkApiPacket() claiming damage of %f on object %d.", OutPacket.UdpObjDamageAmount, OutPacket.UdpObjDamageId);
      display (DebugBuf, LOG_MOST);
      }
   if (DamageToClaim >= 100000)
      { // Get here infrequently. This is a good time to transmit "ThrustReadiness" to the Server.
      OutPacket.UdpObjThrust = ThrustReadiness; // Inform Server of this aircraft's combat readiness summary to help it detect cheating attempts.
      }
   //
   // Update the logfiles with anything that might be of tactical interest to players
   // that damage airfields, etc.
   if (OutPacket.UdpObjDamageAmount > 1000.0)
      {
      UpdateOnlineScoreLogFileWithVictories();
      }
   if (OutPacket.UdpObjDamageId == MissionObjectHqBlue)
      { // Get here if we claim any damage against the BlueTeam HQ Airfield
      if (OutPacket.UdpObjDamageAmount > 0.0)
         {
         sprintf (DebugBuf, "SendNetworkApiPacket(): You damaged the BlueTeam HQ Airfield by %f kilojoules.", OutPacket.UdpObjDamageAmount);
         display (DebugBuf, LOG_MOST);
         }
      }
   if (OutPacket.UdpObjDamageId == MissionObjectHqRed)
      { // Get here if we claim any damage against the RedTeam HQ Airfield
      if (OutPacket.UdpObjDamageAmount > 0.0)
         {
         sprintf (DebugBuf, "SendNetworkApiPacket(): You damaged the RedTeam HQ Airfield by %f kilojoules.", OutPacket.UdpObjDamageAmount);
         display (DebugBuf, LOG_MOST);
         }
      }
   //
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "1"
   // among those three bits to signal all other network sentients when
   // indicating that he is changing to Mumble's "root" channel. When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleChannelMainRequested)
      {  // Get here if the operator has recently pressed "key_CommsMacro10".
      OutPacket.UdpObjPlayerNumber += 1*32;   // Set subfield value to 1.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleChannelMainRequested = 0;
      }
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "2"
   // among those three bits to signal all other network sentients when
   // this player has pressed the key that he has defined as "key_MumbleWhisper",
   // indicating that he is requesting Mumble "Whisper Broadcast". When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleBroadcastRequested)
      {  // Get here if the operator has recently pressed "key_MumblePtt".
      OutPacket.UdpObjPlayerNumber += 2*32;   // Set subfield value to 2.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleBroadcastRequested = 0;
      }
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "3"
   // among those three bits to signal all other network sentients when
   // indicating that he is changing to the current mission channel. When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleCurrentMissionChannelRequested)
      {  // Get here if the operator has recently pressed "key_CommsMacro01".
      OutPacket.UdpObjPlayerNumber += 3*32;   // Set subfield value to 3.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleCurrentMissionChannelRequested = 0;
      }
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "4"
   // among those three bits to signal all other network sentients when
   // this player has pressed the key that he has defined as "key_MumblePtt",
   // indicating that he is requesting Mumble voice transmission. When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleTransmissionRequested)
      {  // Get here if the operator has recently pressed "key_MumblePtt".
      OutPacket.UdpObjPlayerNumber += 4*32;   // Set subfield value to 4.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleTransmissionRequested = 0;
      }
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "5"
   // among those three bits to signal all other network sentients when
   // indicating that he is changing to the current mission's Blue subchannel. When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleCurrentMissionBlueSubChannelRequested)
      {  // Get here if the operator has recently pressed "key_CommsMacro02".
      OutPacket.UdpObjPlayerNumber += 5*32;   // Set subfield value to 5.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleCurrentMissionBlueSubChannelRequested = 0;
      }
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "6"
   // among those three bits to signal all other network sentients when
   // indicating that he is changing to the current mission's Red subchannel. When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleCurrentMissionRedSubChannelRequested)
      {  // Get here if the operator has recently pressed "key_CommsMacro02".
      OutPacket.UdpObjPlayerNumber += 6*32;   // Set subfield value to 6.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleCurrentMissionRedSubChannelRequested = 0;
      }
   //
   // Special logic for the overloaded UdpObjPlayerNumber field, which uses its
   // upper three bits to encode extra information. It uses a value of "7"
   // among those three bits to signal all other network sentients when
   // indicating that he is changing to a Mumble channel outside our interests. When an
   // InPacket is received with that value set in this field, GetNetworkApiPacket()
   // sets a related, global flag named "NewestMumblePacketId", which is
   // subsequently used within cockpit.cpp to illuminate a corresponding
   // indicator on the cockpit telemetry panel so that all sentients within
   // the mission are aware that a mumble transmission might be heard (if they
   // have installed the optional, external, well-known "mumble" voice app.
   //
   if (MumbleChannelExitRequested)
      {  // Get here if the operator has recently pressed "key_CommsMacro02".
      OutPacket.UdpObjPlayerNumber += 7*32;   // Set subfield value to 7.
      NewestMumblePacketId = MyNetworkId;    // To illuminate our Light in Telemetry panel
      MissionMumbleTimer[MyNetworkId] = 400; // Duration of illumination for our Light in Telemetry panel
      MumbleChannelExitRequested = 0;
      }

   //
   // Now, if this is the very first packet requesting GunCam services for a new GunCam segment,
   // we want to put a special signal into the OutPacket. That signal must be ignored by
   // LAC, but it must be detectable by GunCamera utilities so that the beginnings of new
   // segments can be found within GunCamera files. To create this special little signal, we
   // will invert the floating-point value of the OutPacket.UdpObjSpeed field. Since aircraft
   // speed should never be a negative number, future versions of LAC can safely ignore this
   // special signal by simply inverting any negative numbers they ever see there.
   //
   // GunCamera file processing applications will be able to identify the start of a
   // new GunCamera segment by searching for the combination of a negative floating-point
   // value in the UdpObjSpeed field combined with the "GunCamera Bit" in the
   // "UdpObjFlightDetails" field.
   if (GunCameraStartSegmentFlag)
      {
      display ((char *)"SendNetworkApiPacket() marking a GunCameraStartSegment.", LOG_MOST);
      sprintf (DebugBuf, "   Changing OutPacket.UdpObjSpeed from %f", OutPacket.UdpObjSpeed);
      display (DebugBuf, LOG_MOST);
      OutPacket.UdpObjSpeed *= -1.0;     // Invert Speed for this packet only, to mark start of GunCam segment
      sprintf (DebugBuf, "   to %f", OutPacket.UdpObjSpeed);
      display (DebugBuf, LOG_MOST);
      GunCameraStartSegmentFlag = false; // Ensure this is the only affected packet.
      OutPacket.UdpObjFlightDetails = 128; // Set MSB to indicate a GunCameraStart marker
      }


   if (GunCameraStopSegmentFlag)
      {
      // Get here if this OutPacket ended a GunCamera Segment for this user
      //
      // Now we will put another special signal into the OutPacket, which also must be ignored
      // by LAC: Once again, we will invert the floating-point value of the OutPacket's
      // "UdpObjSpeed" field. When this is combined with "0" in the "GunCamera Bit",
      // GunCamera file processing applications will be able to identify this packet as
      // the end of a GunCamera segment for this player:
      //
      display ((char *)"SendNetworkApiPacket() marking a GunCameraStopSegment.", LOG_MOST);
      sprintf (DebugBuf, "   Changing OutPacket.UdpObjSpeed from %f", OutPacket.UdpObjSpeed);
      display (DebugBuf, LOG_MOST);
      OutPacket.UdpObjSpeed *= -1;  // Invert Speed for this packet only, to mark start of GunCam segment
      sprintf (DebugBuf, "   to %f", OutPacket.UdpObjSpeed);
      display (DebugBuf, LOG_MOST);
      GunCameraStopSegmentFlag = false; // Ensure this is the only affected packet.
      OutPacket.UdpObjFlightDetails = 0; // Clear MSB to indicate a GunCameraStop marker
      }

   SignOutPacket();                                          // Calculate  signature and put into "OutGoingPacketSignature".
   OutPacket.UdpObjHash = OutGoingPacketSignature;           // This is the last data in the packet payload.
   // Now transmit that OutPacket through the previously opened UDP socket:
   if ((NetworkMode & 1) == 0)
      { // Get here when configured for PeerToPeer network mode, which uses separate Sockets for sending vs. Receiving.
      display ((char *)"SendNetworkApiPacket() PeerToPeer mode: Sending thru OutSocketHandle.", LOG_NET);
      BytesSent =sendto (
                        OutSocketHandle,                      // sendto arg 1 of 6 = sock descriptor
                        OutPacketPointer,                     // sendto arg 2 of 6 = packet payload
                        OutPacketSize,                        // sendto arg 3 of 6 = payload length
                        0,                                    // sendto arg 4 of 6 = well known flags
                        (struct sockaddr *)&OutSocketAddress, // sendto arg 5 of 6 = Destination IP address
                        SockAddrInSize                        // sendto arg 6 of 6 = Length of IP address
                        );
      }
   else if ((NetworkMode & 1) == 1)
      { // Get here when configured for ClientServer network mode, which uses just one socket for both sending and receiving.
      display ((char *)"SendNetworkApiPacket() ClientServer mode: Sending thru ClientSocketHandle.", LOG_NET);
      BytesSent =sendto (
                        ClientSocketHandle,                           // sendto arg 1 of 6 = sock descriptor
                        OutPacketPointer,                             // sendto arg 2 of 6 = packet payload
                        OutPacketSize,                                // sendto arg 3 of 6 = payload length
                        0,                                            // sendto arg 4 of 6 = well known flags
                        (struct sockaddr *)&ClientDestinationAddress, // sendto arg 5 of 6 = Destination IP address
                        SockAddrInSize                                // sendto arg 6 of 6 = Length of IP address
                        );
      }
   //
   // Now figure out how many bytes were actually transmitted, if any:
   if (BytesSent > 0)
      { // Get here if some data was actually sent out the UDP port
      sprintf (DebugBuf, "SendNetworkApiPacket(): Data transmitted. BytesSent = %i", BytesSent);
      display (DebugBuf, LOG_NET);
      UdpSetupCompleted = true;
      display ((char *)"SendNetworkApiPacket(): Setting UdpSetupCompleted true.", LOG_NET);
      if ((NetworkMode & 1) == 0)
         { // PeerToPeer mode. Display extra diagnostic report:
         // Allocate a temporary buffer to store Dotted Decimal representation of ClientDestinationAddress.sin_addr
         char DottedDecimalDestinationAddress[INET_ADDRSTRLEN]; // We'll store the dotted decimal representation of Destination Address here
         // Now build up a dotted decimal IP address string into "DottedDecimalDestinationAddress[]" buffer from OutSockAddress.sin_addr
         inet_ntop(AF_INET, &OutSocketAddress.sin_addr, DottedDecimalDestinationAddress, sizeof(DottedDecimalDestinationAddress));
         // Log and display DottedDecimalClientAddress[] string on debug console
         unsigned short SenderPort = ntohs(OutSocketAddress.sin_port);
         sprintf (DebugBuf, "SendNetworkApiPacket(): OutSocketAddress.sin_addr = %s:%u. This should address a LAC client peer.", DottedDecimalDestinationAddress, SenderPort);
         display (DebugBuf, LOG_NET);
         }
      MissionOutPacketCount++; // Higher values of MissionOutPacketCount imply ownership if the current MyNetworkId value within a mission.
      if (MissionOutPacketCount > 254)
         {
         MissionOutPacketCount = 254; // Establish a stable "ceiling" value;
         }
      if (OutPacket.UdpObjDamageAmount > 0.0 && OutPacket.UdpObjDamageAmount < 200000)
         { // Get here every time we successfully transmit a damage claim
         if (OutPacket.UdpObjDamageId < 11)
            {
            sprintf (SystemMessageBufferA, "YOU DAMAGED AIRCRAFT %d.", OutPacket.UdpObjDamageId);
            }
         else
            {
            sprintf (SystemMessageBufferA, "YOU DAMAGED FACILITY %d.", OutPacket.UdpObjDamageId);
            }
         if (MissionAircraftDamaged%2 == MyNetworkId%2)
            { // Get here if we damaged somebody or something on our own team.
            if (CurrentMissionNumber != MISSION_HEADTOHEAD00)
               { // This is fratricide in all missions except H2H.
               FratricideShameFactor += DamageToClaim; // Accumulate a new level of shame for fratricide.
               sprintf (SystemMessageBufferA, "YOU INFLICTED FRIENDLY FIRE!");
               sound->play (SOUND_BEEP2, false);
               }
            }
         NewSystemMessageNeedsScrolling = true;
         }
      NewestInPacketId = MyNetworkId;
      MissionPacketTimer[MyNetworkId] = 80;
      }
   else
      {
      sprintf (DebugBuf, "SendNetworkApiPacket(): Data NOT transmitted. Bytes Sent = %d. Return Code = %s", BytesSent, strerror(errno));
      display (DebugBuf, LOG_NET);
      }
} // end SendNetworkApiPacket()


//
//
// SignOutPacket()
//
// This function will use a home-grown cyclic redundancy check
// function to calculate a hash of the contents of OutPacket
// and the global string variable "NetworkPassword[]", copying
// the calculated value into "OutGoingPacketSignature".
//
 void SignOutPacket()
   {
   display ((char *)"SignOutPacket(): Function Entry.", LOG_NET);
   // Local Variables:
   unsigned int PayloadSize = sizeof(OutPacket);                // How big is OutPacket payload?
   unsigned int NetworkPasswordSize = 32;                       // How big is NetworkPassword?
   unsigned char CrcByte1of2 = 0;                               // Accumulate first half of the ultimate CRC
   unsigned char CrcByte2of2 = 0;                               // Accumulate second half of the ultimate CRC
   unsigned char OutPacketBuffer[PayloadSize];                  // Holds an extra copy of OutPacket payload
   unsigned char OutPacketPositionPointer=0;                    // Marks processing position within OutPacketBuffer
   unsigned char PasswordPositionPointer = 0;                   // Marks processing position within NetworkPassword
   memcpy (OutPacketBuffer, &OutPacket, PayloadSize );          // Copy OutPacket payload into OutPacketBuffer
   for (PasswordPositionPointer=0; PasswordPositionPointer<NetworkPasswordSize; PasswordPositionPointer++)
      { // Loop for every character in NetworkPassword
      CrcByte1of2 ^= NetworkPassword[PasswordPositionPointer];   // XOR with each byte of NetworkPassword
      }
   CrcByte2of2 = CrcByte1of2;                                    // Start same as CrcByte1of2
   // At this point we have an 8-bit hash of NetwordkPassword in CrcByte1of2 and also in CrcByte2of2
   for (OutPacketPositionPointer = 0; OutPacketPositionPointer < PayloadSize; OutPacketPositionPointer++)
      { // Loop for every character in OutPacket
      CrcByte1of2 ^= OutPacketBuffer[OutPacketPositionPointer];  // XOR each byte with its predecessor
      CrcByte2of2 = (CrcByte1of2 ^ OutPacketPositionPointer);    // Then XOR with position count
      }
   //
   // Now copy CrcByte1of2 and CrcByte2of2 into OutPacketSignature:
   OutGoingPacketSignature  = (Uint16)CrcByte1of2 * 256;         // First Byte shifted left 8 bits
   OutGoingPacketSignature += (Uint16)CrcByte2of2;               // Second Byte added in unshifted
   } // end SignOutPacket()


