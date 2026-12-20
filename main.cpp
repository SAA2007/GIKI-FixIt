// Name : Reg : Quote
// Syed Abdullah Ahmed : 2026718 : "Why did i think working in a team would be easy."
// Syed Ibrahim Kashif : 2026727 : "Why did i think working in a team would be easy. (2)"
// Momin Isam : 2026374 : "This was not the plan."

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>

using namespace std;


//create parallel arrays for accounts.csv
const int MAX_USERS = 100;
string usernames[MAX_USERS], passwords[MAX_USERS], roles[MAX_USERS], regOrSkill[MAX_USERS], hostel[MAX_USERS], room[MAX_USERS];
int isApproved[MAX_USERS], tasksDone[MAX_USERS], ratingPoints[MAX_USERS], payout[MAX_USERS];
int userCount = 0; //global var; can be used by all funcs


//create parallel arrays for tasks.csv
const int MAX_TASKS = 1000;
string taskID[MAX_TASKS], studentUsername[MAX_TASKS], taskHostel[MAX_TASKS], taskRoom[MAX_TASKS], taskDesc[MAX_TASKS], workerUsername[MAX_TASKS], dateCreated[MAX_TASKS], dateCompleted[MAX_TASKS], taskType[MAX_TASKS], taskStatus[MAX_TASKS];
int taskUrgency[MAX_TASKS], allowedHours[MAX_TASKS], taskRating[MAX_TASKS]; //int arrays only where math is needed; str otherwise to keep it simple
int taskCount = 0;


//create parallel arrays for complaints.csv
const int MAX_COMPLAINTS = 500;
string complaintID[MAX_COMPLAINTS], complaintStudent[MAX_COMPLAINTS], complaintTaskID[MAX_COMPLAINTS];
string complaintText[MAX_COMPLAINTS], complaintDate[MAX_COMPLAINTS], complaintStatus[MAX_COMPLAINTS];
int complaintCount = 0;


//prototype functions
string encryptPassword(string password, int index = 0);
bool hasSpaceOrComma(string text);
bool isSafePassword(string pass);
void saveAccounts();
void loadAccounts();
void signUp();
void signIn();
void studentMenu(int userIndex);
void workerMenu(int userIndex);
void adminMenu(int userIndex);
int countWords(const char* ptr);
string getCurrentDate();
int dateToDays(string dateStr);
void updateTaskStatus(string* statusPtr, string newStatus);
void createTask(int userIndex);
void displayStudentTasks(int userIndex);
void rateTask(int userIndex);
void saveTasks();
void loadTasks();
void saveComplaints();
void loadComplaints();
void submitComplaint(int userIndex);
void displayWorkerTasks(int userIndex);
void markAsCompleted(int userIndex);
void displayPendingTasks(int userIndex);
void markAsActive(int userIndex);
void calculateWorkerStats(int userIndex, int& completedTasks, int& aggRating, int& workerPayout);
void displayWorkerStats(int completedTasks, int aggRating, int workerPayout);
void adminApproveWorkers();
void approveAccount(int* approvedPtr);
void buildHostelGrid(int grid[16][5]);
void printHostelGrid(int grid[16][5]);
void adminManageTasks();
void adminCreateAdmin();
void adminViewComplaints();
bool isValidInt(string str);
void adjustWorkerAccountStats(int& pointsRef, int& payoutRef, int newPoints, int newPayout);
void adminModifyWorkerStats();


int main() {

    cout << "Welcome to GIKI FixIt!" << endl;

    // first time setup: create first admin if no accounts exist
    loadAccounts();
    if (userCount == 0) {
        signUp();
    }
    if (userCount == 0) {
        return 0; // exit cleanly if first-admin signup was cancelled
    }

    string choice = "";
    while (choice != "3") {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. Sign In" << endl;
        cout << "2. Sign Up" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: "; getline(cin, choice);
        cout<<endl;

        if (choice == "1") {
            signIn();
        }
        else if (choice == "2") {
            signUp();
        }
        else if (choice == "3") {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Try again! Invalid choice." << endl;
        }
    }

    return 0;
}

// Recursive password encryption (Feature #2)
string encryptPassword(string password, int index) {
    if (index >= (int)password.length()) {
        return password; // Base case
    }
    password[index] = password[index] + 3; // Shift character by +3
    return encryptPassword(password, index + 1); // Recursive call
}

// Blocks spaces/commas so single-word fields and CSV columns never break
bool hasSpaceOrComma(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == ' ' || text[i] == '\t' || text[i] == ',') {
            return true;
        }
    }
    return false;
}

// Ensures password is 8+ printable chars without spaces, commas, or ')' (since ')' + 3 becomes ',')
bool isSafePassword(string pass) {
    if (pass.length() < 8) { return false; }
    for (int i = 0; i < (int)pass.length(); i++) {
        if (pass[i] < 33 || pass[i] > 122 || pass[i] == ',' || pass[i] == ')') {
            return false;
        }
    }
    return true;
}

void saveAccounts() {
    //writes updated data from RAM into csv files
    ofstream f("accounts.csv");

    if (f.is_open()) {
        for (int i = 0; i < userCount; i++) {
            f << usernames[i] << "," << passwords[i] << "," << roles[i] << "," << regOrSkill[i] << "," << hostel[i] << "," << room[i] << "," << isApproved[i] << "," << tasksDone[i] << "," << ratingPoints[i] << "," << payout[i] << "\n";
        }
        f.close();
    }
}

void loadAccounts() {
    ifstream f("accounts.csv");

    userCount = 0;
    if (f.is_open()) {
        string line;

        while (getline(f, line) && userCount < MAX_USERS) {
            if (line.empty() == false && line.back() == '\r') { line.pop_back(); }
            string temp_isApproved, temp_tasksDone, temp_ratingPoints, temp_payout; //use temp string for vars that need to be typeconverted to int for int arrays
            if (line.empty()) continue;
            stringstream ss(line);
            getline(ss, usernames[userCount], ',');
            getline(ss, passwords[userCount], ',');
            getline(ss, roles[userCount], ',');
            getline(ss, regOrSkill[userCount], ',');
            getline(ss, hostel[userCount], ',');
            getline(ss, room[userCount], ',');
            getline(ss, temp_isApproved, ',');
            getline(ss, temp_tasksDone, ',');
            getline(ss, temp_ratingPoints, ',');
            getline(ss, temp_payout, ',');

            //type converting
            isApproved[userCount] = stoi(temp_isApproved);
            tasksDone[userCount] = stoi(temp_tasksDone);
            ratingPoints[userCount] = stoi(temp_ratingPoints);
            payout[userCount] = stoi(temp_payout);

            userCount++;
        }
        f.close();
    }
}

