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




// Namespace 
using namespace std;																				// to clean up code




// FUNCTION PROTOTYPES

// James: Running game of life
vector<int> parseLine(const string& line);															// takes a CSV line of numbers and converts it into a vector of ints													
vector<vector<int>> getFileBoard(const string& fileName);											// opens the CSV file, reads every non-empty line, and builds a 2D grid from the parsed rows
void displayGrid(const vector<vector<int>>& grid);													// prints the grid using 'o' for live cells and '.' for dead cells
pair<int, int> getLifeCount(const vector<vector<int>>& grid);										// counts how many total cells are alive vs. dead in the entire grid
void displayLifeCount(const pair<int,int>& cellLife);												// prints living/dead counts; passed by const reference to avoid copy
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
void displayInitial(const std::vector<std::vector<int>>& initialBoard);    							// (1) display starting state of the board

bool loadInitialFromCSV(std::vector<std::vector<int>>& initialBoard);       						// (2) load a new board from CSV (passed by reference so it can be modified)

void playGameToHalt(const std::vector<std::vector<int>>& initialBoard);     						// (3) play the game until it halts, showing each generation

void printSummaryReport(                                                   							// (4) show summary of all games played
    const std::vector<int>& aliveList,                                     							// 		a) how many cells were alive at the end
    const std::vector<int>& deadList,                                      							// 		b) how many were dead
    const std::vector<int>& yearsList                                      							// 		c) how many years were played
);

void randomPlayRepeat(                                                     							// (5) randomly play the game several times
    int numRuns,
    double aliveProbability,
    int rows,
    int cols,
    std::vector<int>& aliveList,
    std::vector<int>& deadList,
    std::vector<int>& yearsList
);

void findBestInitial(                                                     							 // (6) find best initial board by final alive count
    const std::vector<int>& aliveList,
    const std::vector<std::vector<std::vector<int>>>& boardsPlayed
);

 



// MAIN FUNCTION 
int main()
{
	vector<vector<int>> initialBoard = getFileBoard("board.csv");									// initial board is board.csv
    vector<int> aliveList, deadList, yearsList;       												// summary stats across runs
    vector<vector<vector<int>>> boardsPlayed;         												// store boards if you need (for "best initial")

    bool running = true;

    while (running) 
	{
        showMenu();
        int choice = readMenuChoice();

        switch (choice) 
		{
            case 1: 																				// Displays current initial state
                displayInitial(initialBoard);
                break;

            case 2: 																				// Loads initial from CSV
                if (loadInitialFromCSV(initialBoard)) 
				{
                    cout << "Loaded initial board.\n";
                } 
				else 
				{
                    cout << "Failed to load board.\n";
                }
                break;

            case 3: 																				// Plays to halt (from current initial)
                playGameToHalt(initialBoard); 														// inside, runs the Life loop using a working copy
                break;

            case 4: 
                printSummaryReport(aliveList, deadList, yearsList);									// Prints a summary report of past games
                break;

            case 5: 																				// Randomly runs according to user inputs
                // prompt the user here or pass defaults
                randomPlayRepeat(/*numRuns*/5, /*aliveProb*/0.25, /*rows*/20, /*cols*/30,
                                 aliveList, deadList, yearsList);
                break;

            case 6: 																				// Best initial board by final alive count
                findBestInitial(aliveList, boardsPlayed);
                break;

            case 7: 																				// Quit
                cout << "Goodbye!\n";
                running = false;
                break;

            default:
                cout << "ERROR\n";
                break;
        }

        cout << "\n"; 																				// space between menu cycles
    }

    return 0;
}





