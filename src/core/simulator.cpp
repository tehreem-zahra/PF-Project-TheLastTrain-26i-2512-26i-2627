#include <iostream>
#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
using namespace std;
bool handleMoveCommand(int targetFloor, int targetRoom, int& currentFloor, int& currentRoom, int& energy, int& time, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int& emergencyTripsLeft, bool lift2Operational)      
{
   if((targetFloor<1 || targetFloor>NUM_FLOORS)||(targetRoom<1 || targetRoom>ROOMS_PER_FLOOR))
   {
       cout<<"Invalid destination"<<endl;
       return 0;
   }
   if(targetFloor==currentFloor && targetRoom==currentRoom)
   {
      cout<<"You are currently on your desired destination"<<endl;
      return 0;
   }
   char connType;
   if(isDirectlyConnected(currentFloor,currentRoom,targetFloor,targetRoom,
        horizontalConn,connType)==0)
   {
     cout<<"No direct path exists"<<endl;
     return 0;
   }
   if(canTraverse(targetFloor,targetRoom,connType,inventory,
        inventoryCount,emergencyTripsLeft,lift2Operational)==0)
   {
     cout<<"Movement is blocked"<<endl;
     return 0;
   }
   int energyCost,timeCost;
   if(connType==CONN_WINDOW)
   {
      energyCost=COST_MOVE_WINDOW_ENERGY;
      timeCost=COST_MOVE_WINDOW_TIME;
   }
   else if(connType==CONN_LIFT1 || connType==CONN_LIFT2)
   {
      energyCost=COST_MOVE_LIFT_ENERGY;
      timeCost=COST_MOVE_LIFT_TIME;
   }
   else
   {
      energyCost=COST_MOVE_ORDINARY_ENERGY;
      timeCost=COST_MOVE_ORDINARY_TIME;
   }
   applyResourceDelta(energy,time,energyCost,timeCost);
   if(connType==CONN_LIFT2 && lift2Operational==0 && emergencyTripsLeft>0)
   {
      emergencyTripsLeft-=1;
   }
   currentFloor=targetFloor;
   currentRoom=targetRoom;
   return 1;
}       
void runSimulation(int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    while(1)
    {
       /*making a local variable as there was need of this in move command and it is
         not passed in the parameters as well, and its value is 0, false as it was
         set to 0 by loadinitialstate. It will become 1 when fuse will be installed.*/ 
       bool lift2Operational=objectives[OBJ_LIFT2_ACTIVE];
       //calling functions from viewer iface
       renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,
       inventoryCount,emergencyTripsLeft); //to display score etc
       renderRoomDetails(playerFloor,playerRoom,roomEntities,
       entityCounts[playerFloor-1][playerRoom-1]);//to display room details,inventory
       renderAsciiBuilding(playerFloor,playerRoom);//to display player's location,map
       renderObjectivesChecklist(objectives);//to display objectives list
       char command[MAX_LINE_LEN];
       cin>>command;
       if(stringEquals(command,"move"))
       {
           int targetFloor,targetRoom;
           cin>>targetFloor;
           cout<<" ";
           cin>>targetRoom;
           //calling move function
           handleMoveCommand(targetFloor,targetRoom,playerFloor,playerRoom,energy,time,
           horizontalConn,inventory,inventoryCount,emergencyTripsLeft,lift2Operational);
       }
       else if(stringEquals(command,"inspect"))
       {
           //calling inspect function
           handleInspectCommand(playerFloor,playerRoom,energy,time,roomEntities,
           entityCounts[playerFloor-1][playerRoom-1],objectives,score);
       }
       else if(stringEquals(command,"collect"))
       {
           char itemSymbol;
           cin>>itemSymbol;
           //calling collect function
           handleCollectCommand(itemSymbol,playerFloor,playerRoom,energy,time,score,
           roomEntities,entityCounts[playerFloor-1][playerRoom-1],inventory,
           inventoryCount,objectives);
       }
       else if(stringEquals(command,"use"))
       {
           char itemSymbol;
           cin>>itemSymbol;
           //calling use function
           handleUseCommand(itemSymbol,playerFloor,playerRoom,energy,time,score,
           inventory,inventoryCount,objectives);
       }
       else if(stringEquals(command,"unlock"))
       {
           char code[MAX_LINE_LEN];
           cin>>code;
           //calling unlock function
           handleUnlockCabinetCommand(code,playerFloor,playerRoom,objectives,
           score,roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
       } 
       else if(stringEquals(command,"exit"))
       {
           break;
       }
       else
       {
          cout<<"Unrecognized command"<<endl;
       }
       if(checkEndConditions(energy,time,objectives)==1)
           break;
    }
    //player gets to know the final resources
    renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,
    inventoryCount,emergencyTripsLeft); //to display score etc
    renderObjectivesChecklist(objectives);//to display objectives list
    //final summary
    writeGameSummaryReport("./out/game_summary.txt",score,energy,time,
    objectives,objectives[OBJ_MISSION_WON]);
}
// Modular simulation loop using primitive variables

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){
//checks if the player has enough time and energy to do a certain task
if(energy+COST_INSPECT_ENERGY<0 || time+COST_INSPECT_TIME<0)
{
        return false;
    }
//subtracts the energy and time for inspecting 
applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
    //lists the entities 
    for (int j=0; j<entityCount; j++) {
    char entity = roomEntities[currentFloor][currentRoom][j];
if (entity==ENT_CLUE_4 && !objectives[OBJ_CLUE_4])
{
    objectives[OBJ_CLUE_4]=true;
    applyScoreDelta(score,SCORE_CLUE_FOUND); //adds 10 to score 
}
else if(entity==ENT_CLUE_2 && !objectives[OBJ_CLUE_2]) 
{
objectives[OBJ_CLUE_2]=true;
    applyScoreDelta(score,SCORE_CLUE_FOUND);
        } 
     else if(entity==ENT_CLUE_7 && !objectives[OBJ_CLUE_7])
        {
        objectives[OBJ_CLUE_7]=true;
         applyScoreDelta(score,SCORE_CLUE_FOUND); //adds 10 to score
        }
    }
    return true;
}

