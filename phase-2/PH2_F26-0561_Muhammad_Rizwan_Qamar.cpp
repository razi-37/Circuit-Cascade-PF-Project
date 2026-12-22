
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;
// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
//  Paste this above main(). Do not change the values.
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

// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
	{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
	{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
	{ true,  true,  true,  true  },   // CROSS
	{ true,  true,  true,  true  },   // SOURCE
	{ true,  true,  true,  true  }    // BATTERY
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
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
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
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
// Each cell is 2 characters: the tile code, then its rotation (0 to 3).
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
	{ // V1
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2T1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
	{ // V2
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2I1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
	{ // V3
		"L3T3L3L3I1L3B0L1",
		"I3X3T1X3L1I2I0X3",
		"I3X3L0I1L3I1I0L3",
		"S0I1I1I0I1I1T2T3",
		"I3T1T3L0L1T2I0X1",
		"I1L0T3L2T0I1I0I0",
		"I1L2L1T0I2I3I0X1",
		"T1T1I0T3L2I0B0L1" },
	{ // V4
		"T0L3T0I3L2T1I3B0",
		"L2I3I2L3L2L1T2T2",
		"I3X1L3I0L1I2T2X1",
		"L3L3I2L1I3L0I3L0",
		"S0I1L1T1I0L1I2L3",
		"L1T2I0I2L2I1X1L2",
		"L3I1L3L2L0L3L1L3",
		"T1X2T3T3I1L3L1L2" }
};


// =====================================================
// STARTER DATA
// Yahan starter_data.txt ka poora content paste karo.
// =====================================================


// =====================================================
// PHASE 2 - M1
// D1: PLAYER NAME AND MENUS
// =====================================================

int main()
{
	// Random generator: sirf ek baar initialize hoga.
	srand((unsigned)time(0));

	// ===== VARIABLES =====

	char playerName[NAME_SIZE];
	char inputLine[LINE_SIZE];

	bool validName = false;
	bool hasLetter = false;
	bool validInput = false;

	int mainChoice = 0;
	int levelChoice = 0;
	int currentScore = 0;

	// High scores: Phase 2 mein memory only.
	char scoreNames[MAX_SCORES][NAME_SIZE] = {};
	int scoreValues[MAX_SCORES] = {};
	int scoreLevels[MAX_SCORES] = {};
	int scoreCount = 0;

	//D2 Variables Declaration
	// ===== D2: BOARD ARRAYS =====

	int boardType[ROWS][COLS];
	int boardRot[ROWS][COLS];
	bool boardPowered[ROWS][COLS];

	int queueRow[CELLS];
	int queueCol[CELLS];

	int sourceRow, sourceCol;
	int front, rear;
	int neighbourRow, neighbourCol;
	int direction;
	int randomPick;
	int boardAttempts;
	int poweredBatteryCount;
	int tileIndex;
	char tileSymbol;

	// D4 command variables
	char commandLine[LINE_SIZE];
	char tokens[MAX_TOKENS][TOKEN_SIZE];

	int tokenCount;
	int row, col;
	int swapRow, swapCol;
	int number;
	int parseOK;
	int digit;
	int temp;

	char commandDirection;
	bool levelRunning;
	bool commandAccepted;
	bool quitConfirmed;
	// D6 - Cascade and scoring variables
	int poweredTileCount;
	int cascadeStage;
	int cascadeMultiplier;
	int gainedPoints;
	bool wonLevel;

	// =================================================
	// D1 - PLAYER NAME VALIDATION
	// =================================================

	while (!validName)
	{
		cout << "Enter your name: ";

		cin.getline(inputLine, LINE_SIZE);

		// Agar input khatam ho jaye, program quietly end.
		if (!std::cin)
		{
			return 0;
		}

		// Leading spaces remove karo.
		int start = 0;

		while (inputLine[start] == ' ')
		{
			start++;
		}

		// Trailing spaces remove karo.
		int end = (int)strlen(inputLine) - 1;

		while (end >= start && inputLine[end] == ' ')
		{
			end--;
		}

		int length = end - start + 1;

		validName = true;
		hasLetter = false;

		// Name length check.
		if (length < 1 || length > 20)
		{
			validName = false;
		}

		// Har character check.
		if (validName)
		{
			for (int i = 0; i < length; i++)
			{
				char ch = inputLine[start + i];

				if ((ch >= 'A' && ch <= 'Z') ||
					(ch >= 'a' && ch <= 'z'))
				{
					hasLetter = true;
				}
				else if (ch >= '0' && ch <= '9')
				{
					// Digits allowed.
				}
				else if (ch == ' ')
				{
					// Spaces allowed.
				}
				else
				{
					validName = false;
				}
			}
		}

		// At least one letter zaroori hai.
		if (!hasLetter)
		{
			validName = false;
		}

		if (validName)
		{
			int j = 0;

			for (int i = start; i <= end; i++)
			{
				playerName[j] = inputLine[i];
				j++;
			}

			playerName[j] = '\0';

			std::cout << "\nWelcome, " << playerName << "!\n";
		}
		else
		{
			std::cout << "Invalid name. Use 1 to 20 letters, "
				<< "digits or spaces, with at least one letter.\n";
		}
	}

	// =================================================
	// D1 - MAIN MENU LOOP
	// =================================================

	bool exitProgram = false;

	while (!exitProgram)
	{
		std::cout << "\n=================================\n";
		std::cout << "       CIRCUIT CASCADE\n";
		std::cout << "=================================\n";

		std::cout << "1. Play\n";
		std::cout << "2. How to Play\n";
		std::cout << "3. High Scores\n";
		std::cout << "0. Exit\n";

		std::cout << "Choose: ";

		validInput = false;

		// Menu input validation.
		while (!validInput)
		{
			std::cin.getline(inputLine, LINE_SIZE);

			if (!std::cin)
			{
				return 0;
			}

			int start = 0;
			int end = (int)strlen(inputLine) - 1;

			while (inputLine[start] == ' ')
			{
				start++;
			}

			while (end >= start && inputLine[end] == ' ')
			{
				end--;
			}

			mainChoice = 0;
			validInput = true;

			if (start > end)
			{
				validInput = false;
			}

			for (int i = start; i <= end && validInput; i++)
			{
				if (inputLine[i] >= '0' &&
					inputLine[i] <= '9')
				{
					mainChoice = mainChoice * 10
						+ (inputLine[i] - '0');

					if (mainChoice > 3)
					{
						validInput = false;
					}
				}
				else
				{
					validInput = false;
				}
			}

			if (validInput && mainChoice >= 0 &&
				mainChoice <= 3)
			{
				break;
			}

			std::cout << "Please choose a number from 0 to 3: ";
		}

		// ===== MAIN MENU OPTIONS =====

		switch (mainChoice)
		{
		case 1:
		{
			// LEVEL MENU
			bool backToMain = false;

		
			while (!backToMain)
			{
				std::cout << "\n========== SELECT LEVEL ==========\n";

				for (int i = 0; i < LEVELS; i++)
				{
					std::cout << i + 1 << ". "
						<< LEVEL_NAME[i] << "\n";
				}

				std::cout << "0. Back to Main Menu\n";
				std::cout << "Choose level: ";

				validInput = false;

				while (!validInput)
				{
					std::cin.getline(inputLine, LINE_SIZE);

					if (!std::cin)
					{
						return 0;
					}

					int start = 0;
					int end = (int)strlen(inputLine) - 1;

					while (inputLine[start] == ' ')
					{
						start++;
					}

					while (end >= start &&
						inputLine[end] == ' ')
					{
						end--;
					}

					levelChoice = 0;
					validInput = true;

					if (start > end)
					{
						validInput = false;
					}

					for (int i = start;
						i <= end && validInput; i++)
					{
						if (inputLine[i] >= '0' &&
							inputLine[i] <= '9')
						{
							levelChoice = levelChoice * 10
								+ (inputLine[i] - '0');

							if (levelChoice > LEVELS)
							{
								validInput = false;
							}
						}
						else
						{
							validInput = false;
						}
					}

					if (validInput &&
						levelChoice >= 0 &&
						levelChoice <= LEVELS)
					{
						break;
					}

					std::cout << "Please choose a number "
						<< "from 0 to 3: ";
				}

				if (levelChoice == 0)
				{
					backToMain = true;
				}
				else
				{
					std::cout << "\nSelected Level: "
						<< LEVEL_NAME[levelChoice - 1]
						<< "\n";

					std::cout << "Moves: "
						<< LEVEL_MOVES[levelChoice - 1]
						<< "\n";

					std::cout << "Target: "
						<< LEVEL_TARGET[levelChoice - 1]
						<< "\n";

					std::cout << "Hints: "
						<< LEVEL_HINTS[levelChoice - 1]
						<< "\n";


					// =================================================
					// D2 - STARTING A LEVEL
					// =================================================

					int selectedLevel = levelChoice - 1;

					int movesLeft = LEVEL_MOVES[selectedLevel];
					int totalMoves = movesLeft;
					int targetScore = LEVEL_TARGET[selectedLevel];
					int hintsLeft = LEVEL_HINTS[selectedLevel];
					currentScore = 0;

					std::cout << "\nStarting Level: "
						<< LEVEL_NAME[selectedLevel] << "\n";

					std::cout << "Moves: " << movesLeft << "\n";
					std::cout << "Target: " << targetScore << "\n";
					std::cout << "Hints: " << hintsLeft << "\n";

					// Build board. Repeat if a battery is already powered.
					boardAttempts = 0;

					do
					{
						boardAttempts++;

						sourceRow = -1;
						sourceCol = -1;

						// Build the 8 x 8 board.
						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								char layoutCell = LEVEL_LAYOUT[selectedLevel][r][c];

								if (DEV_TEST >= 1 && DEV_TEST <= 4)
								{
									// Fixed test board V1-V4.
									tileSymbol = TEST_BOARD[DEV_TEST - 1][r][c * 2];

									boardRot[r][c] =
										TEST_BOARD[DEV_TEST - 1][r][c * 2 + 1] - '0';

									boardType[r][c] = STRAIGHT;

									for (int t = 0; t < TILE_TYPES; t++)
									{
										if (TILE_CODE[t] == tileSymbol)
										{
											boardType[r][c] = t;
											break;
										}
									}
								}
								else if (layoutCell == 'S')
								{
									boardType[r][c] = SOURCE;
									boardRot[r][c] = 0;

									sourceRow = r;
									sourceCol = c;
								}
								else if (layoutCell == 'B')
								{
									boardType[r][c] = BATTERY;
									boardRot[r][c] = 0;
								}
								else
								{
									// Random tile generation.
									randomPick = rand() % 100;

									if (randomPick < 30)
										boardType[r][c] = STRAIGHT;
									else if (randomPick < 65)
										boardType[r][c] = CORNER;
									else if (randomPick < 90)
										boardType[r][c] = TEE;
									else
										boardType[r][c] = CROSS;

									boardRot[r][c] = rand() % 4;
								}
							}
						}

						// Find source position.
						if (DEV_TEST >= 1 && DEV_TEST <= 4)
						{
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (boardType[r][c] == SOURCE)
									{
										sourceRow = r;
										sourceCol = c;
									}
								}
							}
						}
						// DUPLICATE BLOCK 1 - BFS NETWORK SEARCH (START BOARD)
						// =============================================
						// D5 DUPLICATE BLOCK 1: NETWORK SEARCH
						// Check powered cells using BFS.
						// =============================================

						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								boardPowered[r][c] = false;
							}
						}

						front = 0;
						rear = 0;
						poweredBatteryCount = 0;

						if (sourceRow != -1)
						{
							boardPowered[sourceRow][sourceCol] = true;

							queueRow[rear] = sourceRow;
							queueCol[rear] = sourceCol;
							rear++;

							while (front < rear)
							{
								int currentRow = queueRow[front];
								int currentCol = queueCol[front];
								front++;

								for (direction = 0; direction < DIRS; direction++)
								{
									neighbourRow =
										currentRow + ROW_STEP[direction];

									neighbourCol =
										currentCol + COL_STEP[direction];

									if (neighbourRow >= 0 &&
										neighbourRow < ROWS &&
										neighbourCol >= 0 &&
										neighbourCol < COLS &&
										!boardPowered[neighbourRow][neighbourCol])
									{
										int oppositeDirection =
											(direction + 2) % 4;

										bool currentOpens =
											BASE_OPEN[boardType[currentRow][currentCol]]
											[(direction - boardRot[currentRow][currentCol] + 4) % 4];

										bool neighbourOpens =
											BASE_OPEN[boardType[neighbourRow][neighbourCol]]
											[(oppositeDirection - boardRot[neighbourRow][neighbourCol] + 4) % 4];

										if (currentOpens && neighbourOpens)
										{
											boardPowered[neighbourRow][neighbourCol] = true;

											queueRow[rear] = neighbourRow;
											queueCol[rear] = neighbourCol;
											rear++;
										}
									}
								}
							}
						}

						// Count powered batteries.
						for (int r = 0; r < ROWS; r++)
						{
							for (int c = 0; c < COLS; c++)
							{
								if (boardPowered[r][c] &&
									boardType[r][c] == BATTERY)
								{
									poweredBatteryCount++;
								}
							}
						}

					} while (poweredBatteryCount > 0 &&
						boardAttempts < START_TRIES);
					levelRunning = true;

					while (levelRunning)
					{

						// =============================================
						// D3 - GAME SCREEN AND BOARD DISPLAY
						// =============================================

						std::cout << "\n============================================\n";
						std::cout << "             CIRCUIT CASCADE\n";
						std::cout << "============================================\n";

						std::cout << "Player: " << playerName << "\n";
						std::cout << "Level: " << LEVEL_NAME[selectedLevel] << "\n";
						std::cout << "Moves: " << movesLeft << "/" << totalMoves << "\n";
						std::cout << "Score: " << currentScore << "/" << targetScore << "\n";
						std::cout << "Hints: " << hintsLeft << "\n";

						std::cout << "============================================\n\n";

						// Column numbers
						std::cout << "    ";

						for (int c = 0; c < COLS; c++)
						{
							std::cout << setw(5) << c + 1;
						}

						std::cout << "\n";

						// Each board row has 3 display lines.
						for (int r = 0; r < ROWS; r++)
						{
							char cellText[3][6];

							for (int line = 0; line < 3; line++)
							{
								std::cout << (line == 1 ? " " : "   ");

								if (line == 1)
									std::cout << setw(2) << r + 1 << " ";
								else
									std::cout << "   ";

								for (int c = 0; c < COLS; c++)
								{
									// Clear the 3 lines of this cell.
									for (int x = 0; x < 3; x++)
									{
										for (int y = 0; y < 5; y++)
										{
											cellText[x][y] = ' ';
										}

										cellText[x][5] = '\0';
									}

									int tile = boardType[r][c];
									int rotation = boardRot[r][c];

									// Check all four open sides.
									for (int d = 0; d < DIRS; d++)
									{
										bool isOpen =
											BASE_OPEN[tile][(d - rotation + 4) % 4];

										if (isOpen)
										{
											if (d == UP)
												cellText[0][2] = '|';

											else if (d == RIGHT)
												cellText[1][4] = '-';

											else if (d == DOWN)
												cellText[2][2] = '|';

											else if (d == LEFT)
												cellText[1][0] = '-';
										}
									}

									// Centre symbol.
									char centreSymbol;

									if (tile == SOURCE)
									{
										centreSymbol = 'S';
									}
									else if (tile == BATTERY)
									{
										centreSymbol = 'B';
									}
									else if (boardPowered[r][c])
									{
										centreSymbol = '*';
									}
									else if (tile == STRAIGHT)
									{
										if (boardRot[r][c] % 2 == 0)
											centreSymbol = '|';
										else
											centreSymbol = '-';
									}
									else
									{
										centreSymbol = '+';
									}

									cellText[1][2] = centreSymbol;

									// Print the selected line.S
									std::cout << cellText[line];
								}

								std::cout << "\n";
							}

							std::cout << "\n";
						}

						std::cout << "============================================\n";
						std::cout << "Commands: R, S, H, HELP, Q\n";
						std::cout << "============================================\n";


						// =============================================
						// D4 - READ AND CHECK COMMANDS
						// =============================================

						std::cout << "\nEnter command: ";

						std::cin.getline(commandLine, LINE_SIZE);

						if (!std::cin)
						{
							return 0;
						}

						// Split command into tokens.
						tokenCount = 0;
						int position = 0;

						while (commandLine[position] == ' ')
							position++;

						while (commandLine[position] != '\0')
						{
							if (tokenCount >= MAX_TOKENS)
								break;

							int length = 0;

							while (commandLine[position] != '\0' &&
								commandLine[position] != ' ')
							{
								char ch = commandLine[position];

								// Convert lowercase to uppercase.
								if (ch >= 'a' && ch <= 'z')
									ch = ch - 'a' + 'A';

								if (length < TOKEN_SIZE - 1)
								{
									tokens[tokenCount][length] = ch;
									length++;
								}

								position++;
							}

							tokens[tokenCount][length] = '\0';
							tokenCount++;

							while (commandLine[position] == ' ')
								position++;
						}

						// Empty command.
						if (tokenCount == 0)
						{
							std::cout << "Type a command. HELP shows the list.\n";
							continue;
						}

						commandAccepted = false;

						// =============================================
						// HELP COMMAND
						// =============================================

						if (strcmp(tokens[0], "HELP") == 0)
						{
							if (tokenCount != 1)
							{
								std::cout << "Usage: HELP\n";
							}
							else
							{
								std::cout << "\nR row col       = Rotate tile\n";
								std::cout << "S row col dir   = Swap tile\n";
								std::cout << "H               = Hint\n";
								std::cout << "HELP            = Show commands\n";
								std::cout << "Q               = Quit level\n";
							}

							continue;
						}

						// =============================================
						// D7 - HINT COMMAND
						if (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0)
						{
							if (tokenCount != 1)
								std::cout << "Usage: H\n";
							else if (hintsLeft <= 0)
								std::cout << "No hints left.\n";
							else
							{
								hintsLeft--;
								int baseCount = 0, bestIncrease = 0;
								for (int r = 0; r < ROWS; r++)
									for (int c = 0; c < COLS; c++)
										if (boardPowered[r][c] && boardType[r][c] != SOURCE && boardType[r][c] != BATTERY) baseCount++;

								int hintRow = -1, hintCol = -1, hintMove = -1;
								bool batteryFound = false;
								// Try in required order: rotate, swap right, swap down.
								for (int r = 0; r < ROWS && !batteryFound; r++)
									for (int c = 0; c < COLS && !batteryFound; c++)
										for (int mt = 0; mt < 3 && !batteryFound; mt++)
										{
											int nr = r, nc = c;
											if (mt == 1) nc++;
											if (mt == 2) nr++;
											if (mt == 0 && (boardType[r][c] == SOURCE || boardType[r][c] == BATTERY || boardType[r][c] == CROSS)) continue;
											if (mt != 0)
											{
												if (nr >= ROWS || nc >= COLS || boardType[r][c] == SOURCE || boardType[r][c] == BATTERY || boardType[nr][nc] == SOURCE || boardType[nr][nc] == BATTERY) continue;
												bool same = true;
												for (int d = 0; d < DIRS; d++)
													if (BASE_OPEN[boardType[r][c]][(d - boardRot[r][c] + 4) % 4] != BASE_OPEN[boardType[nr][nc]][(d - boardRot[nr][nc] + 4) % 4]) same = false;
												if (same) continue;
											}

											int tt[ROWS][COLS], tr[ROWS][COLS];
											bool tp[ROWS][COLS] = {};
											for (int x = 0; x < ROWS; x++) for (int y = 0; y < COLS; y++) { tt[x][y] = boardType[x][y]; tr[x][y] = boardRot[x][y]; }
											if (mt == 0) tr[r][c] = (tr[r][c] + 1) % 4;
											else { int z = tt[r][c]; tt[r][c] = tt[nr][nc]; tt[nr][nc] = z; z = tr[r][c]; tr[r][c] = tr[nr][nc]; tr[nr][nc] = z; }

											int qr[CELLS], qc[CELLS], qf = 0, qrear = 0;
											tp[sourceRow][sourceCol] = true; qr[qrear] = sourceRow; qc[qrear] = sourceCol; qrear++;
											while (qf < qrear)
											{
												int cr = qr[qf], ccol = qc[qf]; qf++;
												for (int d = 0; d < DIRS; d++)
												{
													int ar = cr + ROW_STEP[d], ac = ccol + COL_STEP[d], od = (d + 2) % 4;
													if (ar >= 0 && ar < ROWS && ac >= 0 && ac < COLS && !tp[ar][ac])
													{
														bool oa = BASE_OPEN[tt[cr][ccol]][(d - tr[cr][ccol] + 4) % 4];
														bool ob = BASE_OPEN[tt[ar][ac]][(od - tr[ar][ac] + 4) % 4];
														if (oa && ob) { tp[ar][ac] = true; qr[qrear] = ar; qc[qrear] = ac; qrear++; }
													}
												}
											}
											int batteries = 0, count = 0;
											for (int x = 0; x < ROWS; x++) for (int y = 0; y < COLS; y++) if (tp[x][y]) { if (tt[x][y] == BATTERY) batteries++; else if (tt[x][y] != SOURCE) count++; }
											if (batteries > 0) { hintRow = r; hintCol = c; hintMove = mt; batteryFound = true; }
											else if (count - baseCount > bestIncrease) { bestIncrease = count - baseCount; hintRow = r; hintCol = c; hintMove = mt; }
										}

								if (hintRow == -1) std::cout << "No single move helps the powered network.\n";
								else
								{
									if (hintMove == 0) std::cout << "Hint: R " << hintRow + 1 << " " << hintCol + 1 << "\n";
									else std::cout << "Hint: S " << hintRow + 1 << " " << hintCol + 1 << " " << (hintMove == 1 ? "R" : "D") << "\n";
								}
							}
							continue;
						}

						// =============================================
						// QUIT COMMAND
						// =============================================

						if (strcmp(tokens[0], "Q") == 0 ||
							strcmp(tokens[0], "QUIT") == 0)
						{
							if (tokenCount != 1)
							{
								std::cout << "Usage: Q\n";
								continue;
							}

							char answer[LINE_SIZE];

							std::cout << "Quit this level? Your score will not be saved. (Y/N): ";
							std::cin.getline(answer, LINE_SIZE);

							if (!std::cin)
								return 0;

							// Convert answer to uppercase.
							for (int i = 0; answer[i] != '\0'; i++)
							{
								if (answer[i] >= 'a' && answer[i] <= 'z')
									answer[i] = answer[i] - 'a' + 'A';
							}

							if (strcmp(answer, "Y") == 0 ||
								strcmp(answer, "YES") == 0)
							{
								std::cout << "Returning to main menu.\n";
								levelRunning = false;
							}
							else
							{
								std::cout << "OK. Back to the game.\n";
							}

							continue;
						}

						// =============================================
						// ROTATE COMMAND: R / ROTATE
						// =============================================

						if (strcmp(tokens[0], "R") == 0 ||
							strcmp(tokens[0], "ROTATE") == 0)
						{
							if (tokenCount != 3)
							{
								std::cout << "Usage: R row col.\n";
								continue;
							}

							// Parse row.
							row = 0;
							parseOK = 1;

							for (int i = 0; tokens[1][i] != '\0'; i++)
							{
								if (tokens[1][i] < '0' || tokens[1][i] > '9')
								{
									parseOK = 0;
									break;
								}

								row = row * 10 + tokens[1][i] - '0';
							}

							// Parse column.
							col = 0;

							for (int i = 0; tokens[2][i] != '\0'; i++)
							{
								if (tokens[2][i] < '0' || tokens[2][i] > '9')
								{
									parseOK = 0;
									break;
								}

								col = col * 10 + tokens[2][i] - '0';
							}

							if (!parseOK)
							{
								std::cout << "Usage: R row col.\n";
								continue;
							}

							if (row < 1 || row > ROWS ||
								col < 1 || col > COLS)
							{
								std::cout << "Row and column must be 1 to 8.\n";
								continue;
							}

							row--;
							col--;

							if (boardType[row][col] == SOURCE ||
								boardType[row][col] == BATTERY)
							{
								std::cout << "That tile is fixed and cannot be rotated.\n";
								continue;
							}

							if (boardType[row][col] == CROSS)
							{
								std::cout << "A cross looks the same in every direction.\n";
								continue;
							}

							boardRot[row][col] =
								(boardRot[row][col] + 1) % 4;

							commandAccepted = true;

							std::cout << "OK. Rotated the tile at row "
								<< row + 1 << ", column " << col + 1 << ".\n";
						}

						// =============================================
						// SWAP COMMAND: S / SWAP
						// =============================================

						else if (strcmp(tokens[0], "S") == 0 ||
							strcmp(tokens[0], "SWAP") == 0)
						{
							if (tokenCount != 4)
							{
								std::cout << "Usage: S row col U/D/L/R.\n";
								continue;
							}

							// Parse row.
							row = 0;
							parseOK = 1;

							for (int i = 0; tokens[1][i] != '\0'; i++)
							{
								if (tokens[1][i] < '0' || tokens[1][i] > '9')
								{
									parseOK = 0;
									break;
								}

								row = row * 10 + tokens[1][i] - '0';
							}

							// Parse column.
							col = 0;

							for (int i = 0; tokens[2][i] != '\0'; i++)
							{
								if (tokens[2][i] < '0' || tokens[2][i] > '9')
								{
									parseOK = 0;
									break;
								}

								col = col * 10 + tokens[2][i] - '0';
							}

							if (!parseOK)
							{
								std::cout << "Usage: S row col U/D/L/R.\n";
								continue;
							}

							if (row < 1 || row > ROWS ||
								col < 1 || col > COLS)
							{
								std::cout << "Both tiles must be on the board.\n";
								continue;
							}

							row--;
							col--;

							// Direction.
							int swapDirection = -1;

							if (strcmp(tokens[3], "U") == 0 ||
								strcmp(tokens[3], "UP") == 0)
								swapDirection = UP;

							else if (strcmp(tokens[3], "R") == 0 ||
								strcmp(tokens[3], "RIGHT") == 0)
								swapDirection = RIGHT;

							else if (strcmp(tokens[3], "D") == 0 ||
								strcmp(tokens[3], "DOWN") == 0)
								swapDirection = DOWN;

							else if (strcmp(tokens[3], "L") == 0 ||
								strcmp(tokens[3], "LEFT") == 0)
								swapDirection = LEFT;

							if (swapDirection == -1)
							{
								std::cout << "Usage: S row col U/D/L/R.\n";
								continue;
							}

							swapRow = row + ROW_STEP[swapDirection];
							swapCol = col + COL_STEP[swapDirection];

							if (swapRow < 0 || swapRow >= ROWS ||
								swapCol < 0 || swapCol >= COLS)
							{
								std::cout << "Both tiles must be on the board.\n";
								continue;
							}

							if (boardType[row][col] == SOURCE ||
								boardType[row][col] == BATTERY ||
								boardType[swapRow][swapCol] == SOURCE ||
								boardType[swapRow][swapCol] == BATTERY)
							{
								std::cout << "Fixed tiles (S and B) cannot be swapped.\n";
								continue;
							}

							// Check if both tiles are identical in open sides.
							bool identical = true;

							for (int d = 0; d < DIRS; d++)
							{
								bool firstOpen =
									BASE_OPEN[boardType[row][col]]
									[(d - boardRot[row][col] + 4) % 4];

								bool secondOpen =
									BASE_OPEN[boardType[swapRow][swapCol]]
									[(d - boardRot[swapRow][swapCol] + 4) % 4];

								if (firstOpen != secondOpen)
									identical = false;
							}

							if (identical)
							{
								std::cout << "The two tiles are identical.\n";
								continue;
							}

							// Swap tile types.
							temp = boardType[row][col];
							boardType[row][col] = boardType[swapRow][swapCol];
							boardType[swapRow][swapCol] = temp;

							// Swap rotations.
							temp = boardRot[row][col];
							boardRot[row][col] = boardRot[swapRow][swapCol];
							boardRot[swapRow][swapCol] = temp;

							commandAccepted = true;

							std::cout << "OK. Swapped the tiles.\n";
						}

						else
						{
							std::cout << "Unknown command. Type HELP for the list.\n";
							continue;
						}

						// =============================================
						// ACCEPTED MOVE
						// =============================================

						if (commandAccepted)
						{
							movesLeft--;

							std::cout << "Moves remaining: " << movesLeft << "\n";


							// =============================================
							// D6 - CASCADE AND SCORING
							// =============================================

							cascadeStage = 0;
							wonLevel = false;

							// Repeat while a battery is powered, up to 10 stages.
							while (cascadeStage < MAX_STAGES)
							{
								// DUPLICATE BLOCK 1 - BFS NETWORK SEARCH (CASCADE)
								// Repeated BFS logic to recalculate the powered network
								// after each cascade stage.
								// Reset powered cells before every BFS.
								for (int r = 0; r < ROWS; r++)
								{
									for (int c = 0; c < COLS; c++)
										boardPowered[r][c] = false;
								}

								front = 0;
								rear = 0;
								poweredBatteryCount = 0;

								if (sourceRow >= 0 && sourceRow < ROWS &&
									sourceCol >= 0 && sourceCol < COLS)
								{
									boardPowered[sourceRow][sourceCol] = true;
									queueRow[rear] = sourceRow;
									queueCol[rear] = sourceCol;
									rear++;

									while (front < rear)
									{
										int currentRow = queueRow[front];
										int currentCol = queueCol[front];
										front++;

										for (direction = 0; direction < DIRS; direction++)
										{
											neighbourRow = currentRow + ROW_STEP[direction];
											neighbourCol = currentCol + COL_STEP[direction];

											if (neighbourRow >= 0 && neighbourRow < ROWS &&
												neighbourCol >= 0 && neighbourCol < COLS &&
												!boardPowered[neighbourRow][neighbourCol])
											{
												int oppositeDirection = (direction + 2) % 4;
												bool currentOpens = BASE_OPEN[boardType[currentRow][currentCol]]
													[(direction - boardRot[currentRow][currentCol] + 4) % 4];
												bool neighbourOpens = BASE_OPEN[boardType[neighbourRow][neighbourCol]]
													[(oppositeDirection - boardRot[neighbourRow][neighbourCol] + 4) % 4];

												if (currentOpens && neighbourOpens)
												{
													boardPowered[neighbourRow][neighbourCol] = true;
													queueRow[rear] = neighbourRow;
													queueCol[rear] = neighbourCol;
													rear++;
												}
											}
										}
									}
								}
								// Count powered batteries and powered wire tiles.
								poweredBatteryCount = 0;
								poweredTileCount = 0;
								for (int r = 0; r < ROWS; r++)
								{
									for (int c = 0; c < COLS; c++)
									{
										if (boardPowered[r][c])
										{
											if (boardType[r][c] == BATTERY)
												poweredBatteryCount++;
											else if (boardType[r][c] != SOURCE)
												poweredTileCount++;
										}
									}
								}

								if (poweredBatteryCount == 0)
								{
									std::cout << "No circuit yet.\\n";
									break;
								}

								cascadeStage++;
								cascadeMultiplier = cascadeStage;
								if (cascadeMultiplier > MAX_MULTIPLIER)
									cascadeMultiplier = MAX_MULTIPLIER;

								gainedPoints = poweredTileCount * POINTS_PER_TILE * cascadeMultiplier
									+ poweredBatteryCount * POINTS_BATTERY;
								currentScore += gainedPoints;

								std::cout << "\\nCascade stage: " << cascadeStage << "\\n";
								std::cout << "Powered wires: " << poweredTileCount << "\\n";
								std::cout << "Powered batteries: " << poweredBatteryCount << "\\n";
								std::cout << "Points earned: " << gainedPoints << "\\n";
								std::cout << "Total score: " << currentScore << "\\n";

								// Replace powered wires only; keep source and batteries fixed.
								for (int r = 0; r < ROWS; r++)
								{
									for (int c = 0; c < COLS; c++)
									{
										if (boardPowered[r][c] && boardType[r][c] != SOURCE &&
											boardType[r][c] != BATTERY)
										{
											int roll = rand() % 100;
											if (roll < GEN_WEIGHT[0]) boardType[r][c] = STRAIGHT;
											else if (roll < GEN_WEIGHT[0] + GEN_WEIGHT[1]) boardType[r][c] = CORNER;
											else if (roll < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2]) boardType[r][c] = TEE;
											else boardType[r][c] = CROSS;
											boardRot[r][c] = rand() % 4;
										}
									}
								}
							}

							// Win check has priority over running out of moves.
							if (currentScore >= targetScore)
							{
								wonLevel = true;
								int victoryBonus = movesLeft * BONUS_PER_MOVE;
								currentScore += victoryBonus;
								std::cout << "\\nLEVEL COMPLETED!\\n";
								std::cout << "Victory bonus: " << victoryBonus << "\\n";
								std::cout << "Final score: " << currentScore << "\\n";

								// Save a won level in the top-five table.
								// Strictly greater comparison keeps earlier equal scores first.
								int insertAt = 0;
								while (insertAt < scoreCount &&
									scoreValues[insertAt] >= currentScore)
								{
									insertAt++;
								}

								if (insertAt < MAX_SCORES)
								{
									int newCount = scoreCount;
									if (newCount < MAX_SCORES)
										newCount++;

									for (int k = newCount - 1; k > insertAt; k--)
									{
										scoreValues[k] = scoreValues[k - 1];
										scoreLevels[k] = scoreLevels[k - 1];
										strcpy(scoreNames[k], scoreNames[k - 1]);
									}

									scoreValues[insertAt] = currentScore;
									scoreLevels[insertAt] = selectedLevel + 1;
									strcpy(scoreNames[insertAt], playerName);
									scoreCount = newCount;
								}

								levelRunning = false;
							}
							else if (movesLeft <= 0)
							{
								std::cout << "\\nGAME OVER - no moves remaining.\\n";
								std::cout << "Final score: " << currentScore << "\\n";
								levelRunning = false;
							}
						}


					}
				}




			}

			break;
		}

		case 2:
		{
			// HOW TO PLAY
			std::cout << "\n========== HOW TO PLAY ==========\n";

			std::cout << "Connect the Source (S) to a Battery (B).\n";
			std::cout << "Rotate tiles to connect their open sides.\n";
			std::cout << "R row col       = Rotate a tile\n";
			std::cout << "S row col dir   = Swap two tiles\n";
			std::cout << "H               = Get a hint\n";
			std::cout << "HELP            = Show commands\n";
			std::cout << "Q               = Quit the level\n";

			std::cout << "\nPress Enter to continue...";
			std::cin.getline(inputLine, LINE_SIZE);

			if (!std::cin)
			{
				return 0;
			}

			break;
		}

		case 3:
		{
			// HIGH SCORES - MEMORY ONLY
			std::cout << "\n========== HIGH SCORES ==========\n";

			if (scoreCount == 0)
			{
				std::cout << "No levels completed yet.\n";
			}
			else
			{
				for (int i = 0; i < scoreCount; i++)
				{
					std::cout << i + 1 << ". "
						<< scoreNames[i]
						<< " | Score: "
						<< scoreValues[i]
						<< " | Level: "
						<< scoreLevels[i]
						<< "\n";
				}
			}

			std::cout << "\nPress Enter to continue...";
			std::cin.getline(inputLine, LINE_SIZE);

			if (!std::cin)
			{
				return 0;
			}

			break;
		}

		case 0:
		{
			std::cout << "\nThank you for playing "
				<< "Circuit Cascade!\n";

			exitProgram = true;
			break;
		}
		}
	}

	return 0;
}
