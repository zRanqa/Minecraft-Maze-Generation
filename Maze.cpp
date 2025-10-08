#include "Maze.h"
#include <random>


Maze::Maze() {}
Maze::~Maze() {}
/*  -----GENERAL FUNCTIONS----- */

void Maze::shuffleDirections(std::vector<std::vector<int>> &directions) {
    for (size_t i = 0; i < directions.size(); ++i) {
        size_t j = rand() % directions.size();
        std::vector<int> temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
}   


void Maze::printMaze() {
    
    std::cout << "Basepoint: (" << basePoint.x << ", " << basePoint.y << ", " << basePoint.z << ")" << std::endl;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < length; j++) {
            if (maze[i][j] == mazeID::WALL) { // 0 == Wall node
                std::cout << "X ";
            } else if (maze[i][j] == mazeID::PATH || maze[i][j] == mazeID::EXIT) { // 1 == Path node, 2 == Exit node
                std::cout << ". ";
            }
        }
        std::cout << std::endl;
    }
}


bool Maze::findVisited(mcpp::Coordinate coord) {
    for (mcpp::Coordinate &c : visited) {
        if (c == coord) {
            return true;
        }
    }
    return false;
}


int Maze::getRandomWallPosition(size_t wallLength) {
    size_t random_wall_position = (rand() % (wallLength - 2)) + 1;
    // if the width is even then randomly add or subtract 1 to make it odd
    if (random_wall_position % 2 == 0) {
        if (rand() % 2 == 0) {
            return random_wall_position - 1;
        }
        else {
            return random_wall_position + 1;
        }
    }
    else {
        return random_wall_position;
    }
}


void Maze::reset() {
    maze.clear();
    visited.clear();
    start_vec.clear();
}


/* -----GENERATING MAZE NORMAL MODE----- */


void Maze::generateMaze(int length, int width, bool isTestingMode) {
    this->isTestingMode = isTestingMode;
    
    srand(static_cast<unsigned>(time(0)));

    reset(); // clear the vectors in case a maze already exists

    this->length = length;
    this->width = width;


    /* constructing the maze to be filled with 0s, e.g.
        maze = {
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0}
        }
    */
    maze = std::vector<std::vector<int>> {
        static_cast<size_t>(width), std::vector<int>(static_cast<size_t>(length), mazeID::WALL)
    };

    if (isTestingMode) {
        // starts at the specified point of {1,1}
        maze[1][1] = mazeID::PATH;
        maze[0][1] = mazeID::EXIT; // setting the exit node
        visited.push_back(mcpp::Coordinate(1, 0, 1)); // adding the starting node to the visited vector to prevent loops
        generateNextNode(1, 1); // starts the recursive generation of the maze
    }
    else {
        chooseStart(); // chooses a random wall and starts the maze generation
    }


}


void Maze::chooseStart() {
    int random_wall = rand() % 4;   // chose one of the 4 walls
                                    // (in terminal) 0 = top wall, 1 = bottom wall, 2 = left wall, 3 = right wall
                                    
    if (random_wall == 0) {         // top wall
        int random_wall_position = getRandomWallPosition(length);         // get a random wall position
        maze[0][random_wall_position] = mazeID::EXIT;                     // defines the exit
        maze[1][random_wall_position] = mazeID::PATH;                     // defines the first path node
        start_vec = {1, random_wall_position};                            // saves the starting node
        visited.push_back(mcpp::Coordinate(1, 0, random_wall_position));  // saves the starting node in the visited vector
        generateNextNode(1, random_wall_position);                        // starts the maze generation 
    }
    else if (random_wall == 1) {    // bottom wall
        int random_wall_position = getRandomWallPosition(length); 
        maze[width - 1][random_wall_position] = mazeID::EXIT;
        maze[width - 2][random_wall_position] = mazeID::PATH;
        start_vec = {width - 2, random_wall_position};
        visited.push_back(mcpp::Coordinate(width - 2, 0, random_wall_position));
        generateNextNode(width - 2, random_wall_position);
    }
    else if (random_wall == 2) {    // left wall
        int random_wall_position = getRandomWallPosition(width); 
        maze[random_wall_position][0] = mazeID::EXIT;
        maze[random_wall_position][1] = mazeID::PATH;
        start_vec = {random_wall_position, 1};
        visited.push_back(mcpp::Coordinate(random_wall_position, 0, 1));
        generateNextNode(random_wall_position, 1);
    }
    else if (random_wall == 3) {    // right wall
        int random_wall_position = getRandomWallPosition(width); 
        maze[random_wall_position][length - 1] = mazeID::EXIT;
        maze[random_wall_position][length - 2] = mazeID::PATH;
        start_vec = {random_wall_position, length - 2};
        visited.push_back(mcpp::Coordinate(random_wall_position, 0, length - 2));
        generateNextNode(random_wall_position, length - 2);
    }

}


