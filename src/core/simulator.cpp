#include<iostream>
#include<string>
#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "state.h"

using namespace std;
bool handleMoveCommand(int targetFloor,int targetRoom,int &currentFloor,int &currentRoom,int& energy, int& time,const char horizontalConn[5][3],const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int& emergencyTripsLeft, bool lift2Operational){

char kind;
bool connected = isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, kind);
if (!connected){
  cout << "No Path there"<<endl;
  return false;
}


bool allowed = canTraverse(targetFloor,targetRoom,kind,inventory, inventoryCount, emergencyTripsLeft, lift2Operational);
if (!allowed){
  cout<<"BLOCKED!! Either the door or lift is not working"<<endl;
  return false;
}

int energyCost = 0;
int timeCost = 0;

if (kind == 'D' || kind == 'S' || kind == 'L'){
 energyCost = -2;
  timeCost = -1;
}

else if (kind == 'W'){
  energyCost = -3;
  timeCost = -2;
}
else if (kind == 'A' || kind == 'B'){
  energyCost = -4;
  timeCost = -3;
}

if (kind == 'B' && lift2Operational == false){emergencyTripsLeft = emergencyTripsLeft -1;}
applyResourceDelta (energy, time, energyCost, timeCost);
currentFloor = targetFloor;
currentRoom = targetRoom;
return true;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES]){
if(!hasItem(inventory,inventoryCount,itemSymbol)){
    cout << "You don't have that item." << endl;
    return false;
}
if (itemSymbol == ENT_MEDICAL_KIT){
    if (currentFloor != 3 || currentRoom != 0){
        cout << "The Medical Kit can only be used on the Passenger in F4-R1." << endl;
        return false;
    }
if (objectives[OBJ_PASSENGER_RESCUED]){
    cout << "The Passenger is already rescued." << endl;
    return false; }
applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
objectives[OBJ_PASSENGER_RESCUED] = true;
removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
cout << "Passenger rescued!" << endl;
return true;
}
if(itemSymbol==ENT_CAT_CARRIER){
    if(currentFloor!=2 || currentRoom!=2){
        cout<<"The Cat Carrier can only be used to save cat at F3-R3"<<endl;
        return false;
    }
    if(objectives[OBJ_CAT_SECURED]==true){
        cout<<"The Cat is already rescued"<<endl;
        return false;
    }
    applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
    applyScoreDelta(score,SCORE_SECURE_CAT);
    objectives[OBJ_CAT_SECURED]=true;
    removeItem(inventory,inventoryCount,ENT_CAT_CARRIER);
    cout<<"Cat Rescued!"<< endl;
    return true;
    
}
if(itemSymbol==ENT_FUSE){
    if(currentFloor!=2 || currentRoom!=3){
        cout<<"The Fuse can only be used in F3-R4"<<endl;
        return false;
    }
    if(objectives[OBJ_FUSE_INSTALLED]==true){
        cout<<"The Fuse is already installed"<<endl;
        return false;
    }
    if(!installFuseControlPanel(inventory,inventoryCount,objectives,score)){
    return false;
    }
    applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
    cout<<"Fuse Installed!"<<endl;
    return true;
    
}
if(itemSymbol==ENT_CABINET_TRAIN_KEY){
    if(currentFloor!=4 || currentRoom!=1){
        cout<<"The Train key can only be used in F5-R2"<<endl;
        return false;
    }
    if (objectives[OBJ_PASSENGER_RESCUED]==false || objectives[OBJ_CAT_SECURED]==false){
        cout<<"Cat and Passenger needs to be recued before boarding"<<endl;
        return false;

    }
    applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
    applyScoreDelta(score,SCORE_PREPARE_TRAIN);
    objectives[OBJ_TRAIN_PREPARED]=true;
    objectives[OBJ_MISSION_WON]=true;
    applyScoreDelta(score,SCORE_MISSION_VICTORY);

    cout<<"Congrats Mission Won!"<< endl;
    return true;
    
}
cout << "That item can't be used." << endl;
return false;
}

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){

  applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
  cout << "Inspecting floor " << (currentFloor+1) << "Room" << (currentRoom+1) << endl;
  if (entityCount <= 0){
    cout << "Room is empty "<<endl;
    return true;
  }
  for (int i = 0; i < entityCount; i++){
    char symbol = roomEntities[currentFloor][currentRoom][i];
    cout << "Found :" << symbol << endl;
    if ((symbol == ENT_CLUE_4) && objectives [OBJ_CLUE_4] == false){
      objectives[OBJ_CLUE_4] = true;
      applyScoreDelta(score, SCORE_CLUE_FOUND);
      cout << "Clue Digit 4 discovered! +10 score" << endl;
    }
    else if ((symbol == ENT_CLUE_2) && (objectives[OBJ_CLUE_2] == false)) {
            objectives[OBJ_CLUE_2] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "Clue Digit 2 discovered! +10 score" <<endl;
    }
    else if ((symbol==ENT_CLUE_7) && objectives[OBJ_CLUE_7]==false){
        objectives[OBJ_CLUE_7] = true;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "Clue Digit 7 discovered! +10 score" << endl;
    }
  }
  return true;
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){
  int foundIndex = -1;
  for (int i = 0; i< entityCount; i++){
    if (roomEntities[currentFloor][currentRoom][i] == itemSymbol){
      foundIndex = i;
      break;
    }
  }
  if (foundIndex == -1){
    cout << "That item is not in this room" << endl;
    return false;
  }
  if ((itemSymbol==ENT_CONTROL_PANEL)||(itemSymbol == ENT_PASSENGER)||(itemSymbol == ENT_CAT)){
    cout << "You cannot put this in your inventory"<< endl;
    return false;
  }
  if ((itemSymbol == ENT_CLUE_4) || (itemSymbol == ENT_CLUE_2) || (itemSymbol == ENT_CLUE_7)){
    cout << "Clue digits cannot be collected. Use 'inspect' to record the clue!" << endl;
    return false;
  }
  if ((itemSymbol==ENT_CABINET_TRAIN_KEY)&&(objectives[OBJ_CABINET_UNLOCKED]) == false){
    cout << "The cabinet is locked! Unlock it with the 3-digit code first" << endl;
    return false;
  }
  if (inventoryCount>=MAX_INVENTORY_CAPACITY) {
        cout << "Inventory is full!" <<endl;
        return false;
  }
  
  for (int i = foundIndex; i < entityCount - 1; i++){
      roomEntities[currentFloor][currentRoom][i] = roomEntities[currentFloor][currentRoom][i + 1];}
  roomEntities[currentFloor][currentRoom][entityCount - 1] = ENT_NONE;
  entityCount--;
  if ((itemSymbol == ENT_ENERGY_PACK) || (itemSymbol == ENT_EMERGENCY_TOOLKIT) || (itemSymbol == ENT_OBSERVATION_TOKEN)){
    applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
    if (itemSymbol == ENT_ENERGY_PACK){applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);}
    else if (itemSymbol == ENT_EMERGENCY_TOOLKIT){applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);}
    else {applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);}
    cout << "Collected and used: " << itemSymbol << endl;
    return true;
  }
  
  inventory[inventoryCount] = itemSymbol;
  inventoryCount ++;
  
  applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
  
  if ((itemSymbol == ENT_MASTER_KEY) && (objectives[OBJ_MASTER_KEY] == false)){
    objectives[OBJ_MASTER_KEY] = true;
    applyScoreDelta(score, SCORE_KEY_COLLECT);
  }
  else if (itemSymbol == ENT_FUSE){
    objectives[OBJ_FUSE_COLLECTED] = true;
  }
  else if ((itemSymbol == ENT_LIFT_PASS) && (objectives[OBJ_LIFT_PASS]  == false)) {
        objectives[OBJ_LIFT_PASS] = true;
        applyScoreDelta(score, SCORE_LIFT_PASS);
        if (objectives[OBJ_FUSE_INSTALLED] == true){
          objectives[OBJ_LIFT2_ACTIVE] = true;
        }
        }
  else if (itemSymbol == ENT_CAT_CARRIER) {objectives[OBJ_CAT_CARRIER] = true;}
  else if ((itemSymbol == ENT_CABINET_TRAIN_KEY) && (objectives[OBJ_TRAIN_KEY] == false)) {
        objectives[OBJ_TRAIN_KEY] = true;
        applyScoreDelta(score, SCORE_TRAIN_KEY);
  }

  cout<<"Collected item: "<<itemSymbol<<endl;
  return true;
}


