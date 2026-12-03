#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include "Rooms.h"
#include "GameState.h"
#include "Animation.h"
#include "Items.h"

#ifdef _WIN32
#include <windows.h>
#endif
#ifdef __APPLE__
#include <termios.h>
#include <unistd.h>
#endif
#ifdef __linux__
#include <cstring>
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;
using namespace std::chrono;


Animation ani;
//GameState state;
Items items;
Rooms::Rooms()
{
    airlockArt = R"(--------------------------------------------------------------------------------
|                                                                              |
|               ________________________________________________               |
|              /                                                \              |
|             /                                                  \             |
|            /                                                    \            |
|           /                ---------------------------           \           |
|          /                /         .           .    |            \          |
|         /                /      *          *         |             \         |
|         |               /  *        .              . |             |         |
|         |              /         .     o     .       |             |         |
|         |              |  .                *     *   /             |         |
|         |              |      .                .    /              |         |
|         |              | .         .   *   .       /               |         |
|         |              | *    .          .    .   /                |         |
|         |              ---------------------------                 |         |
|         |                                                          |         |
|         |                                                          |         |
|         -----__________________________________________________-----         |
|            /|                                                  |\            |
|           /                                                      \           |
|__________/                                                        \__________|
|          |                                                        |          |
|                                                                              |
-------------------------------------------------------------------------------)";

    crewQuartersArt = R"(--------------------------------------------------------------------------------
|    |   *    .     .  |                                                       |
|    | .   .    *   *  |                                                  _____|
|    \   .  *     .    /                                                 /\    |
|     \  .      o   * /                          -----------------------/  \   |
|      ---------------                           |\                     \   \__|
|________________________________________________| \                     \  /  |
|                                                \  \_____________________\/___|
|                                                 \ |                     _____|
|                                                  \|                    /\    |
|                                                -----------------------/  \   |
|                                                |\                     \   \__|
|                                                | \                     \  /  |
|                                                \  \_____________________\/___|
|                                                 \ |                     _____|
|                                                  \|                    /\    |
|                                                -----------------------/  \   |
|                                                |\                     \   \__|
|                                                | \                     \  /  |
|                                                \  \_____________________\/___|
|  There's nobody here...                         \ |                          |
|                                                  \|                          |
|                                                   ---------------------------|
|                                                                              |
-------------------------------------------------------------------------------)";

    dockingHubArt = R"(--------------------------------------------------------------------------------
| \            \      \\  \   *   .      .       . o /  //      /            / |
|. \       1   |       \\  \ .      *        .  *   /  //       |   5       /. |
|   \          |   |\   \\  \   .   .   o  .       /  //   /|   |          /   |
|    \         |   | \   \\  \  * .         .    */  //   / |   |         /  o |
| *  .\        |   |  \   \\  --------------------  //   /  |   |        /     |
|     |        |   |   \   \\______________________//   /   |   |        | *   |
| .   |        |   | 2  \  ||                      ||  /  4 |   |        |    .|
|     |        |   |   2|  ||   ________________   ||  |4   |   |        |     |
|     |        |   | |\ |  ||  |                |  ||  | /| |   |        |.  * |
| .  *|        |   | || |  ||  | 3  --------  3 |  ||  | || |   |        |     |
|     |--------|   | ||-|  ||  |    | *  . |----|  ||  | ||-|   |        | .  .|
|  .  |        |   |-|| |  ||  |----|.    .|    |  ||  |-|| |   |--------|     |
| o   |        |   | || |  ||  |    --------    |  ||  | || |   |        |.   *|
|     |        |   | |/ |  ||  |________________|  ||  | \| |   |        | o   |
|  *  |        |   |    |  ||                      ||  |    |   |        |    .|
|    .|        |   |    /  ||______________________||  \    |   |        | *   |
|     |        |   |   /  //                        \\  \   |   |        |   . |
| .   /        |   |  /  //         --------         \\  \  |   |        \ .   |
|    /         |   | /  //         /########\         \\  \ |   |         \    |
|.  /          |   |/  //         /##########\         \\  \|   |          \   |
|  /           |      //         |------------|         \\      |           \ *|
| /            |     //          |            |          \\     |            \ |
|/             /    //           |            |           \\    \             \|
-------------------------------------------------------------------------------)";

    hallwayArt = R"(--------------------------------------------------------------------------------
|                            \                    /                            |
|                             \   [==========]   /                             |
|                              \                /                              |
|                               \              /                               |
|                                \  [======]  /                                |
|                                 \          /                                 |
|                                  \ [====] /                                  |
|                                   \      /                                   |
|                                    \ -- /                                    |
|                                     @@@@                                     |
|                                     @@@@                                     |
|                                     @@@@                                     |
|                                    /    \                                    |
|                                   /      \                                   |
|                                  /        \                                  |
|                                 /          \                                 |
|                                /            \                                |
|                               /              \                               |
|                              /  /\            \                              |
|                             /  /~~\            \                             |
|                            /   \~~/             \                            |
|                           /     \/               \                           |
|                          /                        \                          |
-------------------------------------------------------------------------------)";

    observationDomeArt = R"(--------------------------------------------------------------------------------
