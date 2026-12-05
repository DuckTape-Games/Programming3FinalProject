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
#include <algorithm> //Used for sorting algorithms
#include <fstream> //Used for reading and writing files
using namespace std; //Removes the need to constantly write std::

//Class Forward Declarations
class Bowler;
class Team;

//Global Constants
const int TEAM_SIZE = 4; //Standard 4 bowler teams
const int GAME_MAX_SCORE = 300; //The highest game you can bowl
const int MAX_SCORES = 21; //Based on the USBC minimum of your last 21 games 


//Global Variables
int bowlerCount = 0; //Counts the number of bowlers to give each bowler their own unique ID
int teamCount = 0; //Counts the number of teams to give each team their own unique ID

//Global Vectors
vector<Bowler> bowlerList; //List of all bowlers
vector<Team> teamList; //List of all teams

//Prototypes
void createBowler();
void editBowler();
void viewBowlers();
void removeBowler();

void createTeam();
void editTeam();
void viewTeams();
void removeTeam();

void rankBowlers();
void rankTeams();

void saveBowlers();
void saveTeams();
void loadBowlers();
void loadTeams();

// Bowler Class
class Bowler {

    private:
        //Private Variables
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

        //Constructor for loading a previously registered bowler
        Bowler(string n, int id, deque<int> savedScores) {
            name = n;
            bowlerId = id;
            scores = savedScores;

            //Makes sure future bowlers are given unique IDs
            if (id > bowlerCount) { bowlerCount = id; }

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

        //Lets the user modify a specific score
        void editScore(int score, int scoreIndex) {
            scores[scoreIndex] = score;
            updateAverage();
        }

        //Custom toString method
        string toString() {
            string returnString = "ID: " + to_string(bowlerId);
            returnString += "\nName: " + name;
            returnString += "\nLast " + to_string(scores.size()) + " Games: ";
            for (int i = 0; i < scores.size(); i++) { returnString += to_string(scores[i]) + ", "; } //Gets all the scores the bowler has in scores
            returnString += "\nAverage: " + to_string(average) + "\n";

            return returnString;
        }

        //Lists all the scores with a numeric index
        string listScores() {
            if (scores.size() == 0) { return "This bowler has no recorded scores\n"; }
            string allScores = "";
            for (int i = 0; i < scores.size(); i++) {
                allScores += to_string(i + 1) + ": " + to_string(scores[i]) + "\n";
            }
            return allScores;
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

        //Constructor for loading a previously registered team
        Team(string name, int id, array<int, TEAM_SIZE> team) {
            teamName = name;
            teamId = id;
            teamMembers = team;

            //Makes sure future teams are given unique IDs
            if (id > teamCount) { teamCount = id; }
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

        //Custom toString method
        string toString() {
            string returnString = "Team Name: " + teamName;
            returnString += "\nTeam ID: " + to_string(teamId);
            returnString += "\nTeam Members:\n";
            for (int i = 0; i < teamMembers.size(); i++) {
                for (int b = 0; b < bowlerList.size(); b++) {
                    if (teamMembers[i] == bowlerList[b].getBowlerId()) { returnString += bowlerList[b].toString(); break; }
                }
            }
            return returnString;
        }

        //Gets the combined team average
        int getAverage() {
            int teamAverage = 0; //Running total of each bowler's average

            //Loops through each member of the team
            for (int i = 0; i < teamMembers.size(); i++) {

                //Loops through the entire bowler list to find the specific bowler
                for (int b = 0; b < bowlerList.size(); b++) {
                    if (bowlerList[b].getBowlerId() == teamMembers[i]) {
                        teamAverage += bowlerList[b].getAverage(); //Adds the bowler's average to the combined team average
                        break; //Stops searching once the bowler has been found
                    }
                }
            }

            return teamAverage;
        }

};

///////////////////////////////////////////////////////////////////////////////////////
//////////////////Main Method. Contains the primary menu management////////////////////
///////////////////////////////////////////////////////////////////////////////////////
int main()
{
    //Loads previously saved league information
    loadBowlers();
    loadTeams();
    string choice; //User menu navigation choices
    cout << "Welcome to the Herriman Bowling Management System \n";
    while (true) 
    {
        //Main menu
        cout << "\nWhat would you like to manage?\n";
        cout << "1) Bowler\n";
        cout << "2) Team\n";
        cout << "3) Bowler Rankings\n";
        cout << "4) Team Rankings\n";
        cout << "5) Close App \n";

        //Gets user input and validates it
        while (true) 
        {
            cin >> choice;
            //Bowler management
            if (choice == "1") 
            { 
                cout << "\nWhat would you like to do to the bowlers?\n";
                cout << "1) Add Bowler\n";
                cout << "2) Remove Bowler\n";
                cout << "3) Edit Bowler\n";
                cout << "4) View Bowlers\n";

                while (true) 
                {
                    cin >> choice;
                    if (choice == "1") { createBowler(); break; }
                    if (choice == "2") { removeBowler(); break; }
                    if (choice == "3") { editBowler(); break; }
                    if (choice == "4") { viewBowlers(); break; }
                }
                break; 
            }

            //Team management
            if (choice == "2") 
            { 
                cout << "\nWhat would you like to do to the teams?\n";
                cout << "1) Add Team\n";
                cout << "2) Remove Team\n";
                cout << "3) Edit Teams\n";
                cout << "4) View Teams\n";

                while (true)
                {
                    cin >> choice;
                    if (choice == "1") { createTeam(); break; }
                    if (choice == "2") { removeTeam(); break; }
                    if (choice == "3") { editTeam(); break; }
                    if (choice == "4") { viewTeams(); break; }
                }
                break; 
            }

            //Bowler rankings
            if (choice == "3") { rankBowlers(); break; }

            //Team rankings
            if (choice == "4") { rankTeams(); break; }

            //Saves all league information before closing the program
            if (choice == "5") {
                saveBowlers();
                saveTeams();
                return 0;
            }
        }
    }
}



///////////////////////////////////////////////////
//////////////////Other Methods////////////////////
///////////////////////////////////////////////////

//Adds new bowlers to the league
void createBowler() {
    string bowlerName;
    cout << "What is the bowler's name?\n";
    cin >> bowlerName;
    bowlerList.push_back(Bowler(bowlerName)); //Adds the new bowler to the end of bowlerList
}

//Adds new teams to the league
void createTeam() {
    if (bowlerList.size() < TEAM_SIZE) { cout << "Not Enough Bowlers Registered\n"; return; } //Verifies there are enough bowlers for a full team

    cout << "What is the team name?\n";
    string name;
    cin >> name;

    cout << "Enter The IDs for the " << TEAM_SIZE << " bowlers on the team\n";

    //Variables required for checking validity of the new bowler's ID
    array<int,TEAM_SIZE> team;
    int newBowler;
    string newBowlerInput;
    bool validInput;
    string bowlerVerification;
    bool acceptedBowler;

    for (int i = 0; i < TEAM_SIZE; i++) {
        validInput = false; //Makes sure the following while loop will continue so long as there is not an accepted value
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
                validInput = false; //Resets validInput to false so that it can be set to true for a valid id

                //Loops through the entire bowler list
                for (int b = 0; b < bowlerList.size(); b++) {                  
                    if (bowlerList[b].getBowlerId() == newBowler) {
                        validInput = true;
                        
                        //Checks if the user is sure they want this specific bowler
                        cout << "You want to add " << bowlerList[b].getName() << " to team " << name << "? (y/n)\n";
                        while (true) {
                            cin >> bowlerVerification;
                            if (bowlerVerification == "y" || bowlerVerification == "Y" || bowlerVerification == "n" || bowlerVerification == "N") { break; }
                            cout << "Please input y or n\n";
                        }

                        //Allows the program to continue to the next bowler if the user accepts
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
                else if(!acceptedBowler) { validInput = false; } //Makes sure that the user can input a new bowler without being told there is no bowler with a specifc ID
            }
            
        }
        
    }
    teamList.push_back(Team(name, team)); //Adds the team to teamList
}



//Outputs all bowlers
void viewBowlers() {
    if (bowlerList.size() == 0) { cout << "There are no registered bowlers\n"; return; }

    for (int i = 0; i < bowlerList.size(); i++) {
        cout << bowlerList[i].toString();
    }
}



//Outputs all teams
void viewTeams() {
    if (teamList.size() == 0) { cout << "There are no registered teams\n"; return; }

    for (int i = 0; i < teamList.size(); i++) {
        cout << teamList[i].toString();
    }
}



//Allows the user to modify a bowler
void editBowler() {
    if (bowlerList.size() == 0) { cout << "There are no bowlers to modify\n"; return; }

    cout << "What would you like to modify?\n";
    cout << "1) Change Name\n";
    cout << "2) Add New Score\n";
    cout << "3) Change a Score\n";

    string choice;
    while (true) 
    {
        cin >> choice;
        if (choice == "1" || choice == "2" || choice == "3") { break; }
        cout << "Your choice must be a number 1-3\n";
    }

    cout << "Enter the ID of the bowler you wish to modify\n";
    
    //Temporary variables for the method
    string bowlerInput;
    int bowler;
    bool validInput = false;
    string bowlerVerification;
    bool acceptedBowler = false;
    int selectedBowlerIndex;

    while (true) {
        cin >> bowlerInput;

        //Verifies that the user entered a number
        try { bowler = stoi(bowlerInput); validInput = true; }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "There is no bowler with that ID Number\n"; }

        if (validInput) {
            validInput = false;
            //Loops through the entire bowler list
            for (int b = 0; b < bowlerList.size(); b++) {
                if (bowlerList[b].getBowlerId() == bowler) {
                    validInput = true;

                    //Checks if the user is sure they want this specific bowler
                    cout << "You want to modify " << bowlerList[b].getName() + "? (y/n)\n";
                    while (true) {
                        cin >> bowlerVerification;
                        if (bowlerVerification == "y" || bowlerVerification == "Y" || bowlerVerification == "n" || bowlerVerification == "N") { break; }
                        cout << "Please input y or n\n";
                    }

                    //Allows the program to continue to the next bowler if the user accepts
                    if (bowlerVerification == "y" || bowlerVerification == "Y") {
                        acceptedBowler = true;
                        selectedBowlerIndex = b;
                        break;
                    }
                    acceptedBowler = false;
                    break;
                }
            }
        }
        if (!validInput) { cout << "There is no bowler with that ID Number\n"; }
        else if (!acceptedBowler) { validInput = false; } //Makes sure that the user can input a new bowler without being told there is no bowler with a specifc ID
        else { break; }
    }
    
    //Sets the bowler's new name
    if (choice == "1") {
        string newName;
        cout << "What is the New Name?\n";
        cin >> newName;
        bowlerList[selectedBowlerIndex].setName(newName);
        return;
    }

    //Adds a new score to the selected bowler
    if (choice == "2") {
        string newScoreInput;
        int newScore;
        validInput = false;
        cout << "Please Enter the Score:\n";
        while (true) 
        {
            cin >> newScoreInput;

            //Makes sure the user entered a number
            try {
                newScore = stoi(newScoreInput);
                validInput = true;
            }
            catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
            catch (const out_of_range&) { cout << "Score must be a number 0-" + to_string(GAME_MAX_SCORE) + "\n"; }

            //Verifies the number entered is between 0 and 300
            if (validInput) {
                if (newScore >= 0 && newScore <= GAME_MAX_SCORE) {
                    bowlerList[selectedBowlerIndex].addScore(newScore);
                    cout << "This bowler's new average is " + to_string(bowlerList[selectedBowlerIndex].getAverage());
                    return;
                }
                cout << "Score must be a number 0-300\n";
                validInput = false;
            }
        }
    }

    //Modify score
    if (bowlerList[selectedBowlerIndex].getScores().size() <= 0) { cout << "This bowler has no recorded scores to modify\n"; return; } //Backs out before changing scores. Will only activate if the program reaches 3
    if (choice == "3") {
        cout << "Select the score to be changed: ";
        cout << bowlerList[selectedBowlerIndex].listScores();

        //Temporary variables for the if statement
        string newScoreInput;
        int newScore;
        string indexInput;
        int index;
        validInput = false;

        while (true) 
        {
            cin >> indexInput;

            //Verifies that the input is a number
            try {
                index = stoi(indexInput);
                validInput = true;
            }
            catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
            catch (const out_of_range&) { cout << "Index must be a number 1-" + to_string(bowlerList[selectedBowlerIndex].getScores().size()) + "\n"; }

            //Verifies that the selected score exists
            if (validInput) {
                
                if (!(index <= bowlerList[selectedBowlerIndex].getScores().size()) || !(index > 0)) {
                    validInput = false;
                }
                else { 
                    index--; //Reduces the index by 1 to more easily work as an index
                    break; 
                }
            }
        }
        validInput = false;
        while (true) 
        {
            cin >> newScoreInput;

            //Makes sure the user entered a number
            try {
                newScore = stoi(newScoreInput);
                validInput = true;
            }
            catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
            catch (const out_of_range&) { cout << "Score must be a number 0-" + to_string(GAME_MAX_SCORE) + "\n"; }

            //Verifies the number entered is between 0 and 300
            if (validInput) {
                if (newScore >= 0 && newScore <= GAME_MAX_SCORE) {
                    bowlerList[selectedBowlerIndex].editScore(newScore, index);
                    cout << "This bowler's new average is " + to_string(bowlerList[selectedBowlerIndex].getAverage());
                    return;
                }
                cout << "Score must be a number 0-300\n";
                validInput = false; //Loops back through if the input is not a valid bowling score
            }
        }
    }
}


//Allows the user to modify a team
void editTeam() {
    if (teamList.size() == 0) { cout << "There are no teams registered"; return; } //Verifies that there are teams

    cout << "What would you like to modify?\n";
    cout << "1) Change Team Name\n";
    cout << "2) Change Team Member\n";

    string choice;

    //Validates that the user selected 1 or 2
    while (true) {
        cin >> choice;

        if (choice == "1" || choice == "2") { break; }
        cout << "Please enter a choice 1-2\n";
    }

    cout << "Enter the ID of the team you would like to modify\n";

    //Temporary function specific variables
    string selectedTeamInput;
    int selectedTeam;
    bool validInput = false;
    string teamValidation;
    bool acceptedTeam = false;
    int selectedTeamIndex;

    //Validates team input
    while (true) {
        cin >> selectedTeamInput;

        //Verifies that the user entered a number
        try {
            selectedTeam = stoi(selectedTeamInput);
            validInput = true;
        }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "The team you selected does not exist\n"; }

        //Verifies that the selected team exists
        if (validInput) {
            validInput = false; //Resets validInput so that it can be set to true if the team exists

            //Loops through the entire team list
            for (int i = 0; i < teamList.size(); i++) {
                if (selectedTeam == teamList[i].getTeamId()) {
                    validInput = true;

                    //Checks if the user is sure they want this specific team
                    cout << "You want to modify " << teamList[i].getTeamName() + "? (y/n)\n";
                    while (true) {
                        cin >> teamValidation;
                        if (teamValidation == "y" || teamValidation == "Y" || teamValidation == "n" || teamValidation == "N") { break; }
                        cout << "Please input y or n\n";
                    }

                    //Allows the program to continue to the next team if the user accepts
                    if (teamValidation == "y" || teamValidation == "Y") {
                        acceptedTeam = true;
                        selectedTeamIndex = i;
                        break;
                    }
                    acceptedTeam = false;
                    break;
                }
            }
        }
        if (!validInput) { cout << "There is no team with that ID Number\n"; }
        else if (!acceptedTeam) { validInput = false; } //Makes sure that the user can input a new team without being told there is no team with a specifc ID
        else { break; }
    }

    //Sets the team's new name
    if (choice == "1") {
        cout << "What would you like to rename the team to?\n";

        string newName;
        cin >> newName;

        teamList[selectedTeamIndex].setTeamName(newName);
        return;
    }

    //Allows the user to replace a specific member of the team
    if (choice == "2") {

        array<int, 4> teamMembers = teamList[selectedTeamIndex].getTeamMembers(); //Temporary array containing the selected team's members
        cout << "Which bowler would you like to replace?\n";

        //Temporary variables used to select the bowler being replaced
        string selectedBowlerInput;
        int selectedBowlerId;
        string currentBowlerName;
        validInput = false;

        //Outputs each member of the team. Uses i=1 to make display easier
        for (int i = 1; i <= teamMembers.size(); i++) {

            //Finds the bowler's name based on their ID
            for (int b = 0; b < bowlerList.size(); b++) {
                if (teamMembers[i - 1] == bowlerList[b].getBowlerId()) { currentBowlerName = bowlerList[b].getName(); break; }
            }


            cout << to_string(i) + ") " + currentBowlerName + "\n";
        }

        //Verifies that the user selected one of the 4 team members
        while (true) {
            cin >> selectedBowlerInput;

            if (selectedBowlerInput == "1" || selectedBowlerInput == "2" || selectedBowlerInput == "3" || selectedBowlerInput == "4") {
                selectedBowlerId = teamMembers[stoi(selectedBowlerInput) - 1]; //Subtracts 1 from the input to get the index of the team member
                break;
            }
            cout << "Please enter a number 1-4\n";
        }

        int selectedBowlerIndex;

        //Finds the index of the bowler being replaced in bowlerList
        for (int i = 0; i < bowlerList.size(); i++) {
            if (selectedBowlerId == bowlerList[i].getBowlerId()) { selectedBowlerIndex = i; break; }
        }

        cout << "Enter the ID of the bowler you want to add to the team\n";

        //Temporary variables used to validate the new bowler
        int newBowlerId;
        string newBowlerInput;
        validInput = false;
        int newBowlerIndex;

        //Loops until the user selects and accepts a valid bowler
        while (true) {

            cin >> newBowlerInput;

            //Verifies that the user entered a number
            try {
                newBowlerId = stoi(newBowlerInput);
                validInput = true;
            }
            catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
            catch (const out_of_range&) { cout << "The bowler you selected does not exist\n"; }

            //Verifies that the new bowler exists
            if (validInput) {
                for (int i = 0; i < bowlerList.size(); i++) {
                    if (newBowlerId == bowlerList[i].getBowlerId()) {
                        validInput = true;
                        newBowlerIndex = i; //Remembers the index of the bowler being added
                        break;
                    }
                    validInput = false;
                }
                if (!validInput) { cout << "The bowler you selected does not exist\n"; }
            }

            //Makes sure the user is replacing the correct bowler with the correct new bowler
            if (validInput) {
                cout << "Are you sure you would like to replace " + bowlerList[selectedBowlerIndex].getName() + " with " + bowlerList[newBowlerIndex].getName() + "? y/n\n";
                while (true) {
                    cin >> choice;

                    if (choice == "y" || choice == "Y" || choice == "n" || choice == "N") {
                        if (choice == "n" || choice == "N") { validInput = false; } //Allows the user to select a different bowler
                        break;
                    }
                }
            }

            //Attempts to replace the selected bowler with the new bowler
            if (validInput) {
                bool accept = teamList[selectedTeamIndex].replaceTeamMember(newBowlerId, selectedBowlerId);
                if (!accept) { cout << "Bowler is already on the team\n"; } //replaceTeamMember returns false if the replacement is invalid
                return;
            }
        }
    }
}

//Removes a specific team from the league
void removeTeam() {
    if (teamList.size() == 0) { cout << "There are no teams to remove\n"; return; } //Returns if there are no registered teams

    cout << "Please enter the ID of the team you wish to remove\n";

    //Temporary variables used to validate the selected team
    string teamIdInput;
    int teamId;
    bool validInput = false;

    //Loops until the user removes a valid team
    while (true) {
        cin >> teamIdInput;

        //Verifies that the user entered a number
        try {
            teamId = stoi(teamIdInput);
            validInput = true;
        }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "The team you selected does not exist\n"; }

        string choice;

        //Verifies that the selected team exists
        if (validInput) {
            validInput = false; //Resets validInput for the next iteration if the user does not remove a team

            //Loops through the entire team list
            for (int i = 0; i < teamList.size(); i++) {
                if (teamId == teamList[i].getTeamId()) {

                    //Makes sure the user wants to delete this specific team
                    cout << "Are you sure you want to delete team " + teamList[i].getTeamName() + "? y/n\n";

                    while (true) {
                        cin >> choice;

                        //Removes the selected team from teamList if the user accepts
                        if (choice == "y" || choice == "Y") { teamList.erase(teamList.begin() + i); return; }

                        //Allows the user to select a different team
                        if (choice == "n" || choice == "N") { break; }
                    }
                }
            }

            //Makes sure that the user is not told the team does not exist if they declined to remove the team
            if (!(choice == "n" || choice == "N")) {
                cout << "The team you selected does not exist\n";
            }
        }
    }
}