void signUp(){
    loadAccounts();

    if (userCount >= MAX_USERS) {
        cout << "User database is full! Contact Admin." << endl;
        return;
    }

    if (userCount == 0){
        cout << "Signing up as admin!" << endl;
    }

    string temp_username, temp_password, temp_role;
    bool credentialsDone = false;

    // loop over both username and password so user can go back and change username
    while (credentialsDone == false){
        // username input and validation
        bool unique = false;
        while (unique == false){
            cout << "Enter a unique username: "; getline(cin, temp_username);
            if (temp_username.empty() || hasSpaceOrComma(temp_username) || temp_username == "0"){ //check for empty, '0', spaces, or commas
                cout << "Username cannot be empty, '0', or contain spaces/commas! Try again." << endl;
            }
            else{ //check for uniqueness
                int i = 0; bool found = false;
                while (i < userCount && found == false){
                    if (temp_username == usernames[i]){
                        found = true;
                    }
                    else{
                        i++;
                    }
                }
                if (found == true){
                    cout << "Username already taken! Try again." << endl;
                }
                if (i == userCount && found == false){
                    usernames[userCount] = temp_username; //update username to RAM
                    unique = true;
                }
            }
        }

        // password input and validation
        cout << "Enter a secure password (min 8 chars, no spaces/commas): "; getline(cin, temp_password);
        bool changeUsername = false; //allows exiting incorrect password loop to update username in prev step
        while (isSafePassword(temp_password) == false && changeUsername == false){
            cout << "Password must be 8+ standard chars with no spaces, commas, or ')'!" << endl;
            string temp_choice;
            cout << "Enter '1' to try again, '2' to change username, or '3' to exit sign up: "; getline(cin, temp_choice);
            while (temp_choice != "1" && temp_choice != "2" && temp_choice != "3"){
                cout << "Try again! Enter '1' to try again, '2' to change username, or '3' to exit sign up: "; getline(cin, temp_choice);
            }
            if (temp_choice == "1"){
                cout << "Enter a secure password: "; getline(cin, temp_password);
            }
            else if (temp_choice == "2"){
                changeUsername = true; // exits password loop and repeats outer username loop
            }
            else{
                cout << "Sign up cancelled." << endl;
                return;
            }
        }

        if (isSafePassword(temp_password) == true){
            credentialsDone = true; //exits main loop
        }
    }
    passwords[userCount] = encryptPassword(temp_password); //update encrypted password to RAM

    // filling in rest for admin
    if (userCount == 0){
        roles[0] = "Admin";
        regOrSkill[0] = "N/A";
        hostel[0] = "N/A";
        room[0] = "N/A";
        isApproved[0] = 1;
        tasksDone[0] = 0;
        ratingPoints[0] = 0;
        payout[0] = 0;
    }

    // filling in rest for other users
    else{

        // role
        cout << "Enter '1' for student or '2' for worker: "; getline(cin, temp_role);
        while (temp_role != "1" && temp_role != "2"){
            cout << "Try again!\nEnter '1' for student or '2' for worker: "; getline(cin, temp_role);
        }

        // rest for student
        if (temp_role == "1"){
            string temp_reg, temp_hostel, temp_room;
            cout << "Enter your 7-digit Reg #: "; getline(cin, temp_reg);
            while (temp_reg.length() != 7 || isValidInt(temp_reg) == false || temp_reg[0] == '-'){
                cout << "Try again!\nEnter your 7-digit Reg #: "; getline(cin, temp_reg);
            }

            cout << "Enter your Hostel (1-14 or GH or PL): "; getline(cin, temp_hostel);
            while (temp_hostel != "1" && temp_hostel != "2" && temp_hostel != "3" && temp_hostel != "4" &&
                   temp_hostel != "5" && temp_hostel != "6" && temp_hostel != "7" && temp_hostel != "8" &&
                   temp_hostel != "9" && temp_hostel != "10" && temp_hostel != "11" && temp_hostel != "12" &&
                   temp_hostel != "13" && temp_hostel != "14" &&
                   temp_hostel != "GH" && temp_hostel != "gh" && temp_hostel != "Gh" && temp_hostel != "gH" &&
                   temp_hostel != "PL" && temp_hostel != "pl" && temp_hostel != "Pl" && temp_hostel != "pL"){
                cout << "Try again!\nEnter your Hostel (1-14 or GH or PL): "; getline(cin, temp_hostel);
            }
            if (temp_hostel == "gh" || temp_hostel == "Gh" || temp_hostel == "gH") temp_hostel = "GH";
            if (temp_hostel == "pl" || temp_hostel == "Pl" || temp_hostel == "pL") temp_hostel = "PL";

            cout << "Enter your Room # (e.g. B-05): "; getline(cin, temp_room);
            while (temp_room.empty() || hasSpaceOrComma(temp_room)){
                cout << "Try again!\nEnter your Room #: "; getline(cin, temp_room);
            }

            roles[userCount] = "Student";
            regOrSkill[userCount] = temp_reg;
            hostel[userCount] = temp_hostel;
            room[userCount] = temp_room;
            isApproved[userCount] = 1;
            tasksDone[userCount] = 0;
            ratingPoints[userCount] = 0;
            payout[userCount] = 0;
        }

        // rest for worker
        else{
            string temp_skill;
            cout << "\nSelect your speciality. '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC expertise: "; getline(cin, temp_skill);
            while (temp_skill != "1" && temp_skill != "2" && temp_skill != "3" && temp_skill != "4" && temp_skill != "5"){
                cout << "Try again!\nEnter '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC expertise: "; getline(cin, temp_skill);
            }

            if (temp_skill == "1") temp_skill = "Plumbing"; else if (temp_skill == "2") temp_skill = "Electrical"; else if (temp_skill == "3") temp_skill = "Carpentry"; else if (temp_skill == "4") temp_skill = "Network"; else if (temp_skill == "5") temp_skill = "HVAC";

            roles[userCount] = "Worker";
            regOrSkill[userCount] = temp_skill;
            hostel[userCount] = "N/A";
            room[userCount] = "N/A";
            isApproved[userCount] = 0;
            tasksDone[userCount] = 0;
            ratingPoints[userCount] = 0;
            payout[userCount] = 0;
        }
    }

    userCount++; //update userCount for the loop inside saveAccounts

    saveAccounts(); //update csv files from RAM
    cout << "\nAccount created successfully!" << endl;
}

void signIn() {
    loadAccounts();

    // login loop
    int i = 0; bool successful = false;
    while (successful == false){
        string temp_username, temp_password;
        i=0; bool found = false;

        cout << "Enter your username: "; getline(cin, temp_username);

        // checking if username exists
        while (i < userCount && found == false){
            if (temp_username == usernames[i]){
                found = true;
            }
            else{
                i++;
            }
        }

        if (found == false){
            cout << "\nUsername not found!" << endl << endl;
        }
        // checking if password is correct
        else{
            cout << "Enter your password: "; getline(cin, temp_password);
            if (encryptPassword(temp_password) == passwords[i]){
                successful = true;
            }
            else{
                cout << "\nPassword incorrect!\n\n";
            }
        }

        if (found == false || successful == false){
            string temp_option;
            cout << "Enter '1' to retry login or '0' to return to main menu: "; getline(cin, temp_option);
            while (temp_option != "1" && temp_option != "0"){
                cout << "Try again! Enter '1' to retry or '0' to return: "; getline(cin, temp_option);
            }
            if (temp_option == "0"){
                cout << endl;
                return;
            }
            cout << endl;
        }
    }

    // checking if pending approval; if pending approval, dont route to menu
    if (isApproved[i] == 0){
        cout << "Account pending approval." << endl;
    }
    // route user to relevant menu
    else{
        if (roles[i] == "Student"){
            studentMenu(i);
        }
        else if (roles[i] == "Worker"){
            workerMenu(i);
        }
        else{
            adminMenu(i);
        }
    }
}


void displayStudentTasks(int userIndex) {
    loadTasks();

    int temp_count = 0;
    //initialize variables for task stats underneath table
    int pendingCount = 0, activeCount = 0, completedCount = 0;

    //print in tabular format
    cout << "\n----------------------------------------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(6)  << "ID"
         << setw(13) << "Type"
         << setw(9)  << "Urgency"
         << setw(14) << "Status"
         << setw(14) << "Worker"
         << setw(13) << "Created"
         << setw(13) << "Completed"
         << setw(10) << "Rating"
         << "Description" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < taskCount; i++) {
        if (studentUsername[i] == usernames[userIndex]) {
            string ratingStr = "Unrated";
            if (taskRating[i] != 0) { ratingStr = to_string(taskRating[i]) + "/5"; }

            cout << left
                 << setw(6)  << taskID[i]
                 << setw(13) << taskType[i]
                 << setw(9)  << taskUrgency[i]
                 << setw(14) << taskStatus[i]
                 << setw(14) << workerUsername[i]
                 << setw(13) << dateCreated[i]
                 << setw(13) << dateCompleted[i]
                 << setw(10) << ratingStr
                 << taskDesc[i] << endl;

            temp_count++;
            if (taskStatus[i] == "Pending") pendingCount++;
            else if (taskStatus[i] == "In-Progress" || taskStatus[i] == "Active") activeCount++;
            else if (taskStatus[i] == "Completed") completedCount++;
        }
    }

    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    if (temp_count == 0) {
        cout << "You haven't created any tasks yet." << endl;
    } else { //display stats
        cout << "Summary -> Total: " << temp_count
             << " | Pending: " << pendingCount
             << " | Active: " << activeCount
             << " | Completed: " << completedCount << endl;
    }
}

