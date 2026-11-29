#include "physics.h"
#include "switches.h"
#include "util.h"
bool canUseLift1(int fromFloor, int toFloor)
{
   if((fromFloor==1 && toFloor==2) || (fromFloor==2 && toFloor==1))
         return 1;
   else
         return 0;
}
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
     if(fromFloor!=2 && fromFloor!=4 && fromFloor!=5)
          return 0;
     if(toFloor!=2 && toFloor!=4 && toFloor!=5)
          return 0;
     if(fromFloor==toFloor)
          return 0;
     if(lift2Operational==1)
          return 1;
     else if(emergencyTripsLeft>0)
          return 1;
     else
          return 0;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
    return hasItem(inventory,inventoryCount,ENT_MASTER_KEY);
}
// Door lock mechanics, lifts, and cabinet verification without structures
//installs the fuse into the Control Panel,removes it from inventory and updates the score
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& score)
{
//checks if the fuse has already been installed
if(objectives[OBJ_FUSE_INSTALLED])
{
return false;
}
//checks if the player has the fuse in their inventory(bag)
if(!hasItem(inventory, inventoryCount, ENT_FUSE))
{
return false;
}
//removes the fuse from inventory(bag),updates objectives,and updates score
removeItem(inventory,inventoryCount,ENT_FUSE);
objectives[OBJ_FUSE_INSTALLED]=true;
applyScoreDelta(score,SCORE_INSTALL_FUSE);
if(objectives[OBJ_LIFT_PASS])
{
 objectives[OBJ_LIFT2_ACTIVE] = true;
 }
    return true;
}
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]){
//to check if valid code has been entered
  if(enteredCode==nullptr){
    return false;
  }
  //to check if the player has actualy found 3 code digits to enter
  if(!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7]){
    return false;
  }
  //to check the entered code matches the "427"
  if (enteredCode[0]=='4' && enteredCode[1]=='2' && enteredCode[2]=='7' && enteredCode[3]=='\0'){
        return true;
    }

    return false; 
}