|.   o    .        .     /--------   .   *    --------\         *    .       . |
|         .    .  /------        \         .  / .      ------\       . o .     |
|   .        /----o        .      \  *  .    /                ----\          . |
| .  *   ./--        .    .        \      . /     .    .           --\   *     |
|       ./      *       *           --------      *             .     \     .  |
|       |   *   .    .        . o  /      . \   .      .  *            |       |
|   .  /    .                     /  * .     \                    o  .  \ .    |
|     |        .    /------------|        o   |------------\             |   . |
|  .   \------------    .    .    \ .        /   .  .       ------------/  .   |
|-------|   .    .     .    .    . \   . *  /          .           .   |-------|
| .      \   .           o          --------  .  .  .    *    .       /.       |
|     .   \--      *    .     .    /*       \       * o     .      --/   .  .  |
|    *       \----        .  .    /     .    \    .      .    ----/            |
|.   . .  .       \------        / .   *  .   \        ------/      o .     *  |
|     .      .   .       \------/-       .    --------/  .     .            .  |
|  .               *   .    .  / .\----------/  \  .       *            .      |
|     o   .    .        .     / .                \       .        *         .  |
|-------     .   .     .   . /      .   .    .    \  .       .     .    -------|
|       \----------         /  .  . .     . *      \ .       ----------/       |
|                  \------------        .       ------------/                  |
|                               \--------------/                               |
|                                                                              |
|        As you look out into space, you can't help but think of Home          |
-------------------------------------------------------------------------------)";

}

/* ASCII Colored Text
	RED = "\033[31m";
    GREEN = "\033[32m";
    CYAN = "\033[36m";
    RESET = "\033[0m";
*/
/*
void Rooms::setEcho(bool echoState) {
    #ifdef __APPLE__
        if (!echoState) {
            if (!echo_altered) {
                tcgetattr(STDIN_FILENO, &saved_tio);//backup terminal settings
                echo_altered = true;
            }
            termios new_tio = saved_tio;
            cout << "\033[?25l" << flush;
            new_tio.c_lflag &= ~ECHO;//disable echo
            tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
        } else if (echo_altered) {
            // Restore terminal settings
            cout << "\033[?25h" << flush;
            tcsetattr(STDIN_FILENO, TCSANOW, &saved_tio);
            echo_altered = false;
        }
    #endif
}*/
void Rooms::flushPendingKeystrokes()
{
    #if defined(__APPLE__) || defined(__linux__)
        tcflush(STDIN_FILENO, TCIFLUSH);
    #elif defined(_WIN32)
        HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
        if (hStdin != INVALID_HANDLE_VALUE) {
            FlushConsoleInputBuffer(hStdin);
        }
    #endif
}
void Rooms::resizeConsole()
{
    #if defined(__APPLE__) || defined(__linux__)
        cout << "\033[8;25;80t" << flush;
    #elif defined(_WIN32)
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        SMALL_RECT tiny = {0, 0, 1, 1};
        SetConsoleWindowInfo(hOut, TRUE, &tiny);
        COORD buffer = {80, 25};
        SetConsoleScreenBufferSize(hOut, buffer);
        SMALL_RECT window = {0, 0, 79, 24};
        SetConsoleWindowInfo(hOut, TRUE, &window);
    #endif
}


void Rooms::intro()
{
    ani.printTextScreen( {"PLEASE ADJUST TERMINAL SIZE TO 80 x 25 CHARACTERS", "", "PRESS ENTER TO CONTINUE"});
    ani.printTextScreen( {"WELCOME HOME", "By Miles Crane and Trevor Past", "For the Fall 2026 MSU Game Jam", "", "PRESS ENTER TO CONTINUE"} );
    ani.printTextScreen( {"HOW TO INTERACT WITH GAME:", "", "Options for input will be shown on screen in between", "[square brackets] or (parentheses).", "", "If you are given an \"[Op]tion\", type \"op\" and press Enter to choose it.", "If you are given an \"(O)ption\", just type \"o\" to choose it.", "", "When there are no options or directions shown on screen,", "press Enter to continue."} );

    // log in intro
    ani.clearScreen();

    int borderCol = 1;
    int borderRow = 2;
    string line1 = "CONNECTING TO";
    for (int i = 0; i < 13; i++){
        string jump = "\033[1;"; jump += to_string(borderCol); jump.push_back('H');
        borderCol += 3;
        cout << jump << "---";
        jump = "\033[11;"; jump += to_string(i + 34); jump.push_back('H');
        cout << jump << line1.substr(i, 1);
        cout << flush;
        ani.typingSpeed();
    }

    string line2 = "147.133.116.103";
    for (int i = 0; i < 15; i++){
        string jump;
        if (i == 13){
            jump = "\033[1;"; jump += to_string(borderCol); jump.push_back('H');
            borderCol += 2;
            cout << jump << "--";
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
        }
        else if (i == 14){
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
        }
        else {
            jump = "\033[1;"; jump += to_string(borderCol); jump.push_back('H');
            borderCol += 3;
            cout << jump << "---";
        }
        
        jump = "\033[12;"; jump += to_string(i + 33); jump.push_back('H');
        cout << jump << line2.substr(i, 1);
        cout << flush;
        ani.typingSpeed();
    }

    string line3[7] = {".      ", "..     ", "...    ", "....   ", ".....  ", "...... ", "......."};
    for(int i = 0; i < 7; i++){
        string jump;
        if (i == 6){
            borderCol = 80;
            borderCol -= 3;
            jump = "\033[25;"; jump += to_string(borderCol); jump.push_back('H');
            cout << jump << "---";
        }
        else {
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
            jump = "\033["; jump += to_string(borderRow); jump += ";80H";
            borderRow++;
            cout << jump << "|";
        }
        
        jump = "\033[13;38H";
        cout << jump << "      " << jump << line3[i];
        cout << flush;
        ani.typingSpeed();
    }
    string line4 = "REMOTE CONNECTION ESTABLISHED!";
    for(int i = 0; i < 30; i++){
        string jump;
        if (i < 25){
            borderCol -= 3;
            jump = "\033[25;"; jump += to_string(borderCol); jump.push_back('H');
            cout << jump << "---";
        }
        else if (i == 25){
            borderCol--;
            jump = "\033[25;"; jump += to_string(borderCol); jump.push_back('H');
            cout << jump << "-";

            borderRow = 24;
            jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
            cout << jump << "|";
            borderRow--;
            jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
            cout << jump << "|";
        }
        else {
            borderRow--;
            jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
            cout << jump << "|";
            borderRow--;
            jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
            cout << jump << "|";
            borderRow--;
            jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
            cout << jump << "|";
        }
        jump = "\033[14;"; jump += to_string(i + 26); jump.push_back('H');
        cout << jump << line4.substr(i, 1);
        cout << flush;
        ani.typingSpeed();
    }

    for(int i = 0; i < 3; i++){
        string jump;
        borderRow--;
        jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
        cout << jump << "|";
        borderRow--;
        jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
        cout << jump << "|";
        borderRow--;
        jump = "\033["; jump += to_string(borderRow); jump += ";1H";            
        cout << jump << "|";
        cout << flush;
        ani.typingSpeed();
    }

    cin.ignore();
}

void Rooms::flightDeckIntro(GameState& state)
{
	const string PASSPHRASEFLIGHTDECK = "What if the truth I find is just a prettier lie?";
    const string PASSPHRASEFLIGHTDECK2 = "what if the truth i find is just a prettier lie?";
    const string PASSPHRASEFLIGHTDECK3 = "what if the truth I find is just a prettier lie?";

    string passphrase = "";
	char ch = '0';
	bool flag = true;
    while (flag == true)
    {
        ani.flushPendingKeystrokes();
        passphrase = ani.printTextScreenWithInput({"This is a secure area. Authorization required.", "", "", "", "",
        "Enter Passphrase:"});
        if (passphrase == PASSPHRASEFLIGHTDECK || passphrase == PASSPHRASEFLIGHTDECK2 || passphrase == PASSPHRASEFLIGHTDECK3)
        {
            flag = false;
            state.unlockedRooms.emplace_back(GameState::RoomName::FlightDeck);
            state.enterRoom(GameState::RoomName::FlightDeck, state);
        }
        else
        {
            ani.flushPendingKeystrokes();
            ch = ani.centeredTypingGetChar({"Try Again? (Y/n)"}, {""});
			if (ch == 'n')
			{
                ani.flushPendingKeystrokes();
                state.exitRoom(state);
			}
            ani.flushPendingKeystrokes();
        }
    }
}