void rateTask(int userIndex){
    loadTasks();
    loadAccounts();

    //dont prompt if student has no completed unrated tasks
    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (studentUsername[i] == usernames[userIndex] && taskStatus[i] == "Completed" && taskRating[i] == 0){
            temp_count++;
            break;
        }
    }

    if (temp_count != 0){
        string temp_rateTask;
        cout << "\nEnter '1' if you want to rate an above completed task or '2' to exit: "; getline(cin, temp_rateTask);
        while (temp_rateTask != "1" && temp_rateTask != "2"){
            cout << "Try again!\nEnter '1' if you want to rate a completed task listed above or '2' to Exit: "; getline(cin, temp_rateTask);
            cout << endl;
        }

        if (temp_rateTask == "1"){
            string temp_taskID;
            int matchedIndex = -1; //placehold value
            bool taskID_found = false;
            while (taskID_found == false){
                cout << "Enter the TaskID (e.g. #1) to rate or '0' to cancel: "; getline(cin, temp_taskID);
                if (temp_taskID == "0"){ return; }
                if (temp_taskID.empty() == false && temp_taskID[0] != '#'){ temp_taskID = "#" + temp_taskID; } //compensate missed '#' sign

                for (int i=0; i<taskCount; i++){
                    if (taskID[i] == temp_taskID && studentUsername[i] == usernames[userIndex] && taskStatus[i] == "Completed" && taskRating[i] == 0){
                        taskID_found = true;
                        matchedIndex = i; //update matched index
                        break;
                    }
                }

                if (taskID_found == false){
                    cout << "Invalid TaskID, not completed yet, or already rated. Try again!" << endl;
                }
            }

            string temp_ratingStr;
            cout << "Enter your rating for the task (1-5): "; getline(cin, temp_ratingStr);
            while (temp_ratingStr != "1" && temp_ratingStr != "2" && temp_ratingStr != "3" && temp_ratingStr != "4" && temp_ratingStr != "5"){
                cout << "Try again! Enter a rating from 1 to 5: "; getline(cin, temp_ratingStr);
            }

            //update task rating (of the task with the matched index)
            taskRating[matchedIndex] = stoi(temp_ratingStr);
            saveTasks();

            for (int w=0; w<userCount; w++){ //refresh assigned worker stats in accounts.csv
                if (usernames[w] == workerUsername[matchedIndex]){
                    int dummyDone = 0, dummyAgg = 0, dummyPay = 0;
                    calculateWorkerStats(w, dummyDone, dummyAgg, dummyPay); //calc workerstats for the worker with dummy placeholder pass by reference vars
                    break;
                }
            }

            cout << "\nThank you! Task " << taskID[matchedIndex] << " rated " << taskRating[matchedIndex] << "/5." << endl;
        }
    } else {
        cout << "You have no completed unrated tasks to rate." << endl;
    }
}

void createTask(int userIndex){
    loadTasks();
    if (taskCount >= MAX_TASKS){
        cout << "\nTask database is full. Contact Admin." << endl;
        return;
    }

    string temp_taskType, temp_taskDesc;
    int temp_taskUrgency, temp_allowedHours;

    //task type input, validation, and mapping onto fullform
    cout << "\nEnter '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC issues: "; getline(cin, temp_taskType);
    while (temp_taskType != "1" && temp_taskType != "2" && temp_taskType != "3" && temp_taskType != "4" && temp_taskType != "5"){
        cout << "Try again!\nEnter '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC issues: "; getline(cin, temp_taskType);
    }

    if (temp_taskType == "1") temp_taskType = "Plumbing"; else if (temp_taskType == "2") temp_taskType = "Electrical"; else if (temp_taskType == "3") temp_taskType = "Carpentry"; else if (temp_taskType == "4") temp_taskType = "Network"; else if (temp_taskType == "5") temp_taskType = "HVAC";

    //task desc (.c_str() passes string as a const char* pointer into countWords)
    cout << "Enter a brief description of your issue (<20 words and must not include commas): ";
    getline(cin, temp_taskDesc); //input
    int wordCount = countWords(temp_taskDesc.c_str());
    while (wordCount < 1 || wordCount > 20){
        cout << "Try again! Enter 1 to 20 words with no commas: ";
        getline(cin, temp_taskDesc);
        wordCount = countWords(temp_taskDesc.c_str());
    }

    //task urgency; NOTE: urgency scale has been changed from 1-5 to 1-3; thus, the formulae for allowed hours asw
    string temp_urgencyStr;
    cout << "Rate the urgency of your task from 1-3 (1 being the least urgent): "; getline(cin, temp_urgencyStr);
    while (temp_urgencyStr != "1" && temp_urgencyStr != "2" && temp_urgencyStr != "3"){
        cout << "Try again!\nRate the urgency of your task from 1-3 (1 being the least urgent): "; getline(cin, temp_urgencyStr);
    }
    temp_taskUrgency = stoi(temp_urgencyStr); //used str for input initially as good practise

    temp_allowedHours = (8-2*temp_taskUrgency)*24;


    //add task to array using max existing ID + 1 so deletions never cause duplicate IDs
    int maxID = 0;
    for (int i = 0; i < taskCount; i++){
        if (taskID[i].length() > 1){
            int num = stoi(taskID[i].substr(1));
            if (num > maxID){ maxID = num; }
        }
    }
    taskID[taskCount] = "#" + to_string(maxID + 1);
    studentUsername[taskCount] = usernames[userIndex];
    taskHostel[taskCount] = hostel[userIndex]; //this works on the assumption that a student can only create a task for their own hostel and room
    taskRoom[taskCount] = room[userIndex];
    taskDesc[taskCount] = temp_taskDesc;
    workerUsername[taskCount] = "N/A";
    dateCreated[taskCount] = getCurrentDate(); // record today's real date using <ctime>
    dateCompleted[taskCount] = "N/A"; //use N/A for placeholders for string
    taskType[taskCount] = temp_taskType;
    taskUrgency[taskCount] = temp_taskUrgency;
    taskStatus[taskCount] = "Pending";
    allowedHours[taskCount] = temp_allowedHours;
    taskRating[taskCount] = 0; //use 0 for placeholders for int

    cout << "\nTask created successfully!" << endl;

    taskCount++;
    saveTasks();
}

void saveTasks(){
    //overwrites tasks.csv with updated content of parallel arrays
    ofstream f("tasks.csv");

    if (f.is_open()){
        for (int i=0; i<taskCount; i++){
            f << taskID[i] << "," << studentUsername[i] << "," << taskHostel[i] << "," << taskRoom[i] << "," << taskDesc[i] << "," << workerUsername[i] << "," << dateCreated[i] << "," << dateCompleted[i] << "," << taskType[i] << "," << taskUrgency[i] << "," << taskStatus[i] << "," << allowedHours[i] << "," << taskRating[i] << "\n";
        }
    }

    f.close(); //remember this!!

}

void loadTasks(){
    ifstream f("tasks.csv");

    taskCount=0;
    if (f.is_open()){
        string line; //temp var that holds the line being iterated over
        while (getline(f, line) && taskCount < MAX_TASKS){
            if (line.empty() == false && line.back() == '\r') { line.pop_back(); }
            //copies tasks.csv to local parallel arrays by iterating row by row and splitting lines
            //directly copy to array index using getline for string arrays; however, first copies to string variable, then casts type to int, and only then copies to int arrays
            string temp_taskUrgency, temp_allowedHours, temp_taskRating;
            if (line.empty()) continue; //skip blank lines,
            stringstream ss(line); //converts line into an input stream variable ss, so that it can be splitted asw
            getline(ss, taskID[taskCount], ','); //split each line/ss by ',' and store resulting text in the array index
            getline(ss, studentUsername[taskCount], ',');
            getline(ss, taskHostel[taskCount], ',');
            getline(ss, taskRoom[taskCount], ',');
            getline(ss, taskDesc[taskCount], ',');
            getline(ss, workerUsername[taskCount], ',');
            getline(ss, dateCreated[taskCount], ',');
            getline(ss, dateCompleted[taskCount], ','); //loadtasks and savetasks must follow the exact same order for columns in the database
            getline(ss, taskType[taskCount], ',');
            getline(ss, temp_taskUrgency, ',');
            getline(ss, taskStatus[taskCount], ',');
            getline(ss, temp_allowedHours, ',');
            getline(ss, temp_taskRating, ',');

            taskUrgency[taskCount] = stoi(temp_taskUrgency);
            allowedHours[taskCount] = stoi(temp_allowedHours);
            taskRating[taskCount] = stoi(temp_taskRating);

            taskCount++;
        }
        f.close();
    }
}

