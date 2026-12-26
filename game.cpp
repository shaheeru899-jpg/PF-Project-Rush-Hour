// Name: Shaheer ul Haq
// ID: 260201043
// Section: CS-07 B
// Project: Rush Hour - Taxi Game

// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.

using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 100;

//============= 20x20 board

const int ROWS = 20;
const int COLS = 20; // 20 rows and 20 columns
const int CELL = 40; //Each cell is of 40 pixles
int taxiRow = 0; //Row of the taxi
int taxiCol = 0; //Column of taxi means TOP-LEFT

int passRow[5];
int passCol[5]; //locations of passengers
int passengerCount = 4; //total passengers in the game
int pickedPassenger = -1; // initially no passenger is picked, -1 means no passenger is picked
int dropCount = 0; // how many passengers dropped

bool hasPassenger = false; //koi passenger betha hai ya nhi 
bool isYellowTaxi = true; // initially taxi is yellow
int destRow = 15;
int destCol = 16; // use kaha ddrop krna uski location hai yh
int board[20][20]; //20x20 board 0=road 1=building



// The player's score (increases as the game progresses).
int score = 0;

int timerLeft = 180; // 3 minutes in seconds
int timercount = 0; // Counts how many timer ticks have passed.

int trafficSlow = 0; // Controls how often the demo car moves.

int trafficRow[10] = {0,0,0}; // 3 traffic cars sab se oopar se start hongi
int trafficCol[10] = {2,9,16};

int trafficDirection[10]={0,1,2}; //the cars will be increased by the end na isiliye [10] rakha hai
//0=neeche , 1 = upar , 2 = left , 3 = right

int activeCars = 3; // Number of traffic cars currently active on the screen., baad mai brhen gi

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right

// --- Day 4 - Traffic Cars ---

int lives = 3; // lives in game
bool gameOver = false; // if it becomes true game would end.
// if these two weren't added then game would never meet its end!!

int gamestate = 0; // 0 = menu , 1 = playing , 2 = leaderboard
// to add the another screen for leaderboard and menu
//it is zero 0 in the start so menu will appear first


// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void makeBoard(){
    const char* layout[20] = { //20 constant lines 
        "00000000000000000000",
        "00011100000001110000",
        "00000000000000000000",
        "01110000000110000010",
        "00000000000000000010",
        "00000011110000000000",
        "00000000000001100000",
        "00011000000000000000",
        "00000000000111000000",
        "00000000000000000000",
        "00000111000000001100",
        "00000000000000000000",
        "01100000001110000000",
        "00000000000000011100",
        "00000000000000000000",
        "00001110000000110000",
        "00000000000000000000",
        "01110000000011100000",
        "00000000000000000000",
        "00000011100000000000"
    };
    for(int r = 0; r < ROWS; r++){
        for(int c = 0; c < COLS;c++){
            if(layout[r][c] == '1') //means if row and column dabba is one so waha pr building aaye ga 
            board[r][c] = 1; //means Building
            else
            board[r][c] = 0; //means road
        }
    }
}
void drawBoard(){
    for(int r = 0; r < ROWS; r++){
        for(int c =0; c < COLS; c++){ //to draw those 400 boxes again
            int x = c * CELL; //to convert columns into pixels 0=0pixel, 1 = 40, 2=80 ... and so on
            int y = 800 - (r + 1) * CELL; //we subtracted to show the Row 0 on top
            if(board[r][c] == 0)
            DrawSquare(x,y,CELL,colors[WHITE]); // if box is zero so we will create a white road
            else
            DrawSquare(x,y,CELL,colors[BLACK]); //Black box means building

        }
    }
}


// ============================================================
//  drawCar
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================
void drawCar() {
    int x =taxiCol * CELL;
    int y = 800 - (taxiRow + 1) * CELL;
    if(isYellowTaxi){
        DrawSquare(x, y, CELL, colors[YELLOW]);
    }else{
        DrawSquare(x,y, CELL, colors[RED]);//agar red taxi ho toh red dikhao
    }
    DrawSquare(x + 10, y + 10, 20, colors[LIGHT_BLUE]);//window

}

//for random passenger spawn

void spawnOnePassenger(int i){
    bool bad;
    do{
        bad = false;
        passRow[i] = GetRandInRange(0, 19);
        passCol[i] = GetRandInRange(0, 19);

        if(board[passRow[i]][passCol[i]] != 0) bad = true;
        if(passRow[i] == taxiRow && passCol[i] == taxiCol) bad = true;

        for(int j = 0; j < passengerCount; j++){
            if(j != i && passRow[i] == passRow[j] && passCol[i] == passCol[j])
                bad = true;
        }
        for(int j = 0; j < activeCars; j++){
            if(passRow[i] == trafficRow[j] && passCol[i] == trafficCol[j])
                bad = true;
        }
    } while(bad);
}