void Maze::generateNextNode(int x, int z) {


        std::vector<std::vector<int>> doableDirections;

        // from the given x and y, finds out which nodes of the four directions 
        // are not visited and are within the bounds of the maze, then adds them 
        // to the doable_directions vector
        for (int i = 0; i < 4; ++i) {
            int new_x = x + orderedDirections[i][0] * 2;
            int new_z = z + orderedDirections[i][1] * 2;
            if (new_x > 0 && new_x < width && new_z > 0 && new_z < length && findVisited(mcpp::Coordinate(new_x, 0, new_z)) == false) {
                doableDirections.push_back(orderedDirections.at(i));
            }
        }

        // shuffle doable directions only if its normal mode
        if (!isTestingMode) {
            shuffleDirections(doableDirections);
        }

        // loops through the doable directions and calls itself recursively
        for (size_t i = 0; i < doableDirections.size(); ++i) {
            int new_x = x + doableDirections[i][0] * 2;
            int new_z = z + doableDirections[i][1] * 2;
            // has to re-check if it has already been visited otherwise it will create loops.
            if (findVisited(mcpp::Coordinate(new_x, 0, new_z)) == false && new_x > 0 && new_x < width && new_z > 0 && new_z < length) {
                maze[new_x][new_z] = mazeID::PATH;                                             
                maze[x + doableDirections[i][0]][z + doableDirections[i][1]] = mazeID::PATH;
                visited.push_back(mcpp::Coordinate(new_x, 0, new_z));
                generateNextNode(new_x, new_z);
            }
        }
    }


/* -----READING MAZE FROM TERMINAL----- */


void Maze::setUpMaze(int length, int width, bool isTestingMode) {
    reset();
    this->isTestingMode = isTestingMode;
    this->length = length;
    this->width = width;

    // constructing the maze to be filled with 0s, e.g.
    // maze = {
    //     {0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0}
    // }
    maze = std::vector<std::vector<int>> {
        static_cast<size_t>(width), std::vector<int>(static_cast<size_t>(length), mazeID::WALL)
    };
}


void Maze::readMazeFromTerminal(int index, std::string input) {
    // checks if the input is longer than the length of the maze
    int input_length = static_cast<int>(input.size());

    if (input_length > length) { // defensive programming to read input
        input_length = length;   // even if its out of the range of the maze
    }

    // loops throught the given input, reads the values and sets the maze values
    for (int i = 0; i < input_length; i++) {
        if (input[i] == 'x') {
            maze[index][i] = mazeID::WALL;
        }
        else if (input[i] == '.') {
            // checks if the given index is a path and is on the outer edges, then sets that as the exit
            if (i == 0 || i == (length - 1) || index == 0 || index == (width - 1)) {
                maze[index][i] = mazeID::EXIT;
                // checking which edge the exit is on and setting the start_vec to the closest path node
                if (index == 0) {
                    start_vec = {index + 1, i};
                }
                else if (index == width - 1) {
                    start_vec = {index - 1, i};
                }
                else if (i == 0) {
                    start_vec = {index, 1};
                }
                else if (i == length - 1) {
                    start_vec = {index, (i - 1)};
                }
            }
            else {
                maze[index][i] = mazeID::PATH;
            }
        }
    }
}


/* -----CHECKING IF PERFECT MAZE----- */