// Pointer-based word counter; returns -1 if a comma is found (to protect tasks.csv)
int countWords(const char* ptr){
    int words = 0;
    while (*ptr != '\0'){ // loop until null terminator at end of C-string
        if (*ptr == ','){ return -1; } // comma breaks CSV format
        if (*ptr != ' ' && *ptr != '\t' && (*(ptr + 1) == ' ' || *(ptr + 1) == '\t' || *(ptr + 1) == '\0')){
            words++; // count word whenever a char is right before space, tab, or end
        }
        ptr++; // move pointer to next character
    }
    return words;
}

// Updates task status in place using a pointer
void updateTaskStatus(string* statusPtr, string newStatus){
    *statusPtr = newStatus;
}

// Gets today's date from system clock as DD-MM-YYYY
string getCurrentDate() {
    time_t now = time(0); // current time in seconds
    tm t = *localtime(&now); // convert seconds to calendar struct
    int day = t.tm_mday;
    int month = t.tm_mon + 1; // months are 0-11 in C++
    int year = t.tm_year + 1900; // years are counted since 1900

    string d = to_string(day);
    if (day < 10) { d = "0" + d; } // pad single-digit day like 05
    string m = to_string(month);
    if (month < 10) { m = "0" + m; } // pad single-digit month like 09
    return d + "-" + m + "-" + to_string(year);
}

// Converts DD-MM-YYYY into approximate total days to check if a task finished late
int dateToDays(string dateStr) {
    if (dateStr.length() != 10 || dateStr[0] < '0' || dateStr[0] > '9') {
        return 0; // safely ignore placeholders like N/A
    }
    int d = stoi(dateStr.substr(0, 2));
    int m = stoi(dateStr.substr(3, 2));
    int y = stoi(dateStr.substr(6, 4));
    return (y * 365) + (m * 30) + d;
}

void saveComplaints() {
    ofstream f("complaints.csv");

    if (f.is_open()) {
        for (int i = 0; i < complaintCount; i++) {
            f << complaintID[i] << "," << complaintStudent[i] << "," << complaintTaskID[i] << "," << complaintText[i] << "," << complaintDate[i] << "," << complaintStatus[i] << "\n";
        }

        f.close();
    }
}

void loadComplaints() {
    ifstream f("complaints.csv");

    complaintCount = 0;
    if (f.is_open()) {
        string line;

        while (getline(f, line) && complaintCount < MAX_COMPLAINTS) {
            if (line.empty() == false && line.back() == '\r') { line.pop_back(); }
            if (line.empty()) continue;
            stringstream ss(line);
            getline(ss, complaintID[complaintCount], ',');
            getline(ss, complaintStudent[complaintCount], ',');
            getline(ss, complaintTaskID[complaintCount], ',');
            getline(ss, complaintText[complaintCount], ',');
            getline(ss, complaintDate[complaintCount], ',');
            getline(ss, complaintStatus[complaintCount], ',');
            complaintCount++;
        }

        f.close();
    }
}

void submitComplaint(int userIndex) {
    loadTasks();
    loadComplaints();

    if (complaintCount >= MAX_COMPLAINTS) {
        cout << "\nComplaint database is full. Contact Admin." << endl;
        return;
    }

    bool hasTasks = false;
    for (int i = 0; i < taskCount; i++) {
        if (studentUsername[i] == usernames[userIndex]) {
            hasTasks = true;
            break;
        }
    }

    if (hasTasks == false) {
        cout << "\nYou have no tasks to file a complaint about." << endl;
        return;
    }

    displayStudentTasks(userIndex);

    string targetTaskID;
    bool validTask = false;
    while (validTask == false) {
        cout << "\nEnter the Task ID to complain about (e.g. #1) or '0' to exit: ";
        getline(cin, targetTaskID);

        if (targetTaskID == "0") {
            cout << "Complaint cancelled." << endl;
            return;
        }

        if (targetTaskID.empty() == false && targetTaskID[0] != '#') {
            targetTaskID = "#" + targetTaskID;
        }

        for (int i = 0; i < taskCount; i++) {
            if (taskID[i] == targetTaskID && studentUsername[i] == usernames[userIndex]) {
                validTask = true;
                break;
            }
        }

        if (validTask == false) {
            cout << "Invalid Task ID or task does not belong to you. Try again." << endl;
        }
    }

    string temp_feedback;
    cout << "Enter your feedback/complaint (1 to 30 words, no commas): ";
    getline(cin, temp_feedback);

    int wordCount = countWords(temp_feedback.c_str());
    while (wordCount < 1 || wordCount > 30) {
        cout << "Try again! Enter 1 to 30 words with no commas: ";
        getline(cin, temp_feedback);
        wordCount = countWords(temp_feedback.c_str());
    }

    complaintID[complaintCount] = "C#" + to_string(complaintCount + 1);
    complaintStudent[complaintCount] = usernames[userIndex];
    complaintTaskID[complaintCount] = targetTaskID;
    complaintText[complaintCount] = temp_feedback;
    complaintDate[complaintCount] = getCurrentDate();
    complaintStatus[complaintCount] = "Pending";

    complaintCount++;
    saveComplaints();

    cout << "\nComplaint " << complaintID[complaintCount - 1] << " submitted successfully for admin review!" << endl;
}

void studentMenu(int userIndex) {
    cout << "\nWelcome Student: " << usernames[userIndex] << endl;

    string temp_option;

    do {
        cout << "\nEnter '1' to create a task, '2' to display created tasks, '3' to register a complaint, or '4' to return to main menu: "; getline(cin, temp_option);
        while (temp_option != "1" && temp_option != "2" && temp_option != "3" && temp_option != "4"){
            cout << "Try again!\nEnter '1' to create a task, '2' to display created tasks, '3' to register a complaint, or '4' to return to main menu: "; getline(cin, temp_option);
        }
        cout << endl;

        if (temp_option == "1"){
            createTask(userIndex);
        } else if (temp_option == "2") {
            displayStudentTasks(userIndex);

            rateTask(userIndex);
        } else if (temp_option == "3") {
            submitComplaint(userIndex);
        }
    } while (temp_option != "4");

}

void displayWorkerTasks(int userIndex){
    //displays both tasks that are accepted by working and are pending and the tasks that are accepted by the worker and are completed
    loadTasks();

    int temp_count = 0;
    cout << "\n----------------------------------------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(6)  << "ID"
         << setw(13) << "Type"
         << setw(9)  << "Urgency"
         << setw(12) << "Status"
         << setw(12) << "Location"
         << setw(13) << "Created"
         << setw(13) << "Completed"
         << setw(8)  << "Rating"
         << "Description" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    for (int i=0; i<taskCount; i++){
        if (workerUsername[i] == usernames[userIndex]) { //only display tasks assigned to the same worker
            string location = taskHostel[i] + "-" + taskRoom[i];
            if (taskHostel[i] != "GH" && taskHostel[i] != "PL") { location = "H" + location; }
            string ratingStr = "N/A";
            if (taskRating[i] != 0) { ratingStr = to_string(taskRating[i]) + "/5"; }

            cout << left
                 << setw(6)  << taskID[i]
                 << setw(13) << taskType[i]
                 << setw(9)  << taskUrgency[i]
                 << setw(12) << taskStatus[i]
                 << setw(12) << location
                 << setw(13) << dateCreated[i]
                 << setw(13) << dateCompleted[i]
                 << setw(8)  << ratingStr
                 << taskDesc[i] << endl;
            temp_count++;
        }
    }
    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    if (temp_count == 0) {
        cout << "You haven't accepted or completed any tasks yet!" << endl;
    }
}

