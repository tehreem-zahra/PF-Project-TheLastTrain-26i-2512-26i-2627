#include "switches.h"
#include "util.h"
using namespace std;
// Access control & puzzle validation without structs
bool canUseLift1(int fromFloor, int toFloor);
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft);
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount);
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score){ 
  //to check if fuse is already installed
  if(objectives[OBJ_FUSE_INSTALLED]==true) {
     return false;
  }
  int checkFuse=-1;
  for(int i=0; i<inventoryCount; i++){
     if(inventory[i] == ENT_FUSE){
        checkFuse=i;
        break;
     }
  }
 if(checkFuse== -1){
    return false;
 }
 //removing the fuse from inventory and shifting the rest items to left 
 for(int i=checkFuse; i<inventoryCount -1; i++){
    inventory[i]=inventory[i + 1];
 }
 inventoryCount--;
 //the fuse is successfuly installed and now update the score
 objectives[OBJ_FUSE_INSTALLED]=true;
 score+=SCORE_INSTALL_FUSE;    //SCORE_INSTALL_FUSE=20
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


