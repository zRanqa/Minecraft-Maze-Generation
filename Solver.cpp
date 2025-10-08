#include "Solver.h"

Solver::Solver() {

}

Solver::~Solver() {

}

bool Solver::isInTheMaze(mcpp::Coordinate basePoint, int length, int width) {
    bool isInside;

    playerPos = mc.getPlayerPosition();

    mcpp::Coordinate minDimension = mcpp::Coordinate(basePoint.x + 1, basePoint.y, basePoint.z + 1); 
    mcpp::Coordinate maxDimension = mcpp::Coordinate(basePoint.x + length, basePoint.y, basePoint.z + width); 
    
    //If player's x coordinate is greater or less than the length of the maze
    if ((playerPos.x < minDimension.x) || (maxDimension.x < playerPos.x)) {
        isInside = false;
    }
    //If player's x coordinate is greater or less than the width of the maze
    else if ((playerPos.z < minDimension.z) || (maxDimension.z < playerPos.z)) {
        isInside = false; 
    }
    //If player's y coordinate is greater or less than the floor of the maze
    else if ((playerPos.y < minDimension.y) || (maxDimension.y < playerPos.y)) {
        isInside = false; 
    }
    else {
        isInside = true; 
    }

    return isInside;
}

//Right hand solve maze
void Solver::solveMazeRH() {
    int currStep = 1; 

    currSolverPos = mc.getPlayerPosition();
    findOrientation(currSolverPos); 

    while (mc.getBlock(currSolverPos) != mcpp::Blocks::BLUE_CARPET) {

        std::cout << "step [" << currStep << "] " << currSolverPos << std::endl;  
        mc.setBlock(currSolverPos, mcpp::Blocks::LIME_CARPET); 
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        mc.setBlock(currSolverPos, mcpp::Blocks::AIR); 
        std::this_thread::sleep_for(std::chrono::milliseconds(250));

        //If solver's right hand has no wall
        if (mc.getBlock(rightHandPos) != mcpp::Blocks::ACACIA_WOOD_PLANK) {
            turnRight();
        }
        // //If solver gets blocked 
        else if (mc.getBlock(nextSolverPos) == mcpp::Blocks::ACACIA_WOOD_PLANK) {
            //Keeps turning left until the solver is not blocked
            while (mc.getBlock(nextSolverPos) == mcpp::Blocks::ACACIA_WOOD_PLANK) {
                turnLeft();
            }
        }

        step(); 

        currStep++;
    }
}

// solveMazeRH Helper Methods
void Solver::findOrientation(mcpp::Coordinate& position) {
    //Coordinate of adjacent 4 blocks to position
    mcpp::Coordinate orientations[4] = {position + mcpp::Coordinate(1, 0, 0),
                                        position + mcpp::Coordinate(0, 0, 1),
                                        position + mcpp::Coordinate(-1, 0, 0),
                                        position + mcpp::Coordinate(0, 0, -1),
                                        };

    if (mc.getBlock(orientations[0]) == mcpp::Blocks::ACACIA_WOOD_PLANK) {
        rightHand = XPLUS;
        stepForward = ZMINUS;

        nextSolverPos = orientations[3];
        rightHandPos = orientations[0];
        
    }
    else if (mc.getBlock(orientations[1]) == mcpp::Blocks::ACACIA_WOOD_PLANK) {
        rightHand = ZPLUS;
        stepForward = XPLUS; 

        nextSolverPos = orientations[0];
        rightHandPos = orientations[1];
        
    }
    else if (mc.getBlock(orientations[2]) == mcpp::Blocks::ACACIA_WOOD_PLANK) {
        rightHand = XMINUS;
        stepForward = ZPLUS; 

        nextSolverPos = orientations[1];
        rightHandPos = orientations[2];
    }
    else if (mc.getBlock(orientations[3]) == mcpp::Blocks::ACACIA_WOOD_PLANK) {
        rightHand = ZMINUS;
        stepForward = XMINUS; 

        nextSolverPos = orientations[2];
        rightHandPos = orientations[3];
    }
    else {
        rightHand = 5;
    }
}

