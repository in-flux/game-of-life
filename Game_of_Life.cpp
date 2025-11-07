// Libraries 
#include <iostream>																					// for input and output to the terminal 
#include <fstream>																					// to read and write files
#include <vector>																					// using vectors instead of 2D arrays for simpler dynamic storage
#include <string>																					// for string manipulations
#include <sstream>																					// for stoi (converting from string to integer)
#include <utility>																					// for pairs of variables
#include <thread>																					// for pausing program between iterations
#include <chrono>																					// used to pause program for a specific wait time
#include <limits>																					// to flush bad input
#include <random>																					// for random number generation 




// Namespace 
using namespace std;																				// to clean up code



// Global constant
constexpr int WAIT_MS = 500;																		// Milliseconds between iterations 




// Function prototypes

// James: Running game of life
vector<int> parseLine(const string& line);															// takes a CSV line of numbers and converts it into a vector of ints													
vector<vector<int>> getFileBoard(const string& fileName);											// opens the CSV file, reads every non-empty line, and builds a 2D grid from the parsed rows
void displayGrid(const vector<vector<int>>& grid);													// prints the grid 
pair<int, int> getLifeCount(const vector<vector<int>>& grid);										// counts how many total cells are alive vs. dead in the entire grid
void displayLifeCount(const pair<int,int>& cellLife);												// prints living/dead counts
int countLivingNeighbors(const vector<vector<int>>& grid, int col, int row);						// looks at 8 cells surrounding a given cell and returns how many of them are alive
bool isInBounds(const vector<vector<int>>& grid, int col, int row, int xDir, int yDir);				// checks if a neighbour cell exists inside the valid grid boundaries and is not the cell itself
int updateCell(int cellState, int livingNeighbors);													// returns the new state (alive or dead) for a single cell based on its current state and its number of living neighbours
vector<vector<int>> updateStates(const vector<vector<int>>& grid);									// takes the current grid by const reference and produces the next generation
void updateGrid(vector<vector<int>>& grid);															// replaces previous grid with newly updated grid

// Simone: Menu
// --- UI ---
void showMenu();                                               										// displays menu
int  readMenuChoice();                                         										// reads and returns validated user choice (1–7)

// --- Options ---
void displayInitial(const vector<vector<int>>& initialBoard);    									// (1) display starting state of the board

bool loadInitialFromCSV(vector<vector<int>>& initialBoard, string& fileName);       									// (2) load a new board from CSV (passed by reference so it can be modified)

void playGameToHalt(const std::vector<std::vector<int>>& initialBoard,								// (3) play the game until it halts, showing each generation
                    std::vector<int>& aliveList,
                    std::vector<int>& deadList,
                    std::vector<int>& yearsList);  

void recordRun(const vector<vector<int>>& initialBoard,
               const string& fileName,
               vector<vector<vector<int>>>& boardsPlayed,
               vector<string>& boardNames);

void printSummaryReport																				// (4) show summary of all games played
(                                                   							
    const vector<int>& aliveList,                                     								// 		a) how many cells were alive at the end
    const vector<int>& deadList,                                      								// 		b) how many were dead
    const vector<int>& yearsList,                                      								// 		c) how many years were 
	const vector<string>& boardNames																// 		d) name of initial board file 
);

void randomPlayRepeat																				// (5) randomly play the game several times
(                                                     							
    int numRuns,
    double aliveProbability,
    int rows,
    int cols,
    vector<int>& aliveList,
    vector<int>& deadList,
    vector<int>& yearsList,
	vector<vector<vector<int>>>& boardsPlayed,   
    vector<string>& boardNames
);

vector<vector<int>> makeRandomBoard(int rows, int cols, double aliveProbability);

void findBestInitial																				// (6) find best initial board by final alive count
(                                                     							 
    const vector<int>& aliveList,
    const vector<vector<vector<int>>>& boardsPlayed,
	const vector<string>& boardNames
);

 