//func2 handlecollectcommand 
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){
//checks if the floor number actually exists in the building 
    if(currentFloor<1 || currentFloor>NUM_FLOORS)
    {
        cout<<"Invalid floor number.PLease enter a valid floor number"<<endl;
        return false;
    }
//checks if the room number exists on that floor 
if(currentRoom<1 || currentRoom>ROOMS_PER_FLOOR)
{
    cout<<"Invalid room number.PLease enter a valid room number"<<endl;
        return false;
 }
int floorIndex=currentFloor-1;
int roomIndex=currentRoom-1;
//checks if player has sufficient energy
    if(energy+COST_ITEM_PICKUP_ENERGY<0)
 {
     cout<<"You don't have enough energy to collect that item"<<endl;
        return false;
    }
//checks if player has suffienct time
    if (time+COST_ITEM_PICKUP_TIME<0)
{
        cout<<"You don't have time to collect that item"<<endl;
        return false;
    }

//checks if the player's inventory(bag) has capacity to hold items
    if(inventoryCount>=MAX_INVENTORY_CAPACITY)
    {
        cout<<"You need to remove an item inorder to collect this item"<<endl;
        return false;
  }
  //states the items that are allowed to be collected
bool canCollect=false;
if(itemSymbol==ENT_MASTER_KEY || itemSymbol==ENT_ENERGY_PACK ||itemSymbol==ENT_EMERGENCY_TOOLKIT || itemSymbol==ENT_FUSE ||
    itemSymbol==ENT_LIFT_PASS || itemSymbol==ENT_MEDICAL_KIT || itemSymbol==ENT_EMERGENCY_CARD || itemSymbol==ENT_CABINET_TRAIN_KEY ||
    itemSymbol==ENT_CAT_CARRIER || itemSymbol==ENT_OBSERVATION_TOKEN)
{
    canCollect=true; 
}
if(!canCollect)
{
    cout<<"This item cannot be collected"<<endl;
    return false;
}
//inorder to make sure that player doesnt cheat by grabbing the key without finding the clues"427"
if(itemSymbol==ENT_CABINET_TRAIN_KEY && !objectives[OBJ_CABINET_UNLOCKED])
{
cout<<"The cabinet is locked.You need to unlock it first.\n";
    return false;
}
int index=-1;
for(int i=0; i<entityCount; i++)
{
    if(roomEntities[floorIndex][roomIndex][i]==itemSymbol)
    {
        index=i;
        break;
    }
}
if(index==-1)
{
    cout<<"The item you are looking for is not here"<<endl;
    return false;
}
//subtracts energy and time for picking up an item
applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
//places the item into player's inventory(bag) and updates the number of items in the bag 
inventory[inventoryCount]=itemSymbol;
inventoryCount++;
//removes the item from the room and slides remaining item to the left 
for (int i=index; i<entityCount-1; i++)
{
roomEntities[floorIndex][roomIndex][i]=roomEntities[floorIndex][roomIndex][i+1];
}
roomEntities[floorIndex][roomIndex][entityCount-1]=ENT_NONE;
entityCount--;
//checks if the item player has collected falls in objective and if yes so adds up the score 
if (itemSymbol == ENT_MASTER_KEY && !objectives[OBJ_MASTER_KEY])
{
objectives[OBJ_MASTER_KEY]=true;
    applyScoreDelta(score,SCORE_KEY_COLLECT);
}
else if(itemSymbol==ENT_CABINET_TRAIN_KEY && !objectives[OBJ_TRAIN_KEY])
{
objectives[OBJ_TRAIN_KEY]=true;
    applyScoreDelta(score,SCORE_TRAIN_KEY);
}
else if(itemSymbol==ENT_FUSE && !objectives[OBJ_FUSE_COLLECTED])
{
objectives[OBJ_FUSE_COLLECTED]=true;
}
else if(itemSymbol==ENT_LIFT_PASS && !objectives[OBJ_LIFT_PASS])
{
objectives[OBJ_LIFT_PASS]=true;
    applyScoreDelta(score,SCORE_LIFT_PASS);
    if(objectives[OBJ_FUSE_INSTALLED])
     {
        objectives[OBJ_LIFT2_ACTIVE]=true;
        }
    }
    else if(itemSymbol==ENT_CAT_CARRIER && !objectives[OBJ_CAT_CARRIER])
    {
        objectives[OBJ_CAT_CARRIER]=true;
    }
    cout<<"Collected "<<itemSymbol<<endl;
return true;
 }