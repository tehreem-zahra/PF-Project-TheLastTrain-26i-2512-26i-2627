#include "level.h"
#include "util.h"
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
// Modular implementation using primitive arrays for map parsing and verification