// Main function
int main()
{
	string fileName = "board.csv"; 																	// stores the current file name
	vector<vector<int>> initialBoard = getFileBoard(fileName);										// initial board is board.csv
    vector<int> aliveList, deadList, yearsList;       												// summary stats across runs
    vector<vector<vector<int>>> boardsPlayed;         												// store initial boards (for "best initial")
	vector<string> boardNames;																		// store board file names 
	if (!initialBoard.empty()) 
	{
    boardsPlayed.push_back(initialBoard);
    boardNames.push_back(fileName); 																// fileName is "board.csv" initially
	}
	const int rows = 30, cols = 30;
	

    bool running = true;

	cout << "\nHello! Welcome to the game of life in CMPT 1109. ";

    do 
	{
        showMenu();
        int choice = readMenuChoice();

        switch (choice) 
		{
            case 1: 																				// displays current initial state
                displayInitial(initialBoard);
                break;

            case 2: 																				// loads initial from CSV
                if (loadInitialFromCSV(initialBoard, fileName)) 												// if successful ->
				{
					boardsPlayed.push_back(initialBoard);
					boardNames.push_back(fileName);
					break;
                } 
				else 																				// if failed to load ->
				{
                    cout << "Critical error loading board. Exiting program.\n";						// failure message
					running = false;																// end program
					break;				
                }
            case 3: 																				// plays to halt from current initial board
				recordRun(initialBoard, fileName, boardsPlayed, boardNames);
                playGameToHalt(initialBoard, aliveList, deadList, yearsList); 						// inside, runs the Life loop using a working copy
                break;

            case 4: 
                printSummaryReport(aliveList, deadList, yearsList, boardNames);						// prints a summary report of past games
                break;

            case 5: 	
				{																					// randomly runs according to user inputs
				// default values passed to the function 
				const int DEFAULT_NUM_RUNS = 5; 
				const double DEFAULT_ALIVE_PROB = 0.25;

                randomPlayRepeat(DEFAULT_NUM_RUNS, DEFAULT_ALIVE_PROB, rows, cols,
                                 aliveList, deadList, yearsList, boardsPlayed, boardNames);
                break;
				}

            case 6: 																				// finds best initial board by final alive count
                findBestInitial(aliveList, boardsPlayed, boardNames);
                break;

            case 7: 																				// quit
                cout << "Goodbye!\n";
                running = false;
                break;

            default:
                cout << "ERROR\n";
                break;
        }

        cout << "\n"; 																				// space between menu cycles
    } while (running);

    return 0;
}





// Function definitions 
// James: Running game of life 
vector<int> parseLine(const string& line)															// takes one line from the CSV file and returns a vector of ints
{
	stringstream stream(line);																		// creates a stringstream object using the line to treat the line as an input string
	string cell;																					// temporary string where each cell is stored before being converted
	vector<int> row;																				// stores all converted numbers extracted from the line
 
 
	while (getline(stream, cell, ','))																// reads from the stream until a comma is found (loops once per value in the line)
	{																								// while loop begins 
		row.push_back(stoi(cell));																	// converts the string cell back into an integer using stoi, then appends to the row vector
	}																								// while loop ends
 
 
	return row;																						// returns the finished vector of ints collected from the line 
}




vector<vector<int>> getFileBoard(const string& fileName)											// takes a filename (like "board.csv") and returns a 2D vector representing the whole grid
{
	ifstream boardFile(fileName);																	// tries to open a file for reading
	vector<vector<int>> gridData;																	// till hold all rows read from the file
	string line;																					// temporary string that will store one line at a time while reading 
 
 
	if (!boardFile.is_open())																		// if the file failed to open ->
	{
		cerr << "Error, File Couldn't Be Opened";													// -> print an error message to cerr (standard error) 
		return gridData;																			// -> return an empty grid 
	}
 
 
	while (getline(boardFile, line))																// loop through the file line-by-line until reaching the end
	{
		if (!line.empty())																			// ignores blank lines
			
		{
			gridData.push_back(parseLine(line));													// when line is not empty -> calls parseLine(line) to convert the CSV into a vector of ints, then add that row to the grid
		}
	}
 
 
	boardFile.close();																				// closes the file when finished reading
	return gridData;																				// returns the complete 2D vector
}