void Rooms::crewQuarters(GameState& state)
{
    ani.flushPendingKeystrokes();
    /* ani.printTextScreen(
        {crewQuarters1, crewQuarters2, crewQuarters3, crewQuarters4, crewQuarters5,
            crewQuarters6, crewQuarters7, crewQuarters8, crewQuarters9, crewQuarters10,
            crewQuarters11, crewQuarters12, crewQuarters13, crewQuarters14, crewQuarters15,
            crewQuarters16, crewQuarters17, crewQuarters18, crewQuarters19, "  There's nobody here...                        ████████████████████████████. |",
            crewQuarters21, crewQuarters22, crewQuarters23}
        ); */
    ani.printFullScreen(crewQuartersArt);
    state.exitRoom(state);
}

void Rooms::briefingRoomIntro(GameState& state){
    ani.centeredTypingNoWait({"Papers are strewn across a large metal table.", "On the nearest edge, you spot a small blue sheet of paper."});
    char ch = '0';
    while (ch != 'i' && ch != 'x')
    {
        ch = ani.centeredTypingGetChar({"Papers are strewn across a large metal table.", "On the nearest edge, you spot a small blue sheet of paper.", "", "E(x)it     Zoom (I)n"}, {"Papers are strewn across a large metal table.", "On the nearest edge, you spot a small blue sheet of paper.", "", "E(x)it     Zoom (I)n"});   
    }
    if (ch == 'i')
    {
        const vector<string> menu = {"Today's Menu:", "Breakfast: coffee/green tea, sausage, pancakes and maple syrup", "Lunch: vegetable quiche with wheat flatbread", "Dinner: barbequed beef brisket.", "", "\033[31m MESS HALL\033[0m Hours of Operation:", "Breakfast: 06:00", "Lunch: 12:00", "Dinner: 17:00"};
        ani.centeredTyping(menu, menu, 6, 9);
       // outscr.printTextScreen({"Today's Menu:", "Breakfast: coffee/green tea, sausage, pancakes and maple syrup", "Lunch: vegetable quiche with wheat flatbread", "Dinner: barbequed beef brisket.", "", "\033[31m MESS HALL\033[0m Hours of Operation:", "Breakfast: 06:00", "Lunch: 12:00", "Dinner: 17:00"});
        if (!state.isRoomUnlocked(GameState::RoomName::MessHall, state))
        {state.unlockRoom(GameState::RoomName::MessHall, state);}
        if (!state.isRoomUnlocked(GameState::RoomName::MessHallBreakerBox, state))
        {state.unlockRoom(GameState::RoomName::MessHallBreakerBox, state);}
    }
    else if (ch == 'x')
    {
        state.exitRoom(state);
    }
    state.exitRoom(state);
}

void Rooms::airlock(GameState& state)
{
   // if(!state.isRoomUnlocked(GameState::RoomName::CameraScreen, state) || state.isRoomUnlocked(GameState::RoomName::MedBay, state))
   //{
     //state.setFuelGenerator(0, state);
    ani.flushPendingKeystrokes();
    // ani.setEcho(false);
    // cout << invertedAirlockCopy;
    // cin.ignore();
    // ani.setEcho(true);
    ani.printFullScreen(airlockArt);
    ani.flushPendingKeystrokes();
    //else enter camera
  // }
    if (!state.isRoomUnlocked(GameState::RoomName::FuelStorage, state) && state.isRoomUnlocked(GameState::RoomName::CameraScreen, state))
   {
    items.keycardFuelStorage(state);
    state.unlockRoom(GameState::RoomName::FuelStorage, state);
    state.exitRoom(state);
   }
   state.exitRoom(state);
}


void Rooms::messHall(GameState& state){
    if (!state.enteredMessHall)
    {
    ani.centeredTyping({"What time do astronauts eat?", "", ""});
    ani.centeredTyping({"What time do astronauts eat?", "", "At LaUNCH TIME!"}, {"What time do astronauts eat?", "", ""});
        state.enteredMessHall = true;
    }
/*
    ani.centeredTypingNoWait({"The mess hall is much smaller than one", "might expect for a ship of this size.", " ", "You see metal chairs, each fixed to the", "ground by a small metal column.", " ", "Clean tables and food trays are stacked", "neatly in the kitchen window.", " ", " "});
    */
    char ch = ' ';
    while (ch != 'x' && ch != 'c'){
        ch = ani.centeredTypingGetChar({"The mess hall is much smaller than one", "might expect for a ship of this size.", " ", "You see metal chairs, each fixed to the", "ground by a small aluminum column.", " ", "Clean food trays are stacked", "neatly in the kitchen window.", " ", "(C)ontinue    E(x)it"}, {"The mess hall is much smaller than one", "might expect for a ship of this size.", " ", "You see metal chairs, each fixed to the", "ground by a small aluminum column.", " ", "Clean food trays are stacked", "neatly in the kitchen window.", " ", "(C)ontinue    E(x)it"});
    }
    if (ch == 'c'){ // continue (to breaker box)
        state.enterRoom(GameState::RoomName::MessHallBreakerBox, state);
    }
    else if (ch == 'x'){ // exit (back to room list)
        state.exitRoom(state);
    }
    state.exitRoom(state);
	
}
void Rooms::messHallBreakerBox(GameState& state){
    ani.setEcho(false);
	char ch = ' ';
    if (state.powerRestored){ // power has been restored
        breakerBox(state.breakerSwitches, state.powerRestored);
        cin.ignore();
    }
    else { // power hasn't been restored
        breakerBox(state.breakerSwitches, state.powerRestored);
        ch = ' ';

        if (!state.powerRestored){
            while (ch != 'x'){
                ch = ani._getchAnimation();
                switch (ch){
                    case ('a'):
                        state.breakerSwitches[0] = !(state.breakerSwitches[0]);
                        break;
                    case ('b'):
                        state.breakerSwitches[1] = !(state.breakerSwitches[1]);
                        break;
                    case ('c'):
                        state.breakerSwitches[2] = !(state.breakerSwitches[2]);
                        break;
                    case ('d'):
                        state.breakerSwitches[3] = !(state.breakerSwitches[3]);
                        break;
                    case ('e'):
                        state.breakerSwitches[4] = !(state.breakerSwitches[4]);
                        break;
                    case ('f'):
                        state.breakerSwitches[5] = !(state.breakerSwitches[5]);
                        break;
                }

                if ( state.breakerSwitches[0] && state.breakerSwitches[1] && state.breakerSwitches[2] && state.breakerSwitches[3] && state.breakerSwitches[4] && state.breakerSwitches[5] ){

                    if (!state.isRoomUnlocked(GameState::RoomName::CameraScreen, state))
                    {
                        state.unlockRoom(GameState::RoomName::CameraScreen, state);
                    }
                    state.restoreFuelMode(state);
                    break;
                }

                breakerBox(state.breakerSwitches, state.powerRestored);
            }
        }
        
        if (state.powerRestored){
            breakerBox(state.breakerSwitches, state.powerRestored);

            cin.ignore();
        }
    }
    ani.setEcho(true);
    state.exitRoom(state);
}



