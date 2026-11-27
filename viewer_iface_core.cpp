#include "viewer_iface.h"
#include <iostream>
using namespace std;
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
    const char* todoList[OBJ_TRAIN_PREPARED + 1]={
        "Collect Master Key from Floor 1 - Room 2",
        "Find Clue Digit 4 from Floor 3 - Room 2",
        "Find Clue Digit 2 from Floor 4 - Room 3",
        "Find Clue Digit 7 from Floor 5 - Room 1",
        "Unlock Security Cabinet (Code 427) in Floor 5 - Room 1",
        "Acquire Train Key from Floor 5 - Room 1",
        "Collect Fuse from Floor 3 - Room 2",
        "Install Fuse at Control Panel in Floor 3 - Room 4",
        "Collect Lift Pass from Floor 3 - Room 4",
        "Restore Lift 2 Transit",
        "Rescue Injured Passenger in Floor 4 - Room 1",
        "Collect Cat Carrier from Floor 5 - Room 3",
        "Secure Stranded Cat in Floor 3 - Room 3",
        "Prepare & Board Final Train in Floor 5 - Room 2"
    };
cout<<  "Task Check List"   <<endl;
    for(int i = 0; i <= OBJ_TRAIN_PREPARED; i++) {
        cout<<"  "<<todoList[i] <<" : ";
        if(objectives[i]){
            cout<<"Accomplished"<<endl;
        } 
        else
        {
            cout<<"Pending"<<endl;
        }
    }
 }
