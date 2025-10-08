#ifndef ASSIGN_MAZE_H
#define ASSIGN_MAZE_H

#include <vector>
#include <mcpp/mcpp.h>
#include <cstdlib>
#include <ctime>   
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <unordered_set>
#include <utility>
#include "Maker.h"


enum mazeID { 
    WALL = 0,
    PATH = 1,
    EXIT = 2
};


class Maze {


public:

    Maze();
    ~Maze();

    /* -----Maze Generation----- */

    /**
     * @brief Resets the visited, maze and start_vec vectors
     */
    void reset();

    /**
     * @brief Retrieves the maze vector
     * 
     * @return std::vector<std::vector<int>> maze vector: 0 = Wall, 1 = Path, 2 = Exit
     */
    std::vector<std::vector<int>> getMaze() const { return maze;} 

    /**
     * @brief Generates a random maze with the given length and width
     * 
     * @param length desired length of the maze
     * @param width desired width of the maze
     */
    void generateMaze(int length, int width, bool isTestingMode);

    /**
     * @brief Sets up the maze vector and values
     * with the given length and width
     * 
     * @param length desired length of the maze
     * @param width desired width of the maze
     */
    void setUpMaze(int length, int width, bool isTestingMode);

    /**
     * @brief Reads a line of the maze from the terminal
     * 
     * @param index index of the row
     * @param input input string
     */
    void readMazeFromTerminal(int index, std::string input);

    /**
     * @brief Checks if the maze is a perfect maze, runs the fixExits, findLoops and findIsolatedNodes functions
     */
    void checkIfPerfectMaze();

    /**
     * @brief Print the Basepoint and the maze to the terminal
     */
    void printMaze();

    /**
     * @brief Sets the base point of the maze
     * 
     * @param basePoint mcpp Coordinate
     */
    void setBasePoint(mcpp::Coordinate basePoint) { this->basePoint = basePoint; }

    /**
     * @brief Gets the base point of the maze
     * 
     * @return mcpp::Coordinate basePoint
     */
    mcpp::Coordinate getBasePoint() { return basePoint; }

    /**
     * @brief Gets the length of the maze
     * 
     * @return int length of maze
     */
    int getLength() const { return length; };

    /**
     * @brief Gets the width of the maze
     * 
     * @return int width of maze
     */
    int getWidth() const { return width; };

    /* -----Maze Builder------ */

    /**
     * @brief The public function that is called
     * runs save_blocks, spawn_platform and spawn_maze
     */
    void create_maze();

    /**
     * @brief The alternate public function that is called
     * runs spawn_maze
     */
    void creat_maze_ex();

    /**
     * @brief The public function that is called
     * runs despawn_plat_restore_blocks
     */
    void destroy_maze();

    void destroy_maze_ex();

    /* -----Solve Maze Manually----- */

    /**
     * @brief Teleports player to random location within the maze:
     *          - Normal Mode: Random location
     *          - Testing Mode: Lower-right edge
     */
    void tpToStartPos();

private:

    mcpp::MinecraftConnection mc; 
    
    /* ------Maze Generation----- */
    std::vector<std::vector<int>> maze;
    std::vector<mcpp::Coordinate> visited;

    std::vector<mcpp::Coordinate> isolated_nodes;
    std::vector<mcpp::Coordinate> loop_nodes;
    std::vector<mcpp::Coordinate> flooded_nodes;

    mcpp::Coordinate basePoint = mcpp::Coordinate(0, 0, 0);

    std::vector<int> start_vec;

    const std::vector<std::vector<int>> orderedDirections { {-1, 0}, {0, 1}, {1, 0}, {0, -1} };

    bool isTestingMode = false;

    int length = 0;
    int width = 0;

    int randX, newX;
    int randZ, newZ;
    int blockHeight; 
    int playerHeight; 
    mcpp::Coordinate startPos; 

    /**
     * @brief Chooses a random wall to start the maze and generates the maze
     * from that point
     */
    void chooseStart();

    /**
     * @brief from the given x and y, finds out the possible directions to go,
     *  randomises them and calls itself recursively to generate the maze
     * 
     * @param x x coordinate
     * @param z z coordinate
     */
    void generateNextNode(int x, int z);