char Rooms::cameraScreen(int page, int camerasAvailable, string bottomText, GameState& state){
    int c[8] = {1, 2, 3, 4, 5, 6, 7, 8}; // camera numbers
    if (page < 1){ // adjust camera numbers based on page number
        for (int i : c){
            c[i] = (c[i] + ( 8 * (page - 1) ) );
        }
    }

    cout << "\033[3J" << "\033[?1049h" << flush;
    ani.setEcho(false);
    resizeConsole();

    // print the grid of cameras
    if (camerasAvailable >= c[7]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |      (N)ext Page       | |                        |" << "\n";
        cout << "|                        | |    (P)revious Page     | |                        |" << "\n";
        cout << "|                        | |     (J)ump to Page     | |                        |" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |        Page " << page << "/2        | |                        |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[6]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |      (N)ext Page       | |                        |" << "\n";
        cout << "|                        | |    (P)revious Page     | |                        |" << "\n";
        cout << "|                        | |     (J)ump to Page     | |                        |" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |        Page " << page << "/2        | |                        |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |                        | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |                        | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |                        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[5]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |      (N)ext Page       | |                        |" << "\n";
        cout << "|                        | |    (P)revious Page     | |                        |" << "\n";
        cout << "|                        | |     (J)ump to Page     | |                        |" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |        Page " << page << "/2        | |                        |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[4]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |      (N)ext Page       | |                        |" << "\n";
        cout << "|                        | |    (P)revious Page     | |                        |" << "\n";
        cout << "|                        | |     (J)ump to Page     | |                        |" << "\n";
        cout << "|                        | |                        | |                        |" << "\n";
        cout << "|                        | |        Page " << page << "/2        | |                        |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[3]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |      (N)ext Page       | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | |    (P)revious Page     | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |     (J)ump to Page     | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |        Page " << page << "/2        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[2]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        for (int i = 0; i < 6; i++){
            cout << "|                        | |                        | |                        |" << "\n";
        }
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |      (N)ext Page       | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |    (P)revious Page     | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |     (J)ump to Page     | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |        Page " << page << "/2        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[1]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |                        | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |                        | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |                        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |      (N)ext Page       | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |    (P)revious Page     | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |     (J)ump to Page     | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |        Page " << page << "/2        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else if (camerasAvailable == c[0]){
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "|                        | | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "|                        | | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|                        | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |      (N)ext Page       | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |    (P)revious Page     | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |     (J)ump to Page     | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |        Page " << page << "/2        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }
    else{
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |      (N)ext Page       | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |    (P)revious Page     | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |     (J)ump to Page     | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| |                        | | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |        Page " << page << "/2        | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";

        cout << "-------------------------- -------------------------- --------------------------" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "| / / / / / / / / / / / /| | / / / / / / / / / / / /| | / / / / / / / / / / / /|" << "\n";
        cout << "|/ / / / / / / / / / / / | |/ / / / / / / / / / / / | |/ / / / / / / / / / / / |" << "\n";
        cout << "-------------------------- -------------------------- --------------------------" << "\n";
    }

    // print camera number labels (using escape sequences ooooh) (btw trevor if youre reading this, this reference is awesome: https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797 )
    // thats a super handy resource! - trevor
    cout << "\033[2;3H"; // move cursor to line 2 column 3
    cout << "(" << c[0] << ")" << "\033[30G" /* move cursor to column 30 */ << "(" << c[1] << ")" << "\033[57G" << "(" << c[2] << ")" << "\033[10;3H";
    cout << "(" << c[3] << ")" << "\033[57G" << "(" << c[4] << ")" << "\033[18;3H";
    cout << "(" << c[5] << ")" << "\033[30G" << "(" << c[6] << ")" << "\033[57G" << "(" << c[7] << ")" << "\033[10;3H";
    
    // print room labels
    string roomLabels[8] = {"Flight Deck", "Crew Quarters", "Briefing Room", "Airlock", "Mess Hall", "Lifeboat", "Med Bay", "Fuel Storage"};
    if (page == 2){
        roomLabels[0] = "Docking Hub"; roomLabels[1] = "Exercise Room"; roomLabels[2] = "Engine Room"; roomLabels[3] = "Observation Dome"; roomLabels[4] = "Cargo Bay"; roomLabels[5] = "Research Lab"; roomLabels[6] = "Hallway 1"; roomLabels[7] = "Hydro Farm"; 
    }
    cout << "\033[4;2H"; // move cursor to line 4 column 2
    for (int i = 0; i < 8; i++){
        if (i == 3 || i == 5){
            cout << "\033[8B" << "\033[2G"; // move cursor to next row of cameras, then back to column 2 (first column of blocks)
        }
        else if (i == 1 || i == 6){
            cout << "\033[29G"; // jump to column 29 (middle column of blocks)
        }
        else if (i == 2 || i == 4 || i == 7){
            cout << "\033[56G"; // jump to column 56 (final column of blocks)
        }

        int leftBlankChars = ( (24 - roomLabels[i].length()) / 2);
        int rightBlankChars = (24 - roomLabels[i].length() - leftBlankChars);
        cout << ("\033[" + to_string(leftBlankChars) + string("C"));
        cout << roomLabels[i];
    }

    cout << "\033[25;1H"; // move cursor to beginning of bottom line
    int leftBlankChars = ( (80 - bottomText.length()) / 2);
    int rightBlankChars = (80 - bottomText.length() - leftBlankChars - 17);
    cout << string(leftBlankChars, ' ');
    cout << bottomText;
    cout << string(rightBlankChars, ' ');
    cout << "(O)pen Inventory";

    flushPendingKeystrokes();
    ani.setEcho(true);

    char ch = ' ';
    ch = ani._getchAnimation();

    cout << "\033[?1049l" << flush;

    return ch;
}
char Rooms::cameraScreen(int page, int camerasAvailable, GameState& state){
    return cameraScreen(page, camerasAvailable, "SELECT A CAMERA", state);
}
char Rooms::cameraScreen(GameState& state){
    return cameraScreen(1, 5, "SELECT A CAMERA", state);
}

