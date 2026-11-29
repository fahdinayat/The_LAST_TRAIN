#include<iostream>
#include "switches.h"
#include "util.h"
#include "physics.h"
using namespace std;
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft){
   if (fromFloor != 1 && fromFloor != 3 && fromFloor != 4) return false;
   if (toFloor != 1 && toFloor != 3 && toFloor != 4) return false;

   if (fromFloor == toFloor) return false;

    if(lift2Operational==1 || emergencyTripsLeft>0) sreturn true;
    else return false;
    
}
bool canUseLift1(int fromFloor, int toFloor){
  if ((fromFloor == 0 && toFloor == 1) || (fromFloor == 1 && toFloor == 0)){return true;}
  else {return false;}
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score){
  if (objectives[OBJ_FUSE_INSTALLED] == true){
    cout << "Fuse is already installed "<< endl;
    return false;
  }
  if (hasItem(inventory, inventoryCount, ENT_FUSE) == false){
    cout << "You do not have the fuse in your inventory" << endl;
    return false;
  }
  removeItem(inventory, inventoryCount, ENT_FUSE);
  objectives[OBJ_FUSE_INSTALLED] = true;
  applyScoreDelta(score, SCORE_INSTALL_FUSE);
  
  if (objectives[OBJ_LIFT_PASS] == true){objectives[OBJ_LIFT2_ACTIVE] = true;}
  cout << "Fuse installed into the Control Panel!"<<endl;
  return true;
}


bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount){
  return hasItem(inventory, inventoryCount,ENT_MASTER_KEY);
}
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]){
  bool hasAllClues = (objectives[OBJ_CLUE_4] == true) && (objectives[OBJ_CLUE_2] == true)
                  && (objectives[OBJ_CLUE_7] == true);
  if (hasAllClues == false){return false;}
  if (stringEquals(enteredCode, "427") == true)
  {return true;}
  else {return false;}
}