void Maze::checkIfPerfectMaze() {
    srand(static_cast<unsigned>(time(0)));
    std::cout << "Fixing exits" << std::endl;
    fixExits();
    std::cout << "Checking for loops" << std::endl;
    findLoops();
    std::cout << "Checking for isolated nodes" << std::endl;
    findIsolatedNodes();
}


std::vector<std::vector<int>> Maze::getExits() {

    std::vector<std::vector<int>> exits;
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < length; ++j) {
            if (maze[i][j] == mazeID::EXIT) {
                exits.push_back({i, j});
            }
        }
    }
    return exits;
}


void Maze::getRidOfIllegalExits() {
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < length; ++j) {
            if (maze[i][j] == mazeID::EXIT) {
                // checks if its out of bounds or if its on an even vertex
                if ((i == 0 || i == width - 1 || j == 0 || j == length - 1) && (i % 2 == 0 && j % 2 == 0)) {
                    maze[i][j] = mazeID::WALL;
                }
            }
        }
    }
}


void Maze::setupStartVec() {
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < length; ++j) {
            if (maze[i][j] == mazeID::EXIT) {
                if (i == 0) {
                    start_vec = {i + 1, j};
                }
                else if (i == width - 1) {
                    start_vec = {i - 1, j};
                }
                else if (j == 0) {
                    start_vec = {i, j + 1};
                }
                else if (j == length - 1) {
                    start_vec = {i, j - 1};
                }
            }
        }
    }
}


void Maze::fixExits() {
    getRidOfIllegalExits();
    std::vector<std::vector<int>> exits = getExits();
    while (exits.size() > 1) { // makes sure there is only one exit

        if (!isTestingMode) {  // randomly chooses an exit if its not in testing mode
                               // however if it is in testing mode, it chooses the first exit
            shuffleDirections(exits);
        }
        maze[exits[0][0]][exits[0][1]] = mazeID::WALL; // sets the exit to a wall node
        exits = getExits();    // gets the exits again
    }
    if (exits.size() == 0) { 
        start_vec = {0, 1};
        maze[0][1] = mazeID::EXIT;
    }
    setupStartVec();
}


void Maze::findIsolatedNodes() {
    flooded_nodes.clear();
    isolated_nodes.clear();

    // starts the flood fill from the path node closest to the exit and only looks for path nodes
    floodFill(start_vec[0], start_vec[1], mazeID::PATH);

    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < length; ++j) {
            if (maze[i][j] == mazeID::PATH) {
                if (findFlooded(mcpp::Coordinate(i, 0, j)) == false && (i % 2 == 1 && j % 2 == 1)) {
                    // if the node was not found by flood fill and is on an odd vertex, then it is an isolated node
                    isolated_nodes.push_back(mcpp::Coordinate(i, 0, j));
                }
            }
        }
    }
    if (isolated_nodes.empty()) {
        std::cout << "No isolated nodes found" << std::endl;
    }
    else {

        int node;
        std::vector<std::vector<int>> directions = orderedDirections;
        if (isTestingMode) { // if in testing mode, it chooses the first isolated node
            node = 0; 
        }
        else {               // otherwise it chooses a random isolated node
            node = rand() % isolated_nodes.size();
            
            shuffleDirections(directions);
        }
        
        size_t index = 0;
        bool findDoableDirection = true;
        // loops through the directions to find a doable direction.
        // a "doable direction" is a direction that is within the 
        //   bounds of the maze and is a wall node.
        while (findDoableDirection) {
            if (index >= directions.size()) {
                index = 0;
                findDoableDirection = false;
            }
            else {
                int new_x = isolated_nodes[node].x + directions[index][0];
                int new_z = isolated_nodes[node].z + directions[index][1];
                if ((new_x > 0 && new_x < width - 1 && new_z > 0 && new_z < length - 1) && maze[new_x][new_z] == mazeID::WALL) {
                    // when a doable direction is found, it exits the loop
                    findDoableDirection = false;
                }
                else {
                    // if this direction is not doable, it increments the index
                    index++;
                }
            }
        }
        maze[isolated_nodes[node].x + directions[index][0]][isolated_nodes[node].z + directions[index][1]] = mazeID::PATH;  
        std::cout << "Isolated node at: (" << isolated_nodes[node].x << ", " << isolated_nodes[node].z << ")" << std::endl;

        // recursively calls itself until all isolated nodes are removed
        findIsolatedNodes();
    }


}