// FUNCTION DEFINITIONS
// James: Running game of life 
vector<int> parseLine(const string& line)															// Takes one line from the CSV file and returns a vector of ints
{
	stringstream stream(line);																		// Creates a stringstream object using the line to treat the line as an input string
	string cell;																					// Temporary string where each cell is stored before being converted
	vector<int> row;																				// Stores all converted numbers extracted from the line
 
 
	while (getline(stream, cell, ','))																// Reads from the stream until a comma is found (loops once per value in the line)
	{																								// while loop begins 
		row.push_back(stoi(cell));																	// Converts the string cell back into an integer using stoi, then appends to the row vector
	}																								// while loop ends
 
 
	return row;																						// Returns the finished vector of ints collected from the line 
}




vector<vector<int>> getFileBoard(const string& fileName)											// Takes a filename (like "board.csv") and returns a 2D vector representing the whole grid
{
	ifstream boardFile(fileName);																	// Tries to open a file for reading
	vector<vector<int>> gridData;																	// Will hold all rows read from the file
	string line;																					// Temporary string that will store one line at a time while reading 
 
 
	if (!boardFile.is_open())																		// If the file failed to open ->
	{
		cerr << "Error, File Couldn't Be Opened";													// -> Print an error message to cerr (standard error) 
		return gridData;																			// -> Return an empty grid 
	}
 
 
	while (getline(boardFile, line))																// Loop through the file line-by-line until reaching the end
	{
		if (!line.empty())																			// Ignores blank lines
			
		{
			gridData.push_back(parseLine(line));													// When line is not empty -> calls parseLine(line) to convert the CSV into a vector of ints, then add that row to the grid
		}
	}
 
 
	boardFile.close();																				// Closes the file when finished reading
	return gridData;																				// Returns the complete 2D vector
}




void displayGrid(const vector<vector<int>>& grid)													// Takes the 2D grid as a const reference and prints it 
{
	for (const auto& row : grid)																	// Loops through each row in the grid
	{																								// Outer for each loop begins
		for (int val : row)																			// Loops through each cell value in that row
		{																							// Inner for each loop begins
			if (val == 1) cout << "o ";																// If cell is alive -> prints "o " (space after helps make the cells look nicer)
			else cout << ". ";																		// If cell is dead -> prints ". "
		}																							// Inner for each loop ends
		cout << '\n';																				// When finished printing one row, starts a new line 
	}																								// Outer for each loop ends 
}




void displayLifeCount(const pair<int,int>& cellLife)												// Takes in a pair of variables: first is the number of living cells, second is the number of dead cells 
{
	cout << "\033[2K" << "Living Cells : " << cellLife.first << endl;								// Clears the current terminal line and then prints the living cell count
	cout << "\033[2K" << "Dead Cells : " << cellLife.second << endl;								// Clears the current terminal line again, then prints the dead cell count 
}




pair<int, int> getLifeCount(const vector<vector<int>>& grid)										// Takes the 2D grid and returns a pair: 1st variable is the number of living cells, 2nd is the number of dead cells
{
	int livingCells = 0;																			// Start living cells counter at 0
	int deadCells = 0;																				// Start dead cells counter at 0
 
 
	for (const auto& row : grid)																	// Loops through each row of the grid
	{																								// Outer for each loop begins
		for (int cell : row)																		// Loops through each cell in the row 
		{																							// Inner for each loop begins
			if (cell == 1) livingCells++;															// If cell is alive (value is 1) -> add 1 to living cells counter
			else deadCells++;																		// If cell is dead (value is 0) -> add 1 to dead cells counter
		}																							// Inner for each loop ends
	}																								// Outer for each loop ends
 
 
	return make_pair(livingCells, deadCells);														// Returns the number of living and dead cells as a pair (to organize similar variables)
}