void markAsCompleted(int userIndex){
    loadTasks();
    loadAccounts();

    //dont prompt if worker has no active tasks
    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (workerUsername[i] == usernames[userIndex] && taskStatus[i] == "Active") {
            temp_count++;
            break;
        }
    }

    if (temp_count != 0) {
        string temp_markAsCompleted;
        cout << "\nEnter '1' if you want to mark an above displayed active task as completed or '2' to exit: "; getline(cin, temp_markAsCompleted);
        while (temp_markAsCompleted != "1" && temp_markAsCompleted != "2"){
            cout << "Try again!\nEnter '1' if you want to mark an active task listed above as completed or '2' to Exit: "; getline(cin, temp_markAsCompleted);
            cout << endl;
        }

        if (temp_markAsCompleted == "1"){
            string temp_taskID;
            bool taskID_found = false;
            while (taskID_found == false){
                cout << "Enter the TaskID (e.g. #1) to mark completed or '0' to cancel: "; getline(cin, temp_taskID);
                if (temp_taskID == "0") { return; }
                if (temp_taskID.empty() == false && temp_taskID[0] != '#') { temp_taskID = "#" + temp_taskID; }

                for (int i=0; i<taskCount; i++){
                    if (taskID[i] == temp_taskID && workerUsername[i] == usernames[userIndex] && taskStatus[i] == "Active"){
                        taskID_found = true;
                        updateTaskStatus(&taskStatus[i], "Completed"); // update status via pointer
                        dateCompleted[i] = getCurrentDate();
                        break;
                    }
                }

                if (taskID_found == false){
                    cout << "Invalid TaskID or task is not currently active under your name. Try again!" << endl;
                }
            }

            saveTasks();
            int dummyDone = 0, dummyAgg = 0, dummyPay = 0;
            calculateWorkerStats(userIndex, dummyDone, dummyAgg, dummyPay); // refresh worker payout in accounts.csv
            cout << "\nTask marked as completed on " << getCurrentDate() << "!" << endl;
        }
    } else {
        cout << "You have no active tasks to mark as completed." << endl;
    }
}

void displayPendingTasks(int userIndex){
    loadTasks();

    int temp_count = 0;
    cout << "\n------------------------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(6)  << "ID"
         << setw(13) << "Type"
         << setw(9)  << "Urgency"
         << setw(12) << "AllowedHrs"
         << setw(12) << "Location"
         << setw(13) << "Created"
         << "Description" << endl;
    cout << "------------------------------------------------------------------------------------------------" << endl;

    for (int i=0; i<taskCount; i++){
        if (taskStatus[i] == "Pending" && taskType[i] == regOrSkill[userIndex]) { //only display pending tasks matching worker's specialty
            string location = taskHostel[i] + "-" + taskRoom[i];
            if (taskHostel[i] != "GH" && taskHostel[i] != "PL") { location = "H" + location; }
            cout << left
                 << setw(6)  << taskID[i]
                 << setw(13) << taskType[i]
                 << setw(9)  << taskUrgency[i]
                 << setw(12) << allowedHours[i]
                 << setw(12) << location
                 << setw(13) << dateCreated[i]
                 << taskDesc[i] << endl;
            temp_count++;
        }
    }
    cout << "------------------------------------------------------------------------------------------------" << endl;

    if (temp_count == 0) {
        cout << "No pending " << regOrSkill[userIndex] << " tasks found. You are free for now!" << endl;
    }
}

void markAsActive(int userIndex){
    loadTasks();

    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (taskStatus[i] == "Pending" && taskType[i] == regOrSkill[userIndex]) {
            temp_count++;
            break;
        }
    }

    if (temp_count != 0) {
        string temp_markAsActive;
        cout << "\nEnter '1' if you want to mark an above displayed task as active or '2' to exit: "; getline(cin, temp_markAsActive);
        while (temp_markAsActive != "1" && temp_markAsActive != "2"){
            cout << "Try again!\nEnter '1' if you want to mark a pending task listed above as active or '2' to Exit: "; getline(cin, temp_markAsActive);
            cout << endl;
        }

        if (temp_markAsActive == "1"){
            string temp_taskID;
            bool taskID_found = false;
            while (taskID_found == false){
                cout << "Enter the TaskID (e.g. #1) to mark active or '0' to cancel: "; getline(cin, temp_taskID);
                if (temp_taskID == "0") { return; }
                if (temp_taskID.empty() == false && temp_taskID[0] != '#') { temp_taskID = "#" + temp_taskID; }

                for (int i=0; i<taskCount; i++){
                    if (taskID[i] == temp_taskID && taskStatus[i] == "Pending" && taskType[i] == regOrSkill[userIndex]){
                        taskID_found = true;
                        updateTaskStatus(&taskStatus[i], "Active"); // update status via pointer
                        workerUsername[i] = usernames[userIndex];
                        break;
                    }
                }

                if (taskID_found == false){
                    cout << "Invalid TaskID, not pending, or outside your specialty (" << regOrSkill[userIndex] << "). Try again!" << endl;
                }
            }

            saveTasks();
            cout << "\nTask marked as active and assigned to you!" << endl;
        }
    }
}

void calculateWorkerStats(int userIndex, int& completedTasks, int& aggRating, int& workerPayout){
    loadTasks();
    completedTasks = 0;
    aggRating = 0;
    workerPayout = 0;

    int temp_ratingPoints = 0, temp_totalRating = 0, temp_ratedTasks = 0, temp_lateTasks = 0;

    for (int i=0; i<taskCount; i++){
        if (workerUsername[i] == usernames[userIndex] && taskStatus[i] == "Completed"){
            completedTasks++;
            if (taskRating[i] != 0){
                temp_totalRating += taskRating[i];
                temp_ratedTasks++;
            }

            int startDays = dateToDays(dateCreated[i]);
            int endDays = dateToDays(dateCompleted[i]);
            if (startDays > 0 && endDays > 0 && (endDays - startDays) * 24 > allowedHours[i]){ // late if hours taken > allowedHours
                temp_lateTasks++;
            }
        }
    }

    if (completedTasks != 0){
        if (temp_ratedTasks != 0){
            aggRating = temp_totalRating/temp_ratedTasks;
        } else {
            aggRating = 3; // default rating until rated by student
            temp_totalRating = aggRating * completedTasks;
        }

        temp_ratingPoints = (completedTasks*10)+(temp_totalRating*2)-(temp_lateTasks*5);
        workerPayout = (completedTasks*500)+(temp_ratingPoints*25);
    }

    // save updated worker stats into accounts.csv
    tasksDone[userIndex] = completedTasks;
    ratingPoints[userIndex] = temp_ratingPoints;
    payout[userIndex] = workerPayout;
    saveAccounts();
}

void displayWorkerStats(int completedTasks, int aggRating, int workerPayout){
    if (completedTasks != 0 || workerPayout != 0){
        string ratingText = "N/A";
        if (aggRating != 0){ ratingText = to_string(aggRating) + "/5"; }

        cout << "\n--- Your Worker Stats ---" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << left
             << setw(20) << "Tasks Completed"
             << setw(20) << "Aggregate Rating"
             << setw(14) << "Payout (PKR)" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << left
             << setw(20) << completedTasks
             << setw(20) << ratingText
             << setw(14) << workerPayout << endl;
        cout << "------------------------------------------------------" << endl;
    } else {
        cout<<"\nYou havent completed any tasks yet!"<<endl;
    }
}