void Solver::step() {
    if (rightHand == 5) {
        //move forward 1 step
        currSolverPos = currSolverPos + MOVE_XPLUS; 
        rightHandPos = rightHandPos + MOVE_XPLUS; 
        findOrientation(currSolverPos);
    }
    else if (stepForward == XPLUS) {
        currSolverPos = nextSolverPos;
        rightHandPos = rightHandPos + MOVE_XPLUS; 
        nextSolverPos = nextSolverPos + MOVE_XPLUS; 
    }
    else if (stepForward == ZPLUS) {
        currSolverPos = nextSolverPos; 
        rightHandPos = rightHandPos + MOVE_ZPLUS;
        nextSolverPos = nextSolverPos + MOVE_ZPLUS; 
    }
    else if (stepForward == XMINUS) {
        currSolverPos = nextSolverPos; 
        rightHandPos = rightHandPos + MOVE_XMINUS;
        nextSolverPos = nextSolverPos + MOVE_XMINUS; 
    }
    else if (stepForward == ZMINUS) {
        currSolverPos = nextSolverPos;
        rightHandPos = rightHandPos + MOVE_ZMINUS;
        nextSolverPos = nextSolverPos + MOVE_ZMINUS; 
    }
}

void Solver::turnLeft() {

    if (stepForward == XPLUS) {
        stepForward = ZMINUS;
        rightHand = XPLUS;

        rightHandPos = nextSolverPos; 
        nextSolverPos = currSolverPos + MOVE_ZMINUS; 
    }
    else if (stepForward == ZMINUS) {
        stepForward = XMINUS;
        rightHand = ZMINUS; 

        rightHandPos = nextSolverPos; 
        nextSolverPos = currSolverPos + MOVE_XMINUS; 
    }
    else if (stepForward == XMINUS) {
        stepForward = ZPLUS;
        rightHand = XMINUS; 
        
        rightHandPos = nextSolverPos; 
        nextSolverPos = currSolverPos + MOVE_ZPLUS; 
    }
    else if (stepForward == ZPLUS) {
        stepForward = XPLUS;
        rightHand = ZPLUS; 

        rightHandPos = nextSolverPos; 
        nextSolverPos = currSolverPos + MOVE_XPLUS; 
    }
}

void Solver::turnRight() { 
    if (rightHand == XPLUS) {
        stepForward = XPLUS;
        rightHand = ZPLUS;

        nextSolverPos = currSolverPos + MOVE_XPLUS; 
        rightHandPos = currSolverPos + mcpp::Coordinate(0, 0, 1);
    }
    else if (rightHand == ZMINUS) {
        stepForward = ZMINUS;
        rightHand = XPLUS;

        nextSolverPos = currSolverPos + MOVE_ZMINUS; 
        rightHandPos = currSolverPos + mcpp::Coordinate(1, 0, 0);
    }
    else if (rightHand == XMINUS) {
        stepForward = XMINUS;
        rightHand = ZMINUS;

        nextSolverPos = currSolverPos + MOVE_XMINUS; 
        rightHandPos = currSolverPos + mcpp::Coordinate(0, 0, -1);
    }
    else if (rightHand == ZPLUS) {
        stepForward = ZPLUS;
        rightHand = XMINUS; 

        nextSolverPos = currSolverPos + MOVE_ZPLUS; 
        rightHandPos = currSolverPos + mcpp::Coordinate(-1, 0, 0);
    }
} 


//BFS Solve maze
void Solver::solveMazeBFS() {
    //start node
    mcpp::Coordinate currNode = mc.getPlayerPosition(); 
    solutionVec.push_back(currNode); 
    queue.push_back(solutionVec);
    visited.push_back(currNode);

    bool beenVisited; 

    while (mc.getBlock(queue.back().back()) != mcpp::Blocks::BLUE_CARPET) {
        
        for (mcpp::Coordinate breadth : breadths) {
            currNode = queue.at(0).back() + breadth; 
            beenVisited = checkIfVisited(currNode);

            //If not a wall and hasn't been visited
            if((mc.getBlock(currNode) != mcpp::Blocks ::ACACIA_WOOD_PLANK) && !beenVisited) {
                copyVec = solutionVec; 
                copyVec.push_back(currNode); 

                //Enqueue
                queue.push_back(copyVec); 
                visited.push_back(currNode);
            }
        }

        //Dequeue
        queue.erase(queue.begin()); 
        solutionVec = queue.at(0); 

    }

    showSolution(); 

    solutionVec.clear();
    copyVec.clear();
    visited.clear();
    queue.clear(); 
}

bool Solver::checkIfVisited(mcpp::Coordinate& node) { 

    for (mcpp::Coordinate visit : visited) {
        if (node == visit) {
            return true; 
        }
     }

    return false; 
}

void Solver::showSolution() {
    int step = 1;

    for (int i = 0; i < static_cast<int>(queue.back().size() - 1); i++, step++) {

        std::cout << "[" << step << "] " << queue.back().at(i) << std::endl; 

        mc.setBlock(queue.back().at(i), mcpp::Blocks::LIME_CARPET); 
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        mc.setBlock(queue.back().at(i), mcpp::Blocks::AIR); 
        std::this_thread::sleep_for(std::chrono::milliseconds(250));

    }
}