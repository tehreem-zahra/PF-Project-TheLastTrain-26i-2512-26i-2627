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

// Movement validation and resource adjustments without structures