void workerMenu(int userIndex) {
    cout << "\nWelcome Worker: " << usernames[userIndex] << endl;

    string temp_option;
    do {
        cout << "\nEnter '1' to display your active or completed tasks, '2' to display pending tasks, '3' to view your rating and payout, or '4' to return to main menu: "; getline(cin, temp_option);
        while (temp_option != "1" && temp_option != "2" && temp_option != "3" && temp_option != "4"){
            cout << "Try again!\nEnter '1' to display your active or completed tasks, '2' to display pending tasks, '3' to view your stats, or '4' to return to main menu: "; getline(cin, temp_option);
        }
        cout << endl;

        if (temp_option == "1"){
            displayWorkerTasks(userIndex);

            markAsCompleted(userIndex);
        } else if (temp_option == "2") {
            displayPendingTasks(userIndex);

            markAsActive(userIndex);
        } else if (temp_option == "3") {
            loadAccounts();
            loadTasks();

            // count completed tasks and average star rating from tasks.csv
            int completedTasks = 0, totalRating = 0, ratedTasks = 0, aggRating = 0;
            for (int i = 0; i < taskCount; i++){
                if (workerUsername[i] == usernames[userIndex] && taskStatus[i] == "Completed"){
                    completedTasks++;
                    if (taskRating[i] != 0){
                        totalRating += taskRating[i];
                        ratedTasks++;
                    }
                }
            }
            if (completedTasks != 0){
                if (ratedTasks != 0){ aggRating = totalRating / ratedTasks; }
                else { aggRating = 3; } // default rating until rated by student
            }

            // keep saved payout from accounts.csv so admin bonuses/penalties stay intact;
            // only recalculate if completed task count is out of sync
            int workerPayout = payout[userIndex];
            if (tasksDone[userIndex] != completedTasks){
                calculateWorkerStats(userIndex, completedTasks, aggRating, workerPayout);
            }
            displayWorkerStats(completedTasks, aggRating, workerPayout);
        }
    } while (temp_option != "4");

}

// Approves a worker account in place using a pointer
void approveAccount(int* approvedPtr){
    *approvedPtr = 1;
}

void adminApproveWorkers(){
    loadAccounts();

    int pendingCount = 0;
    cout << "\n------------------------------------------------------------" << endl;
    cout << left
         << setw(18) << "Username"
         << setw(18) << "Specialty"
         << setw(14) << "Status" << endl;
    cout << "------------------------------------------------------------" << endl;

    for (int i = 0; i < userCount; i++){
        if (roles[i] == "Worker" && isApproved[i] == 0){
            cout << left
                 << setw(18) << usernames[i]
                 << setw(18) << regOrSkill[i]
                 << setw(14) << "Pending" << endl;
            pendingCount++;
        }
    }
    cout << "------------------------------------------------------------" << endl;

    if (pendingCount == 0){
        cout << "No pending workers to approve." << endl;
        return;
    }

    string temp_username;
    int matchedIndex = -1;
    while (matchedIndex == -1){
        cout << "Enter Worker username to approve (or '0' to cancel): "; getline(cin, temp_username);
        if (temp_username == "0"){ return; }

        for (int i = 0; i < userCount; i++){
            if (usernames[i] == temp_username && roles[i] == "Worker" && isApproved[i] == 0){
                matchedIndex = i;
                break;
            }
        }
        if (matchedIndex == -1){
            cout << "Pending worker not found. Try again!" << endl;
        }
    }

    approveAccount(&isApproved[matchedIndex]); // pass address to approve via pointer
    saveAccounts();
    cout << "\nWorker '" << usernames[matchedIndex] << "' approved!" << endl;
}

// Fills 2D array [16 hostels][5 task types] from tasks.csv
void buildHostelGrid(int grid[16][5]){
    for (int r = 0; r < 16; r++){
        for (int c = 0; c < 5; c++){
            grid[r][c] = 0;
        }
    }

    loadTasks();
    for (int i = 0; i < taskCount; i++){
        int row = -1;
        if (taskHostel[i] == "GH"){ row = 14; }
        else if (taskHostel[i] == "PL"){ row = 15; }
        else if (taskHostel[i].empty() == false && taskHostel[i][0] >= '0' && taskHostel[i][0] <= '9'){
            int hNum = stoi(taskHostel[i]);
            if (hNum >= 1 && hNum <= 14){ row = hNum - 1; }
        }

        int col = -1;
        if (taskType[i] == "Plumbing") col = 0;
        else if (taskType[i] == "Electrical") col = 1;
        else if (taskType[i] == "Carpentry") col = 2;
        else if (taskType[i] == "Network") col = 3;
        else if (taskType[i] == "HVAC") col = 4;

        if (row != -1 && col != -1){
            grid[row][col]++;
        }
    }
}

// Prints hostel vs task type summary table
void printHostelGrid(int grid[16][5]){
    string hostelNames[16] = {"H1", "H2", "H3", "H4", "H5", "H6", "H7", "H8", "H9", "H10", "H11", "H12", "H13", "H14", "GH", "PL"};
    int colTotals[5] = {0, 0, 0, 0, 0};
    int grandTotal = 0;

    cout << "\n--- Hostel Task Summary (2D Matrix) ---" << endl;
    cout << "--------------------------------------------------------------------------" << endl;
    cout << left
         << setw(10) << "Hostel"
         << setw(11) << "Plumbing"
         << setw(13) << "Electrical"
         << setw(12) << "Carpentry"
         << setw(10) << "Network"
         << setw(8)  << "HVAC"
         << "Total" << endl;
    cout << "--------------------------------------------------------------------------" << endl;

    for (int r = 0; r < 16; r++){
        int rowTotal = grid[r][0] + grid[r][1] + grid[r][2] + grid[r][3] + grid[r][4];
        if (rowTotal > 0){
            cout << left
                 << setw(10) << hostelNames[r]
                 << setw(11) << grid[r][0]
                 << setw(13) << grid[r][1]
                 << setw(12) << grid[r][2]
                 << setw(10) << grid[r][3]
                 << setw(8)  << grid[r][4]
                 << rowTotal << endl;
            for (int c = 0; c < 5; c++){ colTotals[c] += grid[r][c]; }
            grandTotal += rowTotal;
        }
    }
    cout << "--------------------------------------------------------------------------" << endl;
    cout << left
         << setw(10) << "Total"
         << setw(11) << colTotals[0]
         << setw(13) << colTotals[1]
         << setw(12) << colTotals[2]
         << setw(10) << colTotals[3]
         << setw(8)  << colTotals[4]
         << grandTotal << endl;
    cout << "--------------------------------------------------------------------------" << endl;
}

