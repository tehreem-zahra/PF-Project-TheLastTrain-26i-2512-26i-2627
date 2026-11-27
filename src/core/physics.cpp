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
    for(int i=position;i<=inventoryCount-2;i++)
    {
       inventory[i]=inventory[i+1];
    }
    inventoryCount-=1;
    return 1;
}



// Movement validation and resource adjustments without structures
