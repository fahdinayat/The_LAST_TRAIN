#include "physics.h"
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime){
energy = energy + deltaEnergy;
time = time + deltaTime;
if (energy > 100){energy = 100;}
if (time > 50){time = 50;}
if (energy < 0){energy = 0;}
if (time < 0){time = 0;}
}

// Function 5

void applyScoreDelta(int& score, int deltaScore){
score = score + deltaScore;
if (score > 520){score = 520;}
if (score < 0){score = 0;}
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
    if(inventoryCount>=MAX_INVENTORY_CAPACITY) return false;
    inventory[inventoryCount]=itemSymbol;
    inventoryCount=inventoryCount+1;
    return true;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
    int pos=0;
    while (pos < inventoryCount){
        if(inventory[pos]==itemSymbol){
            int j=pos;
            while( j < inventoryCount-1){
                inventory[j]=inventory[j+1];
                j++;}
                inventoryCount--;
            
            return true;
        }
        pos++;
    }
    return false;
}

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,const char horizontalConn[5][3], char& outConnType){
int smaller;
  if (fromF == toF){
    int gap = fromR - toR;
    if (gap < 0){
      gap = -gap;
    }
    if (gap == 1){
      if (fromR < toR){
        smaller = fromR;
      }
      else {
        smaller = toR;
      }
      char letter = horizontalConn[fromF][smaller];
      outConnType = letter;
      if (letter == 'D' || letter == 'W' || letter == 'L'){return true;}
      else {return false;}
    }
  }
  
  // Stairs
  
  if (fromR == 0 && toR == 0){
    if ((fromF == 0 && toF == 1) || (fromF == 1 && toF == 0) ||
      (fromF == 1 && toF == 2) || (fromF == 2 && toF == 1) ||
      (fromF == 3 && toF == 4) || (fromF == 4 && toF == 3)){
      outConnType = 'S';
      return true;
    }
  }
  
  // Lift 1
  if ((fromF == 0 && toF == 1) || (fromF == 1 && toF == 0)){
    if ((fromR == 1 || fromR == 2) && (toR == 1 || toR == 2)){
      outConnType = 'A';
      return true;
    }
  }
  
  // Lift 2
  if (fromR == 3 && toR == 3){
    if ((fromF == 1 || fromF == 3 || fromF == 4) && (toF == 1 || toF == 3 || toF == 4) && (fromF != toF)){
      outConnType = 'B';
      return true;
    }
  }
return false;
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){
  for (int i = 0; i < inventoryCount; i++){
    if (inventory[i] == itemSymbol){return true;}
    }
   return false;            
}
// Function 8
// Check whether we can use the actual connections between the rooms, floors ... etc (staircases, lifts /........)

bool canTraverse(int targetFloor,int targetRoom,char connType,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft, bool lift2Operational){
  (void) targetFloor;
  (void) targetRoom;
  if (connType == 'W' || connType == 'A' || connType == 'S' || connType == 'D'){return true;}
  if (connType == 'L'){return hasItem(inventory, inventoryCount, '<');}
  if (connType == 'B'){
    if (lift2Operational == true){return true;}
    if ( hasItem (inventory, inventoryCount, '$') && emergencyTripsLeft > 0 ){return true;}
  return false;
  }
return false;
}