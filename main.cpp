// Name : Reg : Quote
// Syed Abdullah Ahmed : 2026718 : "Why did i think working in a team would be easy."
// Syed Ibrahim Kashif : 2026727 : "Why did i think working in a team would be easy. (2)"
// Momin Islam : 2026374 : "This was not the plan."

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
void viewStudentTasks(int userIndex);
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


int main() {

    cout << "Welcome to GIKI FixIt!" << endl;

    // first time setup: create first admin if no accounts exist
    loadAccounts(); //call loadAccounts to update userCount var
    loadTasks();
    loadComplaints();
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

void saveAccounts() {
    //writes updated data from RAM into db files; userCount is a global var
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
            string temp_isApproved, temp_tasksDone, temp_ratingPoints, temp_payout; //use a temporary string for vars that need to be typeconverted to int for int arrays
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

    // loading existing accounts from database
    loadAccounts();
    if (userCount >= MAX_USERS) {
        cout << "User database is full! Contact Admin." << endl;
        return;
    }

    // checking if first user; userCount global var alr updated to number of users in loadAccounts()
    if (userCount == 0){
        cout << "Signing up as admin!" << endl;
    }

    // declarations
    string temp_username, temp_password, temp_role;
    bool credentialsDone = false;

    // loop over both username and password so user can go back and change username
    while (credentialsDone == false){
        // username input and validation
        bool unique = false;
        while (unique == false){
            int i = 0; bool found = false;
            cout << "Enter a unique username: "; getline(cin, temp_username);
            if (temp_username.empty() || hasSpaceOrComma(temp_username)){
                cout << "Username cannot be empty or contain spaces/commas! Try again." << endl;
            }
            else{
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
                    usernames[userCount] = temp_username;
                    unique = true;
                }
            }
        }

        //password input and validation
        cout << "Enter a secure password (min 8 chars, no spaces/commas): "; getline(cin, temp_password);
        bool changeUsername = false;
        while ((temp_password.length() < 8 || hasSpaceOrComma(temp_password)) && changeUsername == false){
            string pwChoice;
            cout << "Password must be at least 8 characters with no spaces/commas!" << endl;
            cout << "Enter '1' to try again, '2' to change username, or '3' to exit sign up: "; getline(cin, pwChoice);
            while (pwChoice != "1" && pwChoice != "2" && pwChoice != "3"){
                cout << "Try again (1/2/3): "; getline(cin, pwChoice);
            }
            if (pwChoice == "1"){
                cout << "Enter a secure password: "; getline(cin, temp_password);
            }
            else if (pwChoice == "2"){
                changeUsername = true; // exits password loop and repeats outer username loop
            }
            else{
                cout << "Sign up cancelled." << endl;
                return;
            }
        }

        if (temp_password.length() >= 8 && hasSpaceOrComma(temp_password) == false){
            credentialsDone = true;
        }
    }
    passwords[userCount] = encryptPassword(temp_password);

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

    // filling in for rest of other users
    else{

        // role
        cout << "Enter '1' for student or '2' for worker: "; getline(cin, temp_role);
        while (temp_role != "1" && temp_role != "2"){
            cout << "Try again!\nEnter '1' for student or '2' for worker: "; getline(cin, temp_role);
        }

        // student
        if (temp_role == "1"){
            string temp_reg, temp_hostel, temp_room;
            cout << "Enter your 7-digit Reg #: "; getline(cin, temp_reg);
            while (temp_reg.length() != 7 || hasSpaceOrComma(temp_reg)){
                cout << "Try again!\nEnter your 7-digit Reg #: "; getline(cin, temp_reg);
            }

            cout << "Enter your Hostel (1-14 or GH or PL): "; getline(cin, temp_hostel); // GH is girls Hostel, and PL is Parents Lodge
            while (temp_hostel != "1" && temp_hostel != "2" && temp_hostel != "3" && temp_hostel != "4" &&
                   temp_hostel != "5" && temp_hostel != "6" && temp_hostel != "7" && temp_hostel != "8" &&
                   temp_hostel != "9" && temp_hostel != "10" && temp_hostel != "11" && temp_hostel != "12" &&
                   temp_hostel != "13" && temp_hostel != "14" && temp_hostel != "GH" && temp_hostel != "gh" &&
                   temp_hostel != "PL" && temp_hostel != "pl"){
                cout << "Try again!\nEnter your Hostel (1-14 or GH or PL): "; getline(cin, temp_hostel);
            }
            if (temp_hostel == "gh") temp_hostel = "GH";
            if (temp_hostel == "pl") temp_hostel = "PL";

            cout << "Enter your Room #: "; getline(cin, temp_room);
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

        // worker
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

    userCount++; //update total number of users

    saveAccounts();
    cout << "\nAccount created successfully!" << endl;
}

void signIn() {

    // loading accounts
    loadAccounts();

    // login loop
    bool successful = false;
    int i = 0;
    while (successful == false){
        string temp_username, temp_password;
        bool found = false;
        i = 0;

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
                cout << "\nPassword incorrect!" << endl << endl;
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

    // checking if pending approval
    if (isApproved[i] == 0){
        cout << "Account pending approval." << endl;
    }
    // calling menu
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


void viewStudentTasks(int userIndex) {
    loadTasks();

    int temp_count = 0;
    int pendingCount = 0, inProgressCount = 0, completedCount = 0;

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
            else if (taskStatus[i] == "In-Progress" || taskStatus[i] == "Active") inProgressCount++;
            else if (taskStatus[i] == "Completed") completedCount++;
        }
    }

    cout << "----------------------------------------------------------------------------------------------------------------" << endl;

    if (temp_count == 0) {
        cout << "You haven't created any tasks yet." << endl;
    } else {
        cout << "Summary -> Total: " << temp_count
             << " | Pending: " << pendingCount
             << " | In-Progress: " << inProgressCount
             << " | Completed: " << completedCount << endl;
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


    //add task to array
    taskID[taskCount] = "#" + to_string(taskCount + 1);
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

    viewStudentTasks(userIndex);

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

void rateTask(int userIndex) {
    loadTasks();
    loadAccounts();

    int unratedCount = 0;
    cout << "\n--------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(6)  << "ID"
         << setw(13) << "Type"
         << setw(14) << "Worker"
         << setw(13) << "Completed"
         << "Description" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < taskCount; i++) { // show completed tasks not yet rated (taskRating == 0)
        if (studentUsername[i] == usernames[userIndex] && taskStatus[i] == "Completed" && taskRating[i] == 0) {
            cout << left
                 << setw(6)  << taskID[i]
                 << setw(13) << taskType[i]
                 << setw(14) << workerUsername[i]
                 << setw(13) << dateCompleted[i]
                 << taskDesc[i] << endl;
            unratedCount++;
        }
    }
    cout << "--------------------------------------------------------------------------------" << endl;

    if (unratedCount == 0) {
        cout << "You have no completed unrated tasks right now." << endl;
        return;
    }

    string temp_taskID;
    int matchedIndex = -1;
    while (matchedIndex == -1) {
        cout << "\nEnter the Task ID to rate (e.g. #1) or '0' to cancel: "; getline(cin, temp_taskID);
        if (temp_taskID == "0") { cout << "Rating cancelled." << endl; return; }
        if (temp_taskID.empty() == false && temp_taskID[0] != '#') { temp_taskID = "#" + temp_taskID; }

        for (int i = 0; i < taskCount; i++) {
            if (taskID[i] == temp_taskID && studentUsername[i] == usernames[userIndex] &&
                taskStatus[i] == "Completed" && taskRating[i] == 0) {
                matchedIndex = i;
                break;
            }
        }
        if (matchedIndex == -1) { cout << "Invalid Task ID, not completed yet, or already rated. Try again." << endl; }
    }

    string temp_ratingStr;
    cout << "Rate the worker from 1 to 5 stars: "; getline(cin, temp_ratingStr);
    while (temp_ratingStr != "1" && temp_ratingStr != "2" && temp_ratingStr != "3" &&
           temp_ratingStr != "4" && temp_ratingStr != "5") {
        cout << "Try again! Enter a rating from 1 to 5: "; getline(cin, temp_ratingStr);
    }

    taskRating[matchedIndex] = stoi(temp_ratingStr);
    saveTasks();

    for (int w = 0; w < userCount; w++) { // refresh assigned worker's stats in accounts.csv
        if (usernames[w] == workerUsername[matchedIndex]) {
            int dummyDone = 0, dummyAgg = 0, dummyPay = 0;
            calculateWorkerStats(w, dummyDone, dummyAgg, dummyPay);
            break;
        }
    }

    cout << "\nThank you! Task " << taskID[matchedIndex] << " rated " << taskRating[matchedIndex] << "/5." << endl;
}

void studentMenu(int userIndex) {
    cout << "\nWelcome Student: " << usernames[userIndex] << endl;

    string temp_option;

    do {
        cout << "\nEnter '1' to create a task, '2' to display created tasks, '3' to register a complaint, '4' to rate a completed task, or '5' to return to main menu: "; getline(cin, temp_option);
        while (temp_option != "1" && temp_option != "2" && temp_option != "3" && temp_option != "4" && temp_option != "5"){
            cout << "Try again!\nEnter '1' to create a task, '2' to display created tasks, '3' to register a complaint, '4' to rate a completed task, or '5' to return to main menu: "; getline(cin, temp_option);
            cout << endl;
        }

        if (temp_option == "1"){
            createTask(userIndex);
        } else if (temp_option == "2") {
            viewStudentTasks(userIndex);
        } else if (temp_option == "3") {
            submitComplaint(userIndex);
        } else if (temp_option == "4") {
            rateTask(userIndex);
        }
    } while (temp_option != "5");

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
            string location = "H" + taskHostel[i] + "-" + taskRoom[i];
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
            string location = "H" + taskHostel[i] + "-" + taskRoom[i];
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
    if (completedTasks != 0){
        cout << "\n--- Your Worker Stats ---" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << left
             << setw(20) << "Tasks Completed"
             << setw(20) << "Aggregate Rating"
             << setw(14) << "Payout (PKR)" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << left
             << setw(20) << completedTasks
             << setw(20) << (to_string(aggRating) + "/5")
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
            cout << endl;
        }

        if (temp_option == "1"){
            displayWorkerTasks(userIndex);

            markAsCompleted(userIndex);
        } else if (temp_option == "2") {
            displayPendingTasks(userIndex);

            markAsActive(userIndex);
        } else if (temp_option == "3") {
            int completedTasks = 0, aggRating = 0, workerPayout = 0;

            calculateWorkerStats(userIndex, completedTasks, aggRating, workerPayout);
            displayWorkerStats(completedTasks, aggRating, workerPayout);
        }
    } while (temp_option != "4");

}

void adminMenu(int userIndex) {
    cout << "\nWelcome Admin: " << usernames[userIndex] << endl;
    // TODO (Turn 5 - Abdullah): Add admin oversight options

    cout << "\nThis is the admin menu! Stay tuned for further updates." <<endl;

}
