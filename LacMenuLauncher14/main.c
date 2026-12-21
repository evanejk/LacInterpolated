/*
    LacMenuLauncher (Linux Air combat menu launcher)

    Copyright 2023 by Robert J. Bosen.

    When compiled, this software produces a separate, optional
    software utility intended to accompany Linux Air Combat ("LAC").

    It duplicates the functions of LAC's internal menus, but this
    version is more compatible with diverse desktop LINUX distros
    because it is text-based and does not rely on "mouse" pointers
    or graphical user interfaces.

    It expects to find a copy of LAC (Version 9.48 or later) installed
    at /usr/bin/lac according to well-established LINUX/UNIX norms.

    This is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This software is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    To receive a copy of the GNU General Public License, write to:

    The Free Software Foundation, Inc.
    59 Temple Place, Suite 330,
    Boston, MA  02111-1307  USA

*/


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

// Global Variables:

unsigned char Keystroke; // Always holds the most recent keystroke from the user.


char VideoDynamicLightingASCII;
char VideoFullScreenASCII;
char VideoQualityASCII;
char VideoResolutionASCII;
char VideoSpecialEffectsASCII;
char VideoViewDistanceASCII;

char CommandLine[200] = "lac "; // The command to invoke lac with the parameters chosen by the user
char DebugBuf[200];
char PreferredBrowser[64] = "firefox";

// Function Prototypes:

void ChooseAircraft();
void ChooseCommunityHandle();
void ChooseLaunchPoint();
void ChooseMission();
void ChooseRealm();
void ChooseTeam();
void ExecuteLac();
void RealmTeamMissionStart();
void MainMenu();
void OnlineDocumentation();
void ResetCommandLine();
void SetupOptions();
void WebDisplayActivePlayers();


int main()
{
system ("clear");
printf ("LacMenuLauncher V14\n\n");
sleep (2);
MainMenu();
}

void RealmTeamMissionStart()
   {
   unsigned char RealmTeamMissionStartMenuPick = 0;
   printf ("\n\n");
   printf ("MISSIONS AND TEAMS MENU:\n\n");
   printf ("a    CHOOSE ONE OF THE 32 REALMS\n");
   printf ("b    CHOOSE TEAM (RED OR BLUE)\n");
   printf ("c    CHOOSE A MISSION\n");
   printf ("d    CHOOSE MISSION LAUNCH POINT\n");
   printf ("e    CHECK OUR WEB PAGE TO SEE WHO IS FLYING RIGHT NOW\n\n");
   printf ("f    RETURN TO MAIN MENU\n\n");
   printf ("\n\nDesignate your choice from a, b, c, d, e, or f: ");
   RealmTeamMissionStartMenuPick = tolower(getchar());
   getchar();
   switch (RealmTeamMissionStartMenuPick)
      {
      case 'a':
         { // Choose one of 32 Realms
         ChooseRealm();
         break;
         }
      case 'b':
         {
         ChooseTeam();
         break;
         }
      case 'c':
         {
         ChooseMission();
         break;
         }
      case 'd':
         {
         ChooseLaunchPoint();
         break;
         }
      case 'e':
         {
         WebDisplayActivePlayers();
         break;
         }
      case 'f':
         {
         printf ("\n\nReturning to main menu....\n\n");
         sleep (1);
         break;
         }
      default:
         {
         printf("\n\nYour selection is not available. Returning to main menu...\n\n");
         sleep (1);
         break;
         }
      }
   }

void MainMenu()
   {
   unsigned char MainMenuPick = 0;
   while (MainMenuPick != 27)
      {
      system ("clear");
      printf ("\n\nLinux Air Combat Menu Launcher\n\n\n");
      sleep (1);
      printf ("Here is the command line at present:\n\n");
      printf ("==================================================\n");
      printf ("%s\n", CommandLine);
      printf ("==================================================\n\n\n");
      sleep (1);
      printf ("MAIN MENU:\n\n");
      printf ("a   HELP (WHAT IS THIS MENU LAUNCHER?)\n");
      printf ("b   SETUP OPTIONS\n");
      printf ("c   CHOOSE YOUR AIRCRAFT\n");
      printf ("d   MISSION OPTIONS\n");
      printf ("e   RUN LAC BY EXECUTING COMMAND LINE WITH OPTIONS SHOWN ABOVE\n");
      printf ("f   RESET COMMAND LINE (ERASE ALL OPTIONS)\n");
      printf ("g   LAUNCH MUMBLE (IT'S GOOD TO DO THIS ONCE BEFORE LAUNCHING LAC.)\n");
      printf ("h   ONLINE DOCUMENTATION\n\n");
      printf ("i   EXIT\n\n");
      printf ("\n\nDesignate your choice from a, b, c, d, e, f, g, h, or i: ");
      MainMenuPick = tolower(getchar());
      getchar();
      fflush (stdin);
      switch (MainMenuPick)
         {
         case 'a':
             {
             printf ("\n\n");
             sleep (1);
             printf ("This is the Linux Air Combat Menu Launcher, written in 2023-24 by Robert J. Bosen,\n");
             printf ("publisher of the AskMisterWizard.com web site.\n\n");
             printf ("It is needed by Linux Air Combat users whose desktop LINUX systems are incompatible\n");
             printf ("with the menus that are built into Linux Air Combat (LAC).\n\n");
             printf ("It expects to find a copy of LAC (version 8.49 or later) installed according to the\n");
             printf ("usual pattern at /usr/bin/lac.\n\n");
             printf ("It also expects to have regular access to the well-known firefox web browser.\n\n");
             printf ("This program displays simple, text-based menus that are similar to LAC's built-in\n");
             printf ("menus and which allow you to specify all of the same details to configure the way\n");
             printf ("LAC works on your hardware and to designate your choice of aircraft, realm, team,\n");
             printf ("mission, launch location, and CommunityHandle.\n\n");
             printf ("Selection of a mission is of PARTICULAR IMPORTANCE because it automates traversal of\n");
             printf ("the menu logic that is unresponsive within LAC's built-in menus. This is the primary\n");
             printf ("purpose for which this LacMenuLauncher was created. Until a default mission is\n");
             printf ("designated, there is no easy way to overcome LAC's failure to respond to mouse clicks\n");
             printf ("on its built-in menu buttons.\n\n");
             printf ("As you make menu decisions, this program gradually builds up a command line matching\n");
             printf ("your choices, according to the command line arguments described when you invoke lac\n");
             printf ("without this menu launcher, through a bash shell, with the -help argument.\n\n");
             printf ("It is commonplace to make several passes through the menus, gradually building up\n");
             printf ("your command line, with one or more options to be applied when you run LAC.\n\n");
             printf ("As the new command line is built, it is displayed for examination. When you are\n");
             printf ("happy with it, you can use main menu item e to execute it. LAC will immediately\n");
             printf ("start up, configured according to your choices.\n\n");
             printf ("When you finish your LAC session, you are returned back to this LAC Menu Launcher,\n");
             printf ("which you can continue to use to manage LAC according to the manner that others use\n");
             printf ("through its built-in menus.\n\n");
             printf ("Note that LAC remembers your configuration. Once set up to your liking, you can re-\n");
             printf ("launch it with a command line that simply designates:   lac   \n\n");
             printf ("PRESS <ENTER> TO RETURN TO MAIN MENU: ");
             getchar();
             system ("clear");
             break;
             }
         case 'c':
             {
             ChooseAircraft();
             break;
             }

         case 'd':
             {
             RealmTeamMissionStart();
             break;
             }
         case 'b':
             {
             SetupOptions();
             break;
             }
         case 'e':
             {
             ExecuteLac();
             ResetCommandLine();
             break;
             }
         case 'f':
             {
             ResetCommandLine();
             break;
             }
         case 'g':
             {
             printf ("\n\nAttempting to launch mumble.... (It's good to do this once before launching LAC).\n\n");
             sleep (1);
             //
             // Determine whether Mumble has been installed and
             // store the result in a new local variable to be named
             // WhichStatus:
             //
             int WhichStatus = system("which mumble");
             //
             // Most versions of LINUX reliably return "0" from "which" if the target
             // application is found as expected within the user's execution path.
             // Accordingly, the following logic tests for "0" to indicate success.
             //
             if (WhichStatus == 0)
                { /* mumble found */
                printf ("\n\nmumble is present in the usual place.\n\n");
                sleep (1);
                sprintf (DebugBuf, "mumble mumble://LinuxAirCombat.com --m");
                popen (DebugBuf, "r");
                sleep (1);
                }
             else
                {
                /* mumble not found */
                printf("\n\nmumble is NOT present in the usual place.\n");
                printf("\nSorry. Cannot launch mumble.\n\n");
                sleep(2);
                }
             break;
             }
         case 'h':
             {
             OnlineDocumentation();
             sleep(1);
             break;
             }
         case 'i':
             {
             printf ("\n\nExiting...\n\n");
             sleep(1);
             exit(0);
             break;
             }
         default:
             {
             printf ("Invalid main menu selection. Exiting.\n\n");
             sleep(1);
             exit(0);
             }
         printf ("MainMenu() at function end and returning.\n");
         }
      }
   }