void Rooms::breakerBox(bool switches[6], bool solved){
    cout << "\033[3J" << "\033[?1049h" << flush;
    ani.setEcho(false);
    resizeConsole();

    string frame;
    frame.reserve(2100);//pre-allocate all the available characters on screen


    frame += "\033[H";//move cursor to top left
    frame += string(80, '-') + "\n";//render top line
    frame += "|" + string(78, ' ') + "|\n"; // blank space
    if (solved){
        frame += "|" + string(31, ' ') + "\033[32mPOWER RESTORED!\033[0m" + string(32, ' ') + "|\n";
    }
    else {
        frame += "|" + string(15, ' ') + "You notice a small breaker panel on the wall..." + string(16, ' ') + "|\n";
    }
    for (int i = 0; i < 5; i++){ frame += "|" + string(78, ' ') + "|\n"; } // 5 blank spaces

    // left-to-right centering
    for (int i = 0; i < 3; i++)
    {
        int leftSwitch = i;
        int rightSwitch = (i+3);
        char leftSwitchChar = leftSwitch + 65;
        char rightSwitchChar = rightSwitch + 65; 

        frame += "|" + string(27, ' ') + "----------    ----------" + string(27, ' ') + "|\n";

        if (switches[leftSwitch] == true) { // left switch is on
            if (switches[rightSwitch] == true) { // and right switch is on
                frame += "|" + string(27, ' ') + "| (" + leftSwitchChar + ") \033[32m--]\033[0m|    |\033[32m[--\033[0m (" + rightSwitchChar + ") |" + string(27, ' ') + "|\n";
            }
            else { // and right switch is off
                frame += "|" + string(27, ' ') + "| (" + leftSwitchChar + ") \033[32m--]\033[0m|    | \033[31m--]\033[0m(" + rightSwitchChar + ") |" + string(27, ' ') + "|\n";
            }
        }
        else { // left switch is off
            if (switches[rightSwitch] == true) { // and right switch is on
                frame += "|" + string(27, ' ') + "| (" + leftSwitchChar + ")\033[31m[--\033[0m |    |\033[32m[--\033[0m (" + rightSwitchChar + ") |" + string(27, ' ') + "|\n";
            }
            else { // and right switch is off
                frame += "|" + string(27, ' ') + "| (" + leftSwitchChar + ")\033[31m[--\033[0m |    | \033[31m--]\033[0m(" + rightSwitchChar + ") |" + string(27, ' ') + "|\n";
            }
        }

        frame += "|" + string(27, ' ') + "----------    ----------" + string(27, ' ') + "|\n";
        frame += "|" + string(78, ' ') + "|\n";
    }

    for (int i = 0; i < 3; i++) { frame += "|" + string(78, ' ') + "|\n"; } // 3 blank spaces
    if (solved){
        frame += "|" + string(78, ' ') + "|\n";
    }
    else {
        frame += "| E(x)it" + string(71, ' ') + "|\n";
    }
    frame += string(79, '-'); // bottom line

    cout << frame << flush;
    ani.setEcho(true);
}

void Rooms::inventory(GameState& state){
    ani.centeredTypingNoWait({"INVENTORY", "", "", "", "", "", "", "", "", "", "", "", "E(x)it"});

    string itemString[9] = {"", "", "", "", "", "", "", "", ""};
    for (int i = 0; i < state.unlockedItems.size(); i++){
        itemString[i].push_back('('); itemString[i].push_back(to_string(i+1).front()); itemString[i].push_back(')'); itemString[i].push_back(' ');
        itemString[i] += state.ItemNameAsString(state.unlockedItems[i], state); 
    }
    
    char ch = ' ';
    while (ch != 'x' && ch != '1' && ch != '2' && ch != '3' && ch != '4' && ch != '5' && ch != '6' && ch != '7' && ch != '8' && ch != '9'){
        ch = ani.centeredTypingGetChar({"INVENTORY", "", itemString[0], itemString[1], itemString[2], itemString[3], itemString[4], itemString[5], itemString[6], itemString[7], itemString[8], "", "E(x)it"}, {"INVENTORY", "", itemString[0], itemString[1], itemString[2], itemString[3], itemString[4], itemString[5], itemString[6], itemString[7], itemString[8], "", "E(x)it"});
    }

    if (ch != 'x'){
        int chInt = ch - '0';
        state.callItemFunction(state.unlockedItems[chInt - 1], state);
        ani.setEcho(true);
        cout << "\033[?1049l" << flush;

        inventory(state);
    }
    ani.setEcho(true);
    cout << "\033[?1049l" << flush;

    state.exitRoom(state);
}



void Rooms::fuelStorage(GameState& state)
{
    if (state.isItemUnlocked(GameState::ItemName::KeycardFuelStorage, state))
    {
        if (!state.isRoomUnlocked(GameState::RoomName::DockingHub, state))
        {
        ani.centeredTypingGetChar({"You observe the interior of the fuel storage room.", 
            "You notice several jugs of fuel lined against the walls.", 
            "You decide to send in your drone capsule to investigate."});
        ani.centeredTyping({"(Page 2 of cameras unlocked)"});
            state.unlockRoom(GameState::RoomName::DockingHub, state);
        }
            char ch = '0';
            while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N')
            {ch = ani.centeredTypingGetChar({"Gather fuel? (y/n)"}, {"Gather fuel? (y/n)"});}
            if (ch == 'y' || ch == 'Y')
            {
                state.refillPlayer(state);
                state.exitRoom(state);
            }
            else
            {
                state.exitRoom(state);
            }
        

    }
    state.exitRoom(state);
    
}

//void Rooms::medBay(GameState& state);

