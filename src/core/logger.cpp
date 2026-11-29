#include "logger.h"
#include "util.h"
#include <fstream>
using namespace std;
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    //Opens the file for writing
    ofstream savefile(filename);
    if(!savefile.is_open())
    {
        return false;
    }
    //saves the floor,room,energy,timeleft,score and emergecncy trips left at the time when players pauses 
    savefile<<playerFloor<<" "<<playerRoom<<" "<<energy<<" "<<time<<" "<<score<<" "<<emergencyTripsLeft<<endl;
    //count the number of items in players bag(inventory) and writes the specific items in its bag
    savefile<<inventoryCount<<endl;
    for(int i=0; i< inventoryCount; i++){
        savefile<<inventory[i]<<" ";
    }
    savefile<<endl;
    //writes which objectives/tasks are done and saves true(1) or false(0) to the file
    for(int i=0; i<NUM_OBJECTIVES; i++){
        savefile<<objectives[i]<<" ";
    }
    savefile<<endl;
    //goes into ach floor's room and saves the num of entites and also saves the name of entities
    for(int j=0;j<NUM_FLOORS; j++){
        for(int r=0; r<ROOMS_PER_FLOOR; r++ ){
            savefile<<entityCounts[j][r]<<" ";
            savefile<<endl;
            for(int n=0; n<entityCounts[j][r]; n++){
            savefile<<roomEntities[j][r][n]<<" ";
        }
        savefile<<endl;
    }
  }
    savefile.close();
    return true;
    }
bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
//opens the file for reading 
ifstream readfile(filename);
 if(!readfile.is_open())
  return false;
//reads player's floor,room,energy,time,score,and emergency trips left
readfile>>playerFloor>>playerRoom>>energy>>time>>score>>emergencyTripsLeft;
//reads how many items were in the bag and places each item back into inventory
    readfile>>inventoryCount;
    for (int i=0; i<inventoryCount; i++)
    {
        readfile>>inventory[i];
    }
//reads which tasks were completed
    for (int i=0; i<NUM_OBJECTIVES; i++) {
        readfile>>objectives[i];
    }
//goes into each floor's room reads how many entities are there in each and puts each entity back in the room
 for (int j=0; j < NUM_FLOORS; j++) {
    for (int r=0; r<ROOMS_PER_FLOOR; r++) {
        readfile>>entityCounts[j][r];
            for (int n=0; n<entityCounts[j][r]; n++) {
            readfile>>roomEntities[j][r][n];
            }
        }
    }
    readfile.close();
    return true;
}
void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
//creates and opens file for writing
 ofstream progressfile(filename);
    if (!progressfile.is_open()) {
        return;
    }
progressfile<<"---------PROGRESS REPORT----------"<<endl;
if(victory){
    progressfile<<"WINNER WINNER CHICKEN DINNER"<<endl;
}
else{
    progressfile<<"YOU LOST THE GAME"<<endl;
}
//writes the player's final score energy left and time left
progressfile<<"Final Score:"<<score<<endl;
progressfile<<"Energy Left:"<<remainingEnergy<<endl;
progressfile<<"Time Left:"<<remainingTime<<endl;
//to state the task done and left
for(int i=0; i<NUM_OBJECTIVES; i++){
    if(objectives[i]){
        progressfile<<"objective"<<(i+1)<<":"<<"Completed"<<endl;
    }
    else{
        progressfile<<"objective"<<(i+1)<<":"<<"Not Completed"<<endl;
    }
}
progressfile.close();  
}




                           