bool Maze::findFlooded(mcpp::Coordinate coord) {
    for (mcpp::Coordinate &c : flooded_nodes) {
        if (c == coord) {
            return true;
        }
    }
    return false;
}


void Maze::floodFill(int x, int y, int desiredMazeID) {
    if (x >= 0 && x < width && y >= 0 && y < length && maze[x][y] == desiredMazeID && findFlooded(mcpp::Coordinate(x, 0, y)) == false) {
        flooded_nodes.push_back(mcpp::Coordinate(x, 0, y));
        floodFill(x + 1, y, desiredMazeID);
        floodFill(x - 1, y, desiredMazeID);
        floodFill(x, y + 1, desiredMazeID);
        floodFill(x, y - 1, desiredMazeID);
    }
}


void Maze::findLoops() {
    flooded_nodes.clear();
    loop_nodes.clear();
    if (maze[0][1] == mazeID::EXIT) { // if the exit is at 0, 1 then start the floodfill
                                      // on the wall next to it at 0, 2
        floodFill(0, 2, mazeID::WALL);
    }
    else {                            // otherwise start the floodfill on the wall at 0, 1
        floodFill(0, 1, mazeID::WALL);
    }

    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < length; ++j) {
            if (maze[i][j] == mazeID::WALL) {
                if (findFlooded(mcpp::Coordinate(i, 0, j)) == false && (i % 2 == 0 && j % 2 == 0)) {
                    // if the wall node was not found by flood fill and is on an even vertex, 
                    // then it is a loop node that can be used to remove the loop
                    loop_nodes.push_back(mcpp::Coordinate(i, 0, j));
                }
            }
        }
    }

    if (loop_nodes.empty()) {
        std::cout << "No loop nodes found" << std::endl;
    }
    else {
        
        std::vector<std::vector<int>> directions = orderedDirections;
        int node;
        if (isTestingMode) {
            node = 0;

        }
        else {
            node = rand() % loop_nodes.size();
        
            // shuffle directions
            shuffleDirections(directions);
        }
        size_t index = 0;
        while (index < directions.size() && maze[loop_nodes[node].x + directions[index][0]][loop_nodes[node].z + directions[index][1]] != mazeID::PATH) {
            index++;
        }
        std::cout << "Loop node at: (" << loop_nodes[node].x << ", " << loop_nodes[node].z << ")" << std::endl;
        maze[loop_nodes[node].x + directions[index][0]][loop_nodes[node].z + directions[index][1]] = mazeID::WALL;
        findLoops();
    }
}

/* ------MAZE BUILDING----- */

/* -----STORING & CLEARING BLOCKS----- */

void Maze::save_blocks(cube_saver* & start_nd, cube_saver* & mid_nd, cube_saver* & end_nd){
    mcpp::Coordinate platfrom_base = mcpp::Coordinate(basePoint.x,(basePoint.y -1),basePoint.z);
    mcpp::HeightMap heights = mc.getHeights(platfrom_base, platfrom_base + mcpp::Coordinate(length, 0, width));

    //initiate linked list
    start_nd = new cube_saver();
    end_nd = start_nd;

    for(int x = 0; x < length; ++x){
        for(int z = 0; z < width; ++z){
            //if blocks are higher and level to the player than player itarate storing then lowering
            int maze_index = heights.get(x,z);
            if(maze_index > platfrom_base.y){
                while(maze_index > platfrom_base.y){
                    mcpp::Coordinate blockloc{(platfrom_base.x + x), maze_index,(platfrom_base.z + z)};
                    mcpp::BlockType block_to_save = mc.getBlock(blockloc);
                    mid_nd = new cube_saver(blockloc.x,blockloc.y,blockloc.z,block_to_save);
                    end_nd->insert_after(mid_nd);
                    end_nd = mid_nd;
                    std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                    if(blockloc.y != platfrom_base.y){
                        mc.setBlock(blockloc, mcpp::Blocks::AIR);
                    }
                    maze_index -= 1;
                }
            }
        }
    }
}