void Rooms::lifeboat(GameState& state){
    ani.centeredTypingNoWait({"You observe the interior of the lifeboat--a small, auxiliary spacecraft",  "that provides a means of escape in the event of an emergency", "On the ground, in front of the threshold door,", "is another piece of paper with scribbled writing.", " ", " "});
    char ch = '0';
    while (ch != 'i' && ch != 'x')
    {
        ch = ani.centeredTypingGetChar({"You observe the interior of the lifeboat--a small, auxiliary spacecraft",  "that provides a means of escape in the event of an emergency", "On the ground, in front of the threshold door,", "is another piece of paper with scribbled writing.", " ", "E(x)it     Zoom (I)n"}, {"You observe the interior of the lifeboat--a small, auxiliary spacecraft",  "that provides a means of escape in the event of an emergency", "On the ground, in front of the threshold door,", "is another piece of paper with scribbled writing.", "", ""});   
    }
    if (ch == 'i')
    {
        ani.centeredTyping({"ITEM ADDED TO YOUR INVENTORY", " ", "Note 1"});
        items.note1(state);
        
        //lifeboat(state);
        state.exitRoom(state);
    }
    else if (ch == 'x')
    {
        state.exitRoom(state);
    }
}

void Rooms::engineRoom(GameState& state){
    const string ENGINEROOMPASSCODE = "6324";
    
    ani.centeredTypingNoWait({"On the door to the engine room is a keypad and a note...", "", "The note reads:", "", "", "", "", "", ""}, {"", "", "", "", "", "", "", "", ""});
    ani.centeredTyping({"On the door to the engine room is a keypad and a note...", "", "The note reads:", "Some passengers have been wandering into the engine room lately,", "so I changed the passcode. If you *really* need in,", "the passcode is a 4-digit number hidden in the", "Docking Hub. Please quit messing with my equipment.", "", ""}, {"On the door to the engine room is a keypad and a note...", "", "The note reads:", "Some passengers have been wandering into the engine room lately,", "so I changed the passcode. If you *really* need in,", "the passcode is a 4-digit number hidden in the", "Docking Hub. Please quit messing with my equipment.", "", ""});
    //this_thread::sleep_for(1s);
   // ani.centeredTypingNoWait({"On the door to the engine room is a keypad and a note...", "", "The note reads:", "I know some of you have been tampering in here", "so I changed the passcode. If you *really* need in,", "the passcode is a 4-digit number hidden in the", "Docking Hub. Please quit messing with my equipment.", "", "Enter the passcode:"}, {"On the door to the engine room is a keypad and a note...", "", "The note reads:", "I know some of you have been tampering in here", "so I changed the passcode. If you *really* need in,", "the passcode is a 4-digit number hidden in the", "Docking Hub. Please quit messing with my equipment.", "", ""});
    //ani.setEcho(true);
    string passcode = "";
	char ch = '0';
	bool flag = true;
    while (flag == true)
    {
        ani.flushPendingKeystrokes();
        passcode = ani.centeredTypingGetString({"On the door to the engine room is a keypad and a note...", "", "The note reads:", "Some passengers have been wandering into the engine room lately,", "so I changed the passcode. If you *really* need in,", "the passcode is a 4-digit number hidden in the", "Docking Hub. Please quit messing with my equipment.", "", "Enter the passcode:"}, {"On the door to the engine room is a keypad and a note...", "", "The note reads:", "Some passengers have been wandering into the engine room lately,", "so I changed the passcode. If you *really* need in,", "the passcode is a 4-digit number hidden in the", "Docking Hub. Please quit messing with my equipment.", "", "Enter the passcode:"});

        if (passcode == ENGINEROOMPASSCODE)
        {
            flag = false;
            
            //engine room (actual)
            if ( !state.enteredEngineRoom ){
                state.fuelGenerator = 5; // the fuel crisis begins!!!!!
                state.unlockItem(GameState::ItemName::Fuel, state);
                ani.centeredTypingNoWait({"The engine room is full of the complex and", "strange machinery that powers the ship", "" , "You spot a small door on the wall on which", "\"GENERATOR FUEL\"", "is written.", "", ""});
                ani.centeredTypingNoWait({"The engine room is full of the complex and", "strange machinery that powers the ship", "" , "You spot a small door on the wall on which", "\"GENERATOR FUEL\"", "is written.", "", "E(x)it    (R)efill Generator"}, {"The engine room is full of the complex and", "strange machinery that powers the ship", "" , "You spot a small door on the wall on which", "\"GENERATOR FUEL\"", "is written.", "", ""});
                state.enteredEngineRoom = true;
                state.unlockRoom(GameState::RoomName::ObservationDome, state);
                state.unlockRoom(GameState::RoomName::CargoBay, state);
                state.unlockRoom(GameState::RoomName::ResearchLab, state);
                state.unlockRoom(GameState::RoomName::Hallway, state);
                state.unlockRoom(GameState::RoomName::HydroFarm, state);
            }
            ch = '0';
            while (ch != 'r' && ch != 'x')
            {
                ch = ani.centeredTypingGetChar({"The engine room is full of the complex and", "strange machinery that powers the ship", "" , "You spot a small door on the wall on which", "\"GENERATOR FUEL\"", "is written.", "", "E(x)it    (R)efill Generator"}, {"The engine room is full of the complex and", "strange machinery that powers the ship", "" , "You spot a small door on the wall on which", "\"GENERATOR FUEL\"", "is written.", "", "E(x)it    (R)efill Generator"});   
            }
            if (ch == 'r')
            {
                state.refillGenerator(state);
                items.fuelGauge(state);
                state.exitRoom(state);
            }
            else if (ch == 'x')
            {
                state.exitRoom(state);
            }
        }
        else
        {
            ani.flushPendingKeystrokes();
            ch = ani.centeredTypingGetChar({"Incorrect passcode.", "", "Try Again? (Y/n)"}, {""});
			if (ch == 'n')
			{
                ani.flushPendingKeystrokes();
                state.exitRoom(state);
			}
            ani.flushPendingKeystrokes();
        }
    }
}

