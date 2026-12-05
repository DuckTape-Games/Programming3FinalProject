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

};

///////////////////////////////////////////////////////////////////////////////////////
//////////////////Main Method. Contains the primary menu management////////////////////
///////////////////////////////////////////////////////////////////////////////////////
int main()
{
    string choice; //User menu navigation choices
    cout << "Welcome to the Herriman Bowling Management System \n";
    while (true) 
    {
        //Main menu
        cout << "\nWhat would you like to manage?\n";
        cout << "1) Bowler\n";
        cout << "2) Team\n";
        cout << "3) Close App \n";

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

            if (choice == "3") { return 0; }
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

        try {
            selectedTeam = stoi(selectedTeamInput);
            validInput = true;
        }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "The team you selected does not exist\n"; }

        if (validInput) {
            validInput = false;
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

    if (choice == "1") {
        cout << "What would you like to rename the team to?\n";

        string newName;
        cin >> newName;

        teamList[selectedTeamIndex].setTeamName(newName);
        return;
    }

    if (choice == "2") {
        
        array<int, 4> teamMembers = teamList[selectedTeamIndex].getTeamMembers();
        cout << "Which bowler would you like to replace?\n";

        string selectedBowlerInput;
        int selectedBowlerId;
        string currentBowlerName;
        validInput = false;

        for (int i = 1; i <= teamMembers.size(); i++) {
            for (int b = 0; b < bowlerList.size(); b++) {
                if (teamMembers[i - 1] == bowlerList[b].getBowlerId()) { currentBowlerName = bowlerList[b].getName(); break; }
            }
            
            
            cout << to_string(i) + ") " + currentBowlerName + "\n";
        }

        while(true){
            cin >> selectedBowlerInput;
            
            if (selectedBowlerInput == "1" || selectedBowlerInput == "2" || selectedBowlerInput == "3" || selectedBowlerInput == "4") {
                selectedBowlerId = teamMembers[stoi(selectedBowlerInput)-1];
                break;
            }
            cout << "Please enter a number 1-4\n";
        }

        int selectedBowlerIndex;

        for (int i = 0; i < bowlerList.size(); i++) {
            if (selectedBowlerId == bowlerList[i].getBowlerId()) { selectedBowlerIndex = i; break; }
        }

        cout << "Enter the ID of the bowler you want to add to the team\n";
        int newBowlerId;
        string newBowlerInput;
        validInput = false;
        int newBowlerIndex;

        while (true) {

            cin >> newBowlerInput;

            try {
                newBowlerId = stoi(newBowlerInput);
                validInput = true;
            }
            catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
            catch (const out_of_range&) { cout << "The bowler you selected does not exist\n"; }

            if (validInput) {
                for (int i = 0; i < bowlerList.size(); i++) {
                    if (newBowlerId == bowlerList[i].getBowlerId()) {
                        validInput = true;
                        newBowlerIndex = i;
                        break;
                    }
                    validInput = false;
                }
                if(!validInput){ cout << "The bowler you selected does not exist\n"; }
            }
            if (validInput) {
                cout << "Are you sure you would like to replace " + bowlerList[selectedBowlerIndex].getName() + " with " + bowlerList[newBowlerIndex].getName() + "? y/n\n";
                while (true) {
                    cin >> choice;

                    if (choice == "y" || choice == "Y" || choice == "n" || choice == "N") {
                        if (choice == "n" || choice == "N") { validInput = false; }
                        break;
                    }
                }
            }
            if (validInput) { 
                bool accept = teamList[selectedTeamIndex].replaceTeamMember(newBowlerId, selectedBowlerId);
                if (!accept) { cout << "Bowler is already on the team\n"; }
                return;
            }
        }
    }
}

void removeTeam() {
    if (teamList.size() == 0) { cout << "There are no teams to remove\n"; return; }

    cout << "Please enter the ID of the team you wish to remove\n";
    string teamIdInput;
    int teamId;
    bool validInput = false;

    while (true) {
        cin >> teamIdInput;

        try {
            teamId = stoi(teamIdInput);
            validInput = true;
        }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "The team you selected does not exist\n"; }

        string choice;
        if (validInput) {
            validInput = false;
            for (int i = 0; i < teamList.size(); i++) {
                if (teamId == teamList[i].getTeamId()) {
                    cout << "Are you sure you want to delete team " + teamList[i].getTeamName() + "? y/n\n";
                    
                    while (true) {
                        cin >> choice;

                        if (choice == "y" || choice == "Y") { teamList.erase(teamList.begin() + i); return; }
                        if (choice == "n" || choice == "N") { break; }
                    }
                }
            }
            if (!(choice == "n" || choice == "N")) {
                cout << "The team you selected does not exist\n";
            }
        }
    }
}


void removeBowler() {
    if (bowlerList.size() == 0) { cout << "There are no bowlers to remove\n"; return; }

    cout << "Please enter the ID of the bowler you wish to remove\n";
    string bowlerIdInput;
    int bowlerId;
    bool validInput = false;

    while (true) {
        cin >> bowlerIdInput;

        try {
            bowlerId = stoi(bowlerIdInput);
            validInput = true;
        }
        catch (const invalid_argument&) { cout << "Invalid input. Please only input numbers\n"; }
        catch (const out_of_range&) { cout << "The bowler you selected does not exist\n"; }

        string choice;
        if (validInput) {
            validInput = false;
            for (int i = 0; i < bowlerList.size(); i++) {
                if (bowlerId == bowlerList[i].getBowlerId()) {

                    for (int t = 0; t < teamList.size(); t++) {
                        for (int b = 0; b < teamList[t].getTeamMembers().size(); b++) {
                            if (teamList[t].getTeamMembers()[b] == bowlerId) { cout << "This bowler is a part of at least one team and cannot be deleted\n"; return; }
                        }
                    }
                    cout << "Are you sure you want to delete " + bowlerList[i].getName() + "? y/n\n";

                    while (true) {
                        cin >> choice;

                        if (choice == "y" || choice == "Y") { bowlerList.erase(bowlerList.begin() + i); return; }
                        if (choice == "n" || choice == "N") { break; }
                    }
                }
            }
            if (!(choice == "n" || choice == "N")) {
                cout << "The bowler you selected does not exist\n";
            }
        }
    }
}
