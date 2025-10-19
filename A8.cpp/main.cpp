#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream> //input output file stream
#include <limits> //used for input buffer
#include <cstdio> //used for c functions so I could carry in some stuff from A5
using namespace std;

//class to model player
class Player {
public:
	string name;
	int num_guesses;

	Player() : name(""), num_guesses(0) {}
	Player(string nm, int ng) : name(nm), num_guesses(ng) {};
};

//class for the leaderboard
class LeaderBoard
{
public:
	LeaderBoard();
	void InsertPlayer(const Player& player);
	void Display() const;
	void Read(const string& file);
	void Save(const string& file) const;
private:
	static const int NUM_LEADERS = 5;
	Player leaders[NUM_LEADERS];
	int leaderCount;
};

LeaderBoard::LeaderBoard() : leaderCount(0) {}

//functions from leaderboard:
void LeaderBoard::InsertPlayer(const Player& player) {
	//handle leaderboard...
	if (leaderCount < NUM_LEADERS) {
		leaders[leaderCount]= player;
		leaderCount++;
	}
	else {
		//replace worst if new score is better
		int worstIndex = 0;
		for (int i = 1; i < leaderCount; i++) {
			if (leaders[i].num_guesses > leaders[worstIndex].num_guesses)
				worstIndex = i;
		}
		if (player.num_guesses < leaders[worstIndex].num_guesses) {
			leaders[worstIndex] = player;
		}
		else {
			return;
		}
	}
	//sort
	for (int i = 0; i < leaderCount - 1; i++) {
		for (int j = i + 1; j < leaderCount; j++) {
			if (leaders[j].num_guesses < leaders[i].num_guesses) {
				Player tmp = leaders[i];
				leaders[i] = leaders[j];
				leaders[j] = tmp;
			}
		}
	}
}
void LeaderBoard::Display() const{
	std::cout << "Here are the current leaders:\n";
	for (int i = 0; i < leaderCount; i++) {
		cout << leaders[i].name << " made " << leaders[i].num_guesses << " guesses\n";
	}
	std::cout << "Leaderboard length: " << leaderCount << "\n";
}
void LeaderBoard::Read(const string& file) {
	ifstream in(file);
	leaderCount = 0;
	while (in >> leaders[leaderCount].name >> leaders[leaderCount].num_guesses) {
		leaderCount++;
		if (leaderCount >= NUM_LEADERS) break;
	}
	in.close();
}
void LeaderBoard::Save(const string& file) const {
	FILE* fp = fopen(file.c_str(), "w");
	if (fp) {
		for (int i = 0; i < leaderCount; i++) {
			fprintf(fp, "%s %d\n", leaders[i].name.c_str(), leaders[i].num_guesses);
		}
		fclose(fp);
	}
}

int GetGuess()
{
	int guess;
	while (1) {
		cout << "Guess a value between 10 and 100:";
		if (std::cin >> guess && guess >= 10 && guess <= 100) {
			while (getchar() != '\n'); // clear buffer
			return guess;
		}
		else {
			while (getchar() != '\n'); // clear buffer
			cout << "Make sure your guess is between 10 and 100: ";
		}
	}
}

//Guessing game
Player PlayGuessingGame()
{
	// Generate a random number between 10 and 100 and find its square root
	srand((unsigned int)time(NULL)); // Seed rand with current time
	int guesses = 0;
	int numberToGuess = rand() % 91 + 10;
	double squareRoot = sqrt(numberToGuess);
	std::string playerName;

	//begin game by getting player name
	std::cout << "Please enter your name to start:";
	std::cin >> playerName;
	std::cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer

	std::cout << squareRoot << " is the square root of what number?\n";

	bool done = false;
	while (1)
	{
		int guess = GetGuess();
		guesses++;
		if (guess < numberToGuess) {
			std::cout << "Too low, guess again: \n";
		}
		else if (guess > numberToGuess) {
			std::cout << "Too high, guess again: \n";
		}
		else
			break;
	}
	std::cout << "You got it, baby!\n";
	std::cout << "You made " << guesses << " guesses.\n";
	return Player(playerName, guesses);
}

int main()
{
	LeaderBoard leaderboard;
	string file = "C:\\Users\\Phoenix Yoder\\Documents\\CollegeV2\\Sem3\\A8file";

	leaderboard.Read(file);
	cout << "Welcome! Press 'q' to quit or any other key to continue:\n";
	char c;
	bool game_over = false;
	cin >> c;
	while (!game_over)
	{
		if (c == 'q'){
			game_over = true;
			leaderboard.Save(file);
			cout << "Bye Bye!\n";
		}
		else{
			Player current_player = PlayGuessingGame();
			leaderboard.InsertPlayer(current_player);
			leaderboard.Save(file);
			leaderboard.Display();

			cout << "\nPlay again? Press 'q' to quit or any other key to continue:\n";
			cin >> c;
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //clear newline
		}
	}
	return 0;
}