// HerrimanProgramming3Final.cpp : This file contains the 'main' function. Program execution begins and ends there.
//Chris Herriman Jr
//Due 12/4/2026
//Programming 3 (Data Structures) Final Project

#include <iostream>
#include <stdexcept> //Standard exceptions
#include <deque> //Double ended queue
#include <string> //Safety precaution
#include <vector> //Dynamically sized arrays (essentially a list from Python that requires specific types, or a Java ArrayList)
#include <array> //Used for items with a set size like teams. Also used because traditional arrays cannot be returned by functions
using namespace std; //Removes the need to constantly write std::

//Classes
class Bowler;
class Team;

//Global Constants
const int TEAM_SIZE = 4;
const int MAX_SCORE = 300;

//Global Variables
int bowlerCount = 0; //Counts the number of bowlers to give each bowler their own unique ID
int teamCount = 0; //Counts the number of teams to give each team their own unique ID

//Global Vectors
vector<Bowler> bowlerList; //List of all bowlers
vector<Team> teamList; //List of all teams

//Prototypes
void createBowler();
void createTeam();

// Bowler Class
class Bowler {

    private:
        //Private Variables
        const int MAX_SCORES = 21; //Based on the USBC minimum of your last 21 games 

        int bowlerId; //The bowler's unique ID based on the number of bowlers in the league
        string name; //Bowler's name
        deque<int> scores; //First in first out with the index functionality of a list. Used to calculate average
        int average; //Calculated average based on the bowler's last 21 games


        //Private Methods
        void updateAverage() {
            if (scores.empty()) { average = 0; return; } //Sets average to 0 if there are no scores

            //Calculates average based on the scores in the deque
            int runningTotal = 0;
            for (int i = 0; i < scores.size(); i++) {
                runningTotal += scores[i];
            }
            average = runningTotal / scores.size();
        }

    //Public methods
    public: 
        //Constructor
        Bowler(string n) {
            name = n;
            bowlerCount++; //Increments the number of bowlers before applying the ID
            bowlerId = bowlerCount;
            updateAverage();
        }

        //Setters
        void setName(string n) { name = n; }

        //Getters
        int getBowlerId() { return bowlerId; }
        string getName() { return name; }
        int getAverage() { return average; }
        deque<int> getScores() { return scores; }

        //Methods
        
        //Adds a score and automatically updates the average
        void addScore(int s) {
            scores.push_back(s);
            if (scores.size() > MAX_SCORES) {
                scores.pop_front();
            }
            updateAverage();
        }
};



//Team Class
class Team {

    private:
        //Private Variables
        int teamId; //Unique identifier for teams determined by teamCount
        string teamName;
        array<int,TEAM_SIZE> teamMembers; //4 Bowler Teams. Uses bowlerId as the stored value to avoid storing entire bowlers in Team


    public:
        //Constructor. Copies team into teamMembers
        Team(string name, array<int,TEAM_SIZE> team) {
            teamCount++; //Increments the number of teams before applying the ID
            teamId = teamCount;
            teamName = name;
            teamMembers = team;
        }

        //Getters
        int getTeamId() { return teamId; }
        string getTeamName() { return teamName; }
        array<int, TEAM_SIZE> getTeamMembers() { return teamMembers; }

        //Setters
        void setTeamName(string n) { teamName = n; }

        //Methods

        //Replaces a specific member of the team
        bool replaceTeamMember(int newBowlerId, int oldBowlerId) {
            //Temporary variables for the function
            bool validReplacement = false; //Flag for if the replacement is valid
            int replacementIndex; //Remembers the valid index for the replacement

            for (int i = 0; i < teamMembers.size(); i++) {
                if (teamMembers[i] == newBowlerId) { return false; } //Checks if the new bowler is already on the team

                //Saves the replacement index and marks the replacement as valid assuming the new bowler isn't elsewhere in the array
                if (teamMembers[i] == oldBowlerId) {
                    replacementIndex = i;
                    validReplacement = true;
                }
            }
            //If the replacement is valid, the new bowler is added into the team in the place of the old bowler
            if(validReplacement){
                teamMembers[replacementIndex] = newBowlerId;
            }
            return validReplacement; //Returns true or false depending on if the function replaced the team member properly
        }

};



int main()
{
    string state = "start";
    string choice;
    cout << "Welcome to the Herriman Bowling Management System \n";
    while (true) 
    {
        if (state == "start") 
        {
            
            cout << "\nWhat would you like to do?\n";
            cout << "1) Add New Bowler\n";
            cout << "2) Create New Team\n";

            //Gets user input and validates it
            while (true) {
                cin >> choice;
                if (choice == "1") { createBowler(); break; }
                if (choice == "2") { createTeam(); break; }
            }

        }
    }
}


void createBowler() {
    string bowlerName;
    cout << "What is the bowler's name?\n";
    cin >> bowlerName;
    bowlerList.push_back(Bowler(bowlerName));
}

void createTeam() {
    if (bowlerList.size() < TEAM_SIZE) { cout << "Not Enough Bowlers Registered\n"; return; }

    cout << "What is the team name?\n";
    string name;
    cin >> name;

    cout << "Enter The IDs for the " << TEAM_SIZE << " bowlers on the team\n";

    array<int,TEAM_SIZE> team;
    int newBowler;
    string newBowlerInput;
    bool validInput;
    string bowlerVerification;
    bool acceptedBowler;

    for (int i = 0; i < TEAM_SIZE; i++) {
        validInput = false;
        while (!validInput) {
            cin >> newBowlerInput;

            //Makes sure the input is a number
            try { newBowler = stoi(newBowlerInput); validInput = true; }
            catch(const invalid_argument&) {cout << "Invalid input. Please only input numbers\n";}
            catch (const out_of_range&) {cout << "There is no bowler with that ID Number\n"; }

            //Makes sure the bowler is not already on the team
            if (validInput) {
                for (int b = 0; b < i; b++) {
                    if (team[b] == newBowler) { validInput = false; cout << "That bowler is already on the team\n"; break; }
                }
            }

            //Makes sure the input is an existing bowler
            if (validInput) {
                validInput = false;
                for (int b = 0; b < bowlerList.size(); b++) {                  
                    if (bowlerList[b].getBowlerId() == newBowler) {
                        validInput = true;
                        cout << "You want to add " << bowlerList[b].getName() << " to team " << name << "? (y/n)\n";
                        while (true) {
                            cin >> bowlerVerification;
                            if (bowlerVerification == "y" || bowlerVerification == "Y" || bowlerVerification == "n" || bowlerVerification == "N") { break; }
                            cout << "Please input y or n\n";
                        }
                        if (bowlerVerification == "y" || bowlerVerification == "Y") {
                            acceptedBowler = true;
                            team[i] = newBowler;
                            break;
                        }
                        acceptedBowler = false;
                        break;
                    }
                }
                if (!validInput) { cout << "There is no bowler with that ID Number\n"; }
                else if(!acceptedBowler) { validInput = false; }
            }
            
        }
        
    }
    teamList.push_back(Team(name, team));
}