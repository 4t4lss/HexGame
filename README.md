# 🎮 Hex Game

## TEAM GCC
- Andres
- Shawn 
- Brennan
- Sam
- Dominic

<img width="50%" height="50%" alt="Main Menu Screenshot" src="images/MainMenu.png">

> [!NOTE]
> **USING:** gcc (GCC) 16.2.1 20260810

---

## 🚀 Quick Start
### Prerequisites

Make sure you have the following in your system:
- **Cmake** (version 3.15 or higher recommended)
- A C++ compiler supporting **C++11** (GCC, CLang, or MSVC)
- **Git**
- **SDL4.0**
- **Ninja**

### Installation & Building

1, **Clone the repository:**
```bash
git clone https://github.com/4t4lss/HexGame
```

2, **Configure the project:**
```bash
cmake --preset <your system> .
```

3, **Build the project:**
```bash
cmake --build --preset <your system>
```

4, **Run executable**
Depends on your system.

### Compiling on different machines

Windows:
```bash
git clone https://github.com/4t4lss/HexGame

cd HexGame

cmake --preset windows .

cmake --build --preset windows
```

Mac Os:
```zsh
git clone https://github.com/4t4lss/HexGame

cd HexGame

cmake --preset macos .

cmake --build --preset macos
```

Linux:
```zsh
git clone https://github.com/4t4lss/HexGame

cd HexGame

cmake --preset linux .

cmake --build --preset linux
```

### Running in graphical interface mode

Windows:
```bash
.\build\hexLauncher
```

Linux and Mac:
```zsh
build/hexLauncher
```

### Running in test mode

Windows:
```bash
Get-Content .\testCases\hex_sample_input.txt | .\build\hexLauncher --test > .\build\actualOutput.txt
```

Linux and Mac:
```zsh
build/hexLauncher --test < testCases/hex_sample_input.txt > build/actualOutput.txt
```

---


## 🎨 Overview

### Input controls

Playing this game is just like playing ordinary hex.  
- In order to place a move on the grid, the player must click on the intended cell on their turn. 
- The rest of the controls are simple buttons with labels of what the button does. 
### Known limitations

 There are no limitations >:)

---

## 📁 Repository Structure
```text
.
├── build
│   ├── actualOutput.txt
│   └── hexLauncher
├── CMakeLists.txt
├── CMakePresets.json
├── images
│   ├── Board.png
│   ├── Help.png
│   ├── MainMenu.png
│   └── Pause.png
├── include
│   ├── charPlotter.h
│   ├── GameLogic.h
│   ├── GameObjects.h
│   ├── HashFunction.h
│   ├── InputInterface.h
│   ├── OutputInterface.h
│   ├── SDLInput.h
│   ├── SDLOutput.h
│   ├── SDL_Plotter.h
│   ├── TestInput.h
│   ├── TestOutput.h
│   ├── uiButtons.h
│   └── WindowManager.h
├── README.md
├── src
│   ├── GameLogic.cpp
│   ├── main.cpp
│   ├── SDLInput.cpp
│   ├── SDLOutput.cpp
│   ├── SDL_Plotter.cpp
│   ├── SDL_Plotter_Demo.cpp
│   ├── TestInput.cpp
│   ├── TestOutput.cpp
│   └── WindowManager.cpp
└── testCases
    ├── hash_testing.txt
    ├── hex_sample_input.txt
    ├── hex_sample_output.txt
    ├── max_size_board.txt
    ├── min_size_board.txt
    ├── no_mistakes.txt
    ├── out_of_bounds.txt
    ├── pos_win.txt
    ├── sample_input1.txt
    ├── sample_input2.txt
    ├── sample_input3.txt
    ├── sample_output1.txt
    ├── sample_output2.txt
    └── sample_output3.txt

```

---

## 📸 Gallery / Screenshots
<img width="50%" height="50%" alt="Game Board" src="images/Board.png">
<img width="50%" height="50%" alt="Help Screen" src="images/Help.png">
<img width="50%" height="50%" alt="Pause Menu" src="images/Pause.png">