//Removes a specific bowler from the league
void removeBowler() {
    if (bowlerList.size() == 0) { cout << "There are no bowlers to remove\n"; return; } //Returns if there are no registered bowlers

    cout << "Please enter the ID of the bowler you wish to remove\n";

    //Temporary variables used to validate the selected bowler
    string bowlerIdInput;
    int bowlerId;
    bool validInput = false;

    //Loops until the user removes a bowler or selects a bowler that cannot be removed
    while (true) {
        cin >> bowlerIdInput;

        //Verifies that the user entered a number
        try {
            bowlerId = stoi(bowlerIdInput);
            validInput = true;
        }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "The bowler you selected does not exist\n"; }

        string choice;

        //Verifies that the selected bowler exists
        if (validInput) {
            validInput = false; //Resets validInput for the next iteration if the user does not remove a bowler

            //Loops through the entire bowler list
            for (int i = 0; i < bowlerList.size(); i++) {
                if (bowlerId == bowlerList[i].getBowlerId()) {

                    //Makes sure the bowler is not a member of any existing teams before allowing the user to delete them
                    for (int t = 0; t < teamList.size(); t++) {

                        //Loops through each member of the current team
                        for (int b = 0; b < teamList[t].getTeamMembers().size(); b++) {
                            if (teamList[t].getTeamMembers()[b] == bowlerId) { cout << "This bowler is a part of at least one team and cannot be deleted\n"; return; }
                        }
                    }

                    //Makes sure the user wants to delete this specific bowler
                    cout << "Are you sure you want to delete " + bowlerList[i].getName() + "? y/n\n";

                    while (true) {
                        cin >> choice;

                        //Removes the selected bowler from bowlerList if the user accepts
                        if (choice == "y" || choice == "Y") { bowlerList.erase(bowlerList.begin() + i); return; }

                        //Allows the user to select a different bowler
                        if (choice == "n" || choice == "N") { break; }
                    }
                }
            }

            //Makes sure that the user is not told the bowler does not exist if they declined to remove the bowler
            if (!(choice == "n" || choice == "N")) {
                cout << "The bowler you selected does not exist\n";
            }
        }
    }
}