void displayGrid(const vector<vector<int>>& grid)													// takes the 2D grid as a const reference and prints it 
{
	for (const auto& row : grid)																	// loops through each row in the grid
	{																								// outer for each loop begins
		for (int val : row)																			// loops through each cell value in that row
		{																							// inner for each loop begins
			if (val == 1) cout << "o ";																// if cell is alive -> prints "o " (space after helps make the cells look nicer)
			else cout << ". ";																		// if cell is dead -> prints ". "
		}																							// inner for each loop ends
		cout << '\n';																				// when finished printing one row, starts a new line 
	}																								// outer for each loop ends 
}




void displayLifeCount(const pair<int,int>& cellLife)												// takes in a pair of variables: first is the number of living cells, second is the number of dead cells 
{
	cout << "\033[2K" << "Living Cells : " << cellLife.first << endl;								// clears the current terminal line and then prints the living cell count
	cout << "\033[2K" << "Dead Cells : " << cellLife.second << endl;								// clears the current terminal line again, then prints the dead cell count 
}




pair<int, int> getLifeCount(const vector<vector<int>>& grid)										// takes the 2D grid and returns a pair: 1st variable is the number of living cells, 2nd is the number of dead cells
{
	int livingCells = 0;																			// start living cells counter at 0
	int deadCells = 0;																				// start dead cells counter at 0
 
 
	for (const auto& row : grid)																	// loops through each row of the grid
	{																								// outer for each loop begins
		for (int cell : row)																		// loops through each cell in the row 
		{																							// inner for each loop begins
			if (cell == 1) livingCells++;															// if cell is alive (value is 1) -> add 1 to living cells counter
			else deadCells++;																		// if cell is dead (value is 0) -> add 1 to dead cells counter
		}																							// inner for each loop ends
	}																								// outer for each loop ends
 
 
	return make_pair(livingCells, deadCells);														// returns the number of living and dead cells as a pair (to organize similar variables)
}




int countLivingNeighbors(const vector<vector<int>>& grid, int col, int row)							// takes the grid and a specific cell location and returns how many of the cell's 8 surrounding neighbours are alive
{
	int livingNeighbors = 0;																		// starts the living neighbours counter at 0
 
 
	for (int xDir = -1; xDir <= 1; xDir++)															// column offsets: -1 left, 0 same, +1 right
	{
		for (int yDir = -1; yDir <= 1; yDir++)														// row offsets:    -1 up,   0 same, +1 down
		{																							// for loop begins
			if (isInBounds(grid, col, row, xDir, yDir))												// if neighbour cell position actually exists in the grid and is not the cell itself ->
			{
				if (grid[row + yDir][col + xDir] == 1) livingNeighbors++;							// -> increase living neighbours counter by 1
			}
		}																							// for loop ends 
	}
	return livingNeighbors;																			// returns the number of cell's living neighbours
}




bool isInBounds(const vector<vector<int>>& grid, int col, int row, int xDir, int yDir)				// checks whether a position is valid inside the grid, as well as whether it is the cell's neighbour (not the cell itself)
{
	if (xDir == 0 && yDir == 0) return false;														// if both directions are 0 -> not a neighbour, the cell itself, returns false 
	if (row + yDir < 0) return false;																// off the top edge 
	if (col + xDir < 0) return false;																// off the left edge
	if (row + yDir >= grid.size()) return false;													// off the bottom edge
	if (col + xDir >= grid[row + yDir].size()) return false;										// off the right edge
	return true;																					// if none of the above happened -> return true (neighbour exists and can be checked)
}



int updateCell(int cellState, int livingNeighbors)													// takes the current state of a cell and its number of living neighbours, returns what its state should be next generation
{
	// Rule values 
	const int reproductionValue = 3;																// dead cell becomes alive with exactly 3 neighbours
	const int minSurvivalValue = 2;																	// live cell survives with 2...
	const int maxSurvivalValue = 3;																	// ...or 3 neighbours

	// If cell is currently alive:
	if (cellState == 1)																				
	{
		// stays alive only with 2-3 neighbours 
		if (livingNeighbors >= minSurvivalValue && livingNeighbors <= maxSurvivalValue)				// if living cell has 2-3 neighbours ->
		{
			return 1;																				// -> remains alive
		}
		else																						// if living cell does not have 2-3 neighbours ->
		{
			return 0;																				// -> dies 
		}
	}

	// If cell is currently dead:
	else																							
	{
		// new birth if exactly 3 neighbours	
		if (livingNeighbors == reproductionValue)													// if dead cell has exactly 3 neighbours ->
		{
			return 1;																				// -> becomes alive ("birth")
		}
		else																						// otherwise ->
		{
			return 0;																				// -> remains dead 
		}
	}
}