/* -----SPAWING MAZE & PLATFORM----- */


void Maze::spawn_platform(cube_saver* & start_nd, cube_saver* & mid_nd, cube_saver* & end_nd) {
    mcpp::Coordinate platfrom_base = mcpp::Coordinate(basePoint.x,(basePoint.y -1),basePoint.z);
    mcpp::BlockType placeer = mc.getBlock(platfrom_base);
    mcpp::HeightMap heights = mc.getHeights(platfrom_base, platfrom_base + mcpp::Coordinate(length, 0, width));


    for(int x = 0; x < length; ++x){
        for(int z = 0; z < width; ++z){
            //if there are holes in the ground iterate building up and storing the block being filled as air to replace later
            mcpp::Coordinate looploc{platfrom_base};
            looploc.x += x;
            looploc.z += z;
            int lower_hieght = heights.get(x,z);
            if(lower_hieght < looploc.y){
                looploc.y = lower_hieght;
                while(looploc.y < platfrom_base.y){
                    looploc.y += 1;
                    mid_nd = new cube_saver(looploc.x,looploc.y,looploc.z, mcpp::Blocks::AIR);
                    end_nd->insert_after(mid_nd);
                    end_nd = mid_nd;
                    std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                    mc.setBlock(looploc, placeer);
                }
            }
        }
    }
}

void Maze::do_ex_logic(std::vector<std::vector<int>> maze){
    mcpp::Coordinate platfrom_base = mcpp::Coordinate(basePoint.x,(basePoint.y -1),basePoint.z);
    mcpp::HeightMap heights = mc.getHeights(platfrom_base, platfrom_base + mcpp::Coordinate(length, 0, width));

    max_heifht = heights.get(0,0);

    //iterate through to find the max hieght so the top of the maze can be level
    for(int x = 0; x < length; ++x){
        for(int z = 0; z < width; ++z){
            int maze_index = maze.at(z).at(x);
            int pos_height = heights.get(x,z) + 1;
            
            //if the block is a path do this
            if(maze_index == 1){
                int nexth;
                int dif_finder;
                //checks each cardinal direction to see if there is a path that way
                //if there is compares to find the hieght differance and if greater than +-1 places wall
                if((maze.at(z).at(x+1) == 1) || (maze.at(z).at(x+1) == 2)){
                    nexth = heights.get(x+1,z) + 1;
                    dif_finder = pos_height - nexth;
                    if(!(dif_finder == -1) && !(dif_finder == 1) && !(dif_finder == 0)){
                        maze.at(z).at(x + 1) = 0;
                    }
                }
                
                if((maze.at(z+1).at(x) == 1) || (maze.at(z+1).at(x) == 2)){
                    nexth = heights.get(x,z+1) + 1;
                    dif_finder = pos_height - nexth;
                    if(!(dif_finder == -1) && !(dif_finder == 1) && !(dif_finder == 0)){
                        maze.at(z+1).at(x) = 0;
                    }
                }

                if((maze.at(z).at(x-1) == 1) || (maze.at(z).at(x-1) == 2)){
                    nexth = heights.get(x-1,z) + 1;
                    dif_finder = pos_height - nexth;
                    if(!(dif_finder == -1) && !(dif_finder == 1) && !(dif_finder == 0)){
                        maze.at(z).at(x-1) = 0;
                    }
                }

                if((maze.at(z-1).at(x) == 1) || (maze.at(z-1).at(x) == 2)){
                    nexth = heights.get(x,z-1) + 1;
                    dif_finder = pos_height - nexth;
                    if(!(dif_finder == -1) && !(dif_finder == 1) && !(dif_finder == 0)){
                        maze.at(z-1).at(x) = 0;
                    }
                }
            }
                if(pos_height > max_heifht){
                max_heifht = pos_height;
            }
        }
    }

    max_heifht += 2;

}