int countLivingNeighbors(const vector<vector<int>>& grid, int col, int row)							// Takes the grid and a specific cell location and returns how many of the cell's 8 surrounding neighbours are alive
{
	int livingNeighbors = 0;																		// Starts the living neighbours counter at 0
 
 
	for (int xDir = -1; xDir <= 1; xDir++)															// Column offsets: -1 left, 0 same, +1 right
	{
		for (int yDir = -1; yDir <= 1; yDir++)														// Row offsets:    -1 up,   0 same, +1 down
		{																							// for loop begins
			if (isInBounds(grid, col, row, xDir, yDir))												// If neighbour cell position actually exists in the grid and is not the cell itself ->
			{
				if (grid[row + yDir][col + xDir] == 1) livingNeighbors++;							// -> Increase living neighbours counter by 1
			}
		}																							// for loop ends 
	}
	return livingNeighbors;																			// Returns the number of cell's living neighbours
}




bool isInBounds(const vector<vector<int>>& grid, int col, int row, int xDir, int yDir)				// Checks whether a position is valid inside the grid, as well as whether it is the cell's neighbour (not the cell itself)
{
	if (xDir == 0 && yDir == 0) return false;														// If both directions are 0 -> not a neighbour, the cell itself, returns false 
	if (row + yDir < 0) return false;																// Off the top edge 
	if (col + xDir < 0) return false;																// Off the left edge
	if (row + yDir >= grid.size()) return false;													// Off the bottom edge
	if (col + xDir >= grid[row + yDir].size()) return false;										// Off the right edge
	return true;																					// If none of the above happened -> return true (neighbour exists and can be checked)
}



int updateCell(int cellState, int livingNeighbors)													// Takes the current state of a cell and its number of living neighbours, returns what its state should be next generation
{
	// Rule values 
	const int reproductionValue = 3;																// Dead cell becomes alive with exactly 3 neighbours
	const int minSurvivalValue = 2;																	// Live cell survives with 2...
	const int maxSurvivalValue = 3;																	// ...or 3 neighbours

	// If cell is currently alive:
	if (cellState == 1)																				
	{
		// stays alive only with 2-3 neighbours 
		if (livingNeighbors >= minSurvivalValue && livingNeighbors <= maxSurvivalValue)				// If living cell has 2-3 neighbours ->
		{
			return 1;																				// -> Remains alive
		}
		else																						// If living cell does not have 2-3 neighbours ->
		{
			return 0;																				// -> Dies 
		}
	}

	// If cell is currently dead:
	else																							
	{
		// new birth if exactly 3 neighbours	
		if (livingNeighbors == reproductionValue)													// If dead cell has exactly 3 neighbours ->
		{
			return 1;																				// -> Becomes alive ("birth")
		}
		else																						// Otherwise ->
		{
			return 0;																				// -> Remains dead 
		}
	}
}




vector<vector<int>> updateStates(const vector<vector<int>>& grid)									// Takes a copy of the entire current grid and produces a brand new grid representing the next generation 
{
	vector<vector<int>> updatedGrid;																// Will store the updated grid
 
 
	for (int row = 0; row < grid.size(); row++)														// Loops through every row index in the original grid 
	{																								// Outer for loop begins
		vector<int> updatedRow;																		// Start a fresh row that will hold the newly computed states for this row
		for (int col = 0; col < grid[row].size(); col++)											// Loop through each column in that row 
		{																							// Inner for loop begins
			int newState = updateCell(grid[row][col], countLivingNeighbors(grid, col, row));		// Call updateCell to figure out what cell should become next generation 
			updatedRow.push_back(newState);															// Push back the new state into the new row
		}																							// Inner for loop ends 
		updatedGrid.push_back(updatedRow);															// Once a whole updated row is built, adds it to the updated grid
	}																								// Outer for loop ends
 
 
	return updatedGrid;																				// Return the fully built grid for the next generation 
}




void updateGrid(vector<vector<int>> &grid)															// Takes the current grid by reference and updates it 
{
	vector<vector<int>> updatedGrid = updateStates(grid);											// Call updatedStates to compute the next generation and store it in a temporary grid
 
 
	for (int row = 0; row < grid.size(); row++)														// Loops through each row index of the grid
	{																								// Outer for loop begins
		for (int col = 0; col < grid[row].size(); col++)											// Loops through each column index of the grid
		{																							// Inner for loop begins 
			grid[row][col] = updatedGrid[row][col];													// For each cell position, copy the updated value from the new grid back into the original grid 
		}																							// Inner for loop ends
	}																								// Outer for loop ends
}

