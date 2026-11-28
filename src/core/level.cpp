#include <iostream>
#include <fstream>
#include "level.h"
#include "util.h"
using namespace std;
const char* getEntityName(char entitySymbol)
{
   if(entitySymbol==ENT_MASTER_KEY)
       return "Master Key";
   else if(entitySymbol==ENT_ENERGY_PACK)
       return "Energy Pack";
   else if(entitySymbol==ENT_EMERGENCY_TOOLKIT)
       return "Emergency Toolkit";
   else if(entitySymbol==ENT_CLUE_4)
       return "Clue Digit 4";
   else if(entitySymbol==ENT_FUSE)
       return "Fuse";
   else if(entitySymbol==ENT_CAT)
       return "Stranded Cat";
   else if(entitySymbol==ENT_CONTROL_PANEL)
       return "Control Panel Terminal";
   else if(entitySymbol==ENT_LIFT_PASS)
       return "Lift Pass";
   else if(entitySymbol==ENT_PASSENGER)
       return "Stranded Passenger";
   else if(entitySymbol==ENT_MEDICAL_KIT)
       return "Medical Kit";
   else if(entitySymbol==ENT_EMERGENCY_CARD)
       return "Emergency Access Card";
   else if(entitySymbol==ENT_CLUE_2)
       return "Clue Digit 2";
   else if(entitySymbol==ENT_CLUE_7)
       return "Clue Digit 7";
   else if(entitySymbol==ENT_CABINET_TRAIN_KEY)
       return "Cabinet / Train Key";
   else if(entitySymbol==ENT_CAT_CARRIER)
       return "Cat Carrier";
   else if(entitySymbol==ENT_OBSERVATION_TOKEN)
       return "Observation Token";
   else 
       return "Unidentified Object";
}
bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
   //horizontalconn is unused here
   if(startFloor<1 || startFloor>NUM_FLOORS)
        return 0;
   if(startRoom<1 || startRoom>ROOMS_PER_FLOOR)
        return 0;
   return 1;
}
bool loadInitialState(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
    //playerfloor,room and inventory were unused
    ifstream file("filename");
    if(file.is_open())
    {  
       inventoryCount=0;
       emergencyTripsLeft=0;
       for(int i=0;i<NUM_OBJECTIVES;i++)
            objectives[i]=0;
       char label[MAX_NAME_LEN],value[MAX_NAME_LEN];
       while(file>>label)
       {
           if(stringEquals(label,"INITIAL_ENERGY:"))
                file>>energy;
           else if(stringEquals(label,"INITIAL_TIME:"))
                file>>time;
           else if(stringEquals(label,"INITIAL_SCORE:"))
                file>>score;
           else if(stringEquals(label,"PASSENGER_RESCUED:"))
           {
                file>>value;   
 objectives[OBJ_PASSENGER_RESCUED]=stringEquals(value,"YES");                                
           }     
           else if(stringEquals(label,"CAT_RESCUED:"))
           {
                file>>value;   
                objectives[OBJ_CAT_SECURED]=stringEquals(value,"YES");                                
           }  
           else if(stringEquals(label,"CABINET_UNLOCKED:"))
           {
                file>>value;   
                objectives[OBJ_CABINET_UNLOCKED]=stringEquals(value,"YES");                                
           }  
           else if(stringEquals(label,"TRAIN_KEY_COLLECTED:"))
           {
                file>>value;   
               objectives[OBJ_TRAIN_KEY]=stringEquals(value,"YES");                                
           }    
           else if(stringEquals(label,"FUSE_INSTALLED:"))
           {
                file>>value;   
                objectives[OBJ_FUSE_INSTALLED]=stringEquals(value,"YES");                                
           }  
           else if(stringEquals(label,"LIFT_PASS_COLLECTED:"))
           {
                file>>value;   
                objectives[OBJ_LIFT_PASS]=stringEquals(value,"YES");                                
           }  
           else if(stringEquals(label,"TRAIN_PREPARED:"))
           {
                file>>value;   
                objectives[OBJ_TRAIN_PREPARED]=stringEquals(value,"YES");                                
           } 
           else
                file>>value; 
       }
       if(energy<0 || energy>MAX_ENERGY || time<0 || time>MAX_TIME)
            file.close();
            return 0;
       file.close();
       cout<<"Initial state loaded"<<endl;
       return 1;
    }
    else
    {
       cout<<"File not found"<<endl;
       return 0;
    }
}
// Modular implementation using primitive arrays for map parsing and verification
