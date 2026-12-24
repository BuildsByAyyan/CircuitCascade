// ============================================================================
//  Name:        Ayyan Amir | Eman Javed
//  Roll Number: 26F-0058 | 26F-0005
//  Phase:       Phase 2 (All logic inside main, no functions, no files)
//  Description: Circuit Cascade console puzzle game - Menus, Name Input,
//               Level Setup, Board Display, Rotate, Swap, Hint, Cascades,
//               Win/Loss Checks, and High Scores.
// ============================================================================
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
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
int main()
{
	system(" ");
	srand((unsigned)time(0));
	char topNames[MAX_SCORES][NAME_SIZE] = {};
	int topScores[MAX_SCORES] = {};
	int topLevels[MAX_SCORES] = {};
	int topCount = 0;
	char inputLine[LINE_SIZE] = {};
	cout << "==============================================================" << endl;
	cout << YELLOW << "   C I R C U I T    C A S C A D E                       " << RESET << endl;
	cout << "   Connect the source to the batteries. Trigger cascades." << endl;
	cout << "==============================================================" << endl;
	// ===== NAME INPUT (D1) =====
	char playerName[LINE_SIZE] = {};
	int movesLeft = 0, levelNum = 0, score = 0, hintsLeft = 0;
	while (1)
	{
		cout << "Enter your name: ";
		if (!cin.getline(playerName, LINE_SIZE))
		{
			return 0;
		}
		// Remove spaces that are at the end of the name
		int nameLen = (int)strlen(playerName);
		while (nameLen > 0 && playerName[nameLen - 1] == ' ')
		{
			playerName[nameLen - 1] = '\0';
			nameLen--;
		}
		// Remove spaces that are at the starting of the name
		int firstChar = 0;
		while (playerName[firstChar] == ' ')
		{
			firstChar++;
		}
		if (firstChar > 0)
		{
			int idx = 0;
			for (idx = 0; playerName[firstChar + idx] != '\0'; idx++)
			{
				playerName[idx] = playerName[firstChar + idx];
			}
			playerName[idx] = '\0';
		}
		int finalLen = (int)strlen(playerName);
		bool hasLetter = false;
		bool validChars = true;
		for (int idx = 0; playerName[idx] != '\0'; idx++)
		{
			if ((playerName[idx] >= 'A' && playerName[idx] <= 'Z') || (playerName[idx] >= 'a' && playerName[idx] <= 'z'))
			{
				hasLetter = true;
			}
			else if (!((playerName[idx] >= '0' && playerName[idx] <= '9') || playerName[idx] == ' '))
			{
				validChars = false;
			}
		}
		if (finalLen >= 1 && finalLen < NAME_SIZE && hasLetter && validChars)
		{
			break;
		}
		cout << "   Invalid name. Use 1 to " << (NAME_SIZE - 1) << " letters, digits or spaces, with at least one letter." << endl;
	}
	cout << "Welcome, " << playerName << "!" << endl;
	// ===== MAIN MENU (D1) =====
	while (1)
	{
		cout << endl << "MAIN MENU" << endl;
		cout << "    1  Play a level" << endl;
		cout << "    2  How to play" << endl;
		cout << "    3  High scores" << endl;
		cout << "    0  Exit" << endl;
		cout << "Choice: ";
		if (!cin.getline(inputLine, LINE_SIZE))
		{
			return 0;
		}
		// Convert other inputs other then 0,1,2,3 to 4 that goes to default
		// This help in error handling
		int menuChoice = 0;
		if (inputLine[0] >= '0' && inputLine[0] <= '9' && inputLine[1] == '\0')
		{
			menuChoice = inputLine[0] - '0';
		}
		else
		{
			menuChoice = 4;
		}
		cout << endl;
		switch (menuChoice)
		{
		case 1:
		{
			// ===== LEVEL MENU (D1) =====
			levelNum = -1;
			while (1)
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
				cout << "Choice: ";
				if (!cin.getline(inputLine, LINE_SIZE))
				{
					return 0;
				}
				if (inputLine[0] >= '0' && inputLine[0] <= '9' && inputLine[1] == '\0')
				{
					levelNum = inputLine[0] - '0';
				}
				else
				{
					levelNum = -1;
				}
				if (levelNum >= 0 && levelNum <= LEVELS)
				{
					break;
				}
				cout << "   Invalid choice! Please enter a number from 0 to " << LEVELS << "." << endl << endl;
			}
			if (levelNum >= 1 && levelNum <= LEVELS)
			{
				// ===== START THE LEVEL (D2) =====
				int levelIdx = levelNum - 1;
				movesLeft = LEVEL_MOVES[levelIdx];
				int maxMoves = LEVEL_MOVES[levelIdx];
				int targetScore = LEVEL_TARGET[levelIdx];
				score = 0;
				hintsLeft = LEVEL_HINTS[levelIdx];
				int bestStage = 0;
				int totalCascades = 0;
				// Stores tile type (0 to 5)
				int board[ROWS][COLS] = {};
				// Stores tile rotation (0 to 3)
				int tileRot[ROWS][COLS] = {};
				bool powered[ROWS][COLS] = {};
				int srcRow = 0, srcCol = 0;
				if (DEV_TEST >= 1 && DEV_TEST <= 4)
				{
					// Loads fixed test board V1 to V4
					int testIdx = DEV_TEST - 1;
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
							if (board[row][col] == SOURCE)
							{
								srcRow = row;
								srcCol = col;
							}
						}
					}
				}
				else
				{
					// Build random board with no starting circuit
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
									srcRow = row;
									srcCol = col;
								}
								else if (cell == TILE_CODE[BATTERY])
								{
									board[row][col] = BATTERY;
									tileRot[row][col] = 0;
								}
								else
								{
									int chance = rand() % 100;
									if (chance < GEN_WEIGHT[STRAIGHT])
									{
										board[row][col] = STRAIGHT;
									}
									else if (chance < GEN_WEIGHT[STRAIGHT] + GEN_WEIGHT[CORNER])
									{
										board[row][col] = CORNER;
									}
									else if (chance < GEN_WEIGHT[STRAIGHT] + GEN_WEIGHT[CORNER] + GEN_WEIGHT[TEE])
									{
										board[row][col] = TEE;
									}
									else
									{
										board[row][col] = CROSS;
									}
									tileRot[row][col] = rand() % DIRS;
								}
							}
						}
						// DUPLICATE 1 of 4: network search (start-board no-circuit check)
						for (int row = 0; row < ROWS; row++)
						{
							for (int col = 0; col < COLS; col++)
							{
								powered[row][col] = false;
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
								if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS && !powered[nextRow][nextCol])
								{
									if (BASE_OPEN[board[curRow][curCol]][(dir - tileRot[curRow][curCol] + DIRS) % DIRS] &&
										BASE_OPEN[board[nextRow][nextCol]][((dir + 2) % DIRS - tileRot[nextRow][nextCol] + DIRS) % DIRS])
									{
										powered[nextRow][nextCol] = true;
										queueRow[tail] = nextRow;
										queueCol[tail] = nextCol;
										tail++;
									}
								}
							}
						}
						int startBatteries = 0;
						for (int row = 0; row < ROWS; row++)
						{
							for (int col = 0; col < COLS; col++)
							{
								if (powered[row][col] && board[row][col] == BATTERY)
								{
									startBatteries++;
								}
							}
						}
						if (startBatteries == 0)
						{
							break;
						}
					}
				}
				char statusMsg[LINE_SIZE] = "OK. Build a path from S to a battery B.";
				while (1)
				{
					// DUPLICATE 2 of 4: network search (update powered board before drawing)
					for (int row = 0; row < ROWS; row++)
					{
						for (int col = 0; col < COLS; col++)
						{
							powered[row][col] = false;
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
							if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS && !powered[nextRow][nextCol])
							{
								if (BASE_OPEN[board[curRow][curCol]][(dir - tileRot[curRow][curCol] + DIRS) % DIRS] &&
									BASE_OPEN[board[nextRow][nextCol]][((dir + 2) % DIRS - tileRot[nextRow][nextCol] + DIRS) % DIRS])
								{
									powered[nextRow][nextCol] = true;
									queueRow[tail] = nextRow;
									queueCol[tail] = nextCol;
									tail++;
								}
							}
						}
					}
					// ===== SHOW SCREEN (D3) =====
					cout << "==============================================================" << endl;
					cout << "LEVEL " << levelNum << ": " << LEVEL_NAME[levelIdx] << "        Player: " << playerName << endl;
					cout << "Moves Left: " << movesLeft << "/" << maxMoves << "   "
						<< "Score: " << YELLOW << score << "/" << targetScore << "   " << RESET
						<< "Hints: " << hintsLeft << endl;
					cout << "==============================================================" << endl;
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
									if (BASE_OPEN[tileType][(UP - tileRot[row][col] + DIRS) % DIRS])
									{
										int upRow = row - 1;
										bool isLinked = (upRow >= 0 && BASE_OPEN[board[upRow][col]][(DOWN - tileRot[upRow][col] + DIRS) % DIRS]);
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
									if (BASE_OPEN[tileType][(LEFT - tileRot[row][col] + DIRS) % DIRS])
									{
										int leftCol = col - 1;
										bool isLinked = (leftCol >= 0 && BASE_OPEN[board[row][leftCol]][(RIGHT - tileRot[row][leftCol] + DIRS) % DIRS]);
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
									if (BASE_OPEN[tileType][(RIGHT - tileRot[row][col] + DIRS) % DIRS])
									{
										int rightCol = col + 1;
										bool isLinked = (rightCol < COLS && BASE_OPEN[board[row][rightCol]][(LEFT - tileRot[row][rightCol] + DIRS) % DIRS]);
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
									if (BASE_OPEN[tileType][(DOWN - tileRot[row][col] + DIRS) % DIRS])
									{
										int downRow = row + 1;
										bool isLinked = (downRow < ROWS && BASE_OPEN[board[downRow][col]][(UP - tileRot[downRow][col] + DIRS) % DIRS]);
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
					cout << endl << CYAN << "     1    2    3    4    5    6    7    8" << RESET << endl << endl;
					cout << statusMsg << endl << endl;
					cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit" << endl;
					cout << "> ";
					// ===== READ COMMAND (D4) =====
					if (!cin.getline(inputLine, LINE_SIZE))
					{
						return 0;
					}
					// Split line into words (tokens) and convert to UPPERCASE
					char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
					int tokenCount = 0;
					int charPos = 0;
					for (int idx = 0; inputLine[idx] != '\0'; idx++)
					{
						if (inputLine[idx] != ' ')
						{
							if (tokenCount < MAX_TOKENS && charPos < TOKEN_SIZE - 1)
							{
								char ch = inputLine[idx];
								if (ch >= 'a' && ch <= 'z')
								{
									ch = ch - 'a' + 'A';
								}
								tokens[tokenCount][charPos] = ch;
								charPos++;
							}
						}
						else if (charPos > 0)
						{
							tokens[tokenCount][charPos] = '\0';
							tokenCount++;
							charPos = 0;
						}
					}
					if (charPos > 0)
					{
						tokens[tokenCount][charPos] = '\0';
						tokenCount++;
					}
					// Empty line check
					if (tokenCount == 0)
					{
						strcpy(statusMsg, "Type a command. HELP shows the list.");
						continue;
					}
					// Check Q or QUIT
					bool isQuit = (tokenCount == 1) &&
						((tokens[0][0] == 'Q' && tokens[0][1] == '\0') ||
							(tokens[0][0] == 'Q' && tokens[0][1] == 'U' && tokens[0][2] == 'I' && tokens[0][3] == 'T' && tokens[0][4] == '\0'));
					// Check HELP
					bool isHelp = (tokenCount == 1) &&
						(tokens[0][0] == 'H' && tokens[0][1] == 'E' && tokens[0][2] == 'L' && tokens[0][3] == 'P' && tokens[0][4] == '\0');
					// Check R or ROTATE
					bool isRotate = ((tokens[0][0] == 'R' && tokens[0][1] == '\0') ||
						(tokens[0][0] == 'R' && tokens[0][1] == 'O' && tokens[0][2] == 'T' && tokens[0][3] == 'A' && tokens[0][4] == 'T' && tokens[0][5] == 'E' && tokens[0][6] == '\0'));
					// Check S or SWAP
					bool isSwap = ((tokens[0][0] == 'S' && tokens[0][1] == '\0') ||
						(tokens[0][0] == 'S' && tokens[0][1] == 'W' && tokens[0][2] == 'A' && tokens[0][3] == 'P' && tokens[0][4] == '\0'));
					// Check H or HINT
					bool isHint = (tokenCount == 1) &&
						((tokens[0][0] == 'H' && tokens[0][1] == '\0') ||
							(tokens[0][0] == 'H' && tokens[0][1] == 'I' && tokens[0][2] == 'N' && tokens[0][3] == 'T' && tokens[0][4] == '\0'));
					bool moveAccepted = false;
					if (isQuit)
					{
						cout << "Quit this level? Your score will not be saved. (Y/N): ";
						if (!cin.getline(inputLine, LINE_SIZE))
						{
							return 0;
						}
						// Get first word of confirmation in UPPERCASE
						char confirm[TOKEN_SIZE] = {};
						int cPos = 0;
						for (int idx = 0; inputLine[idx] != '\0'; idx++)
						{
							if (inputLine[idx] != ' ')
							{
								if (cPos < TOKEN_SIZE - 1)
								{
									char ch = inputLine[idx];
									if (ch >= 'a' && ch <= 'z')
									{
										ch = ch - 'a' + 'A';
									}
									confirm[cPos] = ch;
									cPos++;
								}
							}
							else if (cPos > 0)
							{
								break;
							}
						}
						confirm[cPos] = '\0';
						// Check Y or YES
						if ((confirm[0] == 'Y' && confirm[1] == '\0') ||
							(confirm[0] == 'Y' && confirm[1] == 'E' && confirm[2] == 'S' && confirm[3] == '\0'))
						{
							break;
						}
						else
						{
							strcpy(statusMsg, "OK. Back to the game.");
							continue;
						}
					}
					// ==================== HELP COMMAND ====================
					else if (isHelp)
					{
						cout << endl << "COMMANDS (capital or small letters both work)" << endl;
						cout << "   R row col          Rotate a tile a quarter turn clockwise.   Example: R 4 2" << endl;
						cout << "   S row col dir      Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R" << endl;
						cout << "   H                  Hint: suggests a good move (limited, does not use a move)" << endl;
						cout << "   HELP               Show this list" << endl;
						cout << "   Q                  Quit the level (asks to confirm)" << endl << endl;
						strcpy(statusMsg, "OK. Showing help.");
						continue;
					}
					// ==================== ROTATE COMMAND (R / ROTATE) ====================
					else if (isRotate)
					{
						if (tokenCount != 3 ||
							!(tokens[1][0] >= '0' && tokens[1][0] <= '9' && tokens[1][1] == '\0') ||
							!(tokens[2][0] >= '0' && tokens[2][0] <= '9' && tokens[2][1] == '\0'))
						{
							strcpy(statusMsg, "Usage: R row col");
							continue;
						}
						int targetRow = tokens[1][0] - '0';
						int targetCol = tokens[2][0] - '0';
						if (targetRow < 1 || targetRow > ROWS || targetCol < 1 || targetCol > COLS)
						{
							strcpy(statusMsg, "Row and column must be 1 to 8.");
							continue;
						}
						else if (board[targetRow - 1][targetCol - 1] == SOURCE || board[targetRow - 1][targetCol - 1] == BATTERY)
						{
							strcpy(statusMsg, "That tile is fixed and cannot be rotated.");
							continue;
						}
						else if (board[targetRow - 1][targetCol - 1] == CROSS)
						{
							strcpy(statusMsg, "A cross looks the same in every direction. Rotating it changes nothing.");
							continue;
						}
						else
						{
							tileRot[targetRow - 1][targetCol - 1] = (tileRot[targetRow - 1][targetCol - 1] + 1) % DIRS;
							movesLeft--;
							strcpy(statusMsg, "OK. Rotated the tile.");
							moveAccepted = true;
						}
					}
					// ==================== SWAP COMMAND (S / SWAP) ====================
					else if (isSwap)
					{
						if (tokenCount != 4 ||
							!(tokens[1][0] >= '0' && tokens[1][0] <= '9' && tokens[1][1] == '\0') ||
							!(tokens[2][0] >= '0' && tokens[2][0] <= '9' && tokens[2][1] == '\0'))
						{
							strcpy(statusMsg, "Usage: S row col U/D/L/R");
							continue;
						}
						int targetRow = tokens[1][0] - '0';
						int targetCol = tokens[2][0] - '0';
						int nbrRow = targetRow - 1;
						int nbrCol = targetCol - 1;
						// Check short (U/D/L/R) and long (UP/DOWN/LEFT/RIGHT) directions
						bool validDir = true;
						if ((tokens[3][0] == 'U' && tokens[3][1] == '\0') ||
							(tokens[3][0] == 'U' && tokens[3][1] == 'P' && tokens[3][2] == '\0'))
						{
							nbrRow--;
						}
						else if ((tokens[3][0] == 'D' && tokens[3][1] == '\0') ||
							(tokens[3][0] == 'D' && tokens[3][1] == 'O' && tokens[3][2] == 'W' && tokens[3][3] == 'N' && tokens[3][4] == '\0'))
						{
							nbrRow++;
						}
						else if ((tokens[3][0] == 'L' && tokens[3][1] == '\0') ||
							(tokens[3][0] == 'L' && tokens[3][1] == 'E' && tokens[3][2] == 'F' && tokens[3][3] == 'T' && tokens[3][4] == '\0'))
						{
							nbrCol--;
						}
						else if ((tokens[3][0] == 'R' && tokens[3][1] == '\0') ||
							(tokens[3][0] == 'R' && tokens[3][1] == 'I' && tokens[3][2] == 'G' && tokens[3][3] == 'H' && tokens[3][4] == 'T' && tokens[3][5] == '\0'))
						{
							nbrCol++;
						}
						else
						{
							validDir = false;
						}
						if (targetRow < 1 || targetRow > ROWS || targetCol < 1 || targetCol > COLS)
						{
							strcpy(statusMsg, "Both tiles must be on the board.");
							continue;
						}
						else if (!validDir)
						{
							strcpy(statusMsg, "Usage: S row col U/D/L/R");
							continue;
						}
						else if (nbrRow < 0 || nbrRow >= ROWS || nbrCol < 0 || nbrCol >= COLS)
						{
							strcpy(statusMsg, "Both tiles must be on the board.");
							continue;
						}
						else if (board[targetRow - 1][targetCol - 1] == SOURCE || board[targetRow - 1][targetCol - 1] == BATTERY ||
							board[nbrRow][nbrCol] == SOURCE || board[nbrRow][nbrCol] == BATTERY)
						{
							strcpy(statusMsg, "Fixed tiles (S and B) cannot be swapped.");
							continue;
						}
						// Check if both tiles have identical open sides
						bool sameShape = true;
						for (int dir = 0; dir < DIRS; dir++)
						{
							bool open1 = BASE_OPEN[board[targetRow - 1][targetCol - 1]][(dir - tileRot[targetRow - 1][targetCol - 1] + DIRS) % DIRS];
							bool open2 = BASE_OPEN[board[nbrRow][nbrCol]][(dir - tileRot[nbrRow][nbrCol] + DIRS) % DIRS];
							if (open1 != open2)
							{
								sameShape = false;
								break;
							}
						}
						if (sameShape)
						{
							strcpy(statusMsg, "The two tiles are identical. Swapping them changes nothing.");
							continue;
						}
						// Valid swap
						int tempTile = board[targetRow - 1][targetCol - 1];
						board[targetRow - 1][targetCol - 1] = board[nbrRow][nbrCol];
						board[nbrRow][nbrCol] = tempTile;
						int tempRot = tileRot[targetRow - 1][targetCol - 1];
						tileRot[targetRow - 1][targetCol - 1] = tileRot[nbrRow][nbrCol];
						tileRot[nbrRow][nbrCol] = tempRot;
						movesLeft--;
						strcpy(statusMsg, "OK. Swapped the tiles.");
						moveAccepted = true;
					}
					// ==================== HINT COMMAND (H / HINT) ====================
					else if (isHint)
					{
						if (hintsLeft == 0)
						{
							strcpy(statusMsg, "No hints left in this level.");
							continue;
						}
						else
						{
							hintsLeft--;
							// Count currently powered tiles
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
							// DUPLICATE 3 of 4: network search (hint tries Rotate, Swap Right, Swap Down)
							for (int row = 0; row < ROWS && !foundCircuit; row++)
							{
								for (int col = 0; col < COLS && !foundCircuit; col++)
								{
									// Try 0 = Rotate, 1 = Swap Right, 2 = Swap Down
									for (int action = 0; action < 3 && !foundCircuit; action++)
									{
										int copyBoard[ROWS][COLS];
										int copyRot[ROWS][COLS];
										for (int r = 0; r < ROWS; r++)
										{
											for (int c = 0; c < COLS; c++)
											{
												copyBoard[r][c] = board[r][c];
												copyRot[r][c] = tileRot[r][c];
											}
										}
										if (action == 0)
										{
											if (copyBoard[row][col] == SOURCE || copyBoard[row][col] == BATTERY || copyBoard[row][col] == CROSS)
											{
												continue;
											}
											copyRot[row][col] = (copyRot[row][col] + 1) % DIRS;
										}
										else if (action == 1)
										{
											if (col + 1 >= COLS)
											{
												continue;
											}
											if (copyBoard[row][col] == SOURCE || copyBoard[row][col] == BATTERY ||
												copyBoard[row][col + 1] == SOURCE || copyBoard[row][col + 1] == BATTERY)
											{
												continue;
											}
											int tmpTile = copyBoard[row][col];
											copyBoard[row][col] = copyBoard[row][col + 1];
											copyBoard[row][col + 1] = tmpTile;
											int tmpRot = copyRot[row][col];
											copyRot[row][col] = copyRot[row][col + 1];
											copyRot[row][col + 1] = tmpRot;
										}
										else
										{
											if (row + 1 >= ROWS)
											{
												continue;
											}
											if (copyBoard[row][col] == SOURCE || copyBoard[row][col] == BATTERY ||
												copyBoard[row + 1][col] == SOURCE || copyBoard[row + 1][col] == BATTERY)
											{
												continue;
											}
											int tmpTile = copyBoard[row][col];
											copyBoard[row][col] = copyBoard[row + 1][col];
											copyBoard[row + 1][col] = tmpTile;
											int tmpRot = copyRot[row][col];
											copyRot[row][col] = copyRot[row + 1][col];
											copyRot[row + 1][col] = tmpRot;
										}
										bool testPowered[ROWS][COLS] = {};
										int testQRow[CELLS] = {};
										int testQCol[CELLS] = {};
										int head = 0, tail = 1;
										testPowered[srcRow][srcCol] = true;
										testQRow[0] = srcRow;
										testQCol[0] = srcCol;
										while (head < tail)
										{
											int curRow = testQRow[head];
											int curCol = testQCol[head];
											head++;
											for (int dir = 0; dir < DIRS; dir++)
											{
												int nextRow = curRow + ROW_STEP[dir];
												int nextCol = curCol + COL_STEP[dir];
												if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS && !testPowered[nextRow][nextCol])
												{
													if (BASE_OPEN[copyBoard[curRow][curCol]][(dir - copyRot[curRow][curCol] + DIRS) % DIRS] &&
														BASE_OPEN[copyBoard[nextRow][nextCol]][((dir + 2) % DIRS - copyRot[nextRow][nextCol] + DIRS) % DIRS])
													{
														testPowered[nextRow][nextCol] = true;
														testQRow[tail] = nextRow;
														testQCol[tail] = nextCol;
														tail++;
													}
												}
											}
										}
										int testTiles = 0, testBats = 0;
										for (int r = 0; r < ROWS; r++)
										{
											for (int c = 0; c < COLS; c++)
											{
												if (testPowered[r][c])
												{
													if (copyBoard[r][c] == BATTERY)
													{
														testBats++;
													}
													else if (copyBoard[r][c] != SOURCE)
													{
														testTiles++;
													}
												}
											}
										}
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
							}
							else
							{
								if (hintCmd == 'R')
								{
									strcpy(statusMsg, "Hint: R X Y grows the powered network.");
								}
								else
								{
									strcpy(statusMsg, "Hint: S X Y D grows the powered network.");
								}
								statusMsg[8] = (char)('0' + (hintRow + 1));
								statusMsg[10] = (char)('0' + (hintCol + 1));
								if (hintCmd == 'S')
								{
									statusMsg[12] = hintDir;
								}
							}
							continue;
						}
					}
					else
					{
						strcpy(statusMsg, "Unknown command. Type HELP for the list.");
						continue;
					}
					// ===== CIRCUITS, CASCADES & SCORING (D6) =====
					if (moveAccepted)
					{
						int stage = 0;
						while (stage < MAX_STAGES)
						{
							// DUPLICATE 4 of 4: network search (cascade stage check)
							for (int row = 0; row < ROWS; row++)
							{
								for (int col = 0; col < COLS; col++)
								{
									powered[row][col] = false;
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
									if (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS && !powered[nextRow][nextCol])
									{
										if (BASE_OPEN[board[curRow][curCol]][(dir - tileRot[curRow][curCol] + DIRS) % DIRS] &&
											BASE_OPEN[board[nextRow][nextCol]][((dir + 2) % DIRS - tileRot[nextRow][nextCol] + DIRS) % DIRS])
										{
											powered[nextRow][nextCol] = true;
											queueRow[tail] = nextRow;
											queueCol[tail] = nextCol;
											tail++;
										}
									}
								}
							}
							int poweredTiles = 0, poweredBats = 0;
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
										int chance = rand() % 100;
										if (chance < GEN_WEIGHT[STRAIGHT])
										{
											board[row][col] = STRAIGHT;
										}
										else if (chance < GEN_WEIGHT[STRAIGHT] + GEN_WEIGHT[CORNER])
										{
											board[row][col] = CORNER;
										}
										else if (chance < GEN_WEIGHT[STRAIGHT] + GEN_WEIGHT[CORNER] + GEN_WEIGHT[TEE])
										{
											board[row][col] = TEE;
										}
										else
										{
											board[row][col] = CROSS;
										}
										tileRot[row][col] = rand() % DIRS;
									}
								}
							}
						}
						if (stage >= 2)
						{
							totalCascades++;
						}
						if (stage == 0)
						{
							strcat(statusMsg, " No circuit yet.");
						}
						// ===== WIN CHECK & HIGH SCORES (D6 & D7) =====
						if (score >= targetScore)
						{
							// Draw final board before showing level complete summary
							cout << endl << CYAN << "     1    2    3    4    5    6    7    8" << RESET << endl << endl;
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
											if (BASE_OPEN[tileType][(UP - tileRot[row][col] + DIRS) % DIRS])
											{
												int upRow = row - 1;
												bool isLinked = (upRow >= 0 && BASE_OPEN[board[upRow][col]][(DOWN - tileRot[upRow][col] + DIRS) % DIRS]);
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
											if (BASE_OPEN[tileType][(LEFT - tileRot[row][col] + DIRS) % DIRS])
											{
												int leftCol = col - 1;
												bool isLinked = (leftCol >= 0 && BASE_OPEN[board[row][leftCol]][(RIGHT - tileRot[row][leftCol] + DIRS) % DIRS]);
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
											if (BASE_OPEN[tileType][(RIGHT - tileRot[row][col] + DIRS) % DIRS])
											{
												int rightCol = col + 1;
												bool isLinked = (rightCol < COLS && BASE_OPEN[board[row][rightCol]][(LEFT - tileRot[row][rightCol] + DIRS) % DIRS]);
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
											if (BASE_OPEN[tileType][(DOWN - tileRot[row][col] + DIRS) % DIRS])
											{
												int downRow = row + 1;
												bool isLinked = (downRow < ROWS && BASE_OPEN[board[downRow][col]][(UP - tileRot[downRow][col] + DIRS) % DIRS]);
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
							int moveBonus = movesLeft * BONUS_PER_MOVE;
							int finalScore = score + moveBonus;
							cout << endl << "*** LEVEL COMPLETE! ***" << endl;
							cout << "Score " << score << " + bonus " << moveBonus << " (" << movesLeft << " moves left x " << BONUS_PER_MOVE << ") = " << finalScore << endl;
							cout << "Moves used: " << (maxMoves - movesLeft) << "   Best stage: " << bestStage << " points   Cascades: " << totalCascades << endl;
							// Insert into high score table (sorted highest first, new equal goes after)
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
							if (insertPos != -1)
							{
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
								cout << "Your score is in the high-score table!" << endl;
							}
							break;
						}
						// ===== LOSS CHECK (D6) =====
						if (movesLeft == 0)
						{
							cout << endl << "*** OUT OF MOVES ***" << endl;
							cout << "Final score: " << score << " / " << targetScore << endl;
							break;
						}
					}
				}
			}
			break;
		}
		case 2:
		{
			// ===== HOW TO PLAY (D3) =====
			cout << "HOW TO PLAY" << endl;
			cout << "      The board is an " << ROWS << " x " << COLS << " grid of wire tiles. Energy leaves the source S and" << endl;
			cout << "      flows along wires. Two tiles connect only when both have an arm on the shared side." << endl;
			cout << "      Rotate or swap tiles to build a path from S to a battery B." << endl << endl;
			cout << "      When a battery is powered you complete a CIRCUIT:" << endl;
			cout << "        - every powered wire tile is removed and replaced by a new random tile;" << endl;
			cout << "        - points = tiles x " << POINTS_PER_TILE << " x stage multiplier + " << POINTS_BATTERY << " for each powered battery;" << endl;
			cout << "        - if the new tiles form another circuit, it is a CASCADE: the next stage" << endl;
			cout << "          scores again with a bigger multiplier (x2, then x3 at most), up to " << MAX_STAGES << " stages." << endl << endl;
			cout << "      Each rotate or swap uses one move. Hints and help are free." << endl;
			cout << "      Reach the target score before your moves run out to win the level." << endl;
			cout << "      Moves you have left give a bonus of " << BONUS_PER_MOVE << " points each." << endl;
			cout << "COMMANDS (capital or small letters both work)" << endl;
			cout << "   R row col          Rotate a tile a quarter turn clockwise.   Example: R 4 2" << endl;
			cout << "   S row col dir      Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R" << endl;
			cout << "   H                  Hint: suggests a good move (limited, does not use a move)" << endl;
			cout << "   HELP               Show this list" << endl;
			cout << "   Q                  Quit the level (asks to confirm)" << endl << endl;
			cout << "SYMBOLS" << endl;
			cout << "    S = source (energy starts here)     B = battery (connect it to score)" << endl;
			cout << "    | and - = straight wire   + = corner, T-junction or cross   * = powered wire" << endl;
			cout << "    Yellow = powered. White = connected, no power. Red arm = powered but leads nowhere." << endl;
			cout << "    Two tiles connect only when BOTH have an arm on the side they share." << endl;
			break;
		}
		case 3:
		{
			// ===== HIGH SCORES (D7) =====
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
			break;
		}
		case 0:
		{
			cout << "Goodbye, " << playerName << endl << endl;
			system("pause");
			return 0;
		}
		default:
		{
			cout << "   Invalid choice! Please enter 0, 1, 2, or 3." << endl;
			break;
		}
		}
	}
}