bool checkEndConditions(int energy, int time, const bool objectives[16]){
if (objectives[14]){return true;}
if (energy == 0 || time == 0){return true;}
return false;
}


bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){
  (void)roomEntities;
  (void)entityCount;
  bool cabinetFound = false;
  for (int i = 0; i < entityCount; i++){
        if (roomEntities[currentFloor][currentRoom][i] == ENT_CABINET_TRAIN_KEY){
            cabinetFound = true;
            break;}
  }
  if (cabinetFound == false) {
        cout << "There is no cabinet in this room " << endl;
        return false;}
        
  if (objectives[OBJ_CABINET_UNLOCKED] == true){
     cout<<"The cabinet is already unlocked"<<endl;
    return false;
  }
  
  if (verifyCabinetCode(code, objectives) == false){
    cout<<"Failed to unlock! Make sure all 3 clues are found and code is correct"<<endl;
    return false;}
    
  objectives[OBJ_CABINET_UNLOCKED] = true;
  applyScoreDelta(score, SCORE_CABINET_UNLOCK);

  cout<<"Cabinet unlocked! The Train Key (^) is now ready to be collected."<<endl;
  return true;
}


void runSimulation(int& playerFloor, int& playerRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[16], int& emergencyTripsLeft,char horizontalConn[5][3],char roomEntities[5][4][5],int entityCounts[5][4]){

  bool over=false;
  int tFloor=0,tRoom=0;
  string command = " ";
  while (over==false){
    int fi=playerFloor;
    int ri=playerRoom;
    renderAsciiBuilding(playerFloor+1, playerRoom+1);
    renderDashboard(playerFloor, playerRoom, energy, time, score,inventory,inventoryCount,emergencyTripsLeft);
    renderRoomDetails(playerFloor+1, playerRoom+1, roomEntities, entityCounts[fi][ri]);
    cout << "Enter your command (move, inspect, collect, use, unlock, goals, save, load, quit)"<<endl;
    if (!(cin >> command)){break;}
    if (command == "move"){
      cout << "Enter the target floor and room"<<endl;
      cin >> tFloor >> tRoom;
      if (cin.fail()){cin.clear(); cin.ignore(1000,'\n'); tFloor=0; tRoom=0;}
      if ((tFloor < 1 || tFloor > 5) || (tRoom < 1 || tRoom > 4)){
        cout << "No such room"<<endl;
      }
      else {
        bool Lift2Flag = objectives[9];
        if(handleMoveCommand(tFloor-1, tRoom-1, playerFloor,playerRoom, energy, time,
                          horizontalConn,inventory,inventoryCount,emergencyTripsLeft,Lift2Flag))
                          clearScreen();
      }
    }
    else if (command=="inspect"){
      handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities, entityCounts[fi][ri], objectives, score);
    }
    else if (command=="collect"){
      char symbol;
      cout << "Which item symbol?"<<endl;
      cin >> symbol;
      if (handleCollectCommand(symbol, playerFloor, playerRoom, energy, time, score, roomEntities, entityCounts[fi][ri], inventory, inventoryCount, objectives) && symbol == ENT_EMERGENCY_CARD){emergencyTripsLeft = 3;}
    }
    else if (command=="use"){
      char symbol;
      cout << "Which item symbol?"<<endl;
      cin >> symbol;
      handleUseCommand(symbol, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives);
    }
    else if (command=="unlock"){
      string code;
      cout << "Enter the cabinet code"<<endl;
      cin >> code;
      handleUnlockCabinetCommand(code.c_str(), playerFloor, playerRoom, objectives, score, roomEntities, entityCounts[fi][ri]);
    }
    else if (command=="goals"){renderObjectivesChecklist(objectives);}
    else if (command=="save"){
      if (saveGameStateToFile("./out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts)) cout << "Game saved"<<endl;
      else cout << "Could not save"<<endl;
    }
    else if (command=="load"){
      if (loadGameStateFromFile("./out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts)) cout << "Game loaded"<<endl;
      else cout << "Could not load"<<endl;
    }
    else if (command=="quit"){over = true;}
    else {cout << "Unknown Command"<<endl;}
     if (checkEndConditions(energy, time, objectives) == true){over = true;}
  }
  if (objectives[14] == true ){cout << "VICTORY"<<endl;}
  else if (energy == 0 || time == 0){objectives[15] = true; cout << "Out of Energy or Time"<<endl;}
  else {cout << "You Quit"<<endl;}
  writeGameSummaryReport("./out/game_summary.txt", score, energy, time, objectives, objectives[14]);
  cout << "\n=== GAME SUMMARY ===" << endl;
  cout << "Final Score: " << score << " | Energy: " << energy << " | Time: " << time << endl;
  renderObjectivesChecklist(objectives);
  cout << "Summary report saved to ./out/game_summary.txt" << endl;
}
