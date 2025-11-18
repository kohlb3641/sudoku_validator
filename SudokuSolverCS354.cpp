#include <vector>
#include <unordered_set>
#include <iostream>

using namespace std;

bool sudokuValidation(char board[][9])
{
	int i,j = 0;
	unordered_set<int> rowNums;
	unordered_set<int> colNums;
	// need to verify each row/column has no duplicates

	// verify rows and cols
	for (i = 0; i < 9; i++)
	{
		// iterate through each cell in the row
		for (j = 0; j < 9; j++)
		{
			// test cells for current num
			if (board[i][j] != '.')
			{
				// return false if duplicate found
				if (rowNums.contains(board[i][j]))
				{
					return false;
				}
				rowNums.insert(board[i][j]);

			}
			// iterate through col
			if (board[j][i] != '.')
			{
				// false if duplicate
				if (colNums.contains(board[j][i]))
				{
					return false;
				}
				colNums.insert(board[j][i]);
			}			
		}
		// clear sets for next row
		rowNums.clear();
		colNums.clear();
	}


	unordered_set<int> subgrid;
	// need to verify each 3x3 subgrid has no duplicates
	// iterate through 3x3 subgrid
	for (i = 0; i < 3; i++)
	{
		// iterate through row subgrids
		for (j = 0; j < 3; j++)
		{
			// iterate through each cell in the subgrid
			for (int k = 0; k < 3; k++)
			{
				// iterate through each row of current subgrid
				for (int l = 0; l < 3; l++)
				{
					// iterate through each column of the current row of the current subgrid.
					if (board[i*3 + k][j*3 + l] != '.')
					{
						// false if duplicate
						if (subgrid.contains(board[i*3 + k][j*3 + l]))
						{
							return false;
						}
						subgrid.insert(board[i*3 + k][j*3 + l]);
					}
				}
			}
			subgrid.clear();
		}
	}


	// if made it past everything, return true as board is valid.
	return true;
}

int main()
{
	char boardValid[9][9] = {
		{'5', '3', '.', '.', '7', '.', '.', '.', '.'},
		{'6', '.', '.', '1', '9', '5', '.', '.', '.'},
		{'.', '9', '8', '.', '.', '.', '.', '6', '.'},
		{'8', '.', '.', '.', '6', '.', '.', '.', '3'},
		{'4', '.', '.', '8', '.', '3', '.', '.', '1'},
		{'7', '.', '.', '.', '2', '.', '.', '.', '6'},
		{'.', '6', '.', '.', '.', '.', '2', '8', '.'},
		{'.', '.', '.', '4', '1', '9', '.', '.', '5'},
		{'.', '.', '.', '.', '8', '.', '.', '7', '9'}
	};
	char boardInvalid[9][9] = {
		{'8', '3', '.', '.', '7', '.', '.', '.', '.'},
		{'6', '.', '.', '1', '9', '5', '.', '.', '.'},
		{'.', '9', '8', '.', '.', '.', '.', '6', '.'},
		{'8', '.', '.', '.', '6', '.', '.', '.', '3'},
		{'4', '.', '.', '8', '.', '3', '.', '.', '1'},
		{'7', '.', '.', '.', '2', '.', '.', '.', '6'},
		{'.', '6', '.', '.', '.', '.', '2', '8', '.'},
		{'.', '.', '.', '4', '1', '9', '.', '.', '5'},
		{'.', '.', '.', '.', '8', '.', '.', '7', '9'}
	};

	bool valid = sudokuValidation(boardValid); // valid board

	//bool valid = sudokuValidation(boardInvalid); // invalid board

	if (valid)
	{
		std::cout << "Board is valid!" << std::endl;
	}
	else {
		std::cout << "Board is invalid!" << std::endl;
	}

	return 0;
}