//Sorts all bowlers by their average
void rankBowlers() {
    if (bowlerList.size() == 0) { cout << "There are no bowlers to rank"; return; } //Returns if there are no bowlers

    //Lists the single bowler to avoid sorting when there is only 1
    if (bowlerList.size() == 1) { cout << "1) " + bowlerList[0].getName() + " " + to_string(bowlerList[0].getAverage()) + " average\n"; return; }

    vector<Bowler> sortedBowlers = bowlerList; //Temporary vector that will be sorted by average

    sort(sortedBowlers.begin(), sortedBowlers.end(), [](Bowler a, Bowler b) {return a.getAverage() > b.getAverage();}); //Sorts the bowlers by average using a lambda function

    //Outputs the bowlers. Uses i=1 to make display easier
    for (int i = 1; i <= sortedBowlers.size(); i++) {
        cout << to_string(i) + ") " + sortedBowlers[i - 1].getName() + " " + to_string(sortedBowlers[i-1].getAverage()) + " average\n";
    }
}

//Sorts all teams by their average
void rankTeams() {
    if (teamList.size() == 0) { cout << "There are no teams to rank"; return; } //Returns if there are no teams

    //Lists the single team to avoid sorting when there is only 1
    if (teamList.size() == 1) { cout << "1) " + teamList[0].getTeamName() + " " + to_string(teamList[0].getAverage()) + " average\n"; return; }

    vector<Team> sortedTeams = teamList; //Temporary vector that will be sorted by average

    sort(sortedTeams.begin(), sortedTeams.end(), [](Team a, Team b) {return a.getAverage() > b.getAverage();}); //Sorts the teams by average using a lambda function

    //Outputs the teams. Uses i=1 to make display easier
    for (int i = 1; i <= sortedTeams.size(); i++) {
        cout << to_string(i) + ") " + sortedTeams[i - 1].getTeamName() + " " + to_string(sortedTeams[i - 1].getAverage()) + " average\n";
    }
}


