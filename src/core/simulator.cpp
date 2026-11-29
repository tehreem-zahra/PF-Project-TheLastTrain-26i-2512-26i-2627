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
       inventoryCount,emergencyTripsLeft);
       renderRoomDetails(playerFloor,playerRoom,roomEntities,
       entityCounts[playerFloor-1][playerRoom-1]);
       renderAsciiBuilding(playerFloor,playerRoom);
       renderObjectivesChecklist(objectives);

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
       else if(stringEquals(command,"save"))
       {
           if(saveGameStateToFile("./out/savegame.txt",playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
               cout<<"Game saved successfully"<<endl;
           else
               cout<<"Could not save game"<<endl;
       }
       else if(stringEquals(command,"load"))
       {
           if(loadGameStateFromFile("./out/savegame.txt",playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
               cout<<"Game loaded successfully"<<endl;
           else
               cout<<"Could not load saved game"<<endl;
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
    inventoryCount,emergencyTripsLeft);
    renderObjectivesChecklist(objectives);

    //final summary
    writeGameSummaryReport("./out/game_summary.txt",score,energy,time,
    objectives,objectives[OBJ_MISSION_WON]);
}

// Modular simulation loop using primitive variables

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
{
    //checks if the player has enough time and energy to do a certain task
    if(energy+COST_INSPECT_ENERGY<0 || time+COST_INSPECT_TIME<0)
    {
        return false;
    }

    //subtracts the energy and time for inspecting
    applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);

    //lists the entities
    for(int j=0; j<entityCount; j++)
    {
        char entity = roomEntities[currentFloor-1][currentRoom-1][j];

        if(entity==ENT_CLUE_4 && !objectives[OBJ_CLUE_4])
        {
            objectives[OBJ_CLUE_4]=true;
            applyScoreDelta(score,SCORE_CLUE_FOUND);
        }
        else if(entity==ENT_CLUE_2 && !objectives[OBJ_CLUE_2])
        {
            objectives[OBJ_CLUE_2]=true;
            applyScoreDelta(score,SCORE_CLUE_FOUND);
        }
        else if(entity==ENT_CLUE_7 && !objectives[OBJ_CLUE_7])
        {
            objectives[OBJ_CLUE_7]=true;
            applyScoreDelta(score,SCORE_CLUE_FOUND);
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
                          bool objectives[NUM_OBJECTIVES])
{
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

    //checks if player has sufficient time
    if(time+COST_ITEM_PICKUP_TIME<0)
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

    if(itemSymbol==ENT_MASTER_KEY || itemSymbol==ENT_ENERGY_PACK || itemSymbol==ENT_EMERGENCY_TOOLKIT || itemSymbol==ENT_FUSE ||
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
    applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME);

    //places the item into player's inventory(bag) and updates the number of items in the bag
    inventory[inventoryCount]=itemSymbol;
    inventoryCount++;

    //removes the item from the room and slides remaining item to the left
    for(int i=index; i<entityCount-1; i++)
    {
        roomEntities[floorIndex][roomIndex][i]=roomEntities[floorIndex][roomIndex][i+1];
    }

    roomEntities[floorIndex][roomIndex][entityCount-1]=ENT_NONE;
    entityCount--;

    //checks if the item player has collected falls in objective and if yes so adds up the score
    if(itemSymbol==ENT_MASTER_KEY && !objectives[OBJ_MASTER_KEY])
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

//function 3
//func3 handleUseCommand
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
{
    //checks if the floor number actually exists in the building
    if(currentFloor<1 || currentFloor>NUM_FLOORS)
    {
        cout<<"Invalid floor number. Please enter a valid floor number"<<endl;
        return false;
    }

    //checks if the room number exists on that floor
    if(currentRoom<1 || currentRoom>ROOMS_PER_FLOOR)
    {
        cout<<"Invalid room numberPlease enter a valid room number"<<endl;
        return false;
    }

    //checks if the player actually has the item in their inventory(bag)
    if(!hasItem(inventory,inventoryCount,itemSymbol))
    {
        cout<<"The item you are looking for is not in you bag"<<endl;
        return false;
    }

    //checks if player has sufficient energy
    if(energy+COST_ITEM_USE_ENERGY<0)
    {
        cout<<"You don't have enough energy to use that item"<<endl;
        return false;
    }

    //checks if player has sufficient time
    if(time+COST_ITEM_USE_TIME<0)
    {
        cout<<"You don't have time to use that item"<<endl;
        return false;
    }

    //states the items that are allowed to use and applies their effects
    if(itemSymbol==ENT_MEDICAL_KIT)
    {
        //checks if player is in Floor 4 room 1 where the injured passenger is located
        if(currentFloor!=4 || currentRoom!=1)
        {
            cout<<"No injured passenger in this room"<<endl;
            return false;
        }

        //checks if the passenger has already been rescued
        if(objectives[OBJ_PASSENGER_RESCUED])
        {
            cout<<"The passenger has already been rescued"<<endl;
            return false;
        }

        //subtracts energy and time, removes medical kit, updates objective, and adds up the score
        applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
        removeItem(inventory,inventoryCount,ENT_MEDICAL_KIT);
        objectives[OBJ_PASSENGER_RESCUED] = true;
        applyScoreDelta(score,SCORE_RESCUE_PASSENGER);

        cout<<"Used Medical Kit and the passenger has been rescued"<<endl;
        return true;
    }
    else if(itemSymbol==ENT_CAT_CARRIER)
    {
        //checks if player is in Floor 3 room 3 where the stranded cat is located
        if(currentFloor!=3 || currentRoom!=3)
        {
            cout<<"There is no cat to secure in this room"<<endl;
            return false;
        }

        //checks if the cat has already been secured
        if(objectives[OBJ_CAT_SECURED])
        {
            cout<<"The cat has already been secured"<<endl;
            return false;
        }

        //subtracts energy and time, removes cat carrier, updates objective, and adds up the score
        applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
        removeItem(inventory,inventoryCount,ENT_CAT_CARRIER);
        objectives[OBJ_CAT_SECURED] = true;
        applyScoreDelta(score,SCORE_SECURE_CAT);

        cout<<"Used Cat Carrier and cat has been secured"<<endl;
        return true;
    }
    else if(itemSymbol==ENT_FUSE)
    {
        //checks if player is in Floor 3 room 4 where the control panel is located
        if(currentFloor!=3 || currentRoom!=4)
        {
            cout<<"There is no control panel in this room"<<endl;
            return false;
        }

        //installs the fuse in the control panel
        if(!installFuseControlPanel(inventory,inventoryCount,objectives,score))
        {
            cout<<"Could not install the Fuse"<<endl;
            return false;
        }

        //charges the use cost only after successful installation
        applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
        cout<<"Used Fuse Control panel powered"<<endl;

        if(objectives[OBJ_LIFT_PASS])
        {
            objectives[OBJ_LIFT2_ACTIVE]=true;
            cout<<"Lift 2 activated"<<endl;
        }
        return true;
    }

    //rejects any item that cannot be used directly here
    cout<<"This item can't be used"<<endl;
    return false;
}

// unlocks the security cabinet in Floor 5, Room 1
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
{
    if(currentFloor!=5 || currentRoom!=1)
    {
        cout<<"There is no cabinet in this room"<<endl;
        return false;
    }

    if(objectives[OBJ_CABINET_UNLOCKED])
    {
        cout<<"The cabinet is already unlocked"<<endl;
        return false;
    }

    if(!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7])
    {
        cout<<"You have not found all the clue digits yet"<<endl;
        return false;
    }

    if(!verifyCabinetCode(code,objectives))
    {
        cout<<"Wrong code"<<endl;
        return false;
    }

    objectives[OBJ_CABINET_UNLOCKED] = true;
    applyScoreDelta(score,SCORE_CABINET_UNLOCK);

    //the Train Key is already placed in F5-R1 by building.txt; add it only if missing
    bool trainKeyPresent = false;

    for(int i=0; i<entityCount; i++)
    {
        if(roomEntities[4][0][i]==ENT_CABINET_TRAIN_KEY)
        {
            trainKeyPresent=true;
            break;
        }
    }

    if(!trainKeyPresent && entityCount<MAX_ENTITIES_PER_ROOM)
    {
        roomEntities[4][0][entityCount]=ENT_CABINET_TRAIN_KEY;
        entityCount++;
    }

    cout<<"Cabinet unlocked. You can now collect the Train Key (^)"<<endl;
    return true;
}

// Returns true if the game is over: mission won, mission failed, or energy/time depleted.
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if(objectives[OBJ_MISSION_WON] || objectives[OBJ_MISSION_FAILED])
    {
        return true;
    }

    if(energy<=0 || time<=0)
    {
        return true;
    }

    return false;
}