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

//??Fuel,
//Note1Lifeboat,
//KeycardFuelStorage,
//FuelGauge,
class Items
{
public:
void fuelGauge(GameState& state);
void keycardFuelStorage(GameState& state);
//Tentative list of rooms which these notes may appear:
    //1. lifeboat, 2. crewquarters, 3. dockinghub, 4. engineroom, 5. hallway
    //if we actually have time to make a wide array of rooms I'm
    //ok with switching this around
void noteIntro(GameState& state);
void noteInstructions(GameState& state);
void note1( GameState& state);//Lifeboat
void note2( GameState& state);//ExerciseRoom
void note3( GameState& state);//Hallway
void note4( GameState& state);//HydroFarm
void note5( GameState& state);//MedBay
void note25( GameState& state);//ObservationDome, note 2.5, found last




};