// Simone: Menu UI functions

void showMenu()																						// Displays menu of options 
{
	cout << "\nHello! Welcome to the game of life in CMPT 1109. What would you like to do?" << "\n";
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
	cout.flush();																					// To ensure prompt displays
	return;
}

int readMenuChoice()																				// Continues asking for input until it recieves a valid choice
{
	bool running = true;																			// Flag for while loop 
	int choice = -1;																				// Holds user input

	while (running)
	{
		if (cin >> choice && 																		// If choice saved and...
			(choice >= 1 && choice <= 7))
			{
				return choice;																		// -> Return choice to main
			}
			else																					// If not ->
			{
				cout << "Error: Enter choice (1-7): ";												// Error message
				cin.clear();																		// Clear error flag
				cin.ignore(numeric_limits<streamsize>::max(), '\n');								// Delete bad input
			}
	}
	return 1;																						// Should not get here -- just to satisfy compiler 
}

// Simone: Menu options 
void displayInitial(const std::vector<std::vector<int>>& initialBoard)
{
	if (initialBoard.empty()) 																		// Shouldn't happen because main seeded initialBoard with board.csv
	{
        cout << "No initial board loaded. Choose option 2 first.\n";								// Error message 
        return;
    }

    displayGrid(initialBoard);
    displayLifeCount(getLifeCount(initialBoard));
	return;
}

bool loadInitialFromCSV(std::vector<std::vector<int>>& initialBoard)
{
	cout << "Enter CSV filename (e.g., board.csv): ";
    std::string name;
    if (!(cin >> name)) {
        cout << "Input error.\n";
        return false;
    }

    auto board = getFileBoard(name);
    if (board.empty()) {
        cout << "Failed to read board from file.\n";
        return false;
    }

    initialBoard = std::move(board);   // now option 3 has data
    cout << "Loaded initial board.\n";
    displayGrid(initialBoard);
    displayLifeCount(getLifeCount(initialBoard));
    return true;
}

void playGameToHalt(const std::vector<std::vector<int>>& initialBoard)
{
    if (initialBoard.empty()) 
	{
        cout << "No initial board loaded. Choose option 2 first.\n";
        return;
    }

    vector<vector<int>> grid = initialBoard; // working copy

    cout << "\033[2J\033[H";
    displayGrid(grid);

    int years = 0;

    while (true) 
	{
        auto counts = getLifeCount(grid);
        if (counts.first == 0) break; // halt when no living cells

        updateGrid(grid);
        years++;

        cout << "\033[H";
        displayGrid(grid);
        displayLifeCount(counts);

        this_thread::sleep_for(chrono::milliseconds(500));
    }

    // TODO: push summary stats (alive at end, dead at end, years) to vectors
}

void printSummaryReport(                                                   							// (4) Show summary of all games played
    const std::vector<int>& aliveList,                                     							// 		a) How many cells were alive at the end
    const std::vector<int>& deadList,                                      							// 		b) How many were dead
    const std::vector<int>& yearsList                                      							// 		c) How many years were played
)
{
	return;
}

void randomPlayRepeat(                                                     							// (5) Randomly play the game several times
    int numRuns,
    double aliveProbability,
    int rows,
    int cols,
    std::vector<int>& aliveList,
    std::vector<int>& deadList,
    std::vector<int>& yearsList
)
{
	return;
}

void findBestInitial(                                                     							 // (6) Find best initial board by final alive count
    const std::vector<int>& aliveList,
    const std::vector<std::vector<std::vector<int>>>& boardsPlayed
)
{
	return;
}