void adminManageTasks(){
    int hostelGrid[16][5];
    buildHostelGrid(hostelGrid);
    printHostelGrid(hostelGrid);

    if (taskCount == 0){
        cout << "\nNo tasks in database." << endl;
        return;
    }

    cout << "\n----------------------------------------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(6)  << "ID"
         << setw(13) << "Student"
         << setw(11) << "Location"
         << setw(13) << "Type"
         << setw(9)  << "Urgency"
         << setw(12) << "Status"
         << setw(13) << "Worker"
         << "Description" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < taskCount; i++){
        string location = taskHostel[i] + "-" + taskRoom[i];
        if (taskHostel[i] != "GH" && taskHostel[i] != "PL") { location = "H" + location; }
        cout << left
             << setw(6)  << taskID[i]
             << setw(13) << studentUsername[i]
             << setw(11) << location
             << setw(13) << taskType[i]
             << setw(9)  << taskUrgency[i]
             << setw(12) << taskStatus[i]
             << setw(13) << workerUsername[i]
             << taskDesc[i] << endl;
    }
    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    string temp_action;
    cout << "\nEnter '1' to Modify a task, '2' to Delete a task, or '0' to go back: "; getline(cin, temp_action);
    while (temp_action != "1" && temp_action != "2" && temp_action != "0"){
        cout << "Try again! Enter '1' to Modify, '2' to Delete, or '0' to go back: "; getline(cin, temp_action);
    }
    if (temp_action == "0"){ return; }

    string temp_taskID;
    int idx = -1;
    while (idx == -1){
        cout << "Enter Task ID (e.g. #1) or '0' to cancel: "; getline(cin, temp_taskID);
        if (temp_taskID == "0"){ return; }
        if (temp_taskID.empty() == false && temp_taskID[0] != '#'){ temp_taskID = "#" + temp_taskID; }

        for (int i = 0; i < taskCount; i++){
            if (taskID[i] == temp_taskID){
                idx = i;
                break;
            }
        }
        if (idx == -1){ cout << "Task ID not found. Try again!" << endl; }
    }

    string oldWorker = workerUsername[idx];

    if (temp_action == "1"){
        string editChoice;
        cout << "Enter '1' to change Urgency or '2' to change Status: "; getline(cin, editChoice);
        while (editChoice != "1" && editChoice != "2"){
            cout << "Try again! Enter '1' or '2': "; getline(cin, editChoice);
        }

        if (editChoice == "1"){
            string newUrgencyStr;
            cout << "Enter new urgency (1-3): "; getline(cin, newUrgencyStr);
            while (newUrgencyStr != "1" && newUrgencyStr != "2" && newUrgencyStr != "3"){
                cout << "Try again! Enter 1, 2, or 3: "; getline(cin, newUrgencyStr);
            }
            taskUrgency[idx] = stoi(newUrgencyStr);
            allowedHours[idx] = (8 - 2 * taskUrgency[idx]) * 24;
            cout << "\nTask urgency updated!" << endl;
        } else {
            string statusChoice;
            cout << "Enter new status ('1' = Pending, '2' = Active, '3' = Completed): "; getline(cin, statusChoice);
            while (statusChoice != "1" && statusChoice != "2" && statusChoice != "3"){
                cout << "Try again! Enter 1, 2, or 3: "; getline(cin, statusChoice);
            }
            if (statusChoice == "1"){
                updateTaskStatus(&taskStatus[idx], "Pending");
                workerUsername[idx] = "N/A";
                dateCompleted[idx] = "N/A";
                taskRating[idx] = 0;
            } else if (statusChoice == "2"){
                if (workerUsername[idx] == "N/A"){
                    loadAccounts();
                    int availCount = 0;
                    cout << "\nApproved " << taskType[idx] << " Workers:" << endl;
                    for (int i = 0; i < userCount; i++){
                        if (roles[i] == "Worker" && isApproved[i] == 1 && regOrSkill[i] == taskType[idx]){
                            cout << "- " << usernames[i] << endl;
                            availCount++;
                        }
                    }
                    if (availCount == 0){
                        cout << "\nNo approved " << taskType[idx] << " worker available to assign!" << endl;
                        return;
                    }

                    string temp_worker;
                    bool workerValid = false;
                    while (workerValid == false){
                        cout << "Enter approved " << taskType[idx] << " worker username to assign (or '0' to cancel): "; getline(cin, temp_worker);
                        if (temp_worker == "0"){ return; }
                        for (int i = 0; i < userCount; i++){
                            if (usernames[i] == temp_worker && roles[i] == "Worker" && isApproved[i] == 1 && regOrSkill[i] == taskType[idx]){
                                workerValid = true;
                                break;
                            }
                        }
                        if (workerValid == false){
                            cout << "Invalid or non-" << taskType[idx] << " approved worker. Try again!" << endl;
                        }
                    }
                    workerUsername[idx] = temp_worker;
                }
                updateTaskStatus(&taskStatus[idx], "Active");
                dateCompleted[idx] = "N/A";
                taskRating[idx] = 0;
            } else {
                updateTaskStatus(&taskStatus[idx], "Completed");
                if (dateCompleted[idx] == "N/A"){ dateCompleted[idx] = getCurrentDate(); }
            }
            cout << "\nTask status updated!" << endl;
        }
        saveTasks();

        if (oldWorker != "N/A"){
            loadAccounts();
            int dummyDone = 0, dummyAgg = 0, dummyPay = 0;
            for (int wIdx = 0; wIdx < userCount; wIdx++){
                if (usernames[wIdx] == oldWorker && roles[wIdx] == "Worker"){
                    calculateWorkerStats(wIdx, dummyDone, dummyAgg, dummyPay);
                    break;
                }
            }
        }
        if (workerUsername[idx] != "N/A" && workerUsername[idx] != oldWorker){
            loadAccounts();
            int dummyDone = 0, dummyAgg = 0, dummyPay = 0;
            for (int wIdx = 0; wIdx < userCount; wIdx++){
                if (usernames[wIdx] == workerUsername[idx] && roles[wIdx] == "Worker"){
                    calculateWorkerStats(wIdx, dummyDone, dummyAgg, dummyPay);
                    break;
                }
            }
        }
    } else {
        // shift all 13 parallel task arrays left to delete the entry
        for (int j = idx; j < taskCount - 1; j++){
            taskID[j] = taskID[j + 1];
            studentUsername[j] = studentUsername[j + 1];
            taskHostel[j] = taskHostel[j + 1];
            taskRoom[j] = taskRoom[j + 1];
            taskDesc[j] = taskDesc[j + 1];
            workerUsername[j] = workerUsername[j + 1];
            dateCreated[j] = dateCreated[j + 1];
            dateCompleted[j] = dateCompleted[j + 1];
            taskType[j] = taskType[j + 1];
            taskStatus[j] = taskStatus[j + 1];
            taskUrgency[j] = taskUrgency[j + 1];
            allowedHours[j] = allowedHours[j + 1];
            taskRating[j] = taskRating[j + 1];
        }
        taskCount--;
        saveTasks();

        if (oldWorker != "N/A"){
            loadAccounts();
            int dummyDone = 0, dummyAgg = 0, dummyPay = 0;
            for (int wIdx = 0; wIdx < userCount; wIdx++){
                if (usernames[wIdx] == oldWorker && roles[wIdx] == "Worker"){
                    calculateWorkerStats(wIdx, dummyDone, dummyAgg, dummyPay);
                    break;
                }
            }
        }
        cout << "\nTask deleted successfully!" << endl;
    }
}

void adminCreateAdmin(){
    loadAccounts();
    if (userCount >= MAX_USERS){
        cout << "\nUser database is full!" << endl;
        return;
    }

    string temp_username, temp_password;
    bool unique = false;
    while (unique == false){
        cout << "Enter new Admin username (or '0' to cancel): "; getline(cin, temp_username);
        if (temp_username == "0"){ return; }
        if (temp_username.empty() || hasSpaceOrComma(temp_username)){
            cout << "Username cannot be empty or contain spaces/commas! Try again." << endl;
        } else {
            bool found = false;
            for (int i = 0; i < userCount; i++){
                if (temp_username == usernames[i]){ found = true; break; }
            }
            if (found == true){ cout << "Username already taken! Try again." << endl; }
            else { unique = true; }
        }
    }

    cout << "Enter secure password (min 8 chars, no spaces/commas, or '0' to cancel): "; getline(cin, temp_password);
    while (isSafePassword(temp_password) == false){
        if (temp_password == "0"){ return; }
        cout << "Password must be 8+ standard chars with no spaces, commas, or ')'! Try again (or '0' to cancel): "; getline(cin, temp_password);
    }

    usernames[userCount] = temp_username;
    passwords[userCount] = encryptPassword(temp_password);
    roles[userCount] = "Admin";
    regOrSkill[userCount] = "N/A";
    hostel[userCount] = "N/A";
    room[userCount] = "N/A";
    isApproved[userCount] = 1;
    tasksDone[userCount] = 0;
    ratingPoints[userCount] = 0;
    payout[userCount] = 0;

    userCount++;
    saveAccounts();
    cout << "\nNew Admin '" << temp_username << "' created successfully!" << endl;
}