void Maze::spawn_maze_ex(std::vector<std::vector<int>> maze, cube_saver* & start_nd, cube_saver* & mid_nd, cube_saver* & end_nd){
    mcpp::Coordinate platfrom_base = mcpp::Coordinate(basePoint.x,(basePoint.y -1),basePoint.z);
    mcpp::HeightMap heights = mc.getHeights(platfrom_base, platfrom_base + mcpp::Coordinate(length, 0, width));
    mcpp::BlockType wood{mcpp::Blocks::ACACIA_WOOD_PLANK};
    mcpp::BlockType carpet{mcpp::Blocks::BLUE_CARPET};

    
    start_nd = new cube_saver();
    end_nd = start_nd;

    for(int x = 0; x < length; ++x){
        for(int z = 0; z < width; ++z){
            //if there is a wall iterates through storing the block at the location as air
            //then builds up to the hieght of max_heifht 
            int maze_index = maze.at(z).at(x);
            int pos_height = heights.get(x,z) + 1;
            if(maze_index == mazeID::WALL){
                mcpp::Coordinate looploc{platfrom_base};
                looploc.x += x;
                looploc.z += z;
                looploc.y = pos_height - 1;
                mid_nd = new cube_saver(looploc.x,looploc.y,looploc.z,mc.getBlock(looploc));
                end_nd->insert_after(mid_nd);
                end_nd = mid_nd;
                while(looploc.y < max_heifht){
                    looploc.y += 1;
                    mid_nd = new cube_saver(looploc.x,looploc.y,looploc.z,mcpp::Blocks::AIR);
                    end_nd->insert_after(mid_nd);
                    end_nd = mid_nd;
                    std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                    mc.setBlock(looploc, mcpp::Blocks::ACACIA_WOOD_PLANK);
                }
            }
            
            //places the single carpet for the exit
            else if(maze_index == mazeID::EXIT){
                mcpp::Coordinate looploc{platfrom_base};
                looploc.x += x;
                looploc.z += z;
                looploc.y = pos_height;
                std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                mc.setBlock(looploc,carpet);
                mid_nd = new cube_saver(looploc.x,looploc.y,looploc.z,mcpp::Blocks::AIR);
                end_nd->insert_after(mid_nd);
                end_nd = mid_nd;
            }
        }
    }
}


void Maze::spawn_maze(std::vector<std::vector<int>> maze){  
    mcpp::Coordinate platfrom_base = mcpp::Coordinate(basePoint.x,(basePoint.y -1),basePoint.z);
    mcpp::HeightMap heights = mc.getHeights(platfrom_base, platfrom_base + mcpp::Coordinate(length, 0, width));
    mcpp::BlockType wood{mcpp::Blocks::ACACIA_WOOD_PLANK};
    mcpp::BlockType carpet{mcpp::Blocks::BLUE_CARPET};

    for(int x = 0; x < length; ++x){
        for(int z = 0; z < width; ++z){
            int maze_index = maze.at(z).at(x);
            //if a wall place three acacia planks 
            if(maze_index == mazeID::WALL){
                mcpp::Coordinate looploc{platfrom_base};
                looploc.x += x;
                looploc.z += z;
                looploc.y += 1;
                mcpp::Coordinate place{looploc};
                place.y += 2;
                std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                mc.setBlocks(looploc,place,wood);
            }
            else if(maze_index == mazeID::EXIT){
                mcpp::Coordinate looploc{platfrom_base};
                looploc.x += x;
                looploc.z += z;
                looploc.y += 1;
                std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                mc.setBlock(looploc,carpet);
            }
        }
    }
}

/* -----REMOVING MAZE & PLATFORM ----- */


void Maze::despawn_maze(std::vector<std::vector<int>> maze){
    mcpp::Coordinate platfrom_base(basePoint.x,(basePoint.y -1),basePoint.z);

    for(int x = 0; x < length; ++x){
        for(int z = 0; z < width; ++z){
            int maze_index = maze.at(z).at(x);
            //if the location of the carpet or a wall replace with air
            if((maze_index == mazeID::WALL) || (maze_index == mazeID::EXIT)){
                mcpp::Coordinate looploc{platfrom_base};
                looploc.x += x;
                looploc.z += z;
                looploc.y += 1;
                mcpp::Coordinate place{looploc};
                place.y += 2;
                std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
                mc.setBlocks(looploc,place,(mcpp::Blocks::AIR));
            }
        }
    }
}

