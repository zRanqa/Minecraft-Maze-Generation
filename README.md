[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Jwdk2u8p)
# cosc2804-assignment3-template

Usernames and student numbers:
- s4092185
    name = Jonathan Dummett
    github username = zRanqa
    project part: Member 1, Maze Generation, E3
- s4105226
    name = Joash Koh
    github username = 4105226
    project part: Member 2, Maze Solving, E1
- s4095171
    name = Lyam Jansson
    github username = LyamVJans
    project part: Member 3, Build maze & Cleaning the world, E2

--- Video Demonstration ---
Link to OneDrive with video demo:
https://rmiteduau-my.sharepoint.com/:f:/g/personal/s4105226_student_rmit_edu_au/EqfnwTQsKyxGhrGz2psdQ5IBcuIOQznQtIG2qu4Ibky5xQ?e=DEgU30 
Please email s4105226@student.rmit.edu.au if there are any problems

Note: Video was edited together from seperate recordings as non of our devices were strong enough to record while sharing screen and running the program. 

-- OUR TOP 5 DESIGN CHOICES --
1. Jonno 

- The fix maze function not only fixes isolated vertices and loops, but it also fixes exits.
- The reading maze function can be given both, not enough and too many characters and it will work around the input
- If the input for the length and width is one number instead of two numbers, it will use that number as the length and the width, creating a square maze.
- In the code, the use of a mazeID enum assists in understanding what my code is doing in relation to modifying individual nodes on my maze. For example maze[i][j] == 0 is harder to read then maze[i][j] == mazeID::WALL
- Function like floodFille() and shuffleDirections() were designed to be called multiple times and sometimes used dynamically throughout the program. 


2. Lyam

Top 5:
- Used the gethieghts command so that the program only talks to the server once per block when getting its id, not also the height-- improves efficiency
- After the flattening it gets hieghts again then finds any holes in the area and iterates up from the ground up to the level meaning it doesn't even talk to the server at all also stores into the linked list so no need for extra deletion programs-- improves efficiency
- when doing the logic to make the maze spawnable into minecraft for the extension the iterator is used for multiple different functions so not to bloat the run time -- improves efficiency
- sleeptime variable was declared as a const so that it can be changed globally for testing ease. -- improves testing ease and readability
- linked list is defined into its own file/class to improve readability. -- improves readability

3. Joash

Top 5:
- Broke each step of the right hand solver into smaller functions in order to isolate for testing and to have a controlled environment for troubleshooting
- used enums for directions, to improve readability on which direction the solver will be turning, as well as which direction the next step will be taken
- Defined move coordinates in the positive and negative of each direction to improve effeciency by making adding and subtracting coordinates reusable
- Used 2d vector for BFS solutions for ease of implementation and simplicity of using the solution when found
- isInTheMaze() method to ensure the program doesn't run and cause an infinite loop which would break the program