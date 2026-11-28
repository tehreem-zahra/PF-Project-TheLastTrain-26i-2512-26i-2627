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
// Modular simulation loop using primitive variables
