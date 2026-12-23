# C++ games  
This repo contains two games implemented for the **COMP.CS.115 Programming 3: Interfaces** course at Tampere University in 2025.  
## Path  
The _path_ folder contains a program generating a Path puzzle. The main file and the skeleton for the gameboard class were provided in the
assignment, and the button class as well as the gameboard methods are implemented by me. The _path/path_test_ folder also contains simple unit tests
for the program. The tests are made utilizing Qt:s test framework, and are fully implemented by me.
  
The game starts with four green buttons at the top of the game board and four red buttons at the bottom of the game board, and the goal is to
move all the red buttons to the top and the green buttons to the bottom.
It is not allowed to move a button over another button. When printing the game board, green button is represented by 'G', red button by 'R',
empty hole by 'o', and unused position by empty space.  
```
===============
|   | 1 2 3 4 |
---------------
| 1 | G G G G |
| 2 |   o     |
| 3 |   o o   |
| 4 |   o     |
| 5 | R R R R |
===============
```
  
Each round the player gives a source point and a target point, making the given button
to be moved to the target position (if possible). The coordinates for the points are given one number at a time:
```
Enter start point (x, y) and destination point (x, y), or q to quit: x1  
y1  
x2  
y2  
```
where x1, y1, x2, y2 are the desired coordinates.  
### Running the program  
The Path game can be run in a terminal with just a C++ compiler. Using g++, in the _path_ folder:
```
g++ *.cpp  
./a.out  
```
## Chess  
The _chess_ folder contains a program generating a simplified Chess game that is played through a GUI. The main file and chess, chessboard, chesspiece, knight and pawn classes
as well as the skeletons for the bishop, king, queen and rook classes were provided in the assignment. The mainwindow class and the methods for the
bishop, king, queen and rook are implemented by me. The program is made utilizing Qt classes.  

The game is to be played by two players alternating turns on the same computer. The GUI shows the game board and an info label telling which player's turn it is.
A detailed description of how to play the game can be found in the file "instructions.txt".  
### Running the program
**Prerequisites**  
- C++ compiler
- Qt 5 / Qt 6  

**Build and run**  
Open the .pro file in Qt Creator and click Run  
or  
build via the terminal. In the chess folder:  
```
qmake  
make  
./chess
```
