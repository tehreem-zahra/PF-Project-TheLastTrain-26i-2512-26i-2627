# The Last Train

A procedural C++ console simulation and rescue-escape game set across a 5-floor, 20-room railway facility (`5 floors x 4 rooms per floor`). Built strictly with primitive data types, fixed-size arrays, and modular headers (`no structs`, `no STL containers`).

---

## Project Directory Structure

```text
The_Last_Train/
├── README.md
├── data/
│   ├── building.txt           # ASCII facility layout and room connections
│   └── initial-state.txt      # Starting player coordinates, resources, and entity placements
├── include/
│   ├── config.h               # Grid dimensions, resource caps, action costs, score awards
│   ├── state.h                # Connection codes, entity symbols, 16 objective indices
│   ├── level.h                # Map parsing, initial state setup, entity naming
│   ├── physics.h              # Inventory operations, resource/score deltas, traversal rules
│   ├── switches.h             # Lift access, Floor 3 door lock, Fuse panel, Cabinet code
│   ├── simulator.h            # Main loop, command handlers, win/lose checks
│   ├── viewer_iface.h         # Dashboard, room details, ASCII map, objectives checklist
│   ├── logger.h               # Save/load game state & summary report generation
│   └── util.h                 # String trimming, equality checks, integer clamping, UI headers
└── src/
    └── core/
        ├── main_core.cpp          # Program entry point
        ├── level.cpp              # Map & initial state loading implementation
        ├── physics.cpp            # Movement validation, inventory & resource helpers
        ├── switches.cpp           # Puzzle & lift switch logic
        ├── simulator.cpp          # Command execution & simulation loop
        ├── viewer_iface_core.cpp  # Console rendering & ASCII building display
        ├── logger.cpp             # File persistence & summary reporting
        └── util.cpp               # Core utility functions
```

---

## Game Overview & Mission Objectives

The player navigates the 5-floor railway facility within strict **Energy** (`0–100`) and **Time** (`0–50`) limits to unlock restricted areas, restore lift power, rescue stranded victims, and prepare the final train for departure.

### Key Objectives (`NUM_OBJECTIVES = 16`)
1. **Master Key (`<`):** Collect the Master Key to unlock Floor 3's locked door (`L`).
2. **Clue Digits (`4`, `2`, `7`):** Discover all three clue digits hidden across the facility.
3. **Security Cabinet & Train Key (`^`):** Unlock the security cabinet in **F5-R1** using the code `427` to unlock and collect the Train Key.
4. **Fuse (`*`) & Lift Pass (`(`):** Collect the Lift Pass and install the Fuse into the Control Panel (`;`) in **F3-R4** to activate **Lift 2** (3 emergency trips).
5. **Rescue Passenger (`!`):** Collect the Medical Kit (`%`) and treat the injured passenger in **F4-R1**.
6. **Secure Cat (`~`):** Collect the Cat Carrier (`@`) and secure the stranded cat in **F3-R3**.
7. **Prepare Train & Mission Victory:** Complete all rescue and key objectives to prepare the train and win the mission.

---

## Game Mechanics, Costs & Scoring

### Resource Pools & Action Costs
| Action / Pool | Energy | Time | Notes |
| :--- | :---: | :---: | :--- |
| **Starting Pool** | `100` | `50` | Clamped to `[0, 100]` Energy and `[0, 50]` Time |
| **Ordinary Door (`D`)** | `-2` | `-1` | Standard room-to-room movement |
| **Window (`W`)** | `-3` | `-2` | Window traversal between adjacent rooms |
| **Lift Traversal** | `-4` | `-3` | Moving between floors via Lift 1 or active Lift 2 |
| **Inspect Room / Entity** | `-1` | `-1` | Discovers clue digits (`4`, `2`, `7`) and examines room entities |
| **Collect Item** | `-1` | `-1` | Adds item to inventory (max capacity `10`) or applies instant bonus |
| **Use Item** | `-1` | `-1` | Uses Medical Kit, Cat Carrier, Fuse, or consumable pickups |

### Instant Pickups & Score Awards
| Item / Milestone | Symbol | Effect / Score Award |
| :--- | :---: | :--- |
| **Energy Pack** | `)` | `+25` Energy (capped at `100`) |
| **Emergency Toolkit** | `\` | `+15` Energy (capped at `100`) |
| **Observation Token** | `&` | `+15` Time (capped at `50`) |
| **Master Key** | `<` | `+10` Score |
| **Clue Digits** | `4`, `2`, `7` | `+10` Score each |
| **Train Key** | `^` | `+10` Score (accessible after unlocking cabinet in F5-R1) |
| **Install Fuse** | `*` | `+20` Score (installed at Control Panel `;` in F3-R4) |
| **Lift Pass** | `(` | `+20` Score (activates Lift 2 when paired with installed Fuse) |
| **Unlock Security Cabinet** | — | `+30` Score (requires all 3 clues and code `427`) |
| **Rescue Passenger** | `!` | `+100` Score (use Medical Kit `%` in F4-R1) |
| **Secure Stranded Cat** | `~` | `+100` Score (use Cat Carrier `@` in F3-R3) |
| **Prepare Train & Victory** | — | `+100` Score each |

---

## Build & Run (Windows)

Open the terminal in the project root folder (`The_Last_Train_Skeleton_Final/`) so relative paths to `data/building.txt` and `data/initial-state.txt` load properly.

### Compile
```cmd
g++ -std=c++11 -Wall -Wextra -Iinclude src/core/main_core.cpp src/core/level.cpp src/core/physics.cpp src/core/switches.cpp src/core/simulator.cpp src/core/viewer_iface_core.cpp src/core/logger.cpp src/core/util.cpp -o the_last_train.exe
```

### Run
```cmd
the_last_train.exe
```

---

## Team Work Division

### Member 1 — Building, Map & Movement
* **`src/core/level.cpp`:** `loadBuildingMap`, `loadInitialState`, `validateStartingRoom`, `getEntityName`
* **`src/core/physics.cpp`:** `hasItem`, `addItem`, `removeItem`, `applyResourceDelta`, `applyScoreDelta`, `isDirectlyConnected`, `canTraverse`
* **`src/core/switches.cpp`:** `canUseLift1`, `canUseLift2`, `unlockFloor3Door`
* **`src/core/simulator.cpp`:** `handleMoveCommand`, `runSimulation`, lose condition in `checkEndConditions`
* **`src/core/viewer_iface_core.cpp`:** `renderDashboard`, `renderRoomDetails`, `renderAsciiBuilding`

### Member 2 — Inventory, Puzzles, Persistence & Documentation
* **`src/core/util.cpp`:** `clampInt`, `trimWhitespace`, `stringEquals`, `printHeader`, `clearScreen`
* **`src/core/switches.cpp`:** `verifyCabinetCode`, `installFuseControlPanel`
* **`src/core/simulator.cpp`:** `handleCollectCommand`, `handleInspectCommand`, `handleUseCommand`, `handleUnlockCabinetCommand`, win condition in `checkEndConditions`
* **`src/core/viewer_iface_core.cpp`:** `renderObjectivesChecklist`
* **`src/core/logger.cpp`:** `writeGameSummaryReport`, `saveGameStateToFile`, `loadGameStateFromFile`