void adminViewComplaints(){
    loadComplaints();

    cout << "\n------------------------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(7)  << "ID"
         << setw(14) << "Student"
         << setw(8)  << "Task"
         << setw(13) << "Date"
         << setw(11) << "Status"
         << "Complaint" << endl;
    cout << "------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < complaintCount; i++){
        cout << left
             << setw(7)  << complaintID[i]
             << setw(14) << complaintStudent[i]
             << setw(8)  << complaintTaskID[i]
             << setw(13) << complaintDate[i]
             << setw(11) << complaintStatus[i]
             << complaintText[i] << endl;
    }
    cout << "------------------------------------------------------------------------------------------------" << endl;

    if (complaintCount == 0){
        cout << "No complaints in database." << endl;
        return;
    }

    // ask admin if they want to change a complaint status
    string temp_action;
    cout << "\nEnter '1' to update a complaint's status, or '0' to go back: "; getline(cin, temp_action);
    while (temp_action != "1" && temp_action != "0"){
        cout << "Try again! Enter '1' to update status or '0' to go back: "; getline(cin, temp_action);
    }
    if (temp_action == "0"){ return; }

    string temp_compID;
    int matchedIndex = -1;
    while (matchedIndex == -1){
        cout << "Enter Complaint ID (e.g. C#1 or 1) or '0' to cancel: "; getline(cin, temp_compID);
        if (temp_compID == "0"){ return; }

        // normalize input so "1", "#1", "c#1", and "C#1" all match "C#1"
        if (temp_compID.length() >= 2 && (temp_compID[0] == 'C' || temp_compID[0] == 'c') && temp_compID[1] == '#'){
            temp_compID[0] = 'C';
        } else if (temp_compID.empty() == false && temp_compID[0] == '#'){
            temp_compID = "C" + temp_compID;
        } else if (temp_compID.empty() == false){
            temp_compID = "C#" + temp_compID;
        }

        for (int i = 0; i < complaintCount; i++){
            if (complaintID[i] == temp_compID){
                matchedIndex = i;
                break;
            }
        }
        if (matchedIndex == -1){
            cout << "Complaint ID not found. Try again!" << endl;
        }
    }

    string temp_statusChoice;
    cout << "Enter '1' to mark Resolved or '2' to mark Pending: "; getline(cin, temp_statusChoice);
    while (temp_statusChoice != "1" && temp_statusChoice != "2"){
        cout << "Try again! Enter '1' for Resolved or '2' for Pending: "; getline(cin, temp_statusChoice);
    }

    if (temp_statusChoice == "1"){
        updateTaskStatus(&complaintStatus[matchedIndex], "Resolved");
    } else {
        updateTaskStatus(&complaintStatus[matchedIndex], "Pending");
    }
    saveComplaints();
    cout << "\nComplaint " << complaintID[matchedIndex] << " marked as " << complaintStatus[matchedIndex] << "!" << endl;
}

// Checks that a string is a valid integer (allows optional '-' sign, max 9 digits)
bool isValidInt(string str){
    if (str.empty() == true){ return false; }

    int start = 0;
    if (str[0] == '-'){
        if (str.length() == 1){ return false; }
        start = 1;
    }

    if (str.length() - start > 9){ return false; }

    for (int i = start; i < (int)str.length(); i++){
        if (str[i] < '0' || str[i] > '9'){ return false; }
    }
    return true;
}

// Updates worker rating points and payout using pass-by-reference
void adjustWorkerAccountStats(int& pointsRef, int& payoutRef, int newPoints, int newPayout){
    pointsRef = newPoints;
    payoutRef = newPayout;
}

void adminModifyWorkerStats(){
    loadAccounts();

    // show table of approved workers only
    int workerCount = 0;
    cout << "\n----------------------------------------------------------------------" << endl;
    cout << left
         << setw(18) << "Username"
         << setw(14) << "Specialty"
         << setw(11) << "TasksDone"
         << setw(13) << "RatingPts"
         << setw(14) << "Payout(PKR)" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    for (int i = 0; i < userCount; i++){
        if (roles[i] == "Worker" && isApproved[i] == 1){
            cout << left
                 << setw(18) << usernames[i]
                 << setw(14) << regOrSkill[i]
                 << setw(11) << tasksDone[i]
                 << setw(13) << ratingPoints[i]
                 << setw(14) << payout[i] << endl;
            workerCount++;
        }
    }
    cout << "----------------------------------------------------------------------" << endl;

    if (workerCount == 0){
        cout << "No approved workers found." << endl;
        return;
    }

    string temp_username;
    int matchedIndex = -1;
    while (matchedIndex == -1){
        cout << "\nEnter Worker username to adjust (or '0' to cancel): "; getline(cin, temp_username);
        if (temp_username == "0"){ return; }

        for (int i = 0; i < userCount; i++){
            if (usernames[i] == temp_username && roles[i] == "Worker" && isApproved[i] == 1){
                matchedIndex = i;
                break;
            }
        }
        if (matchedIndex == -1){
            cout << "Approved worker not found. Try again!" << endl;
        }
    }

    string temp_mode;
    cout << "Enter '1' to set exact values, '2' to add/subtract bonus or penalty, or '0' to cancel: "; getline(cin, temp_mode);
    while (temp_mode != "1" && temp_mode != "2" && temp_mode != "0"){
        cout << "Try again! Enter '1', '2', or '0' to cancel: "; getline(cin, temp_mode);
    }
    if (temp_mode == "0"){ return; }

    // read and validate new rating points
    string temp_pts;
    if (temp_mode == "1"){
        cout << "Enter new Rating Points: ";
    } else {
        cout << "Enter Rating Points to add/subtract (e.g. 5 or -5): ";
    }
    getline(cin, temp_pts);
    while (isValidInt(temp_pts) == false){
        cout << "Invalid integer! Try again: "; getline(cin, temp_pts);
    }
    int ptsVal = stoi(temp_pts);

    // read and validate new payout amount
    string temp_pay;
    if (temp_mode == "1"){
        cout << "Enter new Payout (PKR): ";
    } else {
        cout << "Enter Payout to add/subtract (e.g. 500 or -250): ";
    }
    getline(cin, temp_pay);
    while (isValidInt(temp_pay) == false){
        cout << "Invalid integer! Try again: "; getline(cin, temp_pay);
    }
    int payVal = stoi(temp_pay);

    int newPoints = 0;
    int newPayout = 0;
    if (temp_mode == "1"){
        newPoints = ptsVal;
        newPayout = payVal;
    } else {
        newPoints = ratingPoints[matchedIndex] + ptsVal;
        newPayout = payout[matchedIndex] + payVal;
    }

    // prevent negative rating points or payout
    if (newPoints < 0){ newPoints = 0; }
    if (newPayout < 0){ newPayout = 0; }

    adjustWorkerAccountStats(ratingPoints[matchedIndex], payout[matchedIndex], newPoints, newPayout);
    saveAccounts();

    cout << "\nUpdated '" << usernames[matchedIndex] << "' -> Rating Points: "
         << ratingPoints[matchedIndex] << ", Payout: " << payout[matchedIndex] << " PKR" << endl;
}

void adminMenu(int userIndex) {
    cout << "\nWelcome Admin: " << usernames[userIndex] << endl;

    string temp_option;
    int optionNum = 0;
    do{
        cout << "\nEnter '1' to Approve Pending Workers"
             << "\nEnter '2' to View 2D Hostel Summary & Manage Tasks"
             << "\nEnter '3' to Create New Admin Account"
             << "\nEnter '4' to View Student Complaints"
             << "\nEnter '5' to Adjust Worker Stats / Payout"
             << "\nEnter '6' to Logout: "; getline(cin, temp_option);
        while (temp_option != "1" && temp_option != "2" && temp_option != "3" && temp_option != "4" && temp_option != "5" && temp_option != "6"){
            cout << "Try again! Enter '1' to '6': "; getline(cin, temp_option);
        }

        optionNum = stoi(temp_option);
        switch (optionNum){
            case 1:
                adminApproveWorkers();
                break;
            case 2:
                adminManageTasks();
                break;
            case 3:
                adminCreateAdmin();
                break;
            case 4:
                adminViewComplaints();
                break;
            case 5:
                adminModifyWorkerStats();
                break;
            case 6:
                cout << "\nLogging out of Admin panel..." << endl;
                break;
        }
    } while (optionNum != 6);
}