void spawnDestination(){
    do{
        destRow = GetRandInRange(0,19);
        destCol = GetRandInRange(0,19);
    } while(board[destRow][destCol] != 0 ||
            (destRow == taxiRow && destCol == taxiCol));
}

void spawnAllPassengers(){
    for(int i = 0; i < passengerCount; i++)
        spawnOnePassenger(i);
}
    

void drawPassenger(){
    for(int i = 0; i < passengerCount; i++){
        if(hasPassenger && i == pickedPassenger)
            continue; // jo beth gaya, wo road pe na dikhe

        int x = passCol[i] * CELL;
        int y = 800 - (passRow[i] + 1) * CELL;

        DrawCircle(x+20,y+30,8,colors[BLUE]);
        DrawLine(x+20,y+22,x+20,y+8,3,colors[BLUE]);
        DrawLine(x+20,y+8,x+12,y+0,2,colors[BLUE]);
        DrawLine(x+20,y+8,x+28,y+0,2,colors[BLUE]);
    }
}

void drawDestination(){ 
    if(!hasPassenger)
    return; // if no passenger then this function must return !

    int x = destCol * CELL;
    int y = 800 - (destRow + 1) * CELL; //converted them into pixels 

    DrawSquare(x ,y ,CELL, colors[GREEN]); //destination appearance

}

int carHitPenalty(){
    if(isYellowTaxi){
        return 2; // yellow taxi ka penalty kam hai 
    }else{
        return 3; // red taxi ka penalty zyada hai
    }
}

int obstacleHitPenalty(){
    if(isYellowTaxi){
        return 4; // yellow taxi ka penalty zyada hai 
    }else{
        return 2; // iska kam hai
    }
}
void drawTraffic(){
    int trafficColors[3] = {BLUE , GREEN , PURPLE};
    for(int i=0; i<activeCars ; i++){
        int x = trafficCol[i] * CELL;
        int y = 800 - (trafficRow[i] + 1) * CELL;
        DrawSquare(x,y,CELL,colors[trafficColors[i]]); //traffic cars are BLUE , GREEN , and PURPLE in color
        DrawSquare(x + 10, y + 10, 20, colors[WHITE]); //window of traffic cars
        

    }
}



// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================


// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {
    //This function runs 60 times per second and make the display.

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    // Currently set to solid black.
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT); // clears the previous screen as well
      // apply the background color

    
    

    // Display the player's score in the top-left area
    DrawString(50, 800, "Score = " + Num2Str(score), colors[MISTY_ROSE]);
    DrawString(600,800,"Time = " + Num2Str(timerLeft),colors[MISTY_ROSE]);

    //util.h includes DrawString function!
    

 

    drawBoard();

    
   
    // Draw the player's car
    drawCar();

    drawTraffic();
    drawPassenger();
    drawDestination();

    if(gameOver == true) {
        if(score >= 100) {
            DrawString(350, 450, "YOU WIN!", colors[GREEN]);
        } else {
            DrawString(350, 450, "GAME OVER", colors[RED]);
            DrawString(280, 350, "Press R to Restart", colors[YELLOW]);
        }
    }

    // Show everything on screen (do not remove this line)
    glutSwapBuffers();
}


// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) { //key -> arrows , x and y --> mouse ki jagha
                 
    int newRow = taxiRow;// its basically the same as carX and carY but in terms of rows and columns
    int newCol = taxiCol;
    if(key == GLUT_KEY_LEFT)//agar left arrow press kiya toh column kam ho jaye ga
    newCol--; //column kam ho kam ho jaye ga
    if(key == GLUT_KEY_RIGHT)
    newCol++;
    else if(key == GLUT_KEY_UP)
    newRow--;
     else if(key == GLUT_KEY_DOWN)
    newRow++;
    if(newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS)
    if(board[newRow][newCol]==0){
        taxiRow = newRow;
        taxiCol = newCol; //move only if there is neither the grid ends nor the building comes 
         
    }
    

        
        glutPostRedisplay();//redraw the screen after the key press

}


// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    if(key == '1'){ // agar 1 press kiya toh yellow taxi dikhao
        isYellowTaxi = true;
        cout<<"Yellow Taxi Selected!"<<endl;
    }
    if(key == '2'){ // agar 2 press kiya toh red taxi dikhao
        isYellowTaxi = false;
        cout<<"Red Taxi Selected!"<<endl;
    }

    if(key == ' '){
    if(!hasPassenger){
        for(int i = 0; i < passengerCount; i++){
            int distanceRow = taxiRow - passRow[i];
            if(distanceRow < 0) distanceRow = -distanceRow;
            int distanceCol = taxiCol - passCol[i];
            if(distanceCol < 0) distanceCol = -distanceCol;

            if(distanceRow <= 1 && distanceCol <= 1){
                hasPassenger = true;
                pickedPassenger = i;
                spawnDestination();
                cout << "Passenger " << i << " picked!" << endl;
                break;
            }
        }
    }
    else if(taxiRow == destRow && taxiCol == destCol){
        hasPassenger = false;
        score += 10;
        dropCount++;
        cout << "Dropped! Score = " << score << endl;

        spawnOnePassenger(pickedPassenger); // usi ki jagah naya passenger
        pickedPassenger = -1;
    }
}

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }
    

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) { //1secomd mai 10 baar ye function call hoga

    if(!gameOver){

    timercount++; // Increment the timer tick counter
    if (timercount % 10 == 0) { // Every 10 timer ticks (1 second), decrement the timer
        timerLeft--;
        if (timerLeft <= 0) {
            gameOver = true; // Set game over flag when timer reaches zero
            cout << "TIME UP! Final Score = " << score << endl;
        }
        }
    }
    if(!gameOver){

    trafficSlow++; // Increment the slow counter
    if(trafficSlow < 3) { // Move traffic cars only every 3 timer ticks
        glutTimerFunc(100, Timer, 0); // Schedule the next Timer call
        return; // Exit early without moving traffic cars
    }
    trafficSlow = 0;} // Reset the slow counter 

    if(!gameOver){

    for (int i = 0; i < activeCars; i++) {
    int nextRow = trafficRow[i]; 
    int nextCol = trafficCol[i]; 
    //two local variables that would be check the next pos bnefore the traffic car actually moves

    //to check the direction of the car
    if(trafficDirection[i] == 0){ //agar neeche ja rhi hai toh row increase hoga
        nextRow++;
    }else if(trafficDirection[i] == 1){ //agar upar ja rhi hai toh row decrease hoga
        nextRow--;
    }else if(trafficDirection[i] == 2){ //agar left ja rhi hai toh column decrease hoga
        nextCol--;
    }else if(trafficDirection[i] == 3){ //agar right ja rhi hai toh column increase hoga
        nextCol++;
    }

    //now we will check if the next position is valid or not

   

   if(nextRow < 0 || nextRow >= 20 || nextCol < 0 || nextCol >= 20 || board[nextRow][nextCol] == 1){
    // 1. Pehle dekho, 4 taraf me se kaun kaunse raste khaali hain?
    int validDirs[4];
    int count = 0;

    // Kya Neeche ja sakte hain?
    if (trafficRow[i] + 1 < 20 && board[trafficRow[i]+1][trafficCol[i]] == 0) {
        validDirs[count] = 0; count++;
    }
    // Kya Upar ja sakte hain?
    if (trafficRow[i] - 1 >= 0 && board[trafficRow[i]-1][trafficCol[i]] == 0) {
        validDirs[count] = 1; count++;
    }
    // Kya Left ja sakte hain?
    if (trafficCol[i] - 1 >= 0 && board[trafficRow[i]][trafficCol[i]-1] == 0) {
        validDirs[count] = 2; count++;
    }
    // Kya Right ja sakte hain?
    if (trafficCol[i] + 1 < 20 && board[trafficRow[i]][trafficCol[i]+1] == 0) {
        validDirs[count] = 3; count++;
    }

    // 2. Agar koi rasta khaali hai to usme se ek random chun lo
    if (count > 0) {
        int pick = GetRandInRange(0, count ); // count jitne raste hain, unme se ek
        trafficDirection[i] = validDirs[pick];
    }
    // Agar count == 0 hai, matlab 4ro taraf band hai, to car wahi rukegi, ye bohot rare hai
}
else{
    //raasta agar khaali hai toh ..
    trafficRow[i] = nextRow;
    trafficCol[i] = nextCol;

    
}

    
    // 3. Crash check 
    if (taxiRow == trafficRow[i] && taxiCol == trafficCol[i]) {
        score = score - carHitPenalty();
        cout << "CRASH! score = " << score << endl;
        trafficRow[i] = 0;
    }
}
    }
    

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)

    makeBoard();

    spawnAllPassengers(); //spawn all passengers at the start of the game

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    return 0;
}