vector<vector<int>> updateStates(const vector<vector<int>>& grid)									// takes a copy of the entire current grid and produces a brand new grid representing the next generation 
{
	vector<vector<int>> updatedGrid;																// will store the updated grid
 
 
	for (int row = 0; row < grid.size(); row++)														// loops through every row index in the original grid 
	{																								// outer for loop begins
		vector<int> updatedRow;																		// start a fresh row that will hold the newly computed states for this row
		for (int col = 0; col < grid[row].size(); col++)											// loop through each column in that row 
		{																							// inner for loop begins
			int newState = updateCell(grid[row][col], countLivingNeighbors(grid, col, row));		// call updateCell to figure out what cell should become next generation 
			updatedRow.push_back(newState);															// push back the new state into the new row
		}																							// inner for loop ends 
		updatedGrid.push_back(updatedRow);															// once a whole updated row is built, adds it to the updated grid
	}																								// outer for loop ends
 
 
	return updatedGrid;																				// return the fully built grid for the next generation 
}




void updateGrid(vector<vector<int>> &grid)															// takes the current grid by reference and updates it 
{
	vector<vector<int>> updatedGrid = updateStates(grid);											// call updatedStates to compute the next generation and store it in a temporary grid
 
 
	for (int row = 0; row < grid.size(); row++)														// loops through each row index of the grid
	{																								// outer for loop begins
		for (int col = 0; col < grid[row].size(); col++)											// loops through each column index of the grid
		{																							// inner for loop begins 
			grid[row][col] = updatedGrid[row][col];													// for each cell position, copy the updated value from the new grid back into the original grid 
		}																							// inner for loop ends
	}																								// outer for loop ends
}

// Simone: Menu UI functions

void showMenu()																						// displays menu of options 
{
	cout << "What would you like to do?" << "\n";
	cout << "--------------------------------------------------------------------------\n";
	cout << "To display the initial state for the game of life press 1" << "\n";
	cout << "To load a new initial state from a CSV file into memory press 2" << "\n";
	cout << "To play the game of life with the current initial state press 3" << "\n";
	cout << "To report summary statistics on all games played press 4" << "\n";
	cout << "To randomly play the game multiple times press 5" << "\n";
	cout << "To output the best initial board press 6" << "\n";
	cout << "To quit the program press 7" << "\n";
	cout << "--------------------------------------------------------------------------\n";
	cout << "Enter choice (1-7): ";
	cout.flush();																					// to ensure prompt displays
	return;
}

int readMenuChoice()																				// continues asking for input until it recieves a valid choice
{
	bool running = true;																			// flag for while loop 
	int choice = -1;																				// holds user input

	while (running)
	{
		if (cin >> choice && 																		// if choice saved and...
			(choice >= 1 && choice <= 7))
			{
				return choice;																		// -> return choice to main
			}
			else																					// if not ->
			{
				cout << "Error: Enter choice (1-7): ";												// error message
				cin.clear();																		// clear error flag
				cin.ignore(numeric_limits<streamsize>::max(), '\n');								// delete bad input
				continue;
			}
	}
	return 1;																						// should not get here -- just to satisfy compiler 
}

// Simone: Menu options 
void displayInitial(const vector<vector<int>>& initialBoard)										// option 1: Display initial board
{
	if (initialBoard.empty()) 																		// check if intiial board failed to load 
	{
        cout << "No initial board loaded. Choose option 2 first.\n";								// error message 
        return;
    }

    displayGrid(initialBoard);																		// prints initial grid
    displayLifeCount(getLifeCount(initialBoard));													// shows live/dead counts 
	return;
}