//Saves all registered bowlers to a text file
void saveBowlers() {
    ofstream file("bowlers.txt");

    //Verifies that the file opened properly
    if (!file.is_open()) { cout << "Unable to save bowlers\n"; return; }

    file << bowlerCount << "\n"; //Saves the ID counter

    for (int i = 0; i < bowlerList.size(); i++) {
        deque<int> scores = bowlerList[i].getScores();

        //Saves the bowler's ID, name, and number of recorded scores
        file << bowlerList[i].getBowlerId() << " ";
        file << bowlerList[i].getName() << " ";
        file << scores.size();

        //Saves each of the bowler's recorded scores
        for (int b = 0; b < scores.size(); b++) {
            file << " " << scores[b];
        }

        file << "\n";
    }

    file.close();
}

//Saves all registered teams to a text file
void saveTeams() {
    ofstream file("teams.txt");

    //Verifies that the file opened properly
    if (!file.is_open()) { cout << "Unable to save teams\n"; return; }

    file << teamCount << "\n"; //Saves the ID counter

    for (int i = 0; i < teamList.size(); i++) {
        array<int, TEAM_SIZE> members = teamList[i].getTeamMembers();

        //Saves the team's ID and name
        file << teamList[i].getTeamId() << " ";
        file << teamList[i].getTeamName();

        //Saves the IDs of each team member
        for (int b = 0; b < members.size(); b++) {
            file << " " << members[b];
        }

        file << "\n";
    }

    file.close();
}

