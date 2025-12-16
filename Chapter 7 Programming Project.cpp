// Chapter 7 Programming Project.cpp : This file contains the 'main' function. Program execution begins and ends there
// This program grades a multiple-choice exam by comparing a student's answers to an answer key.

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>

using namespace std;


const int NUM_QUESTIONS = 20;

void getAnswers(const string& filename, char answers[]);
int gradeExam(const char key[], const char student[],
	int missedQuestions[], char missedPairs[][2]);
void writeReport(const int missedQuestions[], const char missedPairs[][2], int numMissed);


int main()
{

    char key[NUM_QUESTIONS];
    char student[NUM_QUESTIONS];

    int missedQuestions[NUM_QUESTIONS];
    char missedPairs[NUM_QUESTIONS][2];

	getAnswers("CorrectAnswers.txt", key); // Read the answer key
	getAnswers("StudentAnswers.txt", student); // Read the student's answers

    int numMissed = gradeExam(key, student, missedQuestions, missedPairs);
    writeReport(missedQuestions, missedPairs, numMissed);

    return 0;



}

void getAnswers(const string& filename, char answers[])
{
  ifstream inputFile(filename);

    
        if (!inputFile)
        {
               cerr << "Error opening file: " << filename << endl;
               exit(1);
        }
    

        char ans;
        int i = 0;

        while (i < NUM_QUESTIONS && (inputFile >> ans))
        {
           ans = toupper(static_cast<unsigned char>(ans));
           answers[i] = ans;
            i++;
        }

            if (i < NUM_QUESTIONS)
            {
                cerr << "Error: Not enough answers in file: " << filename << endl;
                exit(1);
            }

                inputFile.close();
}

int gradeExam(const char key[], const char student[],
    int missedQuestions[], char missedPairs[][2])
{
    int numMissed = 0;
    for (int i = 0; i < NUM_QUESTIONS; i++)
    {
        if (student[i] != key[i])
        {
            missedQuestions[numMissed] = i + 1;
            missedPairs[numMissed][0] = key[i];
            missedPairs[numMissed][1] = student[i];
            numMissed++;
        }
    }
    return numMissed;
} 

void writeReport(const int missedQuestions[], const char missedPairs[][2], int numMissed)
{
	int numCorrect = NUM_QUESTIONS - numMissed;
	double percent = (static_cast<double>(numCorrect) / NUM_QUESTIONS) * 100.0;
	bool passed = (percent >= 70.0);

	cout << "-------------------------EXAM REPORT-------------------------" << endl;
    cout << "Correct Answers : " << numCorrect << "/" << NUM_QUESTIONS << "\n";
	cout << "Missed Answers  : " << numMissed << "\n";
	cout << fixed << setprecision(2);
	cout << "Percentage      : " << percent << "%\n";
	cout << "Result          : " << (passed ? "Passed" : "Failed") << "\n";
	cout << "------------------------------------------------------------" << endl;

    if (numMissed == 0)
    {
		cout << "Congratulations! You answered all questions correctly." << endl;
		return;

    }

    cout << " --------------------------------------\n";

    for (int i = 0; i < numMissed; i++)
    {
        cout << left << setw(12) << missedQuestions[i]
			<< setw(16) << missedPairs[i][0]
			<< setw(16) << missedPairs[i][1] << "\n";
        }
	cout << " --------------------------------------\n";


    
}