/* -----RESTORING CLEARED BLOCKS----- */


void Maze::despawn_plat_restore_blocks(cube_saver* start_nd){
    mcpp::Coordinate bpos;
    mcpp::BlockType bid;
    

    //checks if valid then iterates through the linked list placing every stored block
    //runs once more to place and delete end_nd
    if(start_nd != nullptr){
        while(start_nd->get_next_block() != nullptr){
            cube_saver* next = start_nd->get_next_block();
            bpos.x = start_nd->get_xpos();
            bpos.y = start_nd->get_ypos();
            bpos.z = start_nd->get_zpos();
            bid   = start_nd->get_block();
            std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
            mc.setBlock(bpos, bid);
            delete start_nd;
            start_nd = next;
        }
        bpos.x = start_nd->get_xpos();
        bpos.y = start_nd->get_ypos();
        bpos.z = start_nd->get_zpos();
        bid   = start_nd->get_block();
        std::this_thread::sleep_for(std::chrono::milliseconds(sleeptime));
        mc.setBlock(bpos, bid);
        delete start_nd;
    }
}


/* -----FUNCTIONS CALLED BY MAZERUNNER----- */


void Maze::create_maze(){
    //stores all blocks and level with the player
    std::cout << "Storing blocks" << std::endl;
    save_blocks(start_nd, mid_nd, end_nd);
    //fills and stores and holes made
    std::cout << "Filling holes to make a platform" << std::endl;
    spawn_platform(start_nd, mid_nd, end_nd);
    //spawns the maze into the world
    std::cout << "Summoning the maze" << std::endl;
    spawn_maze(maze);
}

void Maze::creat_maze_ex(){
    //does logic to be able to spawn the maze without flattening 
    std::cout << "Making maze placeable" << std::endl;
    do_ex_logic(maze);
    //spawns maze saving wall data into the linked list
    std::cout << "Summoning the maze" << std::endl;
    spawn_maze_ex(maze, start_nd, mid_nd, end_nd);
}

void Maze::destroy_maze_ex(){
    //only runs through the saved blocks because the maze is saved alongside being spawned 
    std::cout << "Deleting the maze" << std::endl;
    despawn_plat_restore_blocks(start_nd);
}

void Maze::destroy_maze(){
    //does the maze spawing in reverse with air
    std::cout << "Deleting the maze" << std::endl;
    despawn_maze(maze);
    //replaces every block in the linked list
    std::cout << "Clearing the holes and replacing the stored blocks" << std::endl;
    despawn_plat_restore_blocks(start_nd);
}


/* -----MAZE SOLVER------*/

void Maze::tpToStartPos() {
    //Normal Mode Function
    if (isTestingMode == false) {

        bool isWall = true; 
        srand(time(NULL)); 

        while (isWall == true) {
            //Generates random number for X coord
            randX = (rand() % (length - 2)) + 1; 

            //Generates random number for Z coord
            randZ = (rand() % (width - 2)) + 1;

            //Gets height at the XZ position
            newX = basePoint.x + randX;
            newZ = basePoint.z + randZ;

            blockHeight = mc.getHeight(newX, newZ) + 1;

            if (blockHeight == basePoint.y) {
                startPos = mcpp::Coordinate(newX, basePoint.y, newZ);
                isWall = false; 
            }
        }
        mc.setPlayerPosition(startPos); 

    } 
    //Testing Mode Function
    else if (isTestingMode == true) {

        newX = basePoint.x + length - 2;
        newZ = basePoint.z + width - 2;
        playerHeight = mc.getHeight(newX, newZ) + 1; 

        startPos = mcpp::Coordinate(newX, playerHeight, newZ); 

        mc.setPlayerPosition(startPos); 

    }
}
