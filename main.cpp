#ifdef _WIN32
#include <windows.h>
#elif defined(__APPLE__) || defined(__linux__)
#include <termios.h>
#include <unistd.h>
#include <cstdio>
#endif


#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include "Animation.h"
#include "Rooms.h"
#include "GameState.h"
#include "Items.h"



using namespace std;
using namespace std::chrono;
using namespace std::chrono_literals;

#if defined(__APPLE__) || defined(__linux__)
char _getch() 
{
    struct termios savedTerm, tempTerm;
    char ch;

    tcgetattr(STDIN_FILENO, &savedTerm);
    tempTerm = savedTerm;//copy settings into temp settings
    tempTerm.c_lflag &= ~(ICANON | ECHO); //turn off line buffering and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &tempTerm);//apply temp settings
    ch = getchar();//get char
    tcsetattr(STDIN_FILENO, TCSANOW, &savedTerm);//restore original settings
    return ch;
}
#endif

int main() {
	//enable ansi sequences in windows
	#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);//finds output stream
    if (hOut != INVALID_HANDLE_VALUE) {//checks if its the console/a valid output stream
        DWORD dwMode = 0;//the rest is weird windows OS settings stuff
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
	#endif

	const string RED = "\033[31m";
    const string GREEN = "\033[32m";
    const string CYAN = "\033[36m";
    const string RESET = "\033[0m";

    cout << "\033[2J\033[H\033[?25l" << flush;
	//cout << "\e[8;25;80t" << flush; // resize terminal window to 80 x 25 characters
	Animation ani;
	Rooms rooms;
	GameState stateMain;
	Items items;


    ani.setEcho(true);
    rooms.intro();
	items.noteIntro(stateMain);
	bool flag = true;
    while (flag == true)
    {
        string userNameInput;
		ani.resizeConsole();
        stateMain.setPlayerName(ani.printTextScreenWithInput({" ENTER NAME NOW "}), stateMain);
        userNameInput = ani.centeredTypingGetChar({"You have entered ", stateMain.getPlayerName(stateMain), "Is this correct? (y/N)?"}, {"You have entered ", stateMain.getPlayerName(stateMain), "Is this correct? (y/N)?"});
        if (userNameInput == "y" || userNameInput == "Y")
        {
            flag = false;
        }
        else
        {
            cin.ignore(streamsize(), '\n');
        }
    }
	items.noteInstructions(stateMain);
	
	ani.centeredTypingNoWait({"Please select a camera to view:", "1. Flight Dic"}, 5);
	this_thread::sleep_for(0.3s);
	ani.centeredTypingNoWait({"Please select a camera to view:", "1. Flight Di"}, {"Please select a camera to view:", "1. Flight Di"}, 5);
	this_thread::sleep_for(0.1s);
	ani.setEcho(true);
        
		stateMain.exitRoom(stateMain);
        //stateMain.exitRoom(stateMain);
	

	return 0;
}
/*
	const string PASSPHRASEFLIGHTDECK = "What if the truth that I find is just a prettier lie?";
	bool flag = true;
    while (flag == true)
    {
        string passphrase = "";
		char ch = "0";
        passphrase = ani.printTextScreenWithInput({" ENTER NAME NOW "});
        if (passphrase == PASSPHRASEFLIGHTDECK)
        {
            flag = false;
        }
        else
        {
            ch = ani.centeredTypingGetChar({"Try Again? (Y/n)"});
			if (ch == "n")
			{
				enterRoom(GameState::RoomName::RoomList);
			}
        }
    }
		*/