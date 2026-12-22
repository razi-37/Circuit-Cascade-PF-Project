#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <limits>
using namespace std;
// ======================== CONSTANTS ========================
const int ROWS = 8, COLS = 8, CELLS = 64;
const int STRAIGHT = 0, CORNER = 1, TEE = 2, CROSS = 3, SOURCE = 4, BATTERY = 5, TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = {
	'I','L','T','X','S','B'
}
;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3, DIRS = 4;
const int ROW_STEP[DIRS] = {
	-1,0,1,0
}
, COL_STEP[DIRS] = {
	0,1,0,-1
}
;
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{
		true,false,true,false
	}
	, {
		true,true,false,false
	}
	, {
		true,true,true,false
	}
	, {
		true,true,true,true
	}
	, {
		true,true,true,true
	}
	, {
		true,true,true,true
	}
}
;
const int MAX_STAGES = 10, MAX_MULTIPLIER = 3, POINTS_PER_TILE = 10, POINTS_BATTERY = 100, BONUS_PER_MOVE = 10, START_TRIES = 500;
const int LEVELS = 3, LEVEL_MOVES[3] = {
	25,22,20
}
, LEVEL_TARGET[3] = {
	400,1000,1800
}
, LEVEL_HINTS[3] = {
	3,3,2
}
;
const char LEVEL_NAME[3][20] = {
	"First Spark","Twin Cells","Power Grid"
}
;
const char LEVEL_LAYOUT[3][ROWS][COLS + 1] = {
	{
		"????????","????????","????????","S??????B","????????","????????","????????","????????"
	}
	,
	{
		"???????B","????????","????????","????????","S???????","????????","????????","???????B"
	}
	,
	{
		"B??????B","????????","????????","???S????","????????","????????","????????","???B????"
	}
}
;
const int MAX_SCORES = 5, NAME_SIZE = 21, LINE_SIZE = 200, MAX_TOKENS = 6, TOKEN_SIZE = 20;
const int GEN_WEIGHT[4] = {
	30,35,25,10
}
;
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
	{
		"I0I2I2L1T0T1L3X2","T3L2I0L3L3L1T1L1","I1L1I2T1L3X2T2L3","S0I1I1I0I1I1I1B0","L1L1T2X3L2X3L1L2","T0L0I0I0L1T0X1L1","I0L0I2L1L0I0I0I0","L2I1X1T0L0L1I0L0"
	}
	,
	{
		"I0I2I2L1T0T1L3X2","T3L2I0L3L3L1T1L1","I1L1I2I1L3X2T2L3","S0I1I1I0I1I1I1B0","L1L1T2X3L2X3L1L2","T0L0I0I0L1T0X1L1","I0L0I2L1L0I0I0I0","L2I1X1T0L0L1I0L0"
	}
	,
	{
		"L3T3L3L3I1L3B0L1","I3X3T1X3L1I2I0X3","I3X3L0I1L3I1I0L3","S0I1I1I0I1I1T2T3","I3T1T3L0L1T2I0X1","I1L0T3L2T0I1I0I0","I1L2L1T0I2I3I0X1","T1T1I0T3L2I0B0L1"
	}
	,
	{
		"T0L3T0I3L2T1I3B0","L2I3I2L3L2L1T2T2","I3X1L3I0L1I2T2X1","L3L3I2L1I3L0I3L0","S0I1L1T1I0L1I2L3","L1T2I0I2L2I1X1L2","L3I1L3L2L0L3L1L3","T1X2T3T3I1L3L1L2"
	}
}
;
// ======================== FUNCTION PROTOTYPES ========================
bool isInside(int r, int c);
bool opensToward(int type, int rot, int dir);
bool isConnected(int t1, int rot1, int t2, int rot2, int dir);
void trimSpaces(char text[]);
void toUpperText(char text[]);
bool parseInt(const char text[], int &value);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
bool isValidName(const char name[]);
bool readLine(char line[], int size);
void readPlayerName(char name[]);
int readMenuChoice(const char *prompt, int low, int high);
int parseDirection(const char token[]);
int randomTile();
void copyBoard(const int source[ROWS][COLS], int dest[ROWS][COLS]);
void startLevel(int level, int board[ROWS][COLS], int rot[ROWS][COLS], bool powered[ROWS][COLS], int &sr, int &sc);
void findNetwork(const int board[ROWS][COLS], const int rot[ROWS][COLS], bool powered[ROWS][COLS], int sr, int sc, int &batteryCount, int &wireCount);
bool checkRotate(const int board[ROWS][COLS], int r, int c);
bool checkSwap(const int board[ROWS][COLS], const int rot[ROWS][COLS], int r, int c, int nr, int nc);
void doRotate(int rot[ROWS][COLS], int r, int c);
void doSwap(int board[ROWS][COLS], int rot[ROWS][COLS], int r, int c, int nr, int nc);
void displayBoard(const int board[ROWS][COLS], const int rot[ROWS][COLS], const bool powered[ROWS][COLS]);
void displayScreen(const char name[], int level, int moves, int total, int score, int target, int hints, const int board[ROWS][COLS], const int rot[ROWS][COLS], const bool powered[ROWS][COLS]);
void showHelp();
void showHowToPlay();
void addHighScore(const char name[], int score, int level, char names[MAX_SCORES][NAME_SIZE], int scores[MAX_SCORES], int levels[MAX_SCORES], int &count);
void showHighScores(const char names[MAX_SCORES][NAME_SIZE], const int scores[MAX_SCORES], const int levels[MAX_SCORES], int count);
bool loadHighScores(char names[MAX_SCORES][NAME_SIZE], int scores[MAX_SCORES], int levels[MAX_SCORES], int &count);
bool saveHighScores(const char names[MAX_SCORES][NAME_SIZE], const int scores[MAX_SCORES], const int levels[MAX_SCORES], int count);
void findHint(const int board[ROWS][COLS], const int rot[ROWS][COLS], int sr, int sc, int &hr, int &hc, int &moveType);
void resolveCascades(int board[ROWS][COLS], int rot[ROWS][COLS], bool powered[ROWS][COLS], int sr, int sc, int &score);
void playLevel(int level, const char name[], char names[MAX_SCORES][NAME_SIZE], int scores[MAX_SCORES], int scoreLevels[MAX_SCORES], int &scoreCount);
// ======================== SMALL HELPERS ========================
bool isInside(int r, int c) {
	return r >= 0 && r < ROWS&&c >= 0 && c < COLS;
}
bool opensToward(int type, int rot, int dir) {
	return BASE_OPEN[type][(dir - rot + 4) % 4];
}
bool isConnected(int t1, int rot1, int t2, int rot2, int dir) {
	return opensToward(t1, rot1, dir) && opensToward(t2, rot2, (dir + 2) % 4);
}
void trimSpaces(char s[]) {
	int a = 0;
	while (s[a] == ' ')a++;
	int b = (int)strlen(s) - 1;
	while (b >= a && s[b] == ' ')b--;
	int j = 0;
	for (int i = a; i <= b; i++)s[j++] = s[i];
	s[j] = '\0';
}
void toUpperText(char s[]) {
	for (int i = 0; s[i]; i++)if (s[i] >= 'a'&&s[i] <= 'z')s[i] = (char)(s[i] - 'a' + 'A');
}
bool parseInt(const char s[], int &v) {
	if (!s[0])return false;
	v = 0;
	for (int i = 0; s[i]; i++) {
		if (s[i]<'0' || s[i]>'9')return false;
		if (v > 1000000)return false;
		v = v * 10 + s[i] - '0';
	}
	return true;
}
int splitTokens(const char line[], char tok[][TOKEN_SIZE]) {
	int i = 0, n = 0;
	while (line[i]) {
		while (line[i] == ' ')i++;
		if (!line[i])break;
		if (n >= MAX_TOKENS)return MAX_TOKENS + 1;
		int j = 0;
		while (line[i] && line[i] != ' ') {
			if (j < TOKEN_SIZE - 1)tok[n][j++] = line[i];
			i++;
		}
		tok[n][j] = '\0';
		toUpperText(tok[n]);
		n++;
	}
	return n;
}
bool isValidName(const char s[]) {
	int len = (int)strlen(s);
	if (len < 1 || len>20)return false;
	bool letter = false;
	for (int i = 0; i < len; i++) {
		char c = s[i];
		if ((c >= 'A'&&c <= 'Z') || (c >= 'a'&&c <= 'z'))letter = true;
		else if (!(c >= '0'&&c <= '9') && c != ' ')return false;
	}
	return letter;
}
bool readLine(char line[], int size) {
	cin.getline(line, size);
	return (bool)cin;
}
void readPlayerName(char name[]) {
	char line[LINE_SIZE];
	do {
		cout << "Enter your name: ";
		if (!readLine(line, LINE_SIZE)) {
			name[0] = '\0';
			return;
		}
		trimSpaces(line);
		if (isValidName(line)) {
			strcpy(name, line);
			break;
		}
		cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
	} while (true);
	cout << "\nWelcome, " << name << "!\n";
}
int readMenuChoice(const char *prompt, int low, int high) {
	char line[LINE_SIZE];
	int value;
	while (true) {
		cout << prompt;
		if (!readLine(line, LINE_SIZE))return low;
		trimSpaces(line);
		if (parseInt(line, value) && value >= low && value <= high)return value;
		cout << "Please enter a number from " << low << " to " << high << ".\n";
	}
}
int parseDirection(const char s[]) {
	if (!strcmp(s, "U") || !strcmp(s, "UP"))return UP;
	if (!strcmp(s, "R") || !strcmp(s, "RIGHT"))return RIGHT;
	if (!strcmp(s, "D") || !strcmp(s, "DOWN"))return DOWN;
	if (!strcmp(s, "L") || !strcmp(s, "LEFT"))return LEFT;
	return -1;
}
int randomTile() {
	int x = rand() % 100;
	if (x < GEN_WEIGHT[0])return STRAIGHT;
	if (x < GEN_WEIGHT[0] + GEN_WEIGHT[1])return CORNER;
	if (x < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])return TEE;
	return CROSS;
}
void copyBoard(const int s[ROWS][COLS], int d[ROWS][COLS]) {
	for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++)d[r][c] = s[r][c];
}
// ======================== BOARD AND NETWORK ========================
void startLevel(int level, int board[ROWS][COLS], int rot[ROWS][COLS], bool powered[ROWS][COLS], int &sr, int &sc) {
	int tries = 0, batteries = 0, wires = 0;
	do {
		tries++;
		sr = sc = -1;
		for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++) {
			char x = LEVEL_LAYOUT[level][r][c];
			if (DEV_TEST >= 1 && DEV_TEST <= 4) {
				char sym = TEST_BOARD[DEV_TEST - 1][r][2 * c];
				rot[r][c] = TEST_BOARD[DEV_TEST - 1][r][2 * c + 1] - '0';
				board[r][c] = STRAIGHT;
				for (int t = 0; t < TILE_TYPES; t++)if (TILE_CODE[t] == sym)board[r][c] = t;
			}
			else if (x == 'S') {
				board[r][c] = SOURCE;
				rot[r][c] = 0;
				sr = r;
				sc = c;
			}
			else if (x == 'B') {
				board[r][c] = BATTERY;
				rot[r][c] = 0;
			}
			else {
				board[r][c] = randomTile();
				rot[r][c] = rand() % 4;
			}
		}
		if (DEV_TEST >= 1 && DEV_TEST <= 4)for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++)if (board[r][c] == SOURCE) {
			sr = r;
			sc = c;
		}
		findNetwork(board, rot, powered, sr, sc, batteries, wires);
	} while (batteries > 0 && tries < START_TRIES);
}
void findNetwork(const int board[ROWS][COLS], const int rot[ROWS][COLS], bool powered[ROWS][COLS], int sr, int sc, int &batteryCount, int &wireCount) {
	int qr[CELLS], qc[CELLS], front = 0, rear = 0;
	batteryCount = wireCount = 0;
	for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++)powered[r][c] = false;
	if (!isInside(sr, sc))return;
	powered[sr][sc] = true;
	qr[rear] = sr;
	qc[rear++] = sc;
	while (front < rear) {
		int r = qr[front], c = qc[front++];
		for (int d = 0; d < DIRS; d++) {
			int nr = r + ROW_STEP[d], nc = c + COL_STEP[d];
			if (isInside(nr, nc) && !powered[nr][nc] && isConnected(board[r][c], rot[r][c], board[nr][nc], rot[nr][nc], d)) {
				powered[nr][nc] = true;
				qr[rear] = nr;
				qc[rear++] = nc;
			}
		}
	}
	for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++)if (powered[r][c]) {
		if (board[r][c] == BATTERY)batteryCount++;
		else if (board[r][c] != SOURCE)wireCount++;
	}
}
bool checkRotate(const int b[ROWS][COLS], int r, int c) {
	return isInside(r, c) && b[r][c] != SOURCE && b[r][c] != BATTERY && b[r][c] != CROSS;
}
bool checkSwap(const int b[ROWS][COLS], const int rot[ROWS][COLS], int r, int c, int nr, int nc) {
	if (!isInside(r, c) || !isInside(nr, nc) || b[r][c] == SOURCE || b[r][c] == BATTERY || b[nr][nc] == SOURCE || b[nr][nc] == BATTERY)return false;
	bool same = true;
	for (int d = 0; d < DIRS; d++)if (opensToward(b[r][c], rot[r][c], d) != opensToward(b[nr][nc], rot[nr][nc], d))same = false;
	return !same;
}
void doRotate(int rot[ROWS][COLS], int r, int c) {
	rot[r][c] = (rot[r][c] + 1) % 4;
}
void doSwap(int b[ROWS][COLS], int rot[ROWS][COLS], int r, int c, int nr, int nc) {
	int t = b[r][c];
	b[r][c] = b[nr][nc];
	b[nr][nc] = t;
	t = rot[r][c];
	rot[r][c] = rot[nr][nc];
	rot[nr][nc] = t;
}
// ======================== DISPLAY ========================
void displayBoard(const int b[ROWS][COLS], const int rot[ROWS][COLS], const bool p[ROWS][COLS]) {
	cout << "    ";
	for (int c = 0; c < COLS; c++)cout << setw(5) << c + 1;
	cout << "\n";
	for (int r = 0; r < ROWS; r++) {
		char cell[3][6];
		for (int line = 0; line < 3; line++) {
			cout << (line == 1 ? " " : "   ");
			if (line == 1)cout << setw(2) << r + 1 << " ";
			else cout << "   ";
			for (int c = 0; c < COLS; c++) {
				for (int x = 0; x < 3; x++) {
					for (int y = 0; y < 5; y++)cell[x][y] = ' ';
					cell[x][5] = '\0';
				}
				for (int d = 0; d < DIRS; d++)if (opensToward(b[r][c], rot[r][c], d)) {
					if (d == UP)cell[0][2] = '|';
					else if (d == RIGHT)cell[1][4] = '-';
					else if (d == DOWN)cell[2][2] = '|';
					else cell[1][0] = '-';
				}
				char centre;
				if (b[r][c] == SOURCE)centre = 'S';
				else if (b[r][c] == BATTERY)centre = 'B';
				else if (p[r][c])centre = '*';
				else if (b[r][c] == STRAIGHT)centre = (rot[r][c] % 2 == 0 ? '|' : '-');
				else centre = '+';
				cell[1][2] = centre;
				cout << cell[line];
			}
			cout << "\n";
		}
		cout << "\n";
	}
}
void displayScreen(const char name[], int level, int moves, int total, int score, int target, int hints, const int b[ROWS][COLS], const int rot[ROWS][COLS], const bool p[ROWS][COLS]) {
	cout << "\n============================================\n             CIRCUIT CASCADE\n============================================\n";
	cout << "Player: " << name << "\nLevel: " << LEVEL_NAME[level] << "\nMoves: " << moves << "/" << total << "\nScore: " << score << "/" << target << "\nHints: " << hints << "\n============================================\n\n";
	displayBoard(b, rot, p);
	cout << "============================================\nCommands: R row col | S row col dir | H | HELP | Q\n============================================\n";
}
void showHelp() {
	cout << "\nR row col       = Rotate tile\nS row col dir   = Swap tile\nH               = Hint\nHELP            = Show commands\nQ               = Quit level\n";
}
void showHowToPlay() {
	cout << "\n========== HOW TO PLAY ==========\nConnect the Source (S) to a Battery (B).\nRotate tiles to connect their open sides.\nR row col = Rotate a tile\nS row col dir = Swap two tiles\nH = Get a hint\nHELP = Show commands\nQ = Quit the level\n\nPress Enter to continue...";
	char line[LINE_SIZE];
	readLine(line, LINE_SIZE);
}
// ======================== HIGH SCORES ========================
void addHighScore(const char name[], int score, int level, char names[MAX_SCORES][NAME_SIZE], int scores[MAX_SCORES], int levels[MAX_SCORES], int &count) {
	int at = 0;
	while (at < count&&scores[at] >= score)at++;
	if (at >= MAX_SCORES)return;
	int newCount = (count < MAX_SCORES ? count + 1 : MAX_SCORES);
	for (int i = newCount - 1; i > at; i--) {
		scores[i] = scores[i - 1];
		levels[i] = levels[i - 1];
		strcpy(names[i], names[i - 1]);
	}
	strcpy(names[at], name);
	scores[at] = score;
	levels[at] = level;
	count = newCount;
}
bool saveHighScores(const char names[MAX_SCORES][NAME_SIZE], const int scores[MAX_SCORES], const int levels[MAX_SCORES], int count) {
	ofstream out("highscores.txt");
	if (!out)return false;
	out << count << '\n';
	for (int i = 0; i < count; i++)out << names[i] << '\n' << scores[i] << ' ' << levels[i] << '\n';
	return (bool)out;
}
bool loadHighScores(char names[MAX_SCORES][NAME_SIZE], int scores[MAX_SCORES], int levels[MAX_SCORES], int &count) {
	ifstream in("highscores.txt");
	count = 0;
	if (!in)return true;
	int n;
	if (!(in >> n) || n<0 || n>MAX_SCORES) {
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
		return false;
	}
	in.ignore(numeric_limits<streamsize>::max(), '\n');
	char tempNames[MAX_SCORES][NAME_SIZE] = {
	}
	;
	int tempScores[MAX_SCORES] = {
	}
	, tempLevels[MAX_SCORES] = {
	}
	;
	for (int i = 0; i < n; i++) {
		char nm[LINE_SIZE];
		if (!in.getline(nm, LINE_SIZE)) {
			cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
			return false;
		}
		trimSpaces(nm);
		int sc, lv;
		if (!isValidName(nm) || strlen(nm) >= NAME_SIZE || !(in >> sc >> lv) || sc < 0 || lv<1 || lv>LEVELS) {
			cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
			return false;
		}
		in.ignore(numeric_limits<streamsize>::max(), '\n');
		strcpy(tempNames[i], nm);
		tempScores[i] = sc;
		tempLevels[i] = lv;
	}
	char extra[LINE_SIZE];
	while (in.getline(extra, LINE_SIZE))if (strlen(extra) > 0) {
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
		return false;
	}
	for (int i = 0; i < n; i++)addHighScore(tempNames[i], tempScores[i], tempLevels[i], names, scores, levels, count);
	return true;
}
void showHighScores(const char names[MAX_SCORES][NAME_SIZE], const int scores[MAX_SCORES], const int levels[MAX_SCORES], int count) {
	cout << "\n========== HIGH SCORES ==========\n";
	if (!count)cout << "No levels completed yet.\n";
	else for (int i = 0; i < count; i++)cout << i + 1 << ". " << names[i] << " | Score: " << scores[i] << " | Level: " << levels[i] << "\n";
	cout << "\nPress Enter to continue...";
	char line[LINE_SIZE];
	readLine(line, LINE_SIZE);
}
// ======================== HINT ========================
void findHint(const int board[ROWS][COLS], const int rot[ROWS][COLS], int sr, int sc, int &hr, int &hc, int &moveType) {
	bool base[ROWS][COLS];
	int bc, bw;
	findNetwork(board, rot, base, sr, sc, bc, bw);
	int baseCount = bw, best = -1;
	hr = hc = moveType = -1;
	for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++)for (int mt = 0; mt < 3; mt++) {
		int nr = r + (mt == 2), nc = c + (mt == 1);
		if (mt == 0 && !checkRotate(board, r, c))continue;
		if (mt != 0 && !checkSwap(board, rot, r, c, nr, nc))continue;
		int tb[ROWS][COLS], tr[ROWS][COLS];
		bool tp[ROWS][COLS];
		copyBoard(board, tb);
		copyBoard(rot, tr);
		if (mt == 0)tr[r][c] = (tr[r][c] + 1) % 4;
		else doSwap(tb, tr, r, c, nr, nc);
		int batteries, wires;
		findNetwork(tb, tr, tp, sr, sc, batteries, wires);
		if (batteries > 0) {
			hr = r;
			hc = c;
			moveType = mt;
			return;
		}
		if (wires - baseCount > best) {
			best = wires - baseCount;
			hr = r;
			hc = c;
			moveType = mt;
		}
	}
}
// ======================== CASCADE AND LEVEL ========================
void resolveCascades(int board[ROWS][COLS], int rot[ROWS][COLS], bool powered[ROWS][COLS], int sr, int sc, int &score) {
	for (int stage = 1; stage <= MAX_STAGES; stage++) {
		int batteries, wires;
		findNetwork(board, rot, powered, sr, sc, batteries, wires);
		if (!batteries) {
			cout << "No circuit yet.\n";
			break;
		}
		int mult = (stage > MAX_MULTIPLIER ? MAX_MULTIPLIER : stage);
		int gained = wires * POINTS_PER_TILE*mult + batteries * POINTS_BATTERY;
		score += gained;
		cout << "\nCascade stage: " << stage << "\nPowered wires: " << wires << "\nPowered batteries: " << batteries << "\nPoints earned: " << gained << "\nTotal score: " << score << "\n";
		for (int r = 0; r < ROWS; r++)for (int c = 0; c < COLS; c++)if (powered[r][c] && board[r][c] != SOURCE && board[r][c] != BATTERY) {
			board[r][c] = randomTile();
			rot[r][c] = rand() % 4;
		}
	}
}
void playLevel(int level, const char name[], char names[MAX_SCORES][NAME_SIZE], int scores[MAX_SCORES], int scoreLevels[MAX_SCORES], int &scoreCount) {
	int board[ROWS][COLS], rot[ROWS][COLS];
	bool powered[ROWS][COLS];
	int sr, sc;
	startLevel(level, board, rot, powered, sr, sc);
	int moves = LEVEL_MOVES[level], total = moves, target = LEVEL_TARGET[level], hints = LEVEL_HINTS[level], score = 0;
	bool running = true;
	while (running) {
		int batteries, wires;
		findNetwork(board, rot, powered, sr, sc, batteries, wires);
		displayScreen(name, level, moves, total, score, target, hints, board, rot, powered);
		char line[LINE_SIZE], tok[MAX_TOKENS][TOKEN_SIZE];
		cout << "\nEnter command: ";
		if (!readLine(line, LINE_SIZE))return;
		int n = splitTokens(line, tok);
		if (n == 0) {
			cout << "Type a command. HELP shows the list.\n";
			continue;
		}
		if (n > MAX_TOKENS) {
			cout << "Too many command words.\n";
			continue;
		}
		if (!strcmp(tok[0], "HELP")) {
			if (n == 1)showHelp();
			else cout << "Usage: HELP\n";
			continue;
		}
		if (!strcmp(tok[0], "H") || !strcmp(tok[0], "HINT")) {
			if (n != 1)cout << "Usage: H\n";
			else if (hints <= 0)cout << "No hints left.\n";
			else {
				hints--;
				int hr, hc, mt;
				findHint(board, rot, sr, sc, hr, hc, mt);
				if (hr < 0)cout << "No single move helps the powered network.\n";
				else if (mt == 0)cout << "Hint: R " << hr + 1 << " " << hc + 1 << "\n";
				else cout << "Hint: S " << hr + 1 << " " << hc + 1 << " " << (mt == 1 ? "R" : "D") << "\n";
			}
			continue;
		}
		if (!strcmp(tok[0], "Q") || !strcmp(tok[0], "QUIT")) {
			if (n != 1) {
				cout << "Usage: Q\n";
				continue;
			}
			char ans[LINE_SIZE];
			cout << "Quit this level? Your score will not be saved. (Y/N): ";
			if (!readLine(ans, LINE_SIZE))return;
			toUpperText(ans);
			trimSpaces(ans);
			if (!strcmp(ans, "Y") || !strcmp(ans, "YES")) {
				cout << "Returning to main menu.\n";
				running = false;
			}
			else cout << "OK. Back to the game.\n";
			continue;
		}
		bool accepted = false;
		if (!strcmp(tok[0], "R") || !strcmp(tok[0], "ROTATE")) {
			int r, c;
			if (n != 3 || !parseInt(tok[1], r) || !parseInt(tok[2], c)) {
				cout << "Usage: R row col.\n";
				continue;
			}
			r--;
			c--;
			if (!isInside(r, c)) {
				cout << "Row and column must be 1 to 8.\n";
				continue;
			}
			if (board[r][c] == SOURCE || board[r][c] == BATTERY) {
				cout << "That tile is fixed and cannot be rotated.\n";
				continue;
			}
			if (board[r][c] == CROSS) {
				cout << "A cross looks the same in every direction.\n";
				continue;
			}
			doRotate(rot, r, c);
			accepted = true;
			cout << "OK. Rotated the tile at row " << r + 1 << ", column " << c + 1 << ".\n";
		}
		else if (!strcmp(tok[0], "S") || !strcmp(tok[0], "SWAP")) {
			int r, c;
			if (n != 4 || !parseInt(tok[1], r) || !parseInt(tok[2], c)) {
				cout << "Usage: S row col U/D/L/R.\n";
				continue;
			}
			int d = parseDirection(tok[3]);
			r--;
			c--;
			if (!isInside(r, c) || d < 0) {
				cout << "Usage: S row col U/D/L/R.\n";
				continue;
			}
			int nr = r + ROW_STEP[d], nc = c + COL_STEP[d];
			if (!isInside(nr, nc)) {
				cout << "Both tiles must be on the board.\n";
				continue;
			}
			if (board[r][c] == SOURCE || board[r][c] == BATTERY || board[nr][nc] == SOURCE || board[nr][nc] == BATTERY) {
				cout << "Fixed tiles (S and B) cannot be swapped.\n";
				continue;
			}
			if (!checkSwap(board, rot, r, c, nr, nc)) {
				cout << "The two tiles are identical.\n";
				continue;
			}
			doSwap(board, rot, r, c, nr, nc);
			accepted = true;
			cout << "OK. Swapped the tiles.\n";
		}
		else {
			cout << "Unknown command. Type HELP for the list.\n";
			continue;
		}
		if (accepted) {
			moves--;
			cout << "Moves remaining: " << moves << "\n";
			resolveCascades(board, rot, powered, sr, sc, score);
			if (score >= target) {
				int bonus = moves * BONUS_PER_MOVE;
				score += bonus;
				cout << "\nLEVEL COMPLETED!\nVictory bonus: " << bonus << "\nFinal score: " << score << "\n";
				addHighScore(name, score, level + 1, names, scores, scoreLevels, scoreCount);
				if (!saveHighScores(names, scores, scoreLevels, scoreCount))cout << "Warning: could not save highscores.txt.\n";
				running = false;
			}
			else if (moves <= 0) {
				cout << "\nGAME OVER - no moves remaining.\nFinal score: " << score << "\n";
				running = false;
			}
		}
	}
}
// ======================== MAIN ========================
int main() {
	srand((unsigned)time(0));
	char playerName[NAME_SIZE];
	char scoreNames[MAX_SCORES][NAME_SIZE] = {
	}
	;
	int scoreValues[MAX_SCORES] = {
	}
	, scoreLevels[MAX_SCORES] = {
	}
	, scoreCount = 0;
	readPlayerName(playerName);
	if (playerName[0] == '\0')return 0;
	loadHighScores(scoreNames, scoreValues, scoreLevels, scoreCount);
	int choice;
	do {
		cout << "\n=================================\n       CIRCUIT CASCADE\n=================================\n1. Play\n2. How to Play\n3. High Scores\n0. Exit\n";
		choice = readMenuChoice("Choose: ", 0, 3);
		if (choice == 1) {
			int level;
			do {
				cout << "\n========== SELECT LEVEL ==========\n";
				for (int i = 0; i < LEVELS; i++)cout << i + 1 << ". " << LEVEL_NAME[i] << "\n";
				cout << "0. Back to Main Menu\n";
				level = readMenuChoice("Choose level: ", 0, LEVELS);
				if (level > 0)playLevel(level - 1, playerName, scoreNames, scoreValues, scoreLevels, scoreCount);
			} while (level != 0);
		}
		else if (choice == 2)showHowToPlay();
		else if (choice == 3)showHighScores(scoreNames, scoreValues, scoreLevels, scoreCount);
	} while (choice != 0);
	cout << "\nThank you for playing Circuit Cascade!\n";
	return 0;
}