bool loadInitialFromCSV(vector<vector<int>>& initialBoard, string& fileName)											// option 2: load a new initial board file from csv
{
    string name;																					// holds filename

	bool askingForInput = true; 																	// flag for input validation while loop 

	while (askingForInput)																			// asks until it recieves valid input
	{
		cout << "Enter CSV filename (e.g., board.csv): ";											// prompt user to enter filename until input is valid 

    	if (!(cin >> name)) 																		// check if input failed
		{
        	cout << "Input error.\n";																// error message
        	cin.clear();																			// clear error flag
			cin.ignore(numeric_limits<streamsize>::max(), '\n');									// delete bad input 
			continue;																				// re-prompt
    	}
		else																						// if input is valid ->
		{
			askingForInput = false;																	// -> end loop
		}
	}

    auto board = getFileBoard(name);																// get board from function getFileName()
    if (board.empty()) 																				// if this fails ->
	{
        cout << "Failed to read board from file.\n";												// -> error message
        return false;																				// return function failed to main 
    }

    initialBoard = std::move(board);   																// transfers contents of board into initial board without copying, leaving board empty
	fileName = name;
    cout << "Loaded initial board.\n";																// output successfully loaded board 
    displayGrid(initialBoard);																		// display new board and begin game
    displayLifeCount(getLifeCount(initialBoard));													// display counts of alive and dead cells 
    return true;																					// return function succeeded 
}

void playGameToHalt(const std::vector<std::vector<int>>& initialBoard,								// (3) play the game until it halts, showing each generation
                    std::vector<int>& aliveList,
                    std::vector<int>& deadList,
                    std::vector<int>& yearsList)								
{
    if (initialBoard.empty()) 																		// check if initial board is empty ->
	{
        cout << "No initial board loaded. Choose option 2 first.\n";								// -> error message
        return;																						
    }

    vector<vector<int>> grid = initialBoard; 														// working copy

    cout << "\033[2J\033[H";																		// clear the screen and move the cursor to the top left corner 
    displayGrid(grid);																				// display the grid 

    int years = 0;																					// stores the number of generations, beginning at 0
	const int MAX_YEARS = 30;																		// maximum number of loops 

    while (true) 																					
	{
		// halt if all cells are dead
        auto counts = getLifeCount(grid);															
        if (counts.first == 0) 
		{
			break; 	
		}															

		// halt if 30 years have passed 
		if (years >= MAX_YEARS)
		{
			break;
		}

		// compute next genetation without mutating yet
		auto next = updateStates(grid);

		// halt if nothing changes
		if (next == grid)
		{
			cout << "\033[H";
			displayGrid(grid);
			displayLifeCount(getLifeCount(grid));
			break;
		}


		// advance 1 step 
        updateGrid(grid);																			// replace old grid with new grid
        years++;																					// add 1 to years 

        cout << "\033[H";																			// move cursor to top left
		cout << "\n";
        displayGrid(grid);																			// display new grid
        displayLifeCount(getLifeCount(grid));																	// display # of cells alive and dead

        this_thread::sleep_for(chrono::milliseconds(WAIT_MS));										// wait between iterations 
    }

	auto finalCounts = getLifeCount(grid);															// holds number of cells 1) alive 2) dead at the end
	int yearsPlayed = years;																		// number of years played before halted

	aliveList.push_back(finalCounts.first);															// store cells alive at the end in aliveList
	deadList.push_back(finalCounts.second);															// store cells alive at the end in deadList
	yearsList.push_back(yearsPlayed);																// store # of years played in yearsList
}

void recordRun(const vector<vector<int>>& initialBoard,
               const string& fileName,
               vector<vector<vector<int>>>& boardsPlayed,
               vector<string>& boardNames)
{
    if (initialBoard.empty()) return;
    boardsPlayed.push_back(initialBoard);
    boardNames.push_back(fileName);
}