void OnlineDocumentation()
   {
   printf ("\n\nLaunching Firefox to access LacOnlineDocs.htm\n\n");
   system ("firefox  --newinstance --private-window http://AskMisterWizard.com/2019/LinuxAirCombat/LacOnlineDocs.htm > /dev/null");
   system ("clear");
   }

void SetupOptions()
   {
   unsigned char SetupOptionsMenuPick = 0;
   char *ConfigDetailsNetworkMode;
   size_t bufsize = 32;
   ConfigDetailsNetworkMode = (char *)malloc(bufsize * sizeof(char));
   if( ConfigDetailsNetworkMode == NULL)
     {
     perror("Unable to allocate ConfigDetailsNetworkMode");
     exit(1);
     }
   char ConfigDetailsNetworkModeSize;
   char *VideoRange;
   VideoRange = (char *)malloc(bufsize * sizeof(char));
   if( VideoRange == NULL)
     {
     perror("Unable to allocate VideoRange");
     exit(1);
     }
   printf ("\n\n");
   printf ("SETUP OPTIONS MENU:");
   printf ("\n\n");
   printf ("a    VIDEO\n");
   printf ("b    AUDIO\n");
   printf ("c    GAME CONTROLS\n");
   printf ("d    CONFIGURATION DETAILS (NETWORKMODE)\n");
   printf ("e    COMMUNITY HANDLE\n\n");
   printf ("f    RETURN TO MAIN MENU\n\n");
   printf ("Enter your choice from menu items a, b, c, d, e, or f: ");
   SetupOptionsMenuPick = tolower(getchar());
   getchar();
   switch (SetupOptionsMenuPick)
      {
      case 'a':
         {
         unsigned char SetupOptionsVideoMenuPick = 0;
         printf ("\n\n");
         printf ("SETUP VIDEO OPTIONS MENU:\n\n");
         printf ("a     QUALITY\n");
         printf ("b     VIEW\n");
         printf ("c     SPECIAL EFFECTS\n");
         printf ("d     DYNAMIC LIGHTING\n");
         printf ("e     VIDEO RESOLUTION\n");
         printf ("f     VIDEO FULLSCREEN\n\n");
         printf ("g     RETURN TO MAIN MENU\n\n");
         printf ("Enter menu choice a, b, c, d, e, f, or g: ");
         SetupOptionsVideoMenuPick = tolower(getchar());
         getchar();
         switch (SetupOptionsVideoMenuPick)
            {
            case 'a':
               {
               printf ("\n");
               printf ("Video Quality\n");
               printf ("\n");
               printf ("Video quality ranges from 0 (lowest quality, highest frame rate)\n");
               printf ("to 5 (highest quality, suitable for more powerful computers).\n\n");
               printf ("Most people find setting 4 to be the best compromise.\n\n");
               printf ("(Raspberry Pi Model 4b and Model 400 users have reported good success\n");
               printf ("with video quality set at 2.)\n\n");
               printf ("Enter desired video quality from 0 to 5: ");
               VideoQualityASCII = tolower(getchar());
               getchar();
               if (VideoQualityASCII == '0')
                  {
                  strncat (CommandLine, " -q", 4);
                  strncat (CommandLine, "0", 2);
                  }
               else if (VideoQualityASCII == '1')
                  {
                  strncat (CommandLine, " -q", 4);
                  strncat (CommandLine, "1", 2);
                  }
               else if (VideoQualityASCII == '2')
                  {
                  strncat (CommandLine, " -q", 4);
                  strncat (CommandLine, "2", 2);
                  }
               else if (VideoQualityASCII == '3')
                  {
                  strncat (CommandLine, " -q", 4);
                  strncat (CommandLine, "3", 2);
                  }
               else if (VideoQualityASCII == '4')
                  {
                  strncat (CommandLine, " -q", 4);
                  strncat (CommandLine, "4", 2);
                  }
               else if (VideoQualityASCII == '5')
                  {
                  strncat (CommandLine, " -q", 4);
                  strncat (CommandLine, "5", 2);
                  }
               else
                  {
                  sleep (1);
                  printf ("\nRequested video quality setting is not available.\n\n");
                  sleep (1);
                  printf ("Returning to main menu.\n\n");
                  sleep (1);
                  break;
                  }
               printf ("\n\nAppending a command-line parameter to set requested video quality....\n\n");
               break;
               }
            case 'b':
               {
               int FogDistance;
               printf ("\n");
               printf ("View Range\n\n");
               printf ("View range, or fog distance, determines the amount of haze in the\n");
               printf ("air. Lower view ranges allow inexpensive computers to sustain a smooth\n");
               printf ("frame rate. For example, most Raspberry Pi model 4b and model 400 users\n");
               printf ("set View range to about 110. Higher view ranges make greater demands on\n");
               printf ("your display hardware and may cause your framerate to diminish. If you\n");
               printf ("have a powerful, gaming-class computer, you can set it to the maximum\n");
               printf ("value of 230 and still expect silky-smooth performance at 60 FPS.\n\n");
               printf ("Enter desired view range from 30 to 230: ");
               getline(&VideoRange,&bufsize,stdin);
               FogDistance = atoi (VideoRange);
               printf ("FogDistance = %d.\n\n", FogDistance);
               if (FogDistance < 30 || FogDistance > 230)
                  {
                  printf ("Values less than 30 or greater than 230 are not supported.\n\n");
                  printf ("Returning to main menu....\n\n");
                  sleep (1);
                  break;
                  }
               printf ("\n\nAppending a command line parameter to set requested fog/view range....\n\n");
               sleep (1);
               strncat (CommandLine, " -f", 4);
               strncat (CommandLine, VideoRange, 3);
               break;
               }
            case 'c':
               {
               printf ("\n\nSpecial Effects:\n\n");
               printf ("If you enable LAC's video special effects, your display hardware will be asked\n");
               printf ("to display reflections, sun glare, and other extras. However, this will make\n");
               printf ("extra demands on your display hardware and may diminish your frame rate.\n\n");
               printf ("Enter 0 or 1 to disable/enable video special effects: ");
               VideoSpecialEffectsASCII = tolower(getchar());
               getchar();
               if (VideoSpecialEffectsASCII == '0')
                  {
                  strncat (CommandLine, " -e0", 5);
                  printf ("\n\nAppending a command line option to disable video special effects (-e0)...\n");
                  }
               else if (VideoSpecialEffectsASCII == '1')
                  {
                  strncat (CommandLine, " -e1", 5);
                  printf ("\n\nAppending a command line option to enable video special effects (-e1)...\n");
                  }
               else
                  {
                  sleep (1);
                  printf ("\n\nRequested special effects setting is not available.\n\n");
                  sleep (1);
                  printf ("Returning to main menu.\n\n");
                  sleep (1);
                  }
               break;
               }
            case 'd':
               {
               printf ("\nDYNAMIC LIGHTING\n\n");
               printf ("If you enable LAC's video dynamic lighting effects, explosions will illuminate\n");
               printf ("the terrain around them.\n\n");
               printf ("Most people don't seem to like this effect, so we recommend leaving these\n");
               printf ("effects disabled.\n\n");
               printf ("Enter 0 or 1 to disable/enable dynamic lighting:  ");
               VideoDynamicLightingASCII = tolower(getchar());
               getchar();
               if (VideoDynamicLightingASCII == '0')
                  {
                  printf ("\nAppending a command-line argument to disable dynamic lighting (-l0)...\n\n");
                  strncat (CommandLine, " -l0", 5);
                  }
               else if (VideoDynamicLightingASCII == '1')
                  {
                  printf ("\nAppending a command-line argument to enable dynamic lighting (-l1)...\n\n");
                  strncat (CommandLine, " -l1", 5);
                  }
               else
                  {
                  sleep (1);
                  printf ("\n\nRequested setting for dynamic lighting is not available.\n\n");
                  sleep (1);
                  printf ("Returning to main menu.\n\n");
                  sleep (1);
                  }
               sleep(1);
               break;
               }
            case 'e':
               {
               printf ("\n\nEnter desired video resolution:\n\n");
               printf ("a    640x480\n");
               printf ("b    720x480\n");
               printf ("c    854x480\n");
               printf ("d    960x480\n");
               printf ("e    800x600\n");
               printf ("f    1024x768\n");
               printf ("g    1366x768\n");
               printf ("h    1278x1024\n");
               printf ("i    1279x600\n");
               printf ("j    1280x720\n");
               printf ("k    1440x960\n");
               printf ("l    1920x1000\n");
               printf ("m    1920x1080\n");
               printf ("n    1920x1200\n\n");
               printf ("o    Other (Designate custom video width and height)\n\n");
               printf ("p    RETURN TO MAIN MENU\n\n");
               printf ("Enter menu choice a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, or p: ");
               VideoResolutionASCII = tolower(getchar());
               getchar();
               switch (VideoResolutionASCII)
                  {
                  case 'a':
                     {
                     strncat (CommandLine, " -x640 ", 8);
                     strncat (CommandLine, " -y480 ", 8);
                     break;
                     }
                  case 'b':
                     {
                     strncat (CommandLine, " -x720 ", 8);
                     strncat (CommandLine, " -y480 ", 8);
                     break;
                     }
                  case 'c':
                     {
                     strncat (CommandLine, " -x854 ", 8);
                     strncat (CommandLine, " -y480 ", 8);
                     break;
                     }
                  case 'd':
                     {
                     strncat (CommandLine, " -x960 ", 8);
                     strncat (CommandLine, " -y480 ", 8);
                     break;
                     }
                  case 'e':
                     {
                     strncat (CommandLine, " -x800 ", 8);
                     strncat (CommandLine, " -y600 ", 8);
                     break;
                     }
                  case 'f':
                     {
                     strncat (CommandLine, " -x1024 ", 9);
                     strncat (CommandLine, " -y768 ", 8);
                     break;
                     }
                  case 'g':
                     {
                     strncat (CommandLine, " -x1366 ", 9);
                     strncat (CommandLine, " -y768 ", 8);
                     break;
                     }
                  case 'h':
                     {
                     strncat (CommandLine, " -x1278 ", 9);
                     strncat (CommandLine, " -y1024 ", 9);
                     break;
                     }
                  case 'i':
                     {
                     strncat (CommandLine, " -x1279 ", 9);
                     strncat (CommandLine, " -y600 ", 8);
                     break;
                     }
                  case 'j':
                     {
                     strncat (CommandLine, " -x1280 ", 9);
                     strncat (CommandLine, " -y720 ", 8);
                     break;
                     }
                  case 'k':
                     {
                     strncat (CommandLine, " -x1440 ", 9);
                     strncat (CommandLine, " -y960 ", 8);
                     break;
                     }
                  case 'l':
                     {
                     strncat (CommandLine, " -x1920 ", 9);
                     strncat (CommandLine, " -y1000 ", 9);
                     break;
                     }
                  case 'm':
                     {
                     strncat (CommandLine, " -x1920 ", 9);
                     strncat (CommandLine, " -y1080 ", 9);
                     break;
                     }
                  case 'n':
                     {
                     strncat (CommandLine, " -x1920 ", 9);
                     strncat (CommandLine, " -y1200 ", 9);
                     break;
                     }
                  case 'o':
                     {
                     unsigned char StringLength = 0;
                     char *VideoWidth;
                     VideoWidth = (char *)malloc(bufsize * sizeof(char));
                     if( VideoWidth == NULL)
                        {
                        perror("Unable to allocate VideoWidth");
                        exit(1);
                        }
                     printf ("\n");
                     printf ("Enter video window width: ");
                     getline(&VideoWidth,&bufsize,stdin);
                     strncat (CommandLine, " -x", 4);
                     StringLength = strlen(VideoWidth);
                     if(StringLength == 5)
                        {
                        strncat (CommandLine, VideoWidth, 4);
                        }
                     else if (StringLength == 4)
                        {
                        strncat (CommandLine, VideoWidth, 3);
                        }
                     char *VideoHeight;
                     VideoHeight = (char *)malloc(bufsize * sizeof(char));
                     if( VideoHeight == NULL)
                        {
                        perror("Unable to allocate VideoHeight");
                        exit(1);
                        }
                     printf ("\n");
                     printf ("Enter video window height: ");
                     getline(&VideoHeight,&bufsize,stdin);
                     strncat (CommandLine, " -y", 4);
                     StringLength = strlen(VideoWidth);
                     if(StringLength == 5)
                        {
                        strncat (CommandLine, VideoHeight, 4);
                        }
                     else if (StringLength == 4)
                        {
                        strncat (CommandLine, VideoHeight, 3);
                        }
                     printf ("\n");
                     break;
                     }
                  case 'p':
                     {
                     printf ("\nReturning to Main Menu....\n\n");
                     sleep (1);
                     break;
                     }
                  default:
                     {
                     printf ("\n\nYour choice is not valid. Returning to main menu....\n\n");
                     sleep (1);
                     break;
                     }
                  }
               if (VideoResolutionASCII != 'p')
                 {
                 printf ("\nAppending command-line arguments to configure the requested x and y resolution....\n\n");
                 sleep (1);
                 }
               break;
               }
            case 'f':
               {
               printf ("\n\nEnter 1 for Fullscreen ON or 0 for Fullscreen OFF: ");
               VideoFullScreenASCII = tolower(getchar());
               getchar();
               if (VideoFullScreenASCII == '0')
                  {
                  strncat (CommandLine, " -s0", 5);
                  printf ("\n\nAppending a command-line parameter to disable fullscreen mode (-s0).\n\n");
                  sleep (1);
                  }
               else if (VideoFullScreenASCII == '1')
                  {
                  strncat (CommandLine, " -s1", 5);
                  printf ("\n\nAppending a command-line parameter to request fullscreen mode (-s1).\n\n");
                  sleep (1);
                  }
               else
                  {
                  sleep (1);
                  printf ("\nRequested setting for full screen video is not available.\n\n");
                  sleep (1);
                  printf ("Returning to main menu.\n\n");
                  sleep (1);
                  }
               break;
               }
            case 'g':
               {
               printf ("\nReturning to main menu....\n\n");
               sleep (1);
               }
            default:
               {
               printf ("\n\nSelection not available. Returning to main menu...\n\n");
               sleep(1);
               }
            }
         break;
         }
      case 'b':
         {
         unsigned char SetupOptionsAudioMenuPick = 0;
         printf ("\n\n");
         printf ("SETUP AUDIO OPTIONS MENU:\n\n");
         printf ("a     SOUND VOLUME\n");
         printf ("b     MUSIC/NARRATION VOLUME\n\n");
         printf ("c     RETURN TO MAIN MENU\n\n");
         printf ("Enter a or b: ");
         SetupOptionsAudioMenuPick = tolower(getchar());
         getchar();
         switch (SetupOptionsAudioMenuPick)
            {
            case 'a':
               {
               char *AudioSoundEffectsLevel;
               size_t bufsize = 32;
               AudioSoundEffectsLevel = (char *)malloc(bufsize * sizeof(char));
               if( AudioSoundEffectsLevel == NULL)
                  {
                  perror("Unable to allocate AudioSoundEffectsLevel");
                  exit(1);
                  }
               printf ("\nEnter sound effects audio percent level from 0 to 100: ");
               getline(&AudioSoundEffectsLevel,&bufsize,stdin);
               printf ("\n\nAppending a command line argument to set requested audio level for sound effects...\n\n");
               sleep (1);
               strncat (CommandLine, " -a", 4);
               strncat (CommandLine, AudioSoundEffectsLevel, 2);
               break;
               }
            case 'b':
               {
               char *AudioBackgroundMusicNarrationLevel;
               size_t bufsize = 32;
               AudioBackgroundMusicNarrationLevel = (char *)malloc(bufsize * sizeof(char));
               if( AudioBackgroundMusicNarrationLevel == NULL)
                  {
                  perror("Unable to allocate AudioBackgroundMusicNarrationLevel");
                  exit(1);
                  }
               printf ("\nEnter background music/narration audio percent level from 0 to 100: ");
               getline(&AudioBackgroundMusicNarrationLevel,&bufsize,stdin);
               printf ("\n\nAppending a command line argument to set requested audio level for background music and narration...\n\n");
               sleep (1);
               strncat (CommandLine, " -b", 4);
               strncat (CommandLine, AudioBackgroundMusicNarrationLevel, 2);
               break;
               }
            case 'c':
               {
               printf ("\n\nRETURNING TO MAIN MENU...\n\n");
               sleep (1);
               return;
               }
            default:
               {
               printf ("\nInvalid Audio Options request.\n\n");
               }
            }
         break;
         }
      case 'c':
         {
         unsigned char MenuChoice;
         printf ("\n\n");
         printf ("SETUP GAME CONTROL OPTIONS MENU:\n\n");
         printf ("The process for customizing game controls has changed.\n\n");
         sleep (1);
         printf ("This LacMenuLauncher utility has no facility for re-mapping LAC's\n");
         printf ("keyboard keys or joystick/mouse buttons. If you cannot access LAC's\n");
         printf ("built-in menus, you will find it necessary to do it the hard way....\n\n");
         printf ("To map keyboard buttons, joystick buttons, or gamepad buttons to\n");
         printf ("flight functions, you must edit the LacControls.txt file from the\n");
         printf ("hidden folder named .LAC that is located beneath your home folder.\n");
         printf ("Further details can be found in LAC FAQ #53 and FAQ #69.\n\n");
         printf ("Here's a URL to that web page:\n\n");
         printf ("https://askmisterwizard.com/2019/LinuxAirCombat/LacFaq.htm\n\n");
         printf ("Enter:\n\n");
         printf ("a    to launch your firefox browser to our LAC FAQ page, or\n\n");
         printf ("b    to return to the main menu of LacMenuLauncher.\n\n");
         printf ("Enter a or b: ");
         MenuChoice = tolower(getchar());
         getchar();
         if (MenuChoice == 'a')
            {
            printf ("\nLaunching firefox to access our LacFAQ page...\n\n");
            printf ("(Remember you will want to scroll forward to FAQ #53 or FAQ #69.)\n\n");
            sleep (3);
            system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/LacFaq.htm > /dev/null");
            system ("clear");
            break;
            }
         else if (MenuChoice == 'b')
            {
            break;
            }
         else
            {
            printf ("Your menu choice is not available. Returning to main menu...\n");
            sleep (1);
            break;
            }
         }
      case 'd':
         {
         unsigned char InputModeChoice;
         printf ("\n\n");
         printf ("Choose one of the following four methods to set NetworkMode:\n\n");
         printf ("a    Use our wizard to calculate the value step-by-step, or\n");
         printf ("b    See a quick summary to help you calculate the value yourself, or\n");
         printf ("c    Just enter the default value of 83, or\n");
         printf ("d    If you already know the value you want, you can enter it directly.\n\n");
         printf ("e    Return to Main Menu\n\n");
         printf ("Enter your choice of a, b, c, d, or e: ");
         InputModeChoice = tolower(getchar());
         getchar();
         sleep (1);
         if (InputModeChoice == 'a')
            {
            unsigned int NetworkMode = 0;
            unsigned char MenuChoice;
            printf ("\n\n");
            sleep (1);
            printf ("LAC CONFIGURATION DETAILS Wizard...\n\n");
            printf ("Part 1 of 11: Peer-to-Peer vs Client/Server mode\n");
            sleep (1);
            printf ("\n");
            printf ("Choose One of the following two NetworkModes:\n\n");
            printf ("a   Peer-to-Peer mode, (for use by two users when no server is available) or\n");
            printf ("b   Client/Server mode (This is the default.)\n\n");
            printf ("Enter a or b: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'a')
               {
               NetworkMode = 0;
               printf ("\n\n");
               printf ("Setting NetworkMode for peer-to-peer operation, bypassing any use of\n");
               printf ("a LAC Server. This will limit you to a maximum of just 2 simultaneous\n");
               printf ("players.\n\n");
               printf ("NOTE: You will need to edit your LacConfig.txt file to designate the IP\n");
               printf ("address of the other peer-to-peer computer participating with you.\n\n");
               printf ("You can find that file within the hidden .LAC folder beneath your home\n");
               printf ("folder. Use your favorite, basic text editor to edit it according to well-\n");
               printf ("established LINUX/UNIX norms.\n\n");
               printf ("Press <ENTER> to continue... ");
               getchar();
               }
            else if (MenuChoice == 'b')
               {
               sleep (1);
               printf ("\n");
               printf ("Setting NetworkMode for client/server operation through the free LAC\n");
               printf ("server, supporting missions with as many as 10 players....\n");
               NetworkMode |= 1;
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            sleep (1);

            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 2 of 11: Mumble Version\n");
            sleep (1);
            printf ("\n");
            printf ("We recommend that you install the optional, well-known, free, mumble\n");
            printf ("VOIP application for voice communication with other LAC players.\n\n");
            sleep (1);
            printf ("By Default, LAC will assume that if you ever install mumble, you will\n");
            printf ("be using a version built since 2014, but if you know you must use\n");
            printf ("an older version, LAC can adjust to that.\n\n");
            printf ("Do you expect to use an older version of Mumble (prior to 2014)?\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Older version of Mumble
               ; // No change.
               }
            else if (MenuChoice == 'n')
               { // Newer version of Mumble
               NetworkMode |= 2;
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 3 of 11: Mumble Management\n");
            sleep (1);
            printf ("\n");
            printf ("By Default, LAC tries to manage mumble for you (only while LAC is running).\n");
            printf ("Usually this is harmless, even if mumble is not installed. But if this causes\n");
            printf ("problems, you can disable LAC's mumble management logic.\n\n");
            printf ("Would you like to DISABLE LAC's mumble management?\n\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Disable Mumble Management
               NetworkMode |= 4;
               }
            else if (MenuChoice == 'n')
               { // Leave Mumble Management enabled (default)
               ; // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 4 of 11: VLC Management\n");
            sleep (1);
            printf ("\n");
            printf ("LAC can also manage the free, optional VLC media player for you. This will never\n");
            printf ("be important until LAC's mission developers begin to insert video clips into\n");
            printf ("their missions.\n\n");
            printf ("At that point, LAC will try to use VLC to play those video clips.\n\n");
            printf ("By Default, LAC already anticipates that need and tries to manage VLC for you (only\n");
            printf ("while LAC is running). Usually this is harmless, whether VLC is installed or not.\n");
            printf ("But if this causes problems, you can disable LAC's VLC management logic.\n\n");
            printf ("Would you like to DISABLE LAC's VLC management?\n\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Disable VLC Management
               NetworkMode |= 8;
               }
            else if (MenuChoice == 'n')
               { // Leave VLC Management enabled (default)
               ; // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 5 of 11: espeak Management\n");
            sleep (1);
            printf ("\n");
            printf ("LAC can also manage the free, optional espeak text-to-speech app for you. LAC's\n");
            printf ("audio is enhanced with additional spoken information when espeak is installed.\n\n");
            printf ("LAC tries to manage espeak for you (only while LAC is running). Usually this is\n");
            printf ("harmless, whether espeak is installed or not. But if this causes problems, you\n");
            printf ("can disable LAC's espeak management logic.\n\n");
            printf ("Would you like to DISABLE LAC's espeak management?\n\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Disable VLC Management
               NetworkMode |= 16;
               }
            else if (MenuChoice == 'n')
               { // Leave VLC Management enabled (default)
               ; // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 6 of 11: Joystick vs Gamepad preference\n");
            sleep (1);
            printf ("\n");
            printf ("A joystick is not required for use with LAC because you can fly\n");
            printf ("with just a mouse and keyboard.\n\n");
            printf ("However, most LAC players use aircraft-oriented joysticks for\n");
            printf ("best performance. Another option is to use a high quality USB\n");
            printf ("gamepad with analog joysticks. These LACK a conventional throttle\n");
            printf ("lever that retains its setting after you release it. Instead, they\n");
            printf ("force you to set throttle with a lever that has a spring-loaded\n");
            printf ("return-to-center mechanism. LAC can compensate for that.\n\n");
            printf ("Are you using a USB gamepad with a spring-loaded throttle lever?\n\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Spring-loaded USB gamepad throttle lever
               NetworkMode |= 32;
               }
            else if (MenuChoice == 'n')
               { // Conventional throttle (default)
               ; // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 7 of 11: Optional keyboard map expansion for non-standard keyboards\n");
            sleep (1);
            printf ("\n");
            printf ("LAC assumes you are using a standard, full-sized keyboard equipped\n");
            printf ("with a rectangular group of six keys for Insert, Delete, Home, End,\n");
            printf ("PageUp, and PageDown. LAC uses these to zoom in and out on map, radar,\n");
            printf ("and view screens, respectively.\n\n");
            printf ("However, instead of clustering those six keys into a nice rectangle, some\n");
            printf ("keyboards scatter them around into odd locations. This tends to make it\n");
            printf ("confusing to control LAC's zoom in/out facilities.\n\n");
            printf ("To compensate, most LAC players like to expand the keyboard setup with\n");
            printf ("additional zoom keys. For example, this option permits zooming the RADAR\n");
            printf ("in and out with the plus and minus keys of the numeric keypad.\n\n");
            printf ("Would you like to enable this option?\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Optional keyboard mapping (better for nonstandard keyboards)
               NetworkMode |= 64;
               }
            else if (MenuChoice == 'n')
               { // Just retain the standard keyboard mapping
               ; // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 8 of 11: High Visibility RADAR/HUD ICON option\n");
            sleep (1);
            printf ("\n");
            printf ("Some players have difficulty seeing the small icons and text of LAC's\n");
            printf ("RADAR and HUD displays. This is especially troublesome with small\n");
            printf ("displays, when LAC is used outdoors in bright sunlight, in a room with\n");
            printf ("a lot of of glare, or when players suffer from poor eyesight.\n\n");
            printf ("LAC can compensate for this by substituting bigger, bolder, brighter\n");
            printf ("RADAR and HUD icons. Would you like to activate this option?\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Optional keyboard mapping (better for nonstandard keyboards)
               NetworkMode |= 128;
               }
            else if (MenuChoice == 'n')
               { // Just retain the standard keyboard mapping
               ; // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 9 of 11: Segmentation Fault Protection\n");
            sleep (1);
            printf ("\n");
            printf ("Experience has shown that a few LINUX distro/hardware architecture\n");
            printf ("combinations (For example, the Valve Steam Deck) suffer from rare\n");
            printf ("segmentation errors from time to time in online flight. By default,\n");
            printf ("LAC activates special protection against these rare situations.\n\n");
            printf ("It's harmless to leave this default protection active, but systems\n");
            printf ("that don't NEED this may enjoy better performance if it is disabled.\n\n");
            printf ("Would you like to disable it?\n\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Optional keyboard mapping (better for nonstandard keyboards)
               NetworkMode |= 256;
               }
            else if (MenuChoice == 'n')
               { // Just retain the standard keyboard mapping
               ; // No change.
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 10 of 11: Optional software frame-rate limiter\n");
            sleep (1);
            printf ("\n");
            printf ("Experience has shown that a few LINUX gaming computers, equipped\n");
            printf ("with powerful, modern display adapters, display LAC's video frames\n");
            printf ("too quickly and too efficiently, sometimes yielding hundreds or even\n");
            printf ("thousands of video frames per second and suffering from wierd graphic\n");
            printf ("anomalies. By default, LAC activates a software frame-rate limiter to\n");
            printf ("prevent these problems. However, most computers don't NEED that\n");
            printf ("protection, and you may enjoy smoother video performance if you\n");
            printf ("supress it.\n\n");
            printf ("Would you like to supress our software frame-rate limiter?\n\n");
            printf ("Enter y or n: ");
            MenuChoice = tolower(getchar());
            getchar();
            if (MenuChoice == 'y')
               { // Optional keyboard mapping (better for nonstandard keyboards)
               printf ("Disabling framerate limiter.\n");
               NetworkMode |= 512;
               }
            else if (MenuChoice == 'n')
               { // Just retain the standard keyboard mapping
               printf ("Retaining framerate limiter.\n"); // No change.
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            printf ("\n\nLAC CONFIGURATION DETAILS Wizard...\n");
            printf ("Part 11 of 11: Cockpit visual detail\n");
            sleep (1);
            printf ("\n");
            printf ("You can configure LAC's cockpit for smoothest framerate and lower\n");
            printf ("visual detail with a modern glass cockpit, or for better visual\n");
            printf ("detail and a more faithful WW2 appearance.\n\n");
            printf ("For the modern glass cockpit (lower detail), press g.\n");
            printf ("For the WW2 appearance (higher detail), press w.\n\n");
            printf ("Enter g or w: ");
            MenuChoice = tolower (getchar());
            getchar();
            if (MenuChoice == 'g')
               { // Configure for Glass Cockpit
               printf ("Retaining the default glass cockpit for best framerate.\n\n");
               }
            else if (MenuChoice == 'w')
               { // Configure for WW2 Cockpit
               printf ("Adding 1024 to NetworkMode to configure high resolution cockpit.\n\n");
               NetworkMode += 1024;
               }
            else
               {
               printf ("\n\nInvalid choice. Returning to main menu....\n\n");
               sleep (1);
               break;
               }
            sleep(1);
            sprintf (DebugBuf, " -c%d", NetworkMode);
            printf ("\nAppending command-line paramter %s.\n\n", DebugBuf);
            strncat (CommandLine, DebugBuf, 8);
            break;
            }
         else if (InputModeChoice == 'b')
            {
            printf ("\n\nSet NetworkMode as follows:\n\n");
            printf ("Start your calculation of NetworkMode with a value of 0.\n\n");
            printf ("If you are using ClientServer mode instead of Peer-to-Peer mode, add 1.\n");
            printf ("To inform LAC that you are using a newer version of Mumble, add 2.\n");
            printf ("To command LAC to completely ignore any use of Mumble, add 4.\n");
            printf ("To command LAC to completely ignore any use of the VLC media player, add 8.\n");
            printf ("To command LAC to create audio messages without the espeak text-to-speech app, add 16.\n");
            printf ("To inform LAC that your analog joystick has spring-loaded return-to-center, add 32.\n");
            printf ("To configure an alternative keyboard using additional numeric keypad buttons, add 64.\n");
            printf ("To configure for enhanced display handling (bigger, brighter icons, etc., add 128.\n");
            printf ("To configure for supression of extra/optional segmentation fault protection, add 256.\n");
            printf ("To configure for supression of the frame-rate limiter, add 512.\n");
            printf ("To enhance LAC's cockpit graphics with more realistic WW2 instruments, add 1024.\n");
            printf ("\n\n");
            printf ("ENTER NUMERIC VALUE OF BITCODED NETWORKMODE/CONFIGDETAILS: ");
            getline(&ConfigDetailsNetworkMode,&bufsize,stdin);
            ConfigDetailsNetworkModeSize = strlen (ConfigDetailsNetworkMode);
            printf ("\nConfiguring command line to set NetworkMode as requested...\n\n");
            sleep(1);
            strncat (CommandLine, " -c", 4);
            strncat (CommandLine, ConfigDetailsNetworkMode, --ConfigDetailsNetworkModeSize);
            break;
            }
         else if (InputModeChoice == 'c')
            {
            printf ("\nConfiguring command line to set NetworkMode to default value (-c83)...\n\n");
            sleep (1);
            strncat (CommandLine, " -c83", 6);
            break;
            }
         else if (InputModeChoice == 'd')
            {
            printf ("\nENTER NUMERIC VALUE OF BITCODED NETWORKMODE/CONFIGDETAILS: ");
            getline(&ConfigDetailsNetworkMode,&bufsize,stdin);
            ConfigDetailsNetworkModeSize = strlen (ConfigDetailsNetworkMode);
            printf ("\nConfiguring command line to set NetworkMode as requested...\n\n");
            sleep(1);
            printf ("\nConfigDetailsNetworkModeSize = %d.", ConfigDetailsNetworkModeSize);
            strncat (CommandLine, " -c", 4);
            strncat (CommandLine, ConfigDetailsNetworkMode, --ConfigDetailsNetworkModeSize);
            break;
            }
         else if (InputModeChoice == 'e')
            {
            printf ("\n\nReturning to Main Menu...\n\n");
            sleep (1);
            break;
            }
         else
            {
            printf ("\n\nYour choice is not valid. Returning to main menu...\n\n");
            sleep (1);
            break;
            }
         }
      case 'e':
         {
         ChooseCommunityHandle();
         break;
         }
      case 'f':
         {
         printf ("\n\nReturning to main menu...\n\n");
         sleep (1);
         break;
         }
      default:
         {
         printf ("\n\nYour choice is not valid. Returning to main menu...\n\n");
         }
      }
   }


void ChooseAircraft()
   {





             unsigned char AircraftNationalOrigen;
             unsigned char MultiMediaYN;
             printf ("\n\nChoose from the aircraft of:\n\n");
             printf ("a    France\n");
             printf ("b    Germany\n");
             printf ("c    Italy\n");
             printf ("d    Japan\n");
             printf ("e    U.K.\n");
             printf ("f    U.S.A.\n");
             printf ("g    U.S.S.R.\n");
             printf ("h    Non-historical, or\n\n");
             printf ("i    Just browse our online videos about all of LAC's aircraft\n\n");
             printf ("j    Return to main menu\n\n");
             printf ("Enter a, b, c, d, e, f, g, h, i, or j: ");
             AircraftNationalOrigen = tolower(getchar());
             getchar();
             switch (AircraftNationalOrigen)
                {
                case 'a':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of France:\n\n");
                   printf ("a    Dewoitine D320\n\n");
                   printf ("b    Return to Main Menu\n\n");
                   printf ("Enter a or b: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the  Dewoitine D320.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/01.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Dewoitine D320... (-p235)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p235", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. (LAC supports only one French aircraft.)\n\n\n");
                         printf (" Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nReturning to Main Menu...\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("The Dewoitine D320 is the only French aircraft supported by Linux Air Combat.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (3);
                      }
                   break;
                   }
                case 'b':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of Germany:\n\n");
                   printf ("a    Dornier 17\n");
                   printf ("b    Focke-Wulf FW190 Butcherbird\n");
                   printf ("c    Heinkel He111\n");
                   printf ("d    Junkers JU-87 Stuka\n");
                   printf ("e    Junkers JU-88\n");
                   printf ("f    Messerschmidt Me-109F\n");
                   printf ("g    Messerschmidt Me-109G\n");
                   printf ("h    Messerschmidt Me-110\n");
                   printf ("i    Messerschmidt Me-163 Komet\n\n");
                   printf ("j    Return to main menu\n\n");
                   printf ("\nEnter a, b, c, d, e, f, g, h, i, j, or k: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the  Dewoitine Dornier 17.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/02.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Dewoitine Dornier 17... (-p244)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p244", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the Focke-Wulf FW190 Butcherbird.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/03.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Focke-Wulf FW190 Butcherbird... (-p217)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p217", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\n\nYou Selected the Heinkel He111.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/04.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Heinkel He111... (-p245)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p245", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'd')
                      {
                      printf ("\n\nYou Selected the Junkers JU-87 Stuka.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/05.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Junkers JU-87 Stuka... (-p209)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p209", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'e')
                      {
                      printf ("\n\nYou Selected the Junkers JU-88.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/06.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Junkers JU-88... (-p246)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p246", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'f')
                      {
                      printf ("\n\nYou Selected the Messerschmidt Me-109F.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/07.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Messerschmidt Me-109F... (-p254)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p254", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'g')
                      {
                      printf ("\n\nYou Selected the Messerschmidt Me-109G.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/08.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Messerschmidt Me-109G... (-p203)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p203", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'h')
                      {
                      printf ("\n\nYou Selected the Messerschmidt Me-110.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/09.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Messerschmidt Me-110... (-p243)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p243", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'i')
                      {
                      printf ("\n\nYou Selected the Messerschmidt Me-1163 Komet.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/10.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Messerschmidt Me-1163 Komet... (-p238)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p238", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'j')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'c':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of Italy:\n\n");
                   printf ("a    Fiat G55 Centauro\n");
                   printf ("b    Macci C202 Folgore\n\n");
                   printf ("c    Return to Main Menu\n\n");
                   printf ("\nEnter a, b, or c: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the Fiat G55 Centauro.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/11.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Fiat G55 Centauro... (-p202)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p202", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the Macci C202 Folgore.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/12.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Macci C202 Folgore... (-p229)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p229", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'd':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of Japan:\n\n");
                   printf ("a    Aichi D3a Val\n");
                   printf ("b    Kawanishi N1K1 Shiden\n");
                   printf ("c    Kawasaki Ki61 Hein\n");
                   printf ("d    Mitsubishi A6M2 Zero\n");
                   printf ("e    Mitsubishi A6M5 Zero\n");
                   printf ("f    Mitsubishi G5M Betty\n");
                   printf ("g    Nakajima B5N Kate\n");
                   printf ("h    Nakajimi Ki43 Oscar\n");
                   printf ("i    Nakajima Ki84\n\n");
                   printf ("j    Return to Main Menu\n\n");
                   printf ("\nEnter a, b, c, d, e, f, g, h, i, or j: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the Aichi D3a Val.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/13.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Aichi D3a Val... (-p240)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p240", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the Kawanishi N1K1 Shiden.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/14.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Kawanishi N1K1 Shiden... (-p219)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p219", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\n\nYou Selected the Kawasaki KI61 Hein.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/15.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Kawasaki KI61 Hein... (-p248)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p248", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'd')
                      {
                      printf ("\n\nYou Selected the Mitsubishi A6M2 Zero.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/16.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Mitsubishi A6M2 Zero... (-p210)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p210", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'e')
                      {
                      printf ("\n\nYou Selected the Mitsubishi A6M5 Zero.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/17.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Mitsubishi A6M5 Zero... (-p250)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p250", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'f')
                      {
                      printf ("\n\nYou Selected the Mitsubishi G5M Betty.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/18.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Mitsubishi G5M Betty... (-p222)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p222", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'g')
                      {
                      printf ("\n\nYou Selected the Nakajima B5N Kate.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/19.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Nakajima B5N Kate... (-p241)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p241", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'h')
                      {
                      printf ("\n\nYou Selected the Nakajimi Ki43 Oscar.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/20.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Nakajimi Ki43 Oscar... (-p206)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p206", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'i')
                      {
                      printf ("\n\nYou Selected the Nakajimi Ki84.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/21.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Nakajimi Ki84... (-p247)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p247", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'j')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'e':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of the United Kingdom:\n\n");
                   printf ("a    Avro Lancaster\n");
                   printf ("b    DeHaviland DH.98 Mosquito\n");
                   printf ("c    Hawker Hurricane\n");
                   printf ("d    Hawker Tempest\n");
                   printf ("e    Hawker Typhoon\n");
                   printf ("f    Supermarine Spitfire MK5\n");
                   printf ("g    Supermarine Spitfire MK9\n\n");
                   printf ("h    Return to Main Menu\n\n");
                   printf ("\nEnter a, b, c, d, e, f, g, or h: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the Avro Lancaster.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/22.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Avro Lancaster... (-p230)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p230", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the  DeHaviland DH.98 Mosquito.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/23.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate DeHaviland DH.98 Mosquito... (-p231)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p231", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\n\nYou Selected the Hawker Hurricane.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/24.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Hawker Hurricane... (-p205)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p205", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'd')
                      {
                      printf ("\n\nYou Selected the Hawker Tempest.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/25.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Hawker Tempest... (-p239)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p239", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'e')
                      {
                      printf ("\n\nYou Selected the Hawker Typhoon.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/26.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Hawker Typhoon... (-p232)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p232", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'f')
                      {
                      printf ("\n\nYou Selected the Supermarine Spitfire MK5.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/27.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Supermarine Spitfire MK5... (-p251)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p251", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'g')
                      {
                      printf ("\n\nYou Selected the Supermarine Spitfire MK9.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/28.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Supermarine Spitfire MK9... (-p207)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p207", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'h')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'f':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of the USA:\n\n");
                   printf ("a    Bell P39 Airacobra\n");
                   printf ("b    Boeing B17G Flying Fortress\n");
                   printf ("c    Boeing B29 SuperFortress\n");
                   printf ("d    Consolodated B24 Liberator\n");
                   printf ("e    Curtiss P40 Warhawk\n");
                   printf ("f    Curtiss SB2C Helldiver\n");
                   printf ("g    Douglas Dauntless\n");
                   printf ("h    Grumman F4F Wildcat\n");
                   printf ("i    Grumman F6F Hellcat\n");
                   printf ("j    Grumman TBF Avenger\n");
                   printf ("k    Lockheed P38F Lightning\n");
                   printf ("l    Lockheed P38L Lightning\n");
                   printf ("m    Martin B26 Marauder\n");
                   printf ("n    North American B25 Mitchell\n");
                   printf ("o    North American P51B Mustang\n");
                   printf ("p    North American P51D Mustang\n");
                   printf ("q    Republic P47B Thunderbolt\n");
                   printf ("r    Republic P47D Thunderbolt\n");
                   printf ("s    Vought F4u Corsair\n\n");
                   printf ("t    Return to Main Menu\n\n");
                   printf ("\nEnter a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, or t: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the Bell P39 Airacobra.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/29.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Bell P39 Airacobra... (-p221)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p221", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the Boeing B17G Flying Fortress.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/30.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Boeing B17G Flying Fortress... (-p216)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p216", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\n\nYou Selected the Boeing B29 SuperFortress.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/31.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Boeing B29 SuperFortress... (-p234)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p234", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'd')
                      {
                      printf ("\n\nYou Selected the Consolodated B24 Liberator.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/32.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Consolodated B24 Liberator... (-p220)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p220", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'e')
                      {
                      printf ("\n\nYou Selected the Curtiss P40 Warhawk.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/33.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Curtiss P40 Warhawk... (-p204)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p204", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'f')
                      {
                      printf ("\n\nYou Selected the Curtiss SB2C Helldiver.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/34.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Curtiss SB2C Helldiver... (-p236)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p236", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'g')
                      {
                      printf ("\n\nYou Selected the Douglas Dauntless.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/35.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Curtiss Douglas Dauntless... (-p242)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p242", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'h')
                      {
                      printf ("\n\nYou Selected the Grumman F4F Wildcat.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/36.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Grumman F4F Wildcat... (-p225)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p225", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'i')
                      {
                      printf ("\n\nYou Selected the Grumman F6F Hellcat.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/37.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Grumman F6F Hellcat... (-p212)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p212", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'j')
                      {
                      printf ("\n\nYou Selected the Grumman TBF Avenger.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/38.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Grumman TBF Avenger... (-p237)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p237", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'k')
                      {
                      printf ("\n\nYou Selected the Lockheed P38F Lightning.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/39.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Lockheed P38F Lightning... (-p255)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p255", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'l')
                      {
                      printf ("\n\nYou Selected the Lockheed P38L Lightning.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/40.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Lockheed P38L Lightning... (-p213)...\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p213", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'm')
                      {
                      printf ("\n\nYou Selected the Martin B26 Marauder.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/41.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Martin B26 Marauder... (-p224)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p224", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'n')
                      {
                      printf ("\n\nYou Selected the North American B25 Mitchell.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/42.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate North American B25 Mitchell... (-p223)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p223", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'o')
                      {
                      printf ("\n\nYou Selected the North American P51B Mustang.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/43.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate North American P51B Mustang... (-p252)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p252", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'p')
                      {
                      printf ("\n\nYou Selected the North American P51D Mustang.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/44.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate North American P51D Mustang... (-p215)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p215", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'q')
                      {
                      printf ("\n\nYou Selected the Republic P47B Thunderbolt.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/45.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Republic P47B Thunderbolt... (-p253)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p253", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'r')
                      {
                      printf ("\n\nYou Selected the Republic P47D Thunderbolt.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/46.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Republic P47D Thunderbolt... (-p214)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p214", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 's')
                      {
                      printf ("\n\nYou Selected the Vought F4u Corsair.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/47.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Vought F4u Corsair... (-p211)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p211", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 't')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'g':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nThe Aircraft of the USSR:\n\n");
                   printf ("a    Ilyushin IL2 Sturmovik\n");
                   printf ("b    Lavochkin LA5 Fantail\n");
                   printf ("c    Lavochkin LA7 Fin\n");
                   printf ("d    Polykarpov I-16\n");
                   printf ("e    Yakovlev Yak1\n");
                   printf ("f    Yakovlev Yak9\n\n");
                   printf ("g    Return to Main Menu\n\n");
                   printf ("\nEnter your choice from listed menu: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the Ilyushin IL2 Sturmovik.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/48.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Ilyushin IL2 Sturmovik... (-p228)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p228", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the Lavochkin LA5 Fantail.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/49.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Lavochkin LA5 Fantail... (-p226)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p226", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\n\nYou Selected the Lavochkin LA7 Fin.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/50.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Lavochkin LA7 Fin... (-p227)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p227", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'd')
                      {
                      printf ("\n\nYou Selected the Polykarpov I-16.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/51.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Polykarpov I-16... (-p208)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p208", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'e')
                      {
                      printf ("\n\nYou Selected the Yakovlev Yak1.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/52.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Yakovlev Yak1... (-p233)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p233", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'f')
                      {
                      printf ("\n\nYou Selected the Yakovlev Yak9.\n\n");
                      printf ("\nWould you like to:\n\n"); sleep (1);
                      printf ("   1: Learn about this airplane from its ad-free, high-speed web page\n      with a rendered image, tabular text description, and links to\n      online documentary videos?\n\n");
                      printf ("   or:\n\n");
                      printf ("   2: Select this aircraft for flight?\n\n");
                      printf ("Enter 1 or 2: ");
                      MultiMediaYN = tolower(getchar());
                      getchar();
                      if (MultiMediaYN == '1')
                         {
                         system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Planes/53.htm > /dev/null");
                         system ("clear");
                         }
                      else if (MultiMediaYN == '2')
                         {
                         printf ("\nConfiguring command line to activate Yakovlev Yak9... (-p218)\n\n");
                         sleep (1);
                         strncat (CommandLine, " -p218", 7);
                         }
                      else
                         {
                         printf ("Your choice was not recognized. Returning to main menu...");
                         sleep (1);
                         }
                      }
                   else if (AircraftMenuChoice == 'g')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'h':
                   {
                   unsigned char AircraftMenuChoice;
                   printf ("\n\nNon-Historical (Whimsical) Aircraft:\n\n");
                   printf ("a    Whimsical Hawk\n");
                   printf ("b    Generic01\n\n");
                   printf ("c    Return to Main Menu\n\n");
                   printf ("\nEnter a, b, or c: ");
                   AircraftMenuChoice = tolower(getchar());
                   getchar();
                   if (AircraftMenuChoice == 'a')
                      {
                      printf ("\n\nYou Selected the Whimsical Hawk.\n\n");
                      printf ("\nConfiguring command line to activate Whimsical Hawk...\n\n");
                      sleep (1);
                      strncat (CommandLine, " -p201", 7);
                      }
                   else if (AircraftMenuChoice == 'b')
                      {
                      printf ("\n\nYou Selected the Generic01.\n\n");
                      printf ("\nConfiguring command line to activate Generic01...\n\n");
                      sleep (1);
                      strncat (CommandLine, " -p249", 7);
                      }
                   else if (AircraftMenuChoice == 'c')
                      {
                      printf ("\nReturning to main menu....\n\n");
                      sleep (1);
                      break;
                      }
                   else
                      {
                      printf ("\nYour choice is not available.\n\n");
                      printf ("Returning to Main Menu...\n\n");
                      sleep (1);
                      }
                   break;
                   }
                case 'i':
                   {
                   system ("firefox --new-instance --private-window  https://askmisterwizard.com/2019/LinuxAirCombat/LAC%20Aircraft.htm  > /dev/null");
                   system ("clear");
                   }
                case 'j':
                   {
                   printf ("\nReturning to main menu....\n\n");
                   sleep (1);
                   break;
                   }
                default:
                   {
                   printf ("\nInvalid choice. Returning to main menu.\n\n");
                   sleep (1);
                   break;
                   }
                }
             }













   void ChooseRealm()
   {
   char *RealmEntry;
   char RealmEntryLength;
   int Realm;
   size_t bufsize = 32;
   RealmEntry = (char *)malloc(bufsize * sizeof(char));
   if( RealmEntry == NULL)
     {
     perror("Unable to allocate RealmEntry");
     exit(1);
     }
   printf ("\n\nLAC Divides users and missions into 32 distinct realms. All users participating\n");
   printf ("in their chosen realm are completely isolated from any users participating in any of\n");
   printf ("the other realms. When this LacMenuLauncher version was created in 2023, the online\n");
   printf ("LAC community was small and most users chose Realm 1.\n\n");
   printf ("\n\nENTER DESIRED REALM (From 0 TO 31) ");
   getline(&RealmEntry,&bufsize,stdin);
   RealmEntryLength = strlen(RealmEntry);
   strncat (CommandLine, " -r", 4);
   Realm = atoi(RealmEntry);
   printf ("\nRequested Realm = %d.\n", Realm);
   sleep (1);
   if (Realm > 31)
      {
      printf ("\n\nOnly Realms from 0 to 31 are valid.\n\n");
      printf ("\n\nReturning to main menu....\n\n");
      sleep (1);
      return;
      }
   else if (Realm == 0)
      {
      printf ("\nRealm 0 is not used much anymore. The replay blokes previously seen\n");
      printf ("in Realm 0 are now seen in Realm 1.\n");
      }
   else if (Realm == 1)
      {
      printf ("\nRealm 1 is our most popular. Within Network Battle 02, Network Battle 03, and\n");
      printf ("Peabody's Mission of Realm 1, the LAC Server inserts Replay Bloke players to\n");
      printf ("ensure a great experience even if no other live, human players are participating.\n");
      }
   if (Realm%2)
      {
      printf ("\nThis is an odd-numbered Realm. LAC's server gives higher bandwidth and higher\n");
      printf ("priority to these realms.\n\n");
      }
   else
      {
      printf ("\nThis is an even-numbered Realm. LAC's server gives lower bandwidth and lower\n");
      printf ("priority to these realms.\n");
      }
   printf ("\nConfiguring command line to set Realm %d as requested...\n\n", Realm);
   printf ("Press <ENTER> to continue: ");
   getchar();
   if (RealmEntryLength == 2)
      {
      strncat (CommandLine, RealmEntry, 1);
      }
   else if (RealmEntryLength == 3)
      {
      strncat (CommandLine, RealmEntry, 2);
      }
   else
      {
      printf ("\n\nPlease enter no more than two characters.\n\n");
      sleep (3);
      }
   }


void ChooseTeam()
   {
   unsigned char TeamCharacter;
   printf("\nChoose Team Affiliation. Enter b for BlueTeam or r for RedTeam: ");
   TeamCharacter = tolower(getchar());
   if (TeamCharacter == 'b')
      {
      printf ("\n\nYou chose BlueTeam. Appending -tb to command line...\n\n");
      strncat (CommandLine, " -tb", 5);
      sleep (1);
      }
   else if (TeamCharacter == 'r')
      {
      printf ("\n\nYou chose RedTeam. Appending -tr to command line...\n\n");
      strncat (CommandLine, " -tr", 5);
      sleep (1);
      }
   else
      {
      printf ("\nInvalid Team designator.\n\n");
      printf ("Returning to main menu...\n\n");
      sleep(1);
      }
   getchar();
   printf ("\n\n");
   }


void ChooseLaunchPoint()
   {
   char StartLocation;
   printf ("\nSpecify 1 of 3 Mission Start locations as follows:\n\n");
   printf ("   1   Near the enemy,\n");
   printf ("   2   Farther Out, or\n");
   printf ("   3   Even farther out\n\n");
   printf ("   4   Return to Main Menu\n\n");
   printf ("Enter 1, 2, or 3: ");
   StartLocation = tolower(getchar());
   getchar();
   if (StartLocation == '1')
      {
      printf("\nAppending a new command line parameter to specify initial start location close to enemy (-i1).\n");
      strncat (CommandLine, " -i", 4);
      strncat (CommandLine, "1", 2);
      }
   else if (StartLocation == '2')
      {
      printf("\nAppending a new command line parameter to specify initial start location as FARTHER OUT (-i2).\n");
      strncat (CommandLine, " -i", 4);
      strncat (CommandLine, "2", 2);
      }
   else if(StartLocation == '3')
      {
      printf("\nAppending a new command line parameter to specify initial start location as EVEN FARTHER OUT (-i3).\n");
      strncat (CommandLine, " -i", 4);
      strncat (CommandLine, "3", 2);
      }
   else if (StartLocation == '4')
      {
      printf ("\n\nReturning to Main Menu....\n\n");
      sleep (1);
      return;
      }
   else
      {
      printf ("\n\nERROR. Please limit Start locations to 1, 2, or 3.\n");
      sleep (3);
      }
   sleep (1);
   printf ("\n");
   }


void ChooseCommunityHandle()
   {
   char *CommunityHandleEntry;
   char CommunityHandleUppercase[32];
   char CommunityHandleSize;
   size_t bufsize = 32;
   CommunityHandleEntry = (char *)malloc(bufsize * sizeof(char));
   if( CommunityHandleEntry == NULL)
     {
     perror("Unable to allocate CommunityHandleEntry");
     exit(1);
     }
   printf ("\n\nYour CommunityHandle is the name by which you will be known among other\n");
   printf ("LAC players. Online players will see your CommunityHandle displayed on their\n");
   printf ("cockpit instruments when they select you as their target. If you install mumble\n");
   printf ("for voice communication, your CommunityHandle will also be used as your mumble\n");
   printf ("user name.\n\n");
   printf ("\nENTER DESIRED COMMUNITYHANDLE (UP TO 8 CHARACTERS): ");
   getline(&CommunityHandleEntry,&bufsize,stdin);
   CommunityHandleSize = strlen(CommunityHandleEntry);
   printf ("\nConfiguring command line to set CommunityHandle as requested...\n\n");
   if (CommunityHandleSize >=10)
      {
      printf ("ERROR: Please limit CommunityHandles to 8 characters or less.\n\n");
      sleep (1);
      return;
      }
   sleep(1);
   // Convert CommunityHandleEntry to uppercase in CommunityHandleUpperCase[]
   for (int i = 0; CommunityHandleEntry[i] != '\0'; i++)
      {
      CommunityHandleUppercase[i] = tolower(CommunityHandleEntry[i]);
      }
   strncat (CommandLine, " -w", 4);
   strncat (CommandLine, CommunityHandleUppercase, --CommunityHandleSize);
   }


void ChooseMission()
   {
   unsigned char SelectedMission;
   unsigned char MultiMediaYN;
   printf ("SELECT A MISSION:\n\n");
   printf ("a    OFFLINE TUTORIAL 1: FLIGHT BASICS\n");
   printf ("b    OFFLINE TUTORIAL 2: AIR TO GROUND\n");
   printf ("c    OFFLINE TUTORIAL 3: FIGHTERS\n");
   printf ("d    OFFLINE TUTORIAL 4: FREE FLIGHT\n\n");
   printf ("e    NETWORK H2H (2 PLAYERS)\n");
   printf ("f    NETWORK BATTLE 01\n");
   printf ("g    NETWORK BATTLE 02\n");
   printf ("h    NETWORK BATTLE 03\n");
   printf ("i    BETA TEST: HYRUM'S NETWORK MISSION\n");
   printf ("j    BLAKE'S NETWORK MISSION\n");
   printf ("k    PEABODY'S NETWORK MISSION\n");
   printf ("l    BETA TEST: NETWORK BATTLE 07\n");
   printf ("m    BETA TEST: NETWORK BATTLE 08\n");
   printf ("n    BETA TEST: NETWORK BATTLE 09\n");
   printf ("o    BETA TEST: NETWORK BATTLE 10\n\n");
   printf ("p    DESIGNATE NO DEFAULT MISSION. (RESTORES LAC'S LEGACY MENUS.)\n\n");
   printf ("q    RETURN TO MAIN MENU.\n\n");
   printf ("Choose a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, or q: ");
   SelectedMission = tolower(getchar());
   getchar();
   switch (SelectedMission)
      {
      case 'a':
         {
         printf ("\n\nYou chose OFFLINE TUTORIAL 1: FLIGHT BASICS.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/08.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to TUTORIAL 1: FLIGHT BASICS (-n8).\n\n");
            sleep (1);
            strncat (CommandLine, " -n8", 5);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'b':
         {
         printf ("\n\nYou chose OFFLINE TUTORIAL 2: AIR TO GROUND.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/12.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to TUTORIAL 2: AIR TO GROUND (-n12).\n\n");
            sleep (1);
            strncat (CommandLine, " -n12", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'c':
         {
         printf ("\n\nYou chose OFFLINE TUTORIAL 3: FIGHTERS.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/10.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to TUTORIAL 3: FIGHTERS (-n10).\n\n");
            sleep (1);
            strncat (CommandLine, " -n10", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'd':
         {
         printf ("\n\nYou chose OFFLINE TUTORIAL 4: FREE FLIGHT.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/31.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to TUTORIAL 4: FREE FLIGHT (-n31).\n\n");
            sleep (1);
            strncat (CommandLine, " -n31", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'e':
         {
         printf ("\n\nYou chose NETWORK H2H (2 PLAYERS).\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/32.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK H2H (2 PLAYERS) (-n32).\n\n");
            sleep (1);
            strncat (CommandLine, " -n32", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'f':
         {
         printf ("\n\nYou chose NETWORK BATTLE 01.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/20.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 01 (-n20).\n\n");
            sleep (1);
            strncat (CommandLine, " -n20", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'g':
         {
         printf ("\n\nYou chose NETWORK BATTLE 02.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/21.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 02 (-n21).\n\n");
            sleep (1);
            strncat (CommandLine, " -n21", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'h':
         {
         printf ("\n\nYou chose NETWORK BATTLE 03.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/23.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 03 (-n23).\n\n");
            sleep (1);
            strncat (CommandLine, " -n23", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'i':
         {
         printf ("\n\nYou chose HYRUM'S MISSION.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/24.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to HYRUM'S MISSION (-n24).\n\n");
            sleep (1);
            strncat (CommandLine, " -n24", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'j':
         {
         printf ("\n\nYou chose BLAKE'S MISSION.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/25.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to BLAKE'S MISSION (-n25).\n\n");
            sleep (1);
            strncat (CommandLine, " -n25", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'k':
         {
         printf ("\n\nYou chose PEABODY'S MISSION.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/26.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to PEABODY'S MISSION (-n26).\n\n");
            sleep (1);
            strncat (CommandLine, " -n26", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'l':
         {
         printf ("\n\nYou chose NETWORK BATTLE 07.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/27.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 07 (-n27).\n\n");
            sleep (1);
            strncat (CommandLine, " -n27", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'm':
         {
         printf ("\n\nYou chose NETWORK BATTLE 08.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/28.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 08 (-n28).\n\n");
            sleep (1);
            strncat (CommandLine, " -n28", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'n':
         {
         printf ("\n\nYou chose NETWORK BATTLE 09.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/29.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 09 (-n29).\n\n");
            sleep (1);
            strncat (CommandLine, " -n29", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'o':
         {
         printf ("\n\nYou chose NETWORK BATTLE 10.\n\n");
         printf ("\nWould you like to:\n\n"); sleep (1);
         printf ("   1: Just check online for multimedia about this mission? or...\n");
         printf ("   2: Select this as your current Default Mission?\n\n");
         printf ("Enter 1 or 2: ");
         MultiMediaYN = tolower(getchar());
         getchar();
         if (MultiMediaYN == '1')
            {
            system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/Missions/30.htm > /dev/null");
            system ("clear");
            }
         else if (MultiMediaYN == '2')
            {
            printf ("\nAppending a new command line parameter to set DefaultMission to NETWORK BATTLE 10 (-n30).\n\n");
            sleep (1);
            strncat (CommandLine, " -n30", 6);
            }
         else
            {
            printf ("Your choice was not recognized. Returning to main menu...");
            sleep (1);
            }
         break;
         }
      case 'p':
         {
         printf("\nAppending a new command line parameter to disable DefaultMission logic and activate LAC's legacy menus (-n0).\n");
         strncat (CommandLine, " -n0", 5);
         break;
         }
      case 'q':
         {
         printf ("\n\nReturning to main menu...\n\n");
         sleep (1);
         break;
         }
      default:
         {
         printf ("\n\nYour selection is not valid.\n\n");
         printf ("Returning to main menu....\n");
         sleep (1);
         break;
         }
      }
   }


void ExecuteLac()
   {
   int ReturnFromSystem = 0;
   printf ("\n\nInvoking Linux Air Combat...\n");
   sleep (1);
   system(CommandLine); // command line arguments can be appended as one would hope!
   if(ReturnFromSystem)
     {
     printf("\nUnable to open process.\n");
     sleep (1);
     }
   }


void ResetCommandLine()
   {
   printf ("\nResetting the command line...\n\n");
   sleep (2);
   strncpy (CommandLine, "lac", 4);
   }


void WebDisplayActivePlayers()
  {
  system ("firefox  --newinstance --private-window https://askmisterwizard.com/2019/LinuxAirCombat/LacCurrentOnlinePlayerList.htm > /dev/null");
  system ("clear");
  }
