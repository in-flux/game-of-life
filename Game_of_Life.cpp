// LIBRARIES
#include <iostream>																					// For input and output to the terminal 
#include <fstream>																					// To read and write files
#include <vector>																					// Using vectors instead of 2D arrays for dynamic storage
#include <string>																					// For string manipulations
#include <sstream>																					// For stoi (converting from string to integer)
#include <utility>																					// For pairs of variables
#include <thread>																					// For pausing program between iterations
#include <chrono>																					// Used to pause program for a specific wait time



// NAMESPACE
using namespace std;																				// Using standard namepsace to clean up code



// FUNCTION PROTOTYPES
vector<int> parseLine(const string& line);															// Takes a CSV line of numbers and converts it into a vector of ints													
vector<vector<int>> getFileBoard(const string& fileName);											// Opens the CSV file, reads every non-empty line, and builds a 2D grid from the parsed rows
void displayGrid(const vector<vector<int>>& grid);													// Prints the grid using 0 for live cells and . for dead cells
pair<int, int> getLifeCount(const vector<vector<int>>& grid);										// Counts how many total cells are alive vs. dead in the entire grid
void displayLifeCount(pair<int, int> cellLife);														// Prints the number of living and dead cells on screen 
int countLivingNeighbors(const vector<vector<int>>& grid, int col, int row);						// Looks at 8 cells surrounding a given cell and returns how many of them are alive
bool isInBounds(const vector<vector<int>>& grid, int col, int row, int xDir, int yDir);				// Checks if a neighbour cell exists inside the valid grid boundaries and is not the cell itself
int updateCell(int cellState, int livingNeighbors);													// Returns the new state (alive or dead) for a single cell based on its current state and its number of living neighbours
vector<vector<int>> updateStates(const vector<vector<int>> grid);									// Creates a new grid by applying updateCell to every cell of the previous grid
void updateGrid(vector<vector<int>>& grid);															// Replaces previous grid with newly updated grid
 


// MAIN FUNCTION 
int main()																							// Program entry point
{
	string fileName = "board.csv";																	// Sets a string variable named fileName to the name of the playing board CSV file 
	vector<vector<int>> grid;																		// Creates a 2D vector called grid, which will hold the board 
 
 
	grid = getFileBoard(fileName);																	// Calls the getFileBoard function, which reads the CSV file and converts it into the 2D grid
 
 
	cout << "\033[2J\033[H";																		// Clears the terminal screen and moves the cursor to the top-left
	displayGrid(grid);																				// Prints the starting board to the screen
 
 
	while (getLifeCount(grid).first > 0)															//
	{
		const int interationWaitTime_MS = 500;														//
		updateGrid(grid);																			//
 
 
		cout << "\033[H";																			//
		displayGrid(grid);																			//
		displayLifeCount(getLifeCount(grid));														//
 
 
		this_thread::sleep_for(chrono::milliseconds(interationWaitTime_MS));						//
	}
 
 
	return 0;																						//
}



// FUNCTION DEFINITIONS
vector<int> parseLine(const string& line)
{
	stringstream stream(line);
	string cell;
	vector<int> row;
 
 
	while (getline(stream, cell, ','))
	{
		row.push_back(stoi(cell));
	}
 
 
	return row;
}



vector<vector<int>> getFileBoard(const string& fileName)
{
	ifstream boardFile(fileName);
	vector<vector<int>> gridData;
	string line;
 
 
	if (!boardFile.is_open())
	{
		cerr << "Error, File Couldn't Be Opened";
		return gridData;
	}
 
 
	while (getline(boardFile, line))
	{
		if (!line.empty())
		{
			gridData.push_back(parseLine(line));
		}
	}
 
 
	boardFile.close();
	return gridData;
}



void displayGrid(const vector<vector<int>>& grid)
{
	for (const auto& row : grid)
	{
		for (int val : row)
		{
			if (val == 1) cout << "o ";
			else cout << ". ";
		}
		cout << '\n';
	}
}



void displayLifeCount(pair<int, int> cellLife)
{
	cout << "\033[2K" << "Living Cells : " << cellLife.first << endl;
	cout << "\033[2K" << "Dead Cells : " << cellLife.second << endl;
}



pair<int, int> getLifeCount(const vector<vector<int>>& grid)
{
	int livingCells = 0;
	int deadCells = 0;
 
 
	for (const auto& row : grid)
	{
		for (int cell : row)
		{
			if (cell == 1) livingCells++;
			else deadCells++;
		}
	}
 
 
	return make_pair(livingCells, deadCells);
}



int countLivingNeighbors(const vector<vector<int>>& grid, int col, int row)
{
	int livingNeighbors = 0;
 
 
	for (int xDir = -1; xDir <= 1; xDir++)
	{
		for (int yDir = -1; yDir <= 1; yDir++)
		{
			if (isInBounds(grid, col, row, xDir, yDir))
			{
				if (grid[row + yDir][col + xDir] == 1) livingNeighbors++;
			}
		}
	}
	return livingNeighbors;
}
 


bool isInBounds(const vector<vector<int>>& grid, int col, int row, int xDir, int yDir)
{
	if (xDir == 0 && yDir == 0) return false;
	if (row + yDir < 0) return false;
	if (col + xDir < 0) return false;
	if (row + yDir >= grid.size()) return false;
	if (col + xDir >= grid[row + yDir].size()) return false;
	return true;
}



int updateCell(int cellState, int livingNeighbors)
{
	const int reproductionValue = 3;
	const int minSurvivalValue = 2;
	const int maxSurvivaleValue = 3;
 
 
 
 
 
 
	if (cellState == 0 && livingNeighbors == reproductionValue) return 1;
	
	if (livingNeighbors >= minSurvivalValue && livingNeighbors <= maxSurvivaleValue) return 1;
 
 
	return 0;
}



vector<vector<int>> updateStates(const vector<vector<int>> grid)
{
	vector<vector<int>> updatedGrid;
 
 
	for (int row = 0; row < grid.size(); row++)
	{
		vector<int> updatedRow;
		for (int col = 0; col < grid[row].size(); col++)
		{
			int newState = updateCell(grid[row][col], countLivingNeighbors(grid, col, row));
			updatedRow.push_back(newState);
		}
		updatedGrid.push_back(updatedRow);
	}
 
 
	return updatedGrid;
}



void updateGrid(vector<vector<int>> &grid)
{
	vector<vector<int>> updatedGrid = updateStates(grid);
 
 
	for (int row = 0; row < grid.size(); row++)
	{
		for (int col = 0; col < grid[row].size(); col++)
		{
			grid[row][col] = updatedGrid[row][col];
		}
	}
}
