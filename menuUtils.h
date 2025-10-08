#include <iostream>

void printStartText(void){
    std::cout << std::endl;
    std::cout << "Welcome to Minecraft MazeRunner!" << std::endl;
    std::cout << "--------------------------------" << std::endl;
}

void printMainMenu(void){
    std::cout << std::endl;
    std::cout << "------------- MAIN MENU -------------" << std::endl;
    std::cout << "1) Generate Maze" << std::endl;
    std::cout << "2) Build Maze in Minecraft" << std::endl;
    std::cout << "3) Solve Maze" << std::endl;
    std::cout << "4) Show Team Information" << std::endl;
    std::cout << "5) Exit" << std::endl;
    std::cout << std::endl;
    std::cout << "Enter Menu item to continue: " << std::endl;
}

void printGenerateMazeMenu(void){
    std::cout << std::endl;
    std::cout << "------------- GENERATE MAZE -------------" << std::endl;
    std::cout << "1) Read Maze from terminal" << std::endl;
    std::cout << "2) Read Maze and Fix Maze" << std::endl;
    std::cout << "3) Generate Random Maze" << std::endl;
    std::cout << "4) Back" << std::endl;
    std::cout << std::endl;
    std::cout << "Enter Menu item to continue: " << std::endl;
}

void printSolveMazeMenu(void){
    std::cout << std::endl;
    std::cout << "------------- SOLVE MAZE -------------" << std::endl;
    std::cout << "1) Solve Manually" << std::endl;
    std::cout << "2) Show Escape Route via Right Hand Method" << std::endl;
    std::cout << "3) Show Escape Route via Breadth First Search" << std::endl;
    std::cout << "4) Back" << std::endl;
    std::cout << std::endl;
    std::cout << "Enter Menu item to continue: " << std::endl;
}


void printTeamInfo(void){
    std::cout << std::endl;
    std::cout << "Team members:" << std::endl;

    std::cout << "\t [1] Jonathan Dummett (s4092185@student.rmit.edu.au)" << std::endl;
    std::cout << "\t [2] Joash Koh (s4105226@student.rmit.edu.au)" << std::endl;
    std::cout << "\t [3] Lyam Jansson (s4095171@student.rmit.edu.au)" << std::endl;

    std::cout << std::endl;
}

void printBuildMazeMenu(void){
    std::cout << std::endl;
    std::cout << "------------- BUILDING MAZE -------------" << std::endl;
    std::cout << "1) Flatten Then Build" << std::endl;
    std::cout << "2) Build Over Existing Terrain" << std::endl;
    std::cout << "3) Back" << std::endl;
    std::cout << std::endl;
    std::cout << "Enter Menu item to continue: " << std::endl;

}

void printExitMassage(void){
    std::cout << std::endl;
    std::cout << "The End!" << std::endl;
    std::cout << std::endl;
}