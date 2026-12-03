#pragma once

#include <string>
#include <vector>
#include "Animation.h"

#ifdef __APPLE__
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;
class GameState;
/*
There is currently a bug, where sometimes, after reading the menu in briefing room
the player is prompted to enter the passphrase in flight deck
*/
class Rooms{
    private:
        Animation ani;
    public:
        Rooms();
        //~Rooms();

        string airlockArt;
        string crewQuartersArt;
        string dockingHubArt;
        string hallwayArt;
        string observationDomeArt;

        
        void setEcho(bool echoState);//setEcho(true) enables cursor and echo, (false) disables both
        void flushPendingKeystrokes();//remove user input from buffer
        void resizeConsole();

        void intro();
        void flightDeckIntro(GameState& state);
        void crewQuarters(GameState& state);
        void briefingRoomIntro(GameState& state);
        void airlock(GameState& state);
        void messHall(GameState& state);
        void messHallBreakerBox(GameState& state);
        string flightDeck(GameState& state);
        void fuelStorage(GameState& state);
        // void medBay(GameState& state);
        void lifeboat(GameState& state);
        void engineRoom(GameState& state);
        void dockingHub(GameState& state);
        // void exerciseRoom(GameState& state);
        void observationDome(GameState& state);
        // void cargoBay(GameState& state);
        // void researchLab(GameState& state);
        void hallway(GameState& state);
        // void hydroFarm(GameState& state);
        //I think we should name the game Welcome Home
        /*NOTE TO MILES: 
        I may need help deciding the best way to create the inventory room
        I already have the logic for inspecting items in Items.cpp
        but am undecided in how we should present the list of
        available items in inventory
        */
        void researchLab(GameState& state);
        void cargoBay(GameState&state);
        void hydroFarm(GameState&state);
        void exerciseRoom(GameState&state);
        void medBay(GameState& state);

        char cameraScreen(int page, int camerasAvailable, string bottomText, GameState& state);
        char cameraScreen(int page, int camerasAvailable, GameState& state);
        char cameraScreen(GameState& state);
        void breakerBox(bool switches[6], bool solved);
        void inventory(GameState& state);
        
        void roomList(GameState& state);
        void lowPowerList(GameState& state);
        
};