    /**
     * @brief Check if the coordinate is in the visited vector
     * 
     * @param coord mcpp Coordinate to check
     * @return true if the coordinate is in the visited vector
     * @return false if the coordinate is not in the visited vector
     */
    bool findVisited(mcpp::Coordinate coord);

    /**
     * @brief Gets a random wall position based on the length or width
     * 
     * @param isLength if the wall is in the 'length' axis
     * @param length length of the maze
     * @param width width of the maze
     * @return size_t random wall position
     */
    int getRandomWallPosition(size_t wallLength);

    /**
     * @brief Uses flood fill on the path nodes to Find any isolated nodes in the maze
     */
    void findIsolatedNodes();

    /**
     * @brief Flood fills the maze using the desiredMazeID, 
     * adds the flooded nodes to the flooded_nodes vector
     */
    void floodFill(int x, int y, int desiredMazeID);

    /**
     * @brief Checks if the given coordinate is in the flooded_nodes vector
     * 
     * @param coord mcpp Coordinate to check
     * @return true if the coordinate is in the flooded_nodes vector
     */
    bool findFlooded(mcpp::Coordinate coord);

    /**
     * @brief Finds the loops in the maze using flood fill on the wall nodes and
     * when a wall is found, a path (random path if normal mode) around that node 
     * is turned into a wall. it then calls itself recursively until all loops are removed
     */
    void findLoops();

    /**
     * @brief Shuffles the directions vector
     */
    void shuffleDirections(std::vector<std::vector<int>> &directions);
    
    /**
     * @brief gets all of the exits of the maze
     * 
     * @return vector of all the exit coordinates
     */
    std::vector<std::vector<int>> getExits();

    /**
     * @brief depending on the exit, sets up the
     * starting vec to be the closes path node
     */
    void setupStartVec();

    /**
     * @brief loops through the maze and removes
     * any exits that are not on odd vertices
     */
    void getRidOfIllegalExits();

    /**
     * @brief this function fixes the exits using all of the other functions, acts as the primary function
     */
    void fixExits();


    /* -----Maze Builder------ */

    cube_saver* start_nd = nullptr;
    cube_saver* mid_nd = nullptr;
    cube_saver* end_nd = nullptr;
    const int sleeptime = 50;
    int max_heifht = 0;


    /**
     * @brief Iterates through every block in the area
     * storing them into the linked list and clearing them if 
     * necessary
     * 
     * @param start_nd The head node of the program used for setting the last node to the beginning
     * @param mid_nd The node that is changed then inserted after the previous node
     * @param end_nd The node used to tell start and mid nodes where to point too
     */
    void save_blocks(cube_saver* & start_nd, cube_saver* & mid_nd, cube_saver* & end_nd);

    /**
     * @brief Iterates through every block in the area 
     * building pillars up to the level the maze will be spawned too
     * 
     */
    void spawn_platform(cube_saver* & start_nd, cube_saver* & mid_nd, cube_saver* & end_nd);

    /**
     * @brief Iterates through every block in the area 
     * checking the maze vector and placing a block when the wall returns true
     * 
     * @param maze the maze as a vector of a vector of ints to be 
     */
    void spawn_maze(std::vector<std::vector<int>> maze);

    /**
     * @brief Iterates through every block in the area 
     * checking the maze vector and placing a ai when the wall or exit returns true
     * 
     * @param maze the maze as a vector of a vector of ints to be 
     */
    void despawn_maze(std::vector<std::vector<int>> maze);

    /**
     * @brief Iterates through every block in the area 
     * checking the maze vector and beginning a loop that stores the airblocks location and then placing the wall
     * 
     * @param maze the maze as a vector of a vector of ints to be 
     */
    void spawn_maze_ex(std::vector<std::vector<int>> maze, cube_saver* & start_nd, cube_saver* & mid_nd, cube_saver* & end_nd);

    /**
     * @brief Iterates through the paths in the maze 
     * checking if the path is accesible
     * 
     * @param maze the maze as a vector of a vector of ints to be 
     */
    void do_ex_logic(std::vector<std::vector<int>> maze);

    /**
     * @brief Iterates through the linked list from the header 
     * spawning a block at the location and with the id stored in the LL 
     * then de-constructing the node that was spawned
     * 
     * @param  start_nd the head node of linked list
     */
    void despawn_plat_restore_blocks(cube_saver* start_nd);
};

#endif //ASSIGN_MAZE_H