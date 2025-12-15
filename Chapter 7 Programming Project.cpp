// Chapter 7 Programming Project.cpp : This file contains the 'main' function. Program execution begins and ends there
// 
//

#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

void getTeams(const string& filename, vector<string>& teams);
int findWinner(const string& team, const vector<string>& winners);

int main()
{


	vector<string> teams;
	vector<string> winners;

	getTeams("Teams.txt", teams);
	getTeams("WorldSeriesWinners.txt", winners);

	cout << "Teams that have won the World Series at lease once. \n";

	for (const string& t : teams) {
		cout << t << "\n";


	}

	cout << "--------------------------------\n";

	string userTeam;
	cout << "Enter a team name to see how many World Series wins (1903-2012). \n";
	cout << "Type \"quit\" to stop.\n\n";

	cout << "Team Name: ";
	getline(cin, userTeam);

	while (userTeam != "quit") {
		int count = findWinner(userTeam, winners);

		cout << userTeam << " won the World Series " << count << " time(s) from 1903 to 2012.\n\n";

		cout << "team name (or \"quit\"): ";
		getline(cin, userTeam);
	}

	cout << "Thank you for using the World Series winner checker. Goodbye!\n";



	return 0;
}

	void getTeams(const string& filename, vector<string>&teams)
	{
		ifstream inputFile(filename);

		if (!inputFile) 
		{
			cerr << "Error opening file: " << filename << endl;
			exit(1);
		}

		string name;
		while (getline(inputFile, name)) 
		{
			if (!name.empty()) 
			{
				teams.push_back(name);
			}
		}
		inputFile.close();
	}

	int findWinner(const string& team, const vector<string>& winners) 
	{
		int count = 0;
		
		for (const string& winner : winners) {
			if (winner == team) {
				count++;
			}
		}
		return count;
	}


