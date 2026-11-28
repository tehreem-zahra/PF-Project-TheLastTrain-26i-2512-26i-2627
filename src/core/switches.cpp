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
