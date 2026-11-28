#include "physics.h"
#include "util.h"
void applyScoreDelta(int& score, int deltaScore)
{
   score+=deltaScore;
}
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
  energy+=deltaEnergy;
  time+=deltaTime;
  energy=clampInt(energy,0,MAX_ENERGY);
  time=clampInt(time,0,MAX_TIME);
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
   for(int i=0;i<inventoryCount;i++)
   {
     if(inventory[i]==itemSymbol)
         return 1;
   }
   return 0;
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
   if(inventoryCount>=MAX_INVENTORY_CAPACITY)
      return 0;
   inventory[inventoryCount]=itemSymbol;
   inventoryCount+=1;
   return 1;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    int position=-1;
    for(int i=0;i<inventoryCount;i++)
    {
       if(inventory[i]==itemSymbol)
       {
           position=i;
           break;
       }
    }
    if(position==-1)
      return 0;
    for(int i=position;i<=inventoryCount-2;i++) /*we subtracted 2 from inventory count as first subtracting 1 means that the i will not be checked out of the boundary and subtracting another 1 means that it does not displays the copy of last item*/
    {
       inventory[i]=inventory[i+1];
    }
    inventoryCount-=1;
    return 1;
}
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType)
{
   outConnType=CONN_NONE;
   if(fromF==toF)
   {
      if(fromR-toR==1 || toR-fromR==1)
      {
          int smaller;
          if(fromR<toR)
            smaller=fromR;
          else
            smaller=toR;
          int gap=smaller-1;
          outConnType=horizontalConn[fromF-1][gap]; /*checks connection type like window etc*/
          if(outConnType==CONN_NONE)
             return 0;
          return 1;
      }
      return 0;
   }
   //checks staircases
   if((fromR==1 && toR==1) && ((fromF==1 && toF==2) || (fromF==2 && toF==1) || (fromF==2 && toF==3) || (fromF==3 && toF==2) || (fromF==4 && toF==5) || (fromF==5 && toF==4)))
   {
      outConnType=CONN_DOOR;
      return 1;
   }
   //check lifts
   if(((fromR==2 || toR==3) && (fromR==3 || toR==2)) && ((fromF==1 && toF==2) || (fromF==2 && toF==1)))
   {
      outConnType=CONN_LIFT1;
      return 1;
   }
   if((fromR==4 && toR==4) && (fromF==2 || fromF==4 || fromF==5) && (toF==2 || toF==4 || toF==5))
   {
      outConnType=CONN_LIFT2;
      return 1;
   } 
   return 0;
}
bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft, bool lift2Operational)
{
  //target floor and room had no use here
  if(connType==CONN_SOLID_WALL)
      return 0;
  if(connType==CONN_LOCKED_DOOR)
      return hasItem(inventory,inventoryCount,ENT_MASTER_KEY);
  if(connType==CONN_LIFT2)
     {
         if(lift2Operational==1)
            return 1;
         if(emergencyTripsLeft>0)
            return 1;
         return 0;
     }   
  return 1;
}
// Movement validation and resource adjustments without structures
