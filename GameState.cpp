
#include <string>
#include <vector>
#include <algorithm>
//#include "OutputScreens.h"
//#include "Animation.h"
#include "GameState.h"
#include "Rooms.h"
#include "Items.h"
#ifdef __APPLE__
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;

        //OutputScreens outscr;
        Animation aniObj;  
        Items itemObj; 
        const int FUELPLAYERMAX = 30;
        const int FUELGENERATORMAX = 20;
  

    GameState::GameState()
    {
        exit = "";
        currentRoom = GameState::RoomName::RoomList;//GameState::RoomName::Exit;//
        fuelPlayer = 0;
        fuelGenerator = 9999;//when engine room is unlocked, set to
        // 0 to introduce mechanic, and reward player with key item
        powerRestored = false;
        lowPowerMode = false;
        enteredEngineRoom = false;
        enteredMessHall = false;
        breakerSwitches[0] = true; breakerSwitches[1] = true; breakerSwitches[2] = true; breakerSwitches[3] = false; breakerSwitches[4] = false; breakerSwitches[5] = true; // A, B, C, D, E, F    true = ON, false = OFF
        unlockedRooms.reserve(50);
        unlockedRooms = {GameState::RoomName::CrewQuarters, GameState::RoomName::BriefingRoomIntro, GameState::RoomName::Airlock, GameState::RoomName::FlightDeckIntro,};
        unlockedRoomsBackup.reserve(50);
        unlockedRoomsBackup = {GameState::RoomName::CrewQuarters, GameState::RoomName::BriefingRoomIntro, GameState::RoomName::Airlock, GameState::RoomName::FlightDeckIntro,};
        unlockedItems.reserve(15);
        unlockedItems = {};
    }

    void GameState::fuelConsumed(GameState& state)
        {            
            if (powerRestored)
                {
                    if (fuelGenerator > 0)
                    {--fuelGenerator;}
                    else
                    {lowFuelMode(state);}
                }
        }

        void GameState::lowFuelMode(GameState& state)
        {
            lowPowerMode = true;
            powerRestored = false;
            breakerSwitches[0] = false;
            breakerSwitches[1] = false;
            breakerSwitches[2] = false;
            breakerSwitches[3] = false; 
            breakerSwitches[4] = false;
            breakerSwitches[5] = false;
            unlockedRoomsBackup = unlockedRooms;
            unlockedRooms = {GameState::RoomName::MessHall, GameState::RoomName::FuelStorage, GameState::RoomName::EngineRoom, GameState::RoomName::DockingHub};
            enterRoom(GameState::RoomName::LowPowerList, state);
        }

        void GameState::restoreFuelMode(GameState& state)
        {
            if (lowPowerMode)
            {
                unlockedRooms = unlockedRoomsBackup;
            }
            lowPowerMode = false;
            powerRestored = true;
            unlockedRoomsBackup = {};
        }


    //Items
        void GameState::setPlayerName(const string& name, GameState& state)
        {
            playerName = name;
        }
        const string& GameState::getPlayerName(GameState& state) const
        {
            return playerName;
        }
        void GameState::refillPlayer(GameState& state)
        {
            fuelPlayer = FUELPLAYERMAX;          
        }
        int GameState::getFuelPlayer(GameState& state) 
        {
            return fuelPlayer;
        }
        void GameState::refillGenerator(GameState& state)
        {
            while (fuelGenerator < FUELGENERATORMAX && fuelPlayer > 0)
            {
                --fuelPlayer;
                ++fuelGenerator;
            }
        }
        int GameState::getFuelGenerator(GameState& state) 
        {
            return fuelGenerator;
        }
        void GameState::setFuelGenerator(int fuel, GameState& state)
        {
            fuelGenerator = fuel;
        }

        void GameState::unlockItem(ItemName item, GameState& state)
        {
            if (!isItemUnlocked(item, state))
            {unlockedItems.emplace_back(item);}
        }
        bool GameState::isItemUnlocked(ItemName item, GameState& state) const
        {
            return std::find(unlockedItems.begin(), unlockedItems.end(), item) != unlockedItems.end();
        }
        string GameState::ItemNameAsString(ItemName item, GameState& state){
            switch (item){
                case (GameState::ItemName::Fuel):{
                    return "Fuel";
                    break;
                }
                case (GameState::ItemName::KeycardFuelStorage):{
                    return "Keycard";
                    break;
                }
                case (GameState::ItemName::Note1):{
                    return "Note 1";
                    break;
                }
                case (GameState::ItemName::Note2):{
                    return "Note 2";
                    break;
                }
                case (GameState::ItemName::Note25):{
                    return "Note 2.5";
                    break;
                }
                case (GameState::ItemName::Note3):{
                    return "Note 3";
                    break;
                }
                case (GameState::ItemName::Note4):{
                    return "Note 4";
                    break;
                }
                case (GameState::ItemName::Note5):{
                    return "Note 5";
                    break;
                }
                default:{
                    return "Item";
                }
            }
        }
        void GameState::callItemFunction(ItemName item, GameState& state){
            switch (item){
                case (GameState::ItemName::Fuel):{
                    itemObj.fuelGauge(state);
                    break;
                }
                case (GameState::ItemName::KeycardFuelStorage):{
                    itemObj.keycardFuelStorage(state);
                    break;
                }
                case (GameState::ItemName::Note1):{
                    itemObj.note1(state);
                    break;
                }
                case (GameState::ItemName::Note2):{
                    itemObj.note2(state);
                    break;
                }
                case (GameState::ItemName::Note25):{
                    itemObj.note25(state);
                    break;
                }
                case (GameState::ItemName::Note3):{
                    itemObj.note3(state);
                    break;
                }
                case (GameState::ItemName::Note4):{
                    itemObj.note4(state);
                    break;
                }
                case (GameState::ItemName::Note5):{
                    itemObj.note5(state);
                    break;
                }
                default:{
                    aniObj.centeredTyping({"BRUH THIS IS A BUG"});
                }
            }
        }


    //Rooms
    GameState::RoomName GameState::getCurrentRoom(GameState& state) const{return GameState::currentRoom;}
    bool GameState::isRoomUnlocked(RoomName room, GameState& state) const
    {
        return std::find(unlockedRooms.begin(), unlockedRooms.end(), room) != unlockedRooms.end();
    }
    void GameState::unlockRoom(GameState::RoomName room, GameState& state)
    {
        if (!isRoomUnlocked(room, state))
        {GameState::unlockedRooms.emplace_back(room);}
    }
    void GameState::setCurrentRoom(const GameState::RoomName& newRoom, GameState& state){currentRoom = newRoom;}

    void GameState::exitRoom(GameState& state)
    {
        aniObj.flushPendingKeystrokes();
        switch (currentRoom)
        {
        case GameState::RoomName::Exit:
        {

            break;
        }
        case GameState::RoomName::MessHallBreakerBox:
        case GameState::RoomName::LowPowerList:
        case GameState::RoomName::FlightDeck:
        case GameState::RoomName::CrewQuarters:
        case GameState::RoomName::BriefingRoom:
        case GameState::RoomName::Airlock:
        case GameState::RoomName::MessHall:
        case GameState::RoomName::FlightDeckIntro:
        case GameState::RoomName::BriefingRoomIntro:
        case GameState::RoomName::RoomList:
        case GameState::RoomName::FuelStorage:
        case GameState::RoomName::ResearchLab:
        case GameState::RoomName::CargoBay:
        case GameState::RoomName::HydroFarm:
        case GameState::RoomName::ExerciseRoom:
        case GameState::RoomName::MedBay:
        case GameState::RoomName::Lifeboat:
        case GameState::RoomName::CameraScreen:
        case GameState::RoomName::DockingHub:
        case GameState::RoomName::EngineRoom:
        case GameState::RoomName::Hallway:
        case GameState::RoomName::ObservationDome:
        case GameState::RoomName::Inventory:
            if (!powerRestored && !lowPowerMode)
                  {enterRoom(GameState::RoomName::RoomList, state);}            
                else if (!powerRestored && lowPowerMode)
                {
                    {enterRoom(GameState::RoomName::LowPowerList, state);}
                }
                else
                {
                  enterRoom(GameState::RoomName::CameraScreen, state);
                  //enterRoom(GameState::RoomName::RoomList);
                }
            break;
        default:
                aniObj.centeredTyping({"THIS IS A BUG BRUH"});
                break;
            }
        }

    void GameState::enterRoom(const GameState::RoomName& room, GameState& state)
    {
        switch (room)
        {
            case GameState::RoomName::CameraScreen:
            {
                
                setCurrentRoom(GameState::RoomName::CameraScreen, state);
                fuelConsumed(state);
                selectCameraScreen1(state);
                break;
            }
            case GameState::RoomName::RoomList:
            {
                setCurrentRoom(GameState::RoomName::RoomList, state);
                fuelConsumed(state);
                roomObj.roomList(state);
                break;
            }
            case GameState::RoomName::LowPowerList:
            {
                setCurrentRoom(GameState::RoomName::LowPowerList, state);
                roomObj.lowPowerList(state);
                break;
            }
            case GameState::RoomName::FlightDeck:
            {
                setCurrentRoom(GameState::RoomName::FlightDeck, state);
                fuelConsumed(state);
                state.exit = roomObj.flightDeck(state);
                break;
            }
            case GameState::RoomName::FlightDeckIntro:
            {
                setCurrentRoom(GameState::RoomName::FlightDeckIntro, state);
                fuelConsumed(state);
                roomObj.flightDeckIntro(state);
                break;
            }
            case GameState::RoomName::CrewQuarters:
            {
                setCurrentRoom(GameState::RoomName::CrewQuarters, state);
                fuelConsumed(state);
                roomObj.crewQuarters(state);
                break;
            }
            case GameState::RoomName::BriefingRoom:
            {
                setCurrentRoom(GameState::RoomName::BriefingRoom, state);
                fuelConsumed(state);
                //roomObj.briefingRoom(state);
                break;
            }
            case GameState::RoomName::BriefingRoomIntro:
            {
                setCurrentRoom(GameState::RoomName::BriefingRoomIntro, state);
                fuelConsumed(state);
                roomObj.briefingRoomIntro(state);
                break;
            }
            case GameState::RoomName::Airlock:
            {
                setCurrentRoom(GameState::RoomName::Airlock, state);
                fuelConsumed(state);
                roomObj.airlock(state);
                break;
            }
            case GameState::RoomName::MessHall:
            {
                setCurrentRoom(GameState::RoomName::MessHall, state);
                fuelConsumed(state);
                roomObj.messHall(state);
                break;
            }
            case GameState::RoomName::MessHallBreakerBox:
            {
                setCurrentRoom(GameState::RoomName::MessHallBreakerBox, state);
                roomObj.messHallBreakerBox(state);
                break;
            }
            case GameState::RoomName::FuelStorage:
            {
                setCurrentRoom(GameState::RoomName::FuelStorage, state);
                fuelConsumed(state);
                roomObj.fuelStorage(state);
                break;
            }
            case GameState::RoomName::MedBay:
            {
                setCurrentRoom(GameState::RoomName::MedBay, state);
                fuelConsumed(state);
                roomObj.medBay(state);
                break;
            }
            case GameState::RoomName::Lifeboat:
            {
                setCurrentRoom(GameState::RoomName::Lifeboat, state);
                fuelConsumed(state);
                roomObj.lifeboat(state);
                break;
            }
            case GameState::RoomName::EngineRoom:
            {
                setCurrentRoom(GameState::RoomName::EngineRoom, state);
                fuelConsumed(state);
                roomObj.engineRoom(state);
                break;
            }
            case GameState::RoomName::DockingHub:
            {
                setCurrentRoom(GameState::RoomName::DockingHub, state);
                fuelConsumed(state);
                roomObj.dockingHub(state);
                break;
            }
            case GameState::RoomName::ExerciseRoom:
            {
                setCurrentRoom(GameState::RoomName::ExerciseRoom, state);
                fuelConsumed(state);
                roomObj.exerciseRoom(state);
                break;
            }
            case GameState::RoomName::ObservationDome:
            {
                setCurrentRoom(GameState::RoomName::ObservationDome, state);
                fuelConsumed(state);
                roomObj.observationDome(state);
                break;
            }
            case GameState::RoomName::CargoBay:
            {
                setCurrentRoom(GameState::RoomName::CargoBay, state);
                fuelConsumed(state);
                roomObj.cargoBay(state);
                break;
            }
            case GameState::RoomName::ResearchLab:
            {
                setCurrentRoom(GameState::RoomName::ResearchLab, state);
                fuelConsumed(state);
                roomObj.researchLab(state);
                break;
            }
            case GameState::RoomName::Hallway:
            {
                setCurrentRoom(GameState::RoomName::Hallway, state);
                fuelConsumed(state);
                roomObj.hallway(state);
                break;
            }
            case GameState::RoomName::HydroFarm:
            {
                setCurrentRoom(GameState::RoomName::HydroFarm, state);
                fuelConsumed(state);
                roomObj.hydroFarm(state);
                break;
            }
            case GameState::RoomName::Inventory:
            {
                setCurrentRoom(GameState::RoomName::Inventory, state);
                roomObj.inventory(state);
                break;
            }
            case GameState::RoomName::Exit:
            {
                setCurrentRoom(GameState::RoomName::Exit, state);
                break;
            }
        }
    }

    void GameState::selectCameraScreen1(GameState& state)
    {
                const string s = "SELECT A CAMERA";
                const string j = "JUMP TO PAGE: ?/2";
                int page1 = 1;
                int page2 = 2;

                int cameras6 = 6;
                int cameras7 = 7;
                int cameras8 = 8;
                /*if (state.isRoomUnlocked(GameState::RoomName::FlightDeckIntro, state)
                && state.isRoomUnlocked(GameState::RoomName::CrewQuarters, state)
                && state.isRoomUnlocked(GameState::RoomName::BriefingRoomIntro, state)
                && state.isRoomUnlocked(GameState::RoomName::Airlock, state) 
                && state.isRoomUnlocked(GameState::RoomName::MessHall, state)
                && !state.isRoomUnlocked(GameState::RoomName::FuelStorage, state))*/
                if (unlockedRooms.size() == 5)
                {
                    char ch5 = 'z';
                    while (ch5 != '1' && ch5 != '2' && ch5 != '3' && ch5 != '4' && ch5 != '5')
                    {
                        ch5 = roomObj.cameraScreen(state);
                        if (ch5 == '1' && !isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeckIntro, state);}
                        else if (ch5 == '1' && isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeck, state);}
                        else if (ch5 == '2')
                            {enterRoom(GameState::RoomName::CrewQuarters, state);}
                        else if (ch5 == '3' && !isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoomIntro, state);}
                        else if (ch5 == '3' && isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoom, state);}
                        else if (ch5 == '4')
                            {enterRoom(GameState::RoomName::Airlock, state);}
                        else if (ch5 == '5')
                            {enterRoom(GameState::RoomName::MessHall, state);}
                        else if ( ch5 == 'o' || ch5 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                    }
                }
                else if (unlockedRooms.size() == 6)
                {
                    char ch6 = 'z';
                    while (ch6 != '1' && ch6 != '2' && ch6 != '3' && ch6 != '4' && ch6 != '5' && ch6 != '6')
                        {
                            ch6 = roomObj.cameraScreen(page1, cameras6, s, state);
                        if (ch6 == '1' && !isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeckIntro, state);}
                        else if (ch6 == '1' && isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeck, state);}
                        else if (ch6 == '2')
                            {enterRoom(GameState::RoomName::CrewQuarters, state);}
                        else if (ch6 == '3' && !isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoomIntro, state);}
                        else if (ch6 == '3' && isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoom, state);}
                        else if (ch6 == '4')
                            {enterRoom(GameState::RoomName::Airlock, state);}
                        else if (ch6 == '5')
                            {enterRoom(GameState::RoomName::MessHall, state);}
                        else if (ch6 == '6')
                            {enterRoom(GameState::RoomName::Lifeboat, state);}
                        else if ( ch6 == 'o' || ch6 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                        }

                }
                else if (unlockedRooms.size() == 7)
                {
                    char ch7 = 'z';
                    while (ch7 != '1' && ch7 != '2' && ch7 != '3' && ch7 != '4' && ch7 != '5' && ch7 != '6' && ch7 != '7')
                    {
                            ch7 = roomObj.cameraScreen(page1, cameras7, s, state);
                        if (ch7 == '1' && !isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeckIntro, state);}
                        else if (ch7 == '1' && isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeck, state);}
                        else if (ch7 == '2')
                            {enterRoom(GameState::RoomName::CrewQuarters, state);}
                        else if (ch7 == '3' && !isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoomIntro, state);}
                        else if (ch7 == '3' && isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoom, state);}
                        else if (ch7 == '4')
                            {enterRoom(GameState::RoomName::Airlock, state);}
                        else if (ch7 == '5')
                            {enterRoom(GameState::RoomName::MessHall, state);}
                        else if (ch7 == '6')
                            {enterRoom(GameState::RoomName::Lifeboat, state);}
                        else if (ch7 == '7')
                            {enterRoom(GameState::RoomName::MedBay, state);}
                            else if ( ch7 == 'o' || ch7 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                    }
                }
                else if (unlockedRooms.size() == 8)
                {
                    char ch8 = 'z';
                    while (ch8 != '1' && ch8 != '2' && ch8 != '3' && ch8 != '4' && ch8 != '5' && ch8 != '6' && ch8 != '7' && ch8 != '8')
                    {
                            ch8 = roomObj.cameraScreen(page1, cameras8, s, state);
                        if (ch8 == '1' && !isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeckIntro, state);}
                        else if (ch8 == '1' && isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeck, state);}
                        else if (ch8 == '2')
                            {enterRoom(GameState::RoomName::CrewQuarters, state);}
                        else if (ch8 == '3' && !isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoomIntro, state);}
                        else if (ch8 == '3' && isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoom, state);}
                        else if (ch8 == '4')
                            {enterRoom(GameState::RoomName::Airlock, state);}
                        else if (ch8 == '5')
                            {enterRoom(GameState::RoomName::MessHall, state);}
                        else if (ch8 == '6')
                            {enterRoom(GameState::RoomName::Lifeboat, state);}
                        else if (ch8 == '7')
                            {enterRoom(GameState::RoomName::MedBay, state);}
                        else if (ch8 == '8')
                            {enterRoom(GameState::RoomName::FuelStorage, state);}
                            else if ( ch8 == 'o' || ch8 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                    }
                }
                else if (unlockedRooms.size() > 8 && unlockedRooms.size() < 17)
                {
                    char chNext = 'z';
                    while (chNext != '1' && chNext != '2' && chNext != '3' && chNext != '4' && chNext != '5' && chNext != '6' && chNext != '7' && chNext != '8')
                    {
                            chNext = roomObj.cameraScreen(page1, cameras8, s, state);
                        if (chNext == '1' && !isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeckIntro, state);}
                        else if (chNext == '1' && isRoomUnlocked(GameState::RoomName::FlightDeck, state))
                            {enterRoom(GameState::RoomName::FlightDeck, state);}
                        else if (chNext == '2')
                            {enterRoom(GameState::RoomName::CrewQuarters, state);}
                        else if (chNext == '3' && !isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoomIntro, state);}
                        else if (chNext == '3' && isRoomUnlocked(GameState::RoomName::BriefingRoom, state))
                            {enterRoom(GameState::RoomName::BriefingRoom, state);}
                        else if (chNext == '4')
                            {enterRoom(GameState::RoomName::Airlock, state);}
                        else if (chNext == '5')
                            {enterRoom(GameState::RoomName::MessHall, state);}
                        else if (chNext == '6')
                            {enterRoom(GameState::RoomName::Lifeboat, state);}
                        else if (chNext == '7')
                            {enterRoom(GameState::RoomName::MedBay, state);}
                        else if (chNext == '8')
                            {enterRoom(GameState::RoomName::FuelStorage, state);}
                        else if ( chNext == 'o' || chNext == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                        else if (chNext == 'n' || chNext == 'N')
                        {
                            selectCameraScreen2(state);
                        }
                        else if (chNext == 'j' || chNext == 'J')
                        {
                            chNext = roomObj.cameraScreen(page1, cameras8, j, state);
                            switch (chNext)
                            {
                                case '2':
                                {
                                    selectCameraScreen2(state);
                                    break;
                                }
                                default:
                                {
                                    chNext = 'z';
                                    break;
                                }
                            }
                        }
                    }

                }
    }

    //[1] = "Docking Hub"; [2] = "Exercise Room"; [3] = "Engine Room"; [4] = "Observation Dome"; 
    //[5] = "Cargo Bay"; [6] = "Research Lab"; [7] = "Hallway 1"; [8] = "Hydro Farm"; 
    void GameState::selectCameraScreen2(GameState& state)
    {
                const string s = "SELECT A CAMERA";
                const string j = "JUMP TO PAGE: ?/";
                int page1 = 1;
                int page2 = 2;
                string exit = "";


                int cameras1 = 1;
                int cameras2 = 2;
                int cameras3 = 3;
                int cameras4 = 4;
                int cameras5 = 5;
                int cameras6 = 6;
                int cameras7 = 7;
                int cameras8 = 8;

               
                setCurrentRoom(GameState::RoomName::CameraScreen, state);
                if (unlockedRooms.size() == 9)
                {
                    char ch1 = 'z';
                    while (ch1 != '1' /*&& exit != "exit"*/)
                    {
                    ch1 = roomObj.cameraScreen(page2, cameras1, s, state);
                    if (ch1 == '1')
                    {enterRoom(GameState::RoomName::DockingHub, state);}
                    else if ( ch1 == 'o' || ch1 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                    if (ch1 == 'p' || ch1 == 'P')
                    {
                        selectCameraScreen1(state);
                        //exit = "exit";
                    }
                        else if (ch1 == 'j' || ch1 == 'J')
                        {
                            ch1 = roomObj.cameraScreen(page2, cameras1, j, state);
                            switch (ch1)
                            {
                                case '1':
                                {
                                    selectCameraScreen1(state);
                                    //exit = "exit";
                                    break;
                                }
                                default:
                                {
                                    ch1 = 'z';
                                    break;
                                }
                            }
                        }
                    }


                }
                if (unlockedRooms.size() >= 10 && unlockedRooms.size() < 12)
                {

                    char ch3 = 'z';
                    while (ch3 != '1' && ch3 != '2')
                    {
                    ch3 = roomObj.cameraScreen(page2, cameras3, s, state);
                    if (ch3 == '1')
                    {enterRoom(GameState::RoomName::DockingHub, state);}
                    if (ch3 == '2')
                    {enterRoom(GameState::RoomName::ExerciseRoom, state);}
                    if (ch3 == '3')
                    {enterRoom(GameState::RoomName::EngineRoom, state);}
                    else if ( ch3 == 'o' || ch3 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}
                    if (ch3 == 'p' || ch3 == 'P')
                    {
                        selectCameraScreen1(state);
                        //exit = "exit";
                    }
                        else if (ch3 == 'j' || ch3 == 'J')
                        {
                            ch3 = roomObj.cameraScreen(page2, cameras3, j, state);
                            switch (ch3)
                            {
                                case '1':
                                {
                                    selectCameraScreen1(state);
                                    //exit = "exit";
                                    break;
                                }
                                default:
                                {
                                    ch3 = 'z';
                                    break;
                                }
                            }
                        }
                    }
                }
                if (unlockedRooms.size() >= 12)
                {
                    char ch8 = 'z';
                    while (ch8 != '1' && ch8 != '2')
                    {
                    ch8 = roomObj.cameraScreen(page2, cameras8, s, state);
                    if (ch8 == '1')
                    {enterRoom(GameState::RoomName::DockingHub, state);}
                    if (ch8 == '2')
                    {enterRoom(GameState::RoomName::ExerciseRoom, state);}
                    if (ch8 == '3')
                    {enterRoom(GameState::RoomName::EngineRoom, state);}
                    if (ch8 == '4')
                    {enterRoom(GameState::RoomName::ObservationDome, state);}
                    if (ch8 == '5')
                    {enterRoom(GameState::RoomName::CargoBay, state);}
                    if (ch8 == '6')
                    {enterRoom(GameState::RoomName::ResearchLab, state);}
                    if (ch8 == '7')
                    {enterRoom(GameState::RoomName::Hallway, state);}
                    if (ch8 == '8')
                    {enterRoom(GameState::RoomName::HydroFarm, state);}
                    else if ( ch8 == 'o' || ch8 == 'O')
                            {enterRoom(GameState::RoomName::Inventory, state);}


                    if (ch8 == 'p' || ch8 == 'P')
                    {
                        selectCameraScreen1(state);
                        //exit = "exit";
                    }
                        else if (ch8 == 'j' || ch8 == 'J')
                        {
                            ch8 = roomObj.cameraScreen(page2, cameras8, j, state);
                            switch (ch8)
                            {
                                case '1':
                                {
                                    selectCameraScreen1(state);
                                    //exit = "exit";
                                    break;
                                }
                                default:
                                {
                                    ch8 = 'z';
                                    break;
                                }
                            }
                        }
                    }
                }
    }
    
