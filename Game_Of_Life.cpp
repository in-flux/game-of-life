#include <iostream>
#include <fstream>
#include <vector>																		
#include <string>
#include <sstream>
#include <utility>
#include <thread>
#include <chrono>
 
 
using namespace std;
 
 
 
 
 
 
 
 
vector<int> parseLine(const string& line);
vector<vector<int>> getFileBoard(const string& fileName);
void displayGrid(const vector<vector<int>>& grid);
pair<int, int> getLifeCount(const vector<vector<int>>& grid);
void displayLifeCount(pair<int, int> cellLife);
int countLivingNeighbors(const vector<vector<int>>& grid, int col, int row);
bool isInBounds(const vector<vector<int>>& grid, int col, int row, int xDir, int yDir);
int updateCell(int cellState, int livingNeighbors);
vector<vector<int>> updateStates(const vector<vector<int>> grid);
void updateGrid(vector<vector<int>>& grid);
 
 
 
 
 
 
 
 
int main()
{
	string fileName = "board.csv";
	vector<vector<int>> grid;
 
 
	grid = getFileBoard(fileName);
 
 
	cout<< "\033[2J\033[H";
	displayGrid(grid);
 
 
	while (getLifeCount(grid).first > 0)
	{
		const int interationWaitTime_MS = 500;
		updateGrid(grid);
 
 
		cout << "\033[H";
		displayGrid(grid);
		displayLifeCount(getLifeCount(grid));
 
 
		this_thread::sleep_for(chrono::milliseconds(interationWaitTime_MS));
	}
 
 
 
 
 
 
 
 
 
 
 
 
 
 
	return 0;
}
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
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
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 