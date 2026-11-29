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
