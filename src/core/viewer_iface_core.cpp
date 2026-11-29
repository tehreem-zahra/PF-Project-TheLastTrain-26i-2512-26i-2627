#include <iostream>
#include "viewer_iface.h"
#include "util.h"
using namespace std;
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft)
{
    cout<<"----DASHBOARD----"<<endl;
    cout<<"Floor Number: "<<playerFloor<<endl;
    cout<<"Room Number: "<<playerRoom<<endl;
    cout<<"Energy: "<<energy<<endl;
    cout<<"Time: "<<time<<endl;
    cout<<"Score: "<<score<<endl;
    cout<<"Emergency Trips Left: "<<emergencyTripsLeft<<endl;
    cout<<"---INVENTORY---";
    if(inventoryCount==0)
       cout<<"   No items in inventory"<<endl;
    else
    {
        for(int i=0;i<inventoryCount;i++)
            cout<<"   "<<inventory[i];
        cout<<endl;
    }
}
void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount)
{
    cout<<"---ROOM DETAILS---"<<endl;
    cout<<"Floor Number: "<<floor<<endl;
    cout<<"Room Number: "<<room<<endl;
    cout<<"---ITEMS---";
    if(entityCount==0)
       cout<<"   No items available in this room"<<endl;
    else
    {
       for(int i=0;i<entityCount;i++)
           cout<<"   "<<roomEntities[floor][room][i];
       cout<<endl;
    }
}
void renderAsciiBuilding(int playerFloor, int playerRoom)
{
   cout<<"---MAP OF BUILDING---"<<endl;
   for(int i=NUM_FLOORS-1;i>=0;i--)
   {
      cout<<"Floor  "<<i<<endl;
      for(int j=0;j<ROOMS_PER_FLOOR;j++)
      {
         if(i==playerFloor-1 && j==playerRoom-1)
             cout<<"Room  "<<j<<"  [PLAYER LOCATION]"<<endl;
         else
             cout<<"Room  "<<j<<endl;
      }
   }
   cout<<endl;
}
// Terminal UI and dashboard rendering using primitive parameters
