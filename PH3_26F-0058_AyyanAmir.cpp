// ============================================================================
//  Name:        Ayyan Amir | Eman Javed
//  Roll Number: 26F-0058 | 26F-0005
//  Phase:       Phase 3 (Functions and File Handling)
//  Description: Circuit Cascade console puzzle game - Menus, Name Input,
//               Level Setup, Board Display, Rotate, Swap, Hint, Cascades,
//               Win/Loss Checks, and High Scores saved in highscores.txt.
// ============================================================================
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<cstring>
#include<cstdlib>
#include<ctime>
using namespace std;
const char* RESET = "\033[0m";
const char* YELLOW = "\033[1;93m";
const char* RED = "\033[1;91m";
const char* GREEN = "\033[1;92m";
const char* MAGENTA = "\033[1;95m";
const char* WHITE = "\033[1;97m";
const char* CYAN = "\033[1;36m";
const char* BG_S = "\033[1;97;45m";
const char* BG_B = "\033[1;97;46m";
// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
// ============================================================================
// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64
// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;                 // T-junction
const int CROSS = 3;
const int SOURCE = 4;                 // fixed
const int BATTERY = 5;                 // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };
// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };
const bool BASE_OPEN[TILE_TYPES][DIRS] =
{
	{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
	{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
	{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
	{ true,  true,  true,  true },    // CROSS
	{ true,  true,  true,  true },    // SOURCE
	{ true,  true,  true,  true }     // BATTERY
};
// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };
// ---------- Rules ----------
const int MAX_STAGES = 10;         // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3;          // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;         // victory bonus for each move left
const int START_TRIES = 500;        // attempts to build a start board with no circuit
// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
// '?' = random tile, 'S' = source, 'B' = battery
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] =
{
	{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
	{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
	{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};
// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;              // 20 characters + '\0'
// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;
// ---------- Test boards (for testing only) ----------
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] =
{
	{ // V1
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2T1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0"
	},
	{ // V2
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2I1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0"
	},
	{ // V3
		"L3T3L3L3I1L3B0L1",
		"I3X3T1X3L1I2I0X3",
		"I3X3L0I1L3I1I0L3",
		"S0I1I1I0I1I1T2T3",
		"I3T1T3L0L1T2I0X1",
		"I1L0T3L2T0I1I0I0",
		"I1L2L1T0I2I3I0X1",
		"T1T1I0T3L2I0B0L1"
	},
	{ // V4
		"T0L3T0I3L2T1I3B0",
		"L2I3I2L3L2L1T2T2",
		"I3X1L3I0L1I2T2X1",
		"L3L3I2L1I3L0I3L0",
		"S0I1L1T1I0L1I2L3",
		"L1T2I0I2L2I1X1L2",
		"L3I1L3L2L0L3L1L3",
		"T1X2T3T3I1L3L1L2"
	}
};
// ============================================================================
//  FUNCTION PROTOTYPES
// ============================================================================
// Input (D1 & D4)
bool readLine(char inputLine[]);
void trimSpaces(char text[]);
void toUpperText(char text[]);
int splitTokens(const char inputLine[], char tokens[][TOKEN_SIZE]);
bool parseInt(const char text[], int& value);
bool isValidName(const char playerName[]);
bool readPlayerName(char playerName[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);
// Board and Network (D2 & D5)
bool isInside(int row, int col);
bool opensToward(int tileType, int rot, int dir);
bool isConnected(const int board[][COLS], const int tileRot[][COLS], int row, int col, int dir);
void randomTile(int& tileType, int& rot);
void copyBoard(const int board[][COLS], const int tileRot[][COLS], int copyBoardArr[][COLS], int copyRotArr[][COLS]);
int findNetwork(const int board[][COLS], const int tileRot[][COLS], bool powered[][COLS], int& poweredBats);
void startLevel(int levelIdx, int board[][COLS], int tileRot[][COLS]);
// Moves, Cascades and Hints (D4, D6 & D7)
bool checkRotate(const int board[][COLS], int row, int col, char statusMsg[]);
void doRotate(int tileRot[][COLS], int row, int col);
bool checkSwap(const int board[][COLS], const int tileRot[][COLS], int row, int col, int dir, char statusMsg[]);
void doSwap(int board[][COLS], int tileRot[][COLS], int row, int col, int dir);
int resolveCascades(int board[][COLS], int tileRot[][COLS], bool powered[][COLS], int& score, int& bestStage);
bool findHint(const int board[][COLS], const int tileRot[][COLS], const bool powered[][COLS], char statusMsg[]);
// Screens, High Scores and Game Flow (D0, D1, D3 & D7)
void displayBoard(const int board[][COLS], const int tileRot[][COLS], const bool powered[][COLS]);
void displayScreen(int levelNum, const char playerName[], int movesLeft, int maxMoves, int score, int targetScore, int hintsLeft, const int board[][COLS], const int tileRot[][COLS], const bool powered[][COLS], const char statusMsg[]);
void showHelp();
void showHowToPlay();
bool addHighScore(char topNames[][NAME_SIZE], int topScores[], int topLevels[], int& topCount, const char playerName[], int finalScore, int levelNum);
void showHighScores(const char topNames[][NAME_SIZE], const int topScores[], const int topLevels[], int topCount);
bool loadHighScores(char topNames[][NAME_SIZE], int topScores[], int topLevels[], int& topCount);
void saveHighScores(const char topNames[][NAME_SIZE], const int topScores[], const int topLevels[], int topCount);
int playLevel(int levelNum, const char playerName[], int& finalScore);
bool runMainMenu(const char playerName[], char topNames[][NAME_SIZE], int topScores[], int topLevels[], int& topCount);
// ============================================================================
//  MAIN FUNCTION (Under 40 lines, no game logic)
// ============================================================================
int main()
{
	system(" ");
	srand((unsigned)time(0));
	char topNames[MAX_SCORES][NAME_SIZE] = {};
	int topScores[MAX_SCORES] = {};
	int topLevels[MAX_SCORES] = {};
	int topCount = 0;
	char playerName[NAME_SIZE] = {};
	loadHighScores(topNames, topScores, topLevels, topCount);
	cout << "==============================================================" << endl;
	cout << YELLOW << "   C I R C U I T    C A S C A D E                       " << RESET << endl;
	cout << "   Connect the source to the batteries. Trigger cascades." << endl;
	cout << "==============================================================" << endl;
	if (!readPlayerName(playerName))
	{
		return 0;
	}
	cout << "Welcome, " << playerName << "!" << endl;
	if (runMainMenu(playerName, topNames, topScores, topLevels, topCount))
	{
		cout << "Goodbye, " << playerName << endl << endl;
		system("pause");
	}
	return 0;
}
// ============================================================================
//  INPUT FUNCTIONS (D1 & D4)
// ============================================================================
// Job: Reads one line of input from keyboard into inputLine.
// Parameters: inputLine (char array of size LINE_SIZE).
// Return: true if a line was read, false at end of input.
bool readLine(char inputLine[])
{
	if (!cin.getline(inputLine, LINE_SIZE))
	{
		return false;
	}
	int len = (int)strlen(inputLine);
	if (len > 0 && inputLine[len - 1] == '\r')
	{
		inputLine[len - 1] = '\0';
	}
	return true;
}
// Job: Removes spaces at the start and end of text.
// Parameters: text (modified in place).
// Return: none.
void trimSpaces(char text[])
{
	// Remove spaces that are at the end
	int len = (int)strlen(text);
	while (len > 0 && (text[len - 1] == ' ' || text[len - 1] == '\r'))
	{
		text[len - 1] = '\0';
		len--;
	}
	// Remove spaces that are at the starting
	int firstChar = 0;
	while (text[firstChar] == ' ')
	{
		firstChar++;
	}
	if (firstChar > 0)
	{
		int idx = 0;
		for (idx = 0; text[firstChar + idx] != '\0'; idx++)
		{
			text[idx] = text[firstChar + idx];
		}
		text[idx] = '\0';
	}
}
// Job: Converts all lowercase letters in text to uppercase.
// Parameters: text (modified in place).
// Return: none.
void toUpperText(char text[])
{
	for (int idx = 0; text[idx] != '\0'; idx++)
	{
		if (text[idx] >= 'a' && text[idx] <= 'z')
		{
			text[idx] = (char)(text[idx] - 'a' + 'A');
		}
	}
}
// Job: Splits inputLine into uppercase words (tokens).
// Parameters: inputLine (read-only), tokens (output 2D array).
// Return: number of tokens found.
int splitTokens(const char inputLine[], char tokens[][TOKEN_SIZE])
{
	int tokenCount = 0;
	int charPos = 0;
	for (int idx = 0; inputLine[idx] != '\0'; idx++)
	{
		if (inputLine[idx] != ' ' && inputLine[idx] != '\r')
		{
			if (tokenCount < MAX_TOKENS && charPos < TOKEN_SIZE - 1)
			{
				tokens[tokenCount][charPos] = inputLine[idx];
				charPos++;
			}
		}
		else if (charPos > 0)
		{
			tokens[tokenCount][charPos] = '\0';
			toUpperText(tokens[tokenCount]);
			tokenCount++;
			charPos = 0;
		}
	}
	if (charPos > 0)
	{
		tokens[tokenCount][charPos] = '\0';
		toUpperText(tokens[tokenCount]);
		tokenCount++;
	}
	return tokenCount;
}
// Job: Converts a digits-only string to an integer.
// Parameters: text (read-only), value (output int by reference).
// Return: true if valid non-negative integer, false otherwise.
bool parseInt(const char text[], int& value)
{
	if (text[0] == '\0')
	{
		return false;
	}
	int num = 0;
	for (int idx = 0; text[idx] != '\0'; idx++)
	{
		if (text[idx] < '0' || text[idx] > '9')
		{
			return false;
		}
		if (num > 100000000)
		{
			return false;
		}
		num = num * 10 + (text[idx] - '0');
	}
	value = num;
	return true;
}
// Job: Checks if playerName follows all name rules (1 to 20 chars, letters/digits/spaces, at least one letter).
// Parameters: playerName (read-only).
// Return: true if valid, false otherwise.
bool isValidName(const char playerName[])
{
	int finalLen = (int)strlen(playerName);
	if (finalLen < 1 || finalLen >= NAME_SIZE)
	{
		return false;
	}
	bool hasLetter = false;
	for (int idx = 0; playerName[idx] != '\0'; idx++)
	{
		if ((playerName[idx] >= 'A' && playerName[idx] <= 'Z') || (playerName[idx] >= 'a' && playerName[idx] <= 'z'))
		{
			hasLetter = true;
		}
		else if (!((playerName[idx] >= '0' && playerName[idx] <= '9') || playerName[idx] == ' '))
		{
			return false;
		}
	}
	return hasLetter;
}
// Job: Prompts for player name until a valid name is entered.
// Parameters: playerName (output array of size NAME_SIZE).
// Return: true if valid name read, false at end of input.
bool readPlayerName(char playerName[])
{
	char tempName[LINE_SIZE] = {};
	while (1)
	{
		cout << "Enter your name: ";
		if (!readLine(tempName))
		{
			return false;
		}
		trimSpaces(tempName);
		if (isValidName(tempName))
		{
			strcpy(playerName, tempName);
			return true;
		}
		cout << "   Invalid name. Use 1 to " << (NAME_SIZE - 1) << " letters, digits or spaces, with at least one letter." << endl;
	}
}
// Job: Reads a menu number between low and high until valid.
// Parameters: low (minimum valid), high (maximum valid).
// Return: valid menu choice, or -1 at end of input.
int readMenuChoice(int low, int high)
{
	char inputLine[LINE_SIZE] = {};
	while (1)
	{
		cout << "Choice: ";
		if (!readLine(inputLine))
		{
			return -1;
		}
		trimSpaces(inputLine);
		int choice = 0;
		if (!parseInt(inputLine, choice))
		{
			cout << "   Please type a number." << endl;
		}
		else if (choice < low || choice > high)
		{
			cout << "   Please choose a number from " << low << " to " << high << "." << endl;
		}
		else
		{
			return choice;
		}
	}
}
// Job: Converts an uppercase direction token (U/R/D/L or UP/RIGHT/DOWN/LEFT) to direction index.
// Parameters: token (read-only uppercase word).
// Return: UP, RIGHT, DOWN, LEFT, or -1 if invalid.
int parseDirection(const char token[])
{
	if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0)
	{
		return UP;
	}
	else if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0)
	{
		return RIGHT;
	}
	else if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0)
	{
		return DOWN;
	}
	else if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0)
	{
		return LEFT;
	}
	return -1;
}
// ============================================================================
//  BOARD AND NETWORK FUNCTIONS (D2 & D5)
// ============================================================================
// Job: Checks whether (row, col) is inside the 8x8 board.
// Parameters: row, col (0-based coordinates).
// Return: true if inside board, false otherwise.
bool isInside(int row, int col)
{
	return (row >= 0 && row < ROWS && col >= 0 && col < COLS);
}
// Job: Checks whether a tile with type tileType and rotation rot opens toward dir.
// Parameters: tileType, rot, dir.
// Return: true if open toward dir, false otherwise.
bool opensToward(int tileType, int rot, int dir)
{
	return BASE_OPEN[tileType][(dir - rot + DIRS) % DIRS];
}
// Job: Checks whether cell (row, col) connects to its neighbour in direction dir.
// Parameters: board (read-only), tileRot (read-only), row, col, dir.
// Return: true if neighbour is inside and both tiles open toward each other.
bool isConnected(const int board[][COLS], const int tileRot[][COLS], int row, int col, int dir)
{
	int nextRow = row + ROW_STEP[dir];
	int nextCol = col + COL_STEP[dir];
	if (!isInside(nextRow, nextCol))
	{
		return false;
	}
	int oppDir = (dir + 2) % DIRS;
	return opensToward(board[row][col], tileRot[row][col], dir) &&
		opensToward(board[nextRow][nextCol], tileRot[nextRow][nextCol], oppDir);
}
// Job: Picks a weighted random wire tile and a random rotation (0 to 3).
// Parameters: tileType, rot (outputs by reference).
// Return: none.
void randomTile(int& tileType, int& rot)
{
	int chance = rand() % 100;
	if (chance < GEN_WEIGHT[STRAIGHT])
	{
		tileType = STRAIGHT;
	}
	else if (chance < GEN_WEIGHT[STRAIGHT] + GEN_WEIGHT[CORNER])
	{
		tileType = CORNER;
	}
	else if (chance < GEN_WEIGHT[STRAIGHT] + GEN_WEIGHT[CORNER] + GEN_WEIGHT[TEE])
	{
		tileType = TEE;
	}
	else
	{
		tileType = CROSS;
	}
	rot = rand() % DIRS;
}
// Job: Copies board and tileRot into copyBoardArr and copyRotArr.
// Parameters: board, tileRot (read-only sources); copyBoardArr, copyRotArr (destinations).
// Return: none.
void copyBoard(const int board[][COLS], const int tileRot[][COLS], int copyBoardArr[][COLS], int copyRotArr[][COLS])
{
	for (int row = 0; row < ROWS; row++)
	{
		for (int col = 0; col < COLS; col++)
		{
			copyBoardArr[row][col] = board[row][col];
			copyRotArr[row][col] = tileRot[row][col];
		}
	}
}
// Job: Runs BFS from SOURCE to mark all powered cells and count powered wire tiles and batteries.
// Parameters: board, tileRot (read-only); powered (output); poweredBats (output by reference).
// Return: count of powered wire tiles (excluding SOURCE and BATTERY).
int findNetwork(const int board[][COLS], const int tileRot[][COLS], bool powered[][COLS], int& poweredBats)
{
	int srcRow = 0, srcCol = 0;
	for (int row = 0; row < ROWS; row++)
	{
		for (int col = 0; col < COLS; col++)
		{
			powered[row][col] = false;
			if (board[row][col] == SOURCE)
			{
				srcRow = row;
				srcCol = col;
			}
		}
	}
	int queueRow[CELLS] = {};
	int queueCol[CELLS] = {};
	int head = 0, tail = 1;
	powered[srcRow][srcCol] = true;
	queueRow[0] = srcRow;
	queueCol[0] = srcCol;
	while (head < tail)
	{
		int curRow = queueRow[head];
		int curCol = queueCol[head];
		head++;
		for (int dir = 0; dir < DIRS; dir++)
		{
			int nextRow = curRow + ROW_STEP[dir];
			int nextCol = curCol + COL_STEP[dir];
			if (isInside(nextRow, nextCol) && !powered[nextRow][nextCol])
			{
				if (isConnected(board, tileRot, curRow, curCol, dir))
				{
					powered[nextRow][nextCol] = true;
					queueRow[tail] = nextRow;
					queueCol[tail] = nextCol;
					tail++;
				}
			}
		}
	}
	int poweredTiles = 0;
	poweredBats = 0;
	for (int row = 0; row < ROWS; row++)
	{
		for (int col = 0; col < COLS; col++)
		{
			if (powered[row][col])
			{
				if (board[row][col] == BATTERY)
				{
					poweredBats++;
				}
				else if (board[row][col] != SOURCE)
				{
					poweredTiles++;
				}
			}
		}
	}
	return poweredTiles;
}
// Job: Initializes the start board from DEV_TEST or randomly from LEVEL_LAYOUT with no starting circuit.
// Parameters: levelIdx (0-based level index); board, tileRot (outputs).
// Return: none.
void startLevel(int levelIdx, int board[][COLS], int tileRot[][COLS])
{
	if (DEV_TEST >= 1 && DEV_TEST <= 4)
	{
		int testIdx = (DEV_TEST >= 1 && DEV_TEST <= 4) ? (DEV_TEST - 1) : 0;
		for (int row = 0; row < ROWS; row++)
		{
			for (int col = 0; col < COLS; col++)
			{
				char code = TEST_BOARD[testIdx][row][2 * col];
				int parsedRot = TEST_BOARD[testIdx][row][2 * col + 1] - '0';
				for (int type = 0; type < TILE_TYPES; type++)
				{
					if (TILE_CODE[type] == code)
					{
						board[row][col] = type;
						break;
					}
				}
				tileRot[row][col] = parsedRot;
			}
		}
		return;
	}
	bool powered[ROWS][COLS] = {};
	for (int attempt = 0; attempt < START_TRIES; attempt++)
	{
		for (int row = 0; row < ROWS; row++)
		{
			for (int col = 0; col < COLS; col++)
			{
				char cell = LEVEL_LAYOUT[levelIdx][row][col];
				if (cell == TILE_CODE[SOURCE])
				{
					board[row][col] = SOURCE;
					tileRot[row][col] = 0;
				}
				else if (cell == TILE_CODE[BATTERY])
				{
					board[row][col] = BATTERY;
					tileRot[row][col] = 0;
				}
				else
				{
					randomTile(board[row][col], tileRot[row][col]);
				}
			}
		}
		int startBatteries = 0;
		findNetwork(board, tileRot, powered, startBatteries);
		if (startBatteries == 0)
		{
			break;
		}
	}
}
// ============================================================================
//  MOVES, CASCADES AND HINTS (D4, D6 & D7)
// ============================================================================
// Job: Checks rotate rules for cell (row, col). Sets statusMsg on failure.
// Parameters: board (read-only), row, col, statusMsg (output).
// Return: true if rotate is legal, false otherwise.
bool checkRotate(const int board[][COLS], int row, int col, char statusMsg[])
{
	if (!isInside(row, col))
	{
		strcpy(statusMsg, "Row and column must be 1 to 8.");
		return false;
	}
	else if (board[row][col] == SOURCE || board[row][col] == BATTERY)
	{
		strcpy(statusMsg, "That tile is fixed and cannot be rotated.");
		return false;
	}
	else if (board[row][col] == CROSS)
	{
		strcpy(statusMsg, "A cross looks the same in every direction. Rotating it changes nothing.");
		return false;
	}
	return true;
}
// Job: Rotates tile at (row, col) one quarter turn clockwise.
// Parameters: tileRot (modified), row, col.
// Return: none.
void doRotate(int tileRot[][COLS], int row, int col)
{
	tileRot[row][col] = (tileRot[row][col] + 1) % DIRS;
}
// Job: Checks swap rules for cell (row, col) with its neighbour in dir. Sets statusMsg on failure.
// Parameters: board, tileRot (read-only), row, col, dir, statusMsg (output).
// Return: true if swap is legal, false otherwise.
bool checkSwap(const int board[][COLS], const int tileRot[][COLS], int row, int col, int dir, char statusMsg[])
{
	int nbrRow = row + ROW_STEP[dir];
	int nbrCol = col + COL_STEP[dir];
	if (!isInside(row, col) || !isInside(nbrRow, nbrCol))
	{
		strcpy(statusMsg, "Both tiles must be on the board.");
		return false;
	}
	else if (board[row][col] == SOURCE || board[row][col] == BATTERY ||
		board[nbrRow][nbrCol] == SOURCE || board[nbrRow][nbrCol] == BATTERY)
	{
		strcpy(statusMsg, "Fixed tiles (S and B) cannot be swapped.");
		return false;
	}
	bool sameShape = true;
	for (int d = 0; d < DIRS; d++)
	{
		if (opensToward(board[row][col], tileRot[row][col], d) !=
			opensToward(board[nbrRow][nbrCol], tileRot[nbrRow][nbrCol], d))
		{
			sameShape = false;
			break;
		}
	}
	if (sameShape)
	{
		strcpy(statusMsg, "The two tiles are identical. Swapping them changes nothing.");
		return false;
	}
	return true;
}
// Job: Exchanges tile type and rotation between (row, col) and its neighbour in dir.
// Parameters: board, tileRot (modified), row, col, dir.
// Return: none.
void doSwap(int board[][COLS], int tileRot[][COLS], int row, int col, int dir)
{
	int nbrRow = row + ROW_STEP[dir];
	int nbrCol = col + COL_STEP[dir];
	int tempTile = board[row][col];
	board[row][col] = board[nbrRow][nbrCol];
	board[nbrRow][nbrCol] = tempTile;
	int tempRot = tileRot[row][col];
	tileRot[row][col] = tileRot[nbrRow][nbrCol];
	tileRot[nbrRow][nbrCol] = tempRot;
}
// Job: Runs the circuit and cascade stage loop after an accepted move, updating score and board.
// Parameters: board, tileRot, powered (modified); score, bestStage (by reference).
// Return: total number of stages triggered.
int resolveCascades(int board[][COLS], int tileRot[][COLS], bool powered[][COLS], int& score, int& bestStage)
{
	int stage = 0;
	while (stage < MAX_STAGES)
	{
		int poweredBats = 0;
		int poweredTiles = findNetwork(board, tileRot, powered, poweredBats);
		if (poweredBats == 0)
		{
			break;
		}
		stage++;
		int mult = (stage < MAX_MULTIPLIER ? stage : MAX_MULTIPLIER);
		int stagePts = poweredTiles * POINTS_PER_TILE * mult + poweredBats * POINTS_BATTERY;
		score += stagePts;
		if (stagePts > bestStage)
		{
			bestStage = stagePts;
		}
		if (stage == 1)
		{
			cout << GREEN << "CIRCUIT! Stage " << stage << ": ";
		}
		else
		{
			cout << MAGENTA << "CASCADE! Stage " << stage << ": ";
		}
		cout << poweredTiles << " tiles x " << POINTS_PER_TILE << " x" << mult
			<< " + " << poweredBats << " battery x " << POINTS_BATTERY
			<< " = " << stagePts << " points" << RESET << endl;
		// Replace powered wire tiles with new random tiles
		for (int row = 0; row < ROWS; row++)
		{
			for (int col = 0; col < COLS; col++)
			{
				if (powered[row][col] && board[row][col] != SOURCE && board[row][col] != BATTERY)
				{
					randomTile(board[row][col], tileRot[row][col]);
				}
			}
		}
	}
	if (stage == MAX_STAGES)
	{
		int dummyBats = 0;
		findNetwork(board, tileRot, powered, dummyBats);
	}
	return stage;
}
// Job: Tries all legal single moves on board copies to find the best hint and writes it into statusMsg.
// Parameters: board, tileRot, powered (read-only); statusMsg (output).
// Return: true if a helpful move was found, false otherwise.
bool findHint(const int board[][COLS], const int tileRot[][COLS], const bool powered[][COLS], char statusMsg[])
{
	int curPoweredCount = 0;
	for (int row = 0; row < ROWS; row++)
	{
		for (int col = 0; col < COLS; col++)
		{
			if (powered[row][col] && board[row][col] != SOURCE && board[row][col] != BATTERY)
			{
				curPoweredCount++;
			}
		}
	}
	int bestCount = curPoweredCount;
	int hintRow = -1, hintCol = -1;
	char hintCmd = 'R';
	char hintDir = 'R';
	bool foundCircuit = false;
	int copyBoardArr[ROWS][COLS] = {};
	int copyRotArr[ROWS][COLS] = {};
	bool testPowered[ROWS][COLS] = {};
	char dummyMsg[LINE_SIZE] = {};
	for (int row = 0; row < ROWS && !foundCircuit; row++)
	{
		for (int col = 0; col < COLS && !foundCircuit; col++)
		{
			// Try 0 = Rotate, 1 = Swap Right, 2 = Swap Down
			for (int action = 0; action < 3 && !foundCircuit; action++)
			{
				if (action == 0)
				{
					if (!checkRotate(board, row, col, dummyMsg))
					{
						continue;
					}
					copyBoard(board, tileRot, copyBoardArr, copyRotArr);
					doRotate(copyRotArr, row, col);
				}
				else
				{
					int dir = (action == 1 ? RIGHT : DOWN);
					if (!checkSwap(board, tileRot, row, col, dir, dummyMsg))
					{
						continue;
					}
					copyBoard(board, tileRot, copyBoardArr, copyRotArr);
					doSwap(copyBoardArr, copyRotArr, row, col, dir);
				}
				int testBats = 0;
				int testTiles = findNetwork(copyBoardArr, copyRotArr, testPowered, testBats);
				if (testBats > 0)
				{
					foundCircuit = true;
					hintRow = row;
					hintCol = col;
					hintCmd = (action == 0 ? 'R' : 'S');
					hintDir = (action == 1 ? 'R' : 'D');
				}
				else if (testTiles > bestCount)
				{
					bestCount = testTiles;
					hintRow = row;
					hintCol = col;
					hintCmd = (action == 0 ? 'R' : 'S');
					hintDir = (action == 1 ? 'R' : 'D');
				}
			}
		}
	}
	if (hintRow == -1)
	{
		strcpy(statusMsg, "Hint: no single move helps. Try to build a path toward a battery.");
		return false;
	}
	else if (foundCircuit)
	{
		if (hintCmd == 'R')
		{
			strcpy(statusMsg, "Hint: R X Y completes a circuit.");
		}
		else
		{
			strcpy(statusMsg, "Hint: S X Y D completes a circuit.");
		}
		statusMsg[8] = (char)('0' + (hintRow + 1));
		statusMsg[10] = (char)('0' + (hintCol + 1));
		if (hintCmd == 'S')
		{
			statusMsg[12] = hintDir;
		}
		return true;
	}
	else
	{
		if (hintCmd == 'R')
		{
			strcpy(statusMsg, "Hint: R X Y grows the powered network to ");
		}
		else
		{
			strcpy(statusMsg, "Hint: S X Y D grows the powered network to ");
		}
		statusMsg[8] = (char)('0' + (hintRow + 1));
		statusMsg[10] = (char)('0' + (hintCol + 1));
		if (hintCmd == 'S')
		{
			statusMsg[12] = hintDir;
		}
		char countText[5] = {};
		int pos = 0;
		if (bestCount >= 10)
		{
			countText[pos] = (char)('0' + (bestCount / 10));
			pos++;
		}
		countText[pos] = (char)('0' + (bestCount % 10));
		countText[pos + 1] = '\0';
		strcat(statusMsg, countText);
		strcat(statusMsg, " tiles.");
		return true;
	}
}
// ============================================================================
//  SCREENS, HIGH SCORES AND GAME FLOW (D0, D1, D3 & D7)
// ============================================================================
// Job: Draws the 8x8 board with coordinates, wire arms, centre symbols and colours.
// Parameters: board, tileRot, powered (all read-only).
// Return: none.
void displayBoard(const int board[][COLS], const int tileRot[][COLS], const bool powered[][COLS])
{
	cout << CYAN << "     1    2    3    4    5    6    7    8" << RESET << endl << endl;
	for (int row = 0; row < ROWS; row++)
	{
		for (int subRow = 0; subRow < 3; subRow++)
		{
			if (subRow == 1)
			{
				cout << CYAN << (row + 1) << RESET << "  ";
			}
			else
			{
				cout << "   ";
			}
			for (int col = 0; col < COLS; col++)
			{
				int tileType = board[row][col];
				if (subRow == 0)
				{
					if (opensToward(tileType, tileRot[row][col], UP))
					{
						bool isLinked = isConnected(board, tileRot, row, col, UP);
						if (powered[row][col] && isLinked)
						{
							cout << YELLOW << "  |  " << RESET;
						}
						else if (powered[row][col] && !isLinked)
						{
							cout << RED << "  |  " << RESET;
						}
						else
						{
							cout << WHITE << "  |  " << RESET;
						}
					}
					else
					{
						cout << "     ";
					}
				}
				else if (subRow == 1)
				{
					if (opensToward(tileType, tileRot[row][col], LEFT))
					{
						bool isLinked = isConnected(board, tileRot, row, col, LEFT);
						if (powered[row][col] && isLinked)
						{
							cout << YELLOW << "--" << RESET;
						}
						else if (powered[row][col] && !isLinked)
						{
							cout << RED << "--" << RESET;
						}
						else
						{
							cout << WHITE << "--" << RESET;
						}
					}
					else
					{
						cout << "  ";
					}
					if (tileType == SOURCE)
					{
						cout << BG_S << TILE_CODE[SOURCE] << RESET;
					}
					else if (tileType == BATTERY)
					{
						cout << BG_B << TILE_CODE[BATTERY] << RESET;
					}
					else if (powered[row][col])
					{
						cout << YELLOW << '*' << RESET;
					}
					else if (tileType == STRAIGHT)
					{
						cout << WHITE << (tileRot[row][col] % 2 == 0 ? '|' : '-') << RESET;
					}
					else
					{
						cout << WHITE << '+' << RESET;
					}
					if (opensToward(tileType, tileRot[row][col], RIGHT))
					{
						bool isLinked = isConnected(board, tileRot, row, col, RIGHT);
						if (powered[row][col] && isLinked)
						{
							cout << YELLOW << "--" << RESET;
						}
						else if (powered[row][col] && !isLinked)
						{
							cout << RED << "--" << RESET;
						}
						else
						{
							cout << WHITE << "--" << RESET;
						}
					}
					else
					{
						cout << "  ";
					}
				}
				else
				{
					if (opensToward(tileType, tileRot[row][col], DOWN))
					{
						bool isLinked = isConnected(board, tileRot, row, col, DOWN);
						if (powered[row][col] && isLinked)
						{
							cout << YELLOW << "  |  " << RESET;
						}
						else if (powered[row][col] && !isLinked)
						{
							cout << RED << "  |  " << RESET;
						}
						else
						{
							cout << WHITE << "  |  " << RESET;
						}
					}
					else
					{
						cout << "     ";
					}
				}
			}
			if (subRow == 1)
			{
				cout << "  " << CYAN << (row + 1) << RESET;
			}
			cout << endl;
		}
	}
	cout << endl << CYAN << "     1    2    3    4    5    6    7    8" << RESET << endl;
}
// Job: Displays the level header, board, status message and command prompt.
// Parameters: level info, playerName, counters, board arrays, statusMsg (all read-only).
// Return: none.
void displayScreen(int levelNum, const char playerName[], int movesLeft, int maxMoves, int score, int targetScore, int hintsLeft, const int board[][COLS], const int tileRot[][COLS], const bool powered[][COLS], const char statusMsg[])
{
	int levelIdx = levelNum - 1;
	cout << "==============================================================" << endl;
	cout << "LEVEL " << levelNum << ": " << LEVEL_NAME[levelIdx] << "        Player: " << playerName << endl;
	cout << "Moves Left: " << movesLeft << "/" << maxMoves << "   "
		<< "Score: " << YELLOW << score << "/" << targetScore << "   " << RESET
		<< "Hints: " << hintsLeft << endl;
	cout << "==============================================================" << endl;
	displayBoard(board, tileRot, powered);
	cout << endl << statusMsg << endl << endl;
	cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit" << endl;
	cout << "> ";
}
// Job: Prints the command reference list.
// Parameters: none.
// Return: none.
void showHelp()
{
	cout << endl << "COMMANDS (capital or small letters both work)" << endl;
	cout << "   R row col          Rotate a tile a quarter turn clockwise.   Example: R 4 2" << endl;
	cout << "   S row col dir      Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R" << endl;
	cout << "   H                  Hint: suggests a good move (limited, does not use a move)" << endl;
	cout << "   HELP               Show this list" << endl;
	cout << "   Q                  Quit the level (asks to confirm)" << endl << endl;
}
// Job: Prints the How to Play instructions, commands and symbols guide.
// Parameters: none.
// Return: none.
void showHowToPlay()
{
	cout << "HOW TO PLAY" << endl;
	cout << "      The board is an " << ROWS << " x " << COLS << " grid of wire tiles. Energy leaves the source S and" << endl;
	cout << "      flows along wires. Two tiles connect only when both have an arm on the shared side." << endl;
	cout << "      Rotate or swap tiles to build a path from S to a battery B." << endl << endl;
	cout << "      When a battery is powered you complete a CIRCUIT:" << endl;
	cout << "        - every powered wire tile is removed and replaced by a new random tile;" << endl;
	cout << "        - points = tiles x " << POINTS_PER_TILE << " x stage multiplier + " << POINTS_BATTERY << " for each powered battery;" << endl;
	cout << "        - if the new tiles form another circuit, it is a CASCADE: the next stage" << endl;
	cout << "          scores again with a bigger multiplier (x2, then x" << MAX_MULTIPLIER << " at most), up to " << MAX_STAGES << " stages." << endl << endl;
	cout << "      Each rotate or swap uses one move. Hints and help are free." << endl;
	cout << "      Reach the target score before your moves run out to win the level." << endl;
	cout << "      Moves you have left give a bonus of " << BONUS_PER_MOVE << " points each." << endl;
	showHelp();
	cout << "SYMBOLS" << endl;
	cout << "    S = source (energy starts here)     B = battery (connect it to score)" << endl;
	cout << "    | and - = straight wire   + = corner, T-junction or cross   * = powered wire" << endl;
	cout << "    Yellow = powered. White = connected, no power. Red arm = powered but leads nowhere." << endl;
	cout << "    Two tiles connect only when BOTH have an arm on the side they share." << endl;
}
// Job: Inserts a score into the sorted high-score table (highest first, equal goes after).
// Parameters: topNames, topScores, topLevels, topCount (modified); playerName, finalScore, levelNum.
// Return: true if the score entered the top MAX_SCORES table, false otherwise.
bool addHighScore(char topNames[][NAME_SIZE], int topScores[], int topLevels[], int& topCount, const char playerName[], int finalScore, int levelNum)
{
	int insertPos = -1;
	for (int idx = 0; idx < topCount; idx++)
	{
		if (finalScore > topScores[idx])
		{
			insertPos = idx;
			break;
		}
	}
	if (insertPos == -1 && topCount < MAX_SCORES)
	{
		insertPos = topCount;
	}
	if (insertPos == -1)
	{
		return false;
	}
	int lastIdx = (topCount < MAX_SCORES ? topCount : MAX_SCORES - 1);
	for (int idx = lastIdx; idx > insertPos; idx--)
	{
		strcpy(topNames[idx], topNames[idx - 1]);
		topScores[idx] = topScores[idx - 1];
		topLevels[idx] = topLevels[idx - 1];
	}
	strcpy(topNames[insertPos], playerName);
	topScores[insertPos] = finalScore;
	topLevels[insertPos] = levelNum;
	if (topCount < MAX_SCORES)
	{
		topCount++;
	}
	return true;
}
// Job: Displays the high-score table.
// Parameters: topNames, topScores, topLevels (read-only); topCount.
// Return: none.
void showHighScores(const char topNames[][NAME_SIZE], const int topScores[], const int topLevels[], int topCount)
{
	cout << "========================================" << endl;
	cout << "              HIGH SCORES               " << endl;
	cout << "========================================" << endl;
	if (topCount == 0)
	{
		cout << "No levels completed yet." << endl << endl;
	}
	else
	{
		for (int idx = 0; idx < topCount; idx++)
		{
			cout << (idx + 1) << ". " << topNames[idx] << " - " << topScores[idx]
				<< " (Level " << topLevels[idx] << ")" << endl;
		}
		cout << endl;
	}
}
// Job: Loads high scores from highscores.txt using all-or-nothing validation.
// Parameters: topNames, topScores, topLevels, topCount (outputs).
// Return: true if missing or valid, false if damaged.
bool loadHighScores(char topNames[][NAME_SIZE], int topScores[], int topLevels[], int& topCount)
{
	topCount = 0;
	ifstream in("highscores.txt");
	if (!in)
	{
		return true;
	}
	char line[LINE_SIZE] = {};
	int fileCount = 0;
	bool fileOk = true;
	if (!in.getline(line, LINE_SIZE))
	{
		fileOk = false;
	}
	else
	{
		trimSpaces(line);
		if (!parseInt(line, fileCount) || fileCount < 0 || fileCount > MAX_SCORES)
		{
			fileOk = false;
		}
	}
	char tempNames[MAX_SCORES][NAME_SIZE] = {};
	int tempScores[MAX_SCORES] = {};
	int tempLevels[MAX_SCORES] = {};
	for (int idx = 0; idx < fileCount && fileOk; idx++)
	{
		char nameLine[LINE_SIZE] = {};
		if (!in.getline(nameLine, LINE_SIZE))
		{
			fileOk = false;
			break;
		}
		trimSpaces(nameLine);
		if (!isValidName(nameLine))
		{
			fileOk = false;
			break;
		}
		char scoreLine[LINE_SIZE] = {};
		if (!in.getline(scoreLine, LINE_SIZE))
		{
			fileOk = false;
			break;
		}
		char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
		int tokCount = splitTokens(scoreLine, tokens);
		int parsedScore = 0, parsedLevel = 0;
		if (tokCount != 2 || !parseInt(tokens[0], parsedScore) || !parseInt(tokens[1], parsedLevel))
		{
			fileOk = false;
			break;
		}
		if (parsedScore < 0 || parsedLevel < 1 || parsedLevel > LEVELS)
		{
			fileOk = false;
			break;
		}
		strcpy(tempNames[idx], nameLine);
		tempScores[idx] = parsedScore;
		tempLevels[idx] = parsedLevel;
	}
	in.close();
	if (!fileOk)
	{
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table." << endl;
		topCount = 0;
		return false;
	}
	for (int idx = 0; idx < fileCount; idx++)
	{
		addHighScore(topNames, topScores, topLevels, topCount, tempNames[idx], tempScores[idx], tempLevels[idx]);
	}
	return true;
}
// Job: Saves the high-score table to highscores.txt.
// Parameters: topNames, topScores, topLevels (read-only); topCount.
// Return: none.
void saveHighScores(const char topNames[][NAME_SIZE], const int topScores[], const int topLevels[], int topCount)
{
	ofstream out("highscores.txt");
	if (!out)
	{
		return;
	}
	out << topCount << "\n";
	for (int idx = 0; idx < topCount; idx++)
	{
		out << topNames[idx] << "\n" << topScores[idx] << " " << topLevels[idx] << "\n";
	}
	out.close();
}
// Job: Plays one complete level from start to win, loss, or quit.
// Parameters: levelNum (1 to LEVELS), playerName (read-only), finalScore (output on win).
// Return: 1 on win, 0 on loss, -1 on quit, -2 at end of input.
int playLevel(int levelNum, const char playerName[], int& finalScore)
{
	int levelIdx = levelNum - 1;
	int movesLeft = LEVEL_MOVES[levelIdx];
	int maxMoves = LEVEL_MOVES[levelIdx];
	int targetScore = LEVEL_TARGET[levelIdx];
	int score = 0;
	int hintsLeft = LEVEL_HINTS[levelIdx];
	int bestStage = 0;
	int totalCascades = 0;
	finalScore = 0;
	int board[ROWS][COLS] = {};
	int tileRot[ROWS][COLS] = {};
	bool powered[ROWS][COLS] = {};
	startLevel(levelIdx, board, tileRot);
	char statusMsg[LINE_SIZE] = "OK. Build a path from S to a battery B.";
	char inputLine[LINE_SIZE] = {};
	while (1)
	{
		int poweredBats = 0;
		findNetwork(board, tileRot, powered, poweredBats);
		displayScreen(levelNum, playerName, movesLeft, maxMoves, score, targetScore, hintsLeft, board, tileRot, powered, statusMsg);
		if (!readLine(inputLine))
		{
			return -2;
		}
		char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
		int tokenCount = splitTokens(inputLine, tokens);
		if (tokenCount == 0)
		{
			strcpy(statusMsg, "Type a command. HELP shows the list.");
			continue;
		}
		bool isQuit = (tokenCount == 1) && (strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0);
		bool isHelp = (tokenCount == 1) && (strcmp(tokens[0], "HELP") == 0);
		bool isHint = (tokenCount == 1) && (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0);
		bool isRotate = (strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0);
		bool isSwap = (strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0);
		if (isQuit)
		{
			cout << "Quit this level? Your score will not be saved. (Y/N): ";
			if (!readLine(inputLine))
			{
				return -2;
			}
			char confirmTokens[MAX_TOKENS][TOKEN_SIZE] = {};
			int cCount = splitTokens(inputLine, confirmTokens);
			if (cCount >= 1 && (strcmp(confirmTokens[0], "Y") == 0 || strcmp(confirmTokens[0], "YES") == 0))
			{
				return -1;
			}
			else
			{
				strcpy(statusMsg, "OK. Back to the game.");
				continue;
			}
		}
		else if (isHelp)
		{
			showHelp();
			strcpy(statusMsg, "OK. Showing help.");
			continue;
		}
		else if (isHint)
		{
			if (hintsLeft == 0)
			{
				strcpy(statusMsg, "No hints left in this level.");
			}
			else
			{
				hintsLeft--;
				findHint(board, tileRot, powered, statusMsg);
			}
			continue;
		}
		else if (isRotate)
		{
			int targetRow = 0, targetCol = 0;
			if (tokenCount != 3 || !parseInt(tokens[1], targetRow) || !parseInt(tokens[2], targetCol))
			{
				strcpy(statusMsg, "Usage: R row col");
				continue;
			}
			if (!checkRotate(board, targetRow - 1, targetCol - 1, statusMsg))
			{
				continue;
			}
			doRotate(tileRot, targetRow - 1, targetCol - 1);
			movesLeft--;
			strcpy(statusMsg, "OK. Rotated the tile.");
		}
		else if (isSwap)
		{
			int targetRow = 0, targetCol = 0;
			int dir = (tokenCount == 4 ? parseDirection(tokens[3]) : -1);
			if (tokenCount != 4 || !parseInt(tokens[1], targetRow) || !parseInt(tokens[2], targetCol) || dir == -1)
			{
				strcpy(statusMsg, "Usage: S row col U/D/L/R");
				continue;
			}
			if (!checkSwap(board, tileRot, targetRow - 1, targetCol - 1, dir, statusMsg))
			{
				continue;
			}
			doSwap(board, tileRot, targetRow - 1, targetCol - 1, dir);
			movesLeft--;
			strcpy(statusMsg, "OK. Swapped the tiles.");
		}
		else
		{
			strcpy(statusMsg, "Unknown command. Type HELP for the list.");
			continue;
		}
		// Circuits, Cascades & Scoring
		int stage = resolveCascades(board, tileRot, powered, score, bestStage);
		if (stage >= 2)
		{
			totalCascades++;
		}
		if (stage == 0)
		{
			strcat(statusMsg, " No circuit yet.");
		}
		// Win check
		if (score >= targetScore)
		{
			cout << endl;
			displayBoard(board, tileRot, powered);
			int moveBonus = movesLeft * BONUS_PER_MOVE;
			finalScore = score + moveBonus;
			cout << endl << "*** LEVEL COMPLETE! ***" << endl;
			cout << "Score " << score << " + bonus " << moveBonus << " (" << movesLeft << " moves left x " << BONUS_PER_MOVE << ") = " << finalScore << endl;
			cout << "Moves used: " << (maxMoves - movesLeft) << "   Best stage: " << bestStage << " points   Cascades: " << totalCascades << endl;
			return 1;
		}
		// Loss check
		if (movesLeft == 0)
		{
			cout << endl << "*** OUT OF MOVES ***" << endl;
			cout << "Final score: " << score << " / " << targetScore << endl;
			return 0;
		}
	}
}
// Job: Runs the main menu loop until Exit (0) or end of input.
// Parameters: playerName (read-only); topNames, topScores, topLevels, topCount (modified).
// Return: true if user exited via menu choice 0, false at end of input.
bool runMainMenu(const char playerName[], char topNames[][NAME_SIZE], int topScores[], int topLevels[], int& topCount)
{
	while (1)
	{
		cout << endl << "MAIN MENU" << endl;
		cout << "    1  Play a level" << endl;
		cout << "    2  How to play" << endl;
		cout << "    3  High scores" << endl;
		cout << "    0  Exit" << endl;
		int menuChoice = readMenuChoice(0, 3);
		if (menuChoice == -1)
		{
			return false;
		}
		cout << endl;
		switch (menuChoice)
		{
		case 1:
		{
			cout << "CHOOSE A LEVEL" << endl;
			for (int lvl = 0; lvl < LEVELS; lvl++)
			{
				cout << "    " << (lvl + 1) << "  " << LEVEL_NAME[lvl]
					<< "   moves " << LEVEL_MOVES[lvl]
					<< "   target " << LEVEL_TARGET[lvl]
					<< "   hints " << LEVEL_HINTS[lvl] << endl;
			}
			cout << "    0  Back" << endl;
			int levelNum = readMenuChoice(0, LEVELS);
			if (levelNum == -1)
			{
				return false;
			}
			if (levelNum >= 1 && levelNum <= LEVELS)
			{
				int finalScore = 0;
				int result = playLevel(levelNum, playerName, finalScore);
				if (result == -2)
				{
					return false;
				}
				if (result == 1)
				{
					if (addHighScore(topNames, topScores, topLevels, topCount, playerName, finalScore, levelNum))
					{
						saveHighScores(topNames, topScores, topLevels, topCount);
						cout << "Your score is in the high-score table!" << endl;
					}
				}
			}
			break;
		}
		case 2:
		{
			showHowToPlay();
			break;
		}
		case 3:
		{
			showHighScores(topNames, topScores, topLevels, topCount);
			break;
		}
		case 0:
		{
			return true;
		}
		}
	}
}