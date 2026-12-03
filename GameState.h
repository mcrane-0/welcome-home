#pragma once

#include <string>
#include <vector>
//#include "OutputScreens.h"
//#include "Animation.h"
#include "Rooms.h"
#ifdef __APPLE__
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;

class GameState
{
    public:
     enum class RoomName
 {
        RoomList,
        LowPowerList,
        CameraScreen,
        FlightDeck,
        FlightDeckIntro,
        CrewQuarters,
        BriefingRoom,
        BriefingRoomIntro,
        Airlock,
        MessHall,
        MessHallBreakerBox,
        FuelStorage,
        MedBay,
        Lifeboat,
        EngineRoom,
        DockingHub,
        ExerciseRoom,
        ObservationDome,
        CargoBay,
        ResearchLab,
        Hallway,
        HydroFarm,
        Inventory,
        Exit,

 };
    enum class ItemName //separate Items class
 {
        Fuel,
        KeycardFuelStorage,//found in fuel storage, grants access to docking hub, 
        //docking hub has puzzle that will reveal PIN to access EngineRoom
        Note1,
        Note2,
        Note25,
        Note3,
        Note4,
        Note5,
        
        
 };
        GameState();
        void setPlayerName(const string& name, GameState& state);
        const string& getPlayerName(GameState& state) const;
        bool powerRestored;
        bool breakerSwitches[6];
        bool lowPowerMode;
        bool enteredEngineRoom;
        bool enteredMessHall;

        //GameState Items
        void lowFuelMode(GameState& state);
        void fuelConsumed(GameState& state);
        void restoreFuelMode(GameState& state);
        int fuelPlayer;
        int fuelGenerator;
        void refillPlayer(GameState& state);
        int getFuelPlayer(GameState& state);
        void setFuelGenerator(int fuel, GameState& state);
        void refillGenerator(GameState& state);
        int getFuelGenerator(GameState& state);
       string exit;

        //Rooms
        vector<RoomName> unlockedRooms;//do .reserve(50) for 50 rooms i think
        vector<RoomName> unlockedRoomsBackup;

        void unlockRoom(RoomName room, GameState& state);
        RoomName getCurrentRoom(GameState& state) const;
        bool isRoomUnlocked(RoomName room, GameState& state) const;
        void setCurrentRoom(const RoomName& newRoom, GameState& state);
        void exitRoom(GameState& state);
        void enterRoom(const RoomName& room, GameState& state);
        void selectCameraScreen1(GameState& state);
        void selectCameraScreen2(GameState& state);

        //Items
        vector<ItemName> unlockedItems;//do .reserve(50) for 50 rooms i think
        void unlockItem(ItemName item, GameState& state);
        bool isItemUnlocked(ItemName item, GameState& state) const;
        string ItemNameAsString(ItemName item, GameState& state);
        void callItemFunction(ItemName item, GameState& state);


        //~();

    private:
        //OutputScreens outscr;
       // Animation ani;
       string playerName;
       Rooms roomObj;
       RoomName currentRoom;
       


};