//Loads previously registered bowlers from a text file
void loadBowlers() {
    ifstream file("bowlers.txt");

    //Returns if there is no existing save file
    if (!file.is_open()) { return; }

    //Temporary variables for loading bowlers
    int id;
    string name;
    int scoreCount;
    int score;

    //Loads the previously saved ID counter
    if (!(file >> bowlerCount)) { return; }

    //Continues loading until there are no more bowlers
    while (file >> id >> name >> scoreCount) {
        deque<int> scores;

        //Verifies that the number of scores is valid
        if (scoreCount < 0 || scoreCount > MAX_SCORES) {
            cout << "Invalid saved bowler data\n";
            return;
        }

        //Loads each of the bowler's recorded scores
        for (int i = 0; i < scoreCount; i++) {
            if (!(file >> score) || score < 0 || score > GAME_MAX_SCORE) {
                cout << "Invalid saved score\n";
                return;
            }

            scores.push_back(score);
        }

        //Creates a bowler using the saved information
        bowlerList.push_back(Bowler(name, id, scores));
    }

    file.close();
}

//Loads previously registered teams from a text file
void loadTeams() {
    ifstream file("teams.txt");

    //Returns if there is no existing save file
    if (!file.is_open()) { return; }

    //Temporary variables for loading teams
    int id;
    string name;

    //Loads the previously saved ID counter
    if (!(file >> teamCount)) { return; }

    //Continues loading until there are no more teams
    while (file >> id >> name) {
        array<int, TEAM_SIZE> members;

        //Loads each of the team's members
        for (int i = 0; i < TEAM_SIZE; i++) {
            if (!(file >> members[i])) {
                cout << "Invalid saved team data\n";
                return;
            }

            bool validBowler = false;

            //Verifies that the saved bowler still exists
            for (int b = 0; b < bowlerList.size(); b++) {
                if (members[i] == bowlerList[b].getBowlerId()) {
                    validBowler = true;
                    break;
                }
            }

            if (!validBowler) {
                cout << "Saved team member does not exist\n";
                return;
            }

            //Verifies that the bowler is not already on the team
            for (int b = 0; b < i; b++) {
                if (members[b] == members[i]) {
                    cout << "Duplicate saved team member\n";
                    return;
                }
            }
        }

        //Creates a team using the saved information
        teamList.push_back(Team(name, id, members));
    }

    file.close();
}
