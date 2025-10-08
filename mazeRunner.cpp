#include <iostream>

#include <mcpp/mcpp.h>
#include <string>
#include <cstring>

#include "menuUtils.h"
#include "Maze.h"
#include "Solver.h"
#include "Maker.cpp"

#define NORMAL_MODE 0
#define TESTING_MODE 1

enum States{
    ST_Main,
    ST_GetMaze,
    ST_SolveMaze,
    ST_Creators,
    ST_Exit
};

/**
 * @param argc is the argument count when run thought command-line
 * @param argv[] is the array where each argument is stored
 */
int main(int argc, char* argv[]){

    mcpp::MinecraftConnection mc;
    mc.doCommand("time set day");

    // Variable Declaration
    bool mode = NORMAL_MODE;  

    States curState = ST_Main;

    std::string readMaze; 
    std::string userInput;

    bool maze_built = false;
    bool ex_maze = false;

    Maze maze;
    Solver solver;

    //Setting mode
    if (argc > 1) {
        if (strcmp(argv[1], "-testmode") == 0) {
            mode = TESTING_MODE;
        }
        else {
            std::cout << argv[1] << std::endl;
        }
    }

    //Welcome text
    printStartText(); 

    //State machine for menu        
    while (curState != ST_Exit)
    {   

        //Main menu
        if (curState == ST_Main) {
            printMainMenu(); 

            try {

                std::getline(std::cin, userInput);
                
                //1) Gen maze
                if (userInput == "1") {

                    //Destroy maze if there is already an existing maze in the game
                    if(maze_built == true){
                        maze.destroy_maze();
                        maze_built = false;
                    }
                    curState = ST_GetMaze; 
                }
                //2) Build maze
                else if (userInput == "2") {
                    //If no maze is ready to be built 
                    if(maze.getMaze().empty()){
                        std::cout << "\nERROR: No maze saved. Please enter a maze and try again" << std::endl; 
                    }
                    //If there is already a maze that has been built in game
                    else if(maze_built == true){
                        std::cout << "\nERROR: Maze already summoned generate a new maze to replace it or exit the program to delete it" << std::endl;
                    }
                    //Build maze in game
                    else{
                        try
                        {
                            printBuildMazeMenu();

                            //int input
                            std::getline(std::cin, userInput);

                            if(userInput == "1") {
                                maze.create_maze();
                                std::cout << "\nOnce you exit the program the maze will be deleted and blocks replaced" << std::endl; 
                                maze_built = true;
                            }
                            else if (userInput == "2") {
                                maze.creat_maze_ex();
                                std::cout << "\nOnce you exit the program the maze will be deleted and blocks replaced" << std::endl; 
                                maze_built = true;
                                ex_maze = true;
                            }
                            else if (userInput == "3") {
                                curState = ST_Main;
                            }
                            else{
                                throw userInput;
                            }
                        }
                        catch(...)
                        {
                            std::cout << "\nINPUT ERROR: Please enter a value between 1 and 3" << std::endl; 
                        }
                    }
                }
                //3) Solve maze
                else if (userInput == "3") {
                    curState = ST_SolveMaze;
                }
                //4) Show team info
                else if (userInput == "4") {
                    curState = ST_Creators; 
                }
                //5) exit program
                else if (userInput == "5") {
                    curState = ST_Exit; 
                }
                //anything else
                else {
                    throw userInput; 
                }
            }
            catch (...) {
                std::cout << "\nINPUT ERROR: Please enter a value between 1 and 5" << std::endl; 
            }
            
        }
        //Generate maze menu
        else if (curState == ST_GetMaze) {
            printGenerateMazeMenu(); 

            try {
                //int input
                std::getline(std::cin, userInput);

                //1) read from terminal
                if (userInput == "1" || userInput == "2") {
                    bool makePerfectMaze = false;
                    if (userInput == "2") {
                        makePerfectMaze = true;
                    }
                    if (!mode) {
                        std::cout << "In minecraft, navigate to where you need the maze\nto be built in Minecraft and type - done:" << std::endl;
                        std::getline(std::cin, userInput);
                    }
                    else {
                        mc.setPlayerPosition(mcpp::Coordinate(4848, 71, 4369));
                    }
                    if (userInput == "done" || mode) {
                        int length, width;

                        mcpp::Coordinate basePoint = mc.getPlayerPosition();
                        basePoint.y = mc.getHeight(basePoint.x, basePoint.z) + 1;
                        maze.setBasePoint(basePoint);

                        std::cout << "Please enter the length and width of the maze:" << std::endl;
                        std::getline(std::cin, userInput);
                        
                        length = std::stoi(userInput.substr(0, userInput.find(" ")));
                        width = std::stoi(userInput.substr(userInput.find(" ") + 1));

                        // check if input is an integer
                        if (length < 1 || width < 1) {
                            std::cout << "INVALID INPUT: Please enter a positive number" << std::endl;
                        }
                        else if (length < 3 || width < 3) {
                            std::cout << "INVALID INPUT: Please enter a value greater than or equal to 3" << std::endl;
                        }
                        else {
                            if (length % 2 == 0 || width % 2 == 0) {
                                std::cout << "INVALID INPUT: Please enter odd numbers" << std::endl;
                            }
                            else {
                                maze.setUpMaze(length, width, mode);
                                std::cout << "Enter the maze structure:" << std::endl;

                                for (int i = 0; i < width; ++i) {
                                    std::getline(std::cin, userInput);
                                    maze.readMazeFromTerminal(i, userInput);
                                }

                                std::cout << "Maze read successfully!" << std::endl;
                                if (makePerfectMaze) {
                                    maze.checkIfPerfectMaze();
                                }
                                std::cout << "**Printing Maze**" << std::endl;
                                maze.printMaze();

                                std::cout << "**End Printing Maze**" << std::endl;
                                curState = ST_Main;
                            }
                        }
                    }
                    else {
                        std::cout << "Invalid input: Please type done" << std::endl;
                    }
                }
                
                //2) gen random

                else if (userInput == "3") {
                    if (!mode) {
                        std::cout << "In minecraft, navigate to where you need the maze\nto be built in Minecraft and type - done:" << std::endl;
                        std::getline(std::cin, userInput);
                    }
                    else {
                        mc.setPlayerPosition(mcpp::Coordinate(4848, 71, 4369));
                    }
                    if (userInput == "done" || mode) {
                        int length, width;

                        mcpp::Coordinate basePoint = mc.getPlayerPosition();
                        basePoint.y = mc.getHeight(basePoint.x, basePoint.z) + 1;
                        maze.setBasePoint(basePoint);

                        std::cout << "Please enter the length and width of the maze:" << std::endl;
                        std::getline(std::cin, userInput);

                        length = std::stoi(userInput.substr(0, userInput.find(" ")));
                        width = std::stoi(userInput.substr(userInput.find(" ") + 1));

                        if (length < 1 || width < 1) {
                            std::cout << "INVALID INPUT: Please enter a value greater than 0" << std::endl;
                        }
                        else {
                            if (length % 2 == 0 || width % 2 == 0) {
                                std::cout << "INVALID INPUT: Please enter odd numbers" << std::endl;
                            }
                            else {
                                maze.generateMaze(length, width, mode);
                                std::cout << "Maze generated successfully!" << std::endl;

                                std::cout << "**Printing Maze**" << std::endl;
                                maze.printMaze();

                                std::cout << "**End Printing Maze**" << std::endl;
                                curState = ST_Main;
                            }
                        }
                    }
                    else {
                        std::cout << "INVALID INPUT: Please type done" << std::endl;
                    }
                    
                }
                //3) back
                else if (userInput == "4") {
                    curState = ST_Main; 
                }
                else {
                    throw userInput; 
                }

            }
            catch (...) {
                std::cout << "\nINPUT ERROR: Please enter a value between 1 and 4" << std::endl; 
            }

        }
        //Solve maze manu
        else if (curState == ST_SolveMaze) {
            printSolveMazeMenu(); 

            if (maze_built == false) {
                    std::cout << "\nERROR: Please build a maze in the game first" << std::endl; 
                    curState = ST_Main; 
            }
            else {
                try {
                    std::getline(std::cin, userInput);

                    //1) Solve manually
                    if (userInput == "1") {
                        maze.tpToStartPos(); 
                    }
                    //2) Show solution vie RH method
                    else if (userInput == "2") {
                        //If player is currently outside the maze
                        if (solver.isInTheMaze(maze.getBasePoint(), maze.getLength(), maze.getWidth()) == false) {
                            std::cout << "\nERROR: Unable to show escape route if player is not in maze" << std::endl; 
                        }
                        else {
                            std::cout << "\n**Solving Maze**" << std::endl;
                            solver.solveMazeRH(); 
                            std::cout << "\n**Maze Solved**" << std::endl; 
                            curState = ST_Main; 
                        }
                        
                    }
                    //3) Show Solution via BFS algorithm
                    else if (userInput == "3") {
                        //If player is currently outside the maze
                        if (solver.isInTheMaze(maze.getBasePoint(), maze.getLength(), maze.getWidth()) == false) {
                            std::cout << "\nERROR: Unable to show escape route if player is not in maze" << std::endl; 
                        }
                        else {
                            std::cout << "\n**Searching for shortest path**" << std::endl; 
                            solver.solveMazeBFS(); 
                            std::cout << "\n**Maze Solved**" << std::endl; 
                            curState = ST_Main; 
                        }
                    }
                    //4) Back
                    else if (userInput == "4") {
                        curState = ST_Main; 
                    }
                    else {
                        throw userInput; 
                    }
                }
                catch (...) {
                    std::cout << "\nINPUT ERROR: Please enter a value between 1 and 4" << std::endl;
                }
            }
        }
        //Team info menu
        else if (curState == ST_Creators) {
            printTeamInfo(); 
            curState = ST_Main;
        }

    }

    if(maze.getMaze().empty() || maze_built == false){
        printExitMassage();
        return EXIT_SUCCESS;
    }
    else if (ex_maze == true){
        maze.destroy_maze_ex();
        printExitMassage();
        return EXIT_SUCCESS;
    }
    else if (ex_maze == false){
        maze.destroy_maze();
        printExitMassage();
        return EXIT_SUCCESS;
    }

}