void printSummaryReport																				// (4) Show summary of all games played
(                                                   							
    const vector<int>& aliveList,                                     								// 		a) how many cells were alive at the end
    const vector<int>& deadList,                                      								// 		b) how many were dead
    const vector<int>& yearsList,                                      								// 		c) how many years were played
	const vector<string>& boardNames                                     							// 		d) initial board file names
)
{
	if(aliveList.empty())
	{
		cout << "You must play a game before displaying a summary of games played.\n";
		return;
	}

	if (aliveList.size() != deadList.size() || aliveList.size() != yearsList.size() ||
    	aliveList.size() != boardNames.size()) 
	{
    cout << "Internal mismatch: stats lists have different sizes.\n";
    return;
	}


	for (int i = 0; i < aliveList.size(); i++)
	{
		cout << "\nGame #: " << i << "\n";
		cout << "Initial board: " << boardNames[i] << "\n";
		cout << "Cells alive at end: " << aliveList[i] << "\n";
		cout << "Cells dead at end: " << deadList[i] << "\n";
		cout << "Years before halted: " << yearsList[i] << "\n\n";
		this_thread::sleep_for(chrono::milliseconds(WAIT_MS));
	}
	return;
}

vector<vector<int>> makeRandomBoard(int rows, int cols, double aliveProbability)
{
	// guard against bad input
	if (rows <= 0)
	{
		rows = 1;
	}
	if (cols <=0)
	{
		cols = 1;
	}
	if (aliveProbability < 0.0) 
	{
		aliveProbability = 0.0;
	}
	if (aliveProbability > 1.0)
	{
		aliveProbability = 1.0;
	}

	// Random number generator
	random_device rd;
	default_random_engine eng(rd());
	std::uniform_real_distribution<double> dist(0.0, 1.0);

	vector<vector<int>> board(rows, vector<int>(cols, 0));

	// Fill grid
	for (int r = 0; r < rows; ++r)
	{
		for (int c = 0; c < cols; ++c)
		{
			double randNum = dist(eng);
			if (randNum < aliveProbability)
			{
				board[r][c] = 1;
			}
			else
			{
				board[r][c] = 0;
			}
		}
	}

	return board;
}

void randomPlayRepeat																				// (5) randomly play the game several times
(                                                     												
    int numRuns,
    double aliveProbability,
    int rows,
    int cols,
    vector<int>& aliveList,
    vector<int>& deadList,
    vector<int>& yearsList, 
	vector<vector<vector<int>>>& boardsPlayed,   
    vector<string>& boardNames
)
{
	cout << "Input the number of times you'd like to randomly play the game: ";
    while (!(cin >> numRuns) || numRuns <= 0) 
	{
        cout << "Error: please enter an integer > 0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Try again: ";
    }

    cout << "Input the probability of a living cell (e.g. 0.25): ";
    while (!(cin >> aliveProbability) || aliveProbability < 0.0 || aliveProbability > 1.0) 
	{
        cout << "Error: please enter a decimal between 0 and 1.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Try again: ";
    }

	for (int i = 0; i < numRuns; ++i)
	{
		auto randBoard = makeRandomBoard(rows, cols, aliveProbability);

		boardsPlayed.push_back(randBoard);
		string name = ("Random_" + to_string(i+1));
		boardNames.push_back(name);

		playGameToHalt(randBoard, aliveList, deadList, yearsList);
	}

	cout << "\nCompleted " << numRuns << " random runs.\n";

	return;
}

void findBestInitial																				// (6) find best initial board by final alive count
(                                                     							 					
    const vector<int>& aliveList,
    const vector<vector<vector<int>>>& boardsPlayed,
	const vector<string>& boardNames
)
{
	// Check if no games have been played yet 
	 if (aliveList.empty() || boardsPlayed.empty() || boardNames.empty()) 
	 {
        cout << "No games recorded yet. Play at least one game first.\n";
        return;
    }

	int maxAlive = aliveList[0];
	int maxPos = 0; 

	for (int i = 0; i < aliveList.size(); i++)
	{
		if (aliveList[i] > maxAlive)
		{
			maxPos = i;
			maxAlive = aliveList[i];
		}
	}

	cout << "Best initial board: " << boardNames[maxPos] << "\n";
	displayGrid(boardsPlayed[maxPos]);
	cout << "Finished with " << maxAlive << " cells alive\n";

	 

	return;
}
