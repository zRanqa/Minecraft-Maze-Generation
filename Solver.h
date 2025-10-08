#ifndef ASSIGN3_SOLVER_H
#define ASSIGN3_SOLVER_H

#include <cstdlib>
#include <iostream>
#include <chrono>
#include <thread>
#include <mcpp/mcpp.h>

#define MOVE_XPLUS mcpp::Coordinate(1,0,0)
#define MOVE_XMINUS mcpp::Coordinate(-1,0,0)
#define MOVE_ZPLUS mcpp::Coordinate(0,0,1)
#define MOVE_ZMINUS mcpp::Coordinate(0,0,-1)

enum directions {
    XPLUS,
    XMINUS,
    ZPLUS,
    ZMINUS
}; 

class Solver
{

public:
    /* Methods */
    Solver();
    ~Solver();

    /**
     * @brief   Checks is the player is actually in the maze
     * 
     * @param   basePoint reference point of where the maze is built
     * @param   length X dimension of the maze
     * @param   width Z dimension of the maze
     * 
     * @return  True if player is in maze, False otherwise
     */
    bool isInTheMaze(mcpp::Coordinate basePoint, int length, int width); 

    /**
     * @brief   Guides the player to the exit using right hand 
     *          wall-follower algorithm 
     */
    void solveMazeRH();

    /**
     * @brief   Shows player the shortest path to the exit 
     *          using the breadth first serach algorithm
     */
    void solveMazeBFS(); 

private:
    /* Variables */
    mcpp::MinecraftConnection mc;

    //for solveMazeRH
    mcpp::Coordinate playerPos; 

    mcpp::Coordinate currSolverPos;
    mcpp::Coordinate rightHandPos;
    mcpp::Coordinate nextSolverPos; 
    mcpp::Coordinate nextRightHandPos; 
    int rightHand;
    int stepForward;

    //for solveMazeBFS
    std::vector<mcpp::Coordinate> breadths = {mcpp::Coordinate(1, 0, 0),
                                              mcpp::Coordinate(0, 0, -1),
                                              mcpp::Coordinate(-1, 0, 0),
                                              mcpp::Coordinate(0, 0, 1)
                                              };

    std::vector<mcpp::Coordinate> solutionVec; 
    std::vector<mcpp::Coordinate> copyVec; 
    std::vector<mcpp::Coordinate> visited;
    std::vector<std::vector<mcpp::Coordinate>> queue;

    /* solveMazeRH Helper Methods */

    /**
     * @brief   Orients the solver so that it's 
     *          right hand is touching a wall
     * 
     * @param   playerPos current position of the player
     */
    void findOrientation(mcpp::Coordinate& playerPos); 

    /**
     * @brief   Makes the solver take a step forward
     * 
     */
    void step();

    /**
     *  @brief  Turns the solver left when a wall is met
     */ 
    void turnLeft();

    /**
     * @brief   Turns the solver right to follow right wall
     */
    void turnRight();

    /* solveMazeBFS Helper Methods */
    /**
     * @brief   Checks if the node passed by ref has been visited by solver
     * 
     * @return  False if not yet visited, true otherwise
     */
    bool checkIfVisited(mcpp::Coordinate& node); 

    /**
     * @brief   Places the carpets in Minecraft to show solution to player
     */
    void showSolution(); 

};



#endif //ASSIGN3_AGENT_H