void Rooms::dockingHub(GameState& state){ // puzzle, 4 (or 5) digit pin to get into engine room
    ani.printFullScreenNoWait(dockingHubArt);
    this_thread::sleep_for(1s);
    if (!state.isRoomUnlocked(GameState::RoomName::ExerciseRoom, state))
    {
        state.unlockRoom(GameState::RoomName::ExerciseRoom, state);
    }
    if (!state.isRoomUnlocked(GameState::RoomName::EngineRoom, state))
    {
        
        state.unlockRoom(GameState::RoomName::EngineRoom, state);   
    }
    // overlay text box (45 x 6)
    cout << "\033[3;18H" << string(45, '-');
    cout << "\033[4;18H" << "|" << string(43, ' ') << "|";
    cout << "\033[5;18H" << "|" << string(43, ' ') << "|";
    cout << "\033[6;18H" << "|" << string(43, ' ') << "|";
    cout << "\033[7;18H" << "|" << string(43, ' ') << "|";
    cout << "\033[8;18H" << string(45, '-');
    cout << "\033[4;20H" << "The Docking Hub seems to be located above";
    cout << "\033[5;20H" << " the rest of the ship, with five docking ";
    cout << "\033[6;20H" << "bays along the walls and a control panel ";
    cout << "\033[7;20H" << "             in the center.              ";
    cin.ignore();

    ani.printFullScreenNoWait(dockingHubArt);
    cout << "\033[23;39H" << "(C)";
    cout << "\033[24;4H" << "E(x)it";
    char ch = '0';
    while (ch != 'c' && ch != 'x')
    {
        ch = ani._getchAnimation();
    }
    if (ch == 'c') // control panel
    {
        ani.centeredTypingNoWait({"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", " "}, {"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", " ", " "});
        this_thread::sleep_for(1s);
        ani.centeredTypingNoWait({"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", ".     "}, {"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", ".     "});
        this_thread::sleep_for(1s);
        ani.centeredTypingNoWait({"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", ". .   "}, {"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", ". .   "});
        this_thread::sleep_for(1s);
        ani.centeredTypingNoWait({"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", ". . . "}, {"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "Welcome USER6324", ". . . "});
        this_thread::sleep_for(1s);

        ani.centeredTypingNoWait({"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "ERROR: Docking Hub system is currently offline.", "Please contact your Station Administrator for assistance.", " ", "(L)og out USER6324"}, {"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "ERROR: Docking Hub system is currently offline.", "Please contact your Station Administrator for assistance.", " ", "(L)og out USER6324"});
        ch = ' ';
        while (ch != 'l')
        {
            ch = ani.centeredTypingGetChar({"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "ERROR: Docking Hub system is currently offline.", "Please contact your Station Administrator for assistance.", " ", "(L)og out USER6324"}, {"SKYPIERCER DOCKING HUB CONTROL PANEL", " ", "ERROR: Docking Hub system is currently offline.", "Please contact your Station Administrator for assistance.", " ", "(L)og out USER6324"});
        }

        // this might be bad design buttt we'll see if it works
        //dockingHub(state);
        state.exitRoom(state);
    }
    else if (ch == 'x')
    {
        state.exitRoom(state);
    }


    state.exitRoom(state);
}

// void Rooms::exerciseRoom(GameState& state);

void Rooms::observationDome(GameState& state){
    ani.printFullScreenNoWait(observationDomeArt);
    this_thread::sleep_for(1s);

    // overlay exit
    cout << "\033[24;3H" << "E(x)it";

    char ch = '0';
    while (ch != 'x')
    {
        ch = ani._getchAnimation();
    }

    if (state.isItemUnlocked(GameState::ItemName::Note5, state))
    {   ani.printTextScreen({"ITEM ADDED TO YOUR INVENTORY", " ", "Note 2.5"});
        items.note25(state);}

    state.exitRoom(state);
}

// void Rooms::cargoBay(GameState& state);

// void Rooms::researchLab(GameState& state);

void Rooms::hallway(GameState& state){
    ani.printFullScreenNoWait(hallwayArt);
    this_thread::sleep_for(1s);

    // overlay text box (50 x 7)
    cout << "\033[3;15H" << string(50, '-');
    cout << "\033[4;15H" << "|" << string(48, ' ') << "|";
    cout << "\033[5;15H" << "|" << string(48, ' ') << "|";
    cout << "\033[6;15H" << "|" << string(48, ' ') << "|";
    cout << "\033[7;15H" << "|" << string(48, ' ') << "|";
    cout << "\033[8;15H" << "|" << string(48, ' ') << "|";
    cout << "\033[9;15H" << string(50, '-');
    cout << "\033[4;17H" << "           This hallway is long...            ";
    cout << "\033[5;17H" << "        The camera can't see the end.         ";
    cout << "\033[6;17H" << "        On the ground is another note.        ";
    cout << "\033[7;17H" << "                                              ";
    cout << "\033[8;18H" << "            E(x)it     Zoom (I)n              ";    
    
    char ch = '0';
    while (ch != 'i' && ch != 'x')
    {
        ch = ani._getchAnimation();
    }
    if (ch == 'i')
    {
        ani.centeredTyping({"ITEM ADDED TO YOUR INVENTORY", " ", "Note 3"});
        items.note3(state);

        hallway(state);
        state.exitRoom(state);
    }
    else if (ch == 'x')
    {
        state.exitRoom(state);
    }
    state.exitRoom(state);
}


void Rooms::exerciseRoom(GameState& state)
{
    if (state.isItemUnlocked(GameState::ItemName::Note1, state))
    {
        if (!state.isItemUnlocked(GameState::ItemName::Note2, state))
        {
            ani.centeredTyping({"You notice a small scrap of paper poking out",
            "from beneath a treadmill"});
            ani.printTextScreen({"ITEM ADDED TO YOUR INVENTORY", " ", "Note 2"});
            items.note2(state);
            state.unlockItem(GameState::ItemName::Note2, state);
            state.exitRoom(state);
        }
        else
        {
            ani.centeredTyping({"(I've been meaning to work out more...)"});
            state.exitRoom(state);
        }
    }
    else
    {
        ani.centeredTyping({"There's nothing here..."});
        state.exitRoom(state);
    }
}


void Rooms::cargoBay(GameState& state)
{
    ani.centeredTyping({"There's nothing here..."});
    state.exitRoom(state);
}

void Rooms::researchLab(GameState& state)
{
    ani.centeredTyping({"There's nothing here..."});
    state.exitRoom(state);
}

void Rooms::hydroFarm(GameState& state)
{

        if (state.isItemUnlocked(GameState::ItemName::Note3, state))
    {
        if (!state.isItemUnlocked(GameState::ItemName::Note4, state))
        {
            ani.centeredTyping({"You see a note,",
            "pinned to the wall by the last row of crops"});
            ani.printTextScreen({"ITEM ADDED TO YOUR INVENTORY", " ", "Note 4"});
            items.note4(state);
            state.unlockItem(GameState::ItemName::Note4, state);
            state.exitRoom(state);
        }
        else
        {
            ani.centeredTyping({"(I've been meaning to cook more...)"});
            state.exitRoom(state);
        }
    }
    else
    {
    ani.centeredTyping({"There's nothing here..."});
    state.exitRoom(state);
    }
}
void Rooms::medBay(GameState& state)
{

        if (state.isItemUnlocked(GameState::ItemName::Note4, state))
    {
        if (!state.isItemUnlocked(GameState::ItemName::Note5, state))
        {
            ani.centeredTyping({"you should visit the observation dome one more time before you leave."});
            ani.printTextScreen({"ITEM ADDED TO YOUR INVENTORY", " ", "Note 5"});
            items.note5(state);
            state.unlockItem(GameState::ItemName::Note5, state);
            state.exitRoom(state);
        }
        else
        {
            ani.centeredTyping({"(I'd like to see the sky one more time.)"});
            state.exitRoom(state);
        }
    }
    else
    {
    ani.centeredTyping({"There's nothing here..."});
    state.exitRoom(state);
    }
}



// void Rooms::hydroFarm(GameState& state);

           string Rooms::flightDeck(GameState& state)
        {
            if (state.isRoomUnlocked(GameState::RoomName::FlightDeck, state))
            {
           char ch = '0';
           ani.centeredTypingNoBorder({"You see another person, their head resting on a table."});
           ani.centeredTypingNoBorder({"You don't know them, but they seem familiar."});
           ani.centeredTypingNoBorder({"They remind you of someone you once knew.",
           "You feel sad."});
           ani.centeredTypingNoBorder({"They look up, weakly, and show a gentle smile.",
           "\"I knew you'd understand.\""});
           ani.centeredTypingNoBorder({"You feel a tear slowly crawl across your cheek."});
           while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N')
           {
                ch = ani.centeredTypingGetChar({"\"Do you still want to go home?\"", "[y]es       [n]o"});
                if (ch == 'n' || ch == 'N')
                {
                    state = GameState{};
                    return "exit";
                    //state.enterRoom(GameState::RoomName::Exit, state);
                    //state.exitRoom(state);
                }
                else if (ch == 'y' || ch == 'Y')
                {
                    string name = state.getPlayerName(state);
                    ani.centeredTypingNoBorder({"They stand up slowly, and stumble towards you."});
                    ani.centeredTypingNoBorder({"They wrap their arms around your drone capsule. An embrace.", 
                        "They mutter into your ear:"});
                    ani.centeredTypingNoBorder({"\"You can go home now,\"", 
                        name});
                    ani.centeredTypingNoBorder({"They crumple into the floor. They must be exhausted."});
                    ani.centeredTypingNoBorderFinal({"WELCOME HOME."});
                    exit(0);
                    //return "end";
                }

           }
        }
           //ani.centeredTypingNoBorder({""});
           return "end"; // wont compile on linux without a return
        }

void Rooms::lowPowerList(GameState& state)
{
    char chlp = ' ';
    while (chlp < '1' || chlp > '4')
    {
        chlp = ani.centeredTypingGetChar(
            {"Low fuel, refill generator and restore power.",
             "1. Mess Hall", "2. Fuel Storage", "3. Engine Room", "4. Docking Hub"},
            {"Low fuel, refill generator and restore power.",
             "1. Mess Hall", "2. Fuel Storage", "3. Engine Room", "4. Docking Hub"});
    }
    switch (chlp)
    {
        case '1':
        {
            state.enterRoom(GameState::RoomName::MessHall, state);
            break;
        }
        case '2':
        {
            state.enterRoom(GameState::RoomName::FuelStorage, state);
            break;
        }
        case '3':
        {
            state.enterRoom(GameState::RoomName::EngineRoom, state);
            break;
        }
        case '4':
        {
            state.enterRoom(GameState::RoomName::DockingHub, state);
            break;
        }
        default:
            break;
    }
}
void Rooms::roomList(GameState& state)
{
    char roomSelection = '0';
    if (state.isRoomUnlocked(GameState::RoomName::MessHall, state)){
        roomSelection = ani.centeredTypingGetChar({"Please select a camera to view:", "1. Flight Deck", "2. Crew Quarters ", "3. Briefing Room", "4. Airlock", "5. Mess Hall"}, {"Please select a camera to view:", "1. Flight D"});
        if (roomSelection != '1' && roomSelection != '2' && roomSelection != '3' && roomSelection != '4' && roomSelection != '5')
        {
            while (roomSelection != '1' && roomSelection != '2' && roomSelection != '3' && roomSelection != '4' && roomSelection != '5')
            {
                roomSelection = ani.centeredTypingGetChar({"Invalid Selection.", " ", "Please select a camera to view:", "1. Flight Deck", "2. Crew Quarters ", "3. Briefing Room", "4. Airlock", "5. Mess Hall"}, {"Invalid Selection.", " ", "Please select a camera to view:", "1. Flight Deck", "2. Crew Quarters ", "3. Briefing Room", "4. Airlock", "5. Mess Hall"});
            }
        }
    }
    else {
        roomSelection = ani.centeredTypingGetChar({"Please select a camera to view:", "1. Flight Deck", "2. Crew Quarters ", "3. Briefing Room", "4. Airlock"}, {"Please select a camera to view:", "1. Flight D"});
        if (roomSelection != '1' && roomSelection != '2' && roomSelection != '3' && roomSelection != '4')
        {
            while (roomSelection != '1' && roomSelection != '2' && roomSelection != '3' && roomSelection != '4')
            {
                roomSelection = ani.centeredTypingGetChar({"Invalid Selection.", " ", "Please select a camera to view:", "1. Flight Deck", "2. Crew Quarters ", "3. Briefing Room", "4. Airlock"}, {"Invalid Selection.", " ", "Please select a camera to view:", "1. Flight Deck", "2. Crew Quarters ", "3. Briefing Room", "4. Airlock"});
            }
        }
    }
	
	//while (true)
	//{
	switch (roomSelection)
	{
        case '1':
            if (state.isRoomUnlocked(GameState::RoomName::FlightDeck, state))
            {
                //state.enterRoom(GameState::RoomName::FlightDeck, state);
                //a way back home... a brief scene plays and the game ends, 
                //returning the player to the reality they had temporarily abandoned
            }
            else
            {
                state.enterRoom(GameState::RoomName::FlightDeckIntro, state);
            }
            break;
        case '2':
            state.enterRoom(GameState::RoomName::CrewQuarters, state);
            break;
        case '3':
            state.enterRoom(GameState::RoomName::BriefingRoomIntro, state);
            break;
        case '4':
            state.enterRoom(GameState::RoomName::Airlock, state);
            break;
        case '5':
            state.enterRoom(GameState::RoomName::MessHall, state);
            break;

        default:
            break;
	}
}
