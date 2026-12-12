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


//prototype functions; TODO do for all
string encryptPassword(string password, int index = 0);
void saveAccounts();
void loadAccounts();
void signUp();
void signIn();
void studentMenu(int userIndex);
void workerMenu(int userIndex);
void adminMenu(int userIndex);
int countWords(const char* desc);
void createTask(int userIndex);
void viewStudentTasks(int userIndex);
void saveTasks();
void loadTasks();
void saveComplaints();
void loadComplaints();
void submitComplaint(int userIndex);
string getCurrentDate();
void displayWorkerTasks(int userIndex);
void markAsCompleted(int userIndex);
void displayPendingTasks();
void markAsActive(int userIndex);


int main() {

    cout << "Welcome to GIKI FixIt!" << endl;

    // first time setup: create first admin if no accounts exist
    loadAccounts(); //call loadAccounts to update userCount var
    if (userCount == 0) {
        signUp();
    }

    string choice = ""; //TODO; why not convert this to simple do-while, lol
    while (choice != "3") {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. Sign In" << endl;
        cout << "2. Sign Up" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: "; cin >> choice;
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
    if (index >= password.length()) {
        return password; // Base case
    }
    password[index] = password[index] + 3; // Shift character by +3
    return encryptPassword(password, index + 1); // Recursive call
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

    // checking if first user; userCount global var alr updated to number of users in loadAccounts()
    if (userCount == 0){
        cout << "Signing up as admin!" << endl;
    }

    // declarations
    string temp_username, temp_password, temp_role;
    bool unique = false;

    // username input and validation
    while (unique == false){
        int i = 0; bool found = false;
        cout << "Enter a unique username: "; cin >> temp_username;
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

    //password input and validation
    cout << "Enter a secure password: "; cin >> temp_password;
    while (temp_password.length() < 8){
        cout << "Try again!\nEnter a secure password: "; cin >> temp_password;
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
        cout << "Enter '1' for student or '2' for worker: "; cin >> temp_role;
        while (temp_role != "1" && temp_role != "2"){
            cout << "Try again!\nEnter '1' for student or '2' for worker: "; cin >> temp_role;
        }

        // student
        if (temp_role == "1"){
            string temp_reg, temp_hostel, temp_room;
            cout << "Enter your 7-digit Reg #: "; cin >> temp_reg;
            while (temp_reg.length() != 7){
                cout << "Try again!\nEnter your 7-digit Reg #: "; cin >> temp_reg;
            }

            cout << "Enter your Hostel (1-14 or GH or PL): "; cin >> temp_hostel; // GH is girls Hostel, and PL is Parents Lodge
            while (temp_hostel != "1" && temp_hostel != "2" && temp_hostel != "3" && temp_hostel != "4" &&
                   temp_hostel != "5" && temp_hostel != "6" && temp_hostel != "7" && temp_hostel != "8" &&
                   temp_hostel != "9" && temp_hostel != "10" && temp_hostel != "11" && temp_hostel != "12" &&
                   temp_hostel != "13" && temp_hostel != "14" && temp_hostel != "GH" && temp_hostel != "gh" &&
                   temp_hostel != "PL" && temp_hostel != "pl"){
                cout << "Try again!\nEnter your Hostel (1-14 or GH or PL): "; cin >> temp_hostel;
            }
            if (temp_hostel == "gh") temp_hostel = "GH";
            if (temp_hostel == "pl") temp_hostel = "PL";

            cout << "Enter your Room #: "; cin >> temp_room;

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
            cout << "\nSelect your speciality. '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC expertise: "; cin >> temp_skill;
            while (temp_skill != "1" && temp_skill != "2" && temp_skill != "3" && temp_skill != "4" && temp_skill != "5"){
                cout << "Try again!\nEnter '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC expertise: "; cin >> temp_skill;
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
    while (successful == false){ //TODO reroute back to main menu instead of signin menu if username or password incorrect; or atleast give the user an option to do so
        string temp_username, temp_password;
        bool found = false;
        i = 0;

        cout << "Enter your username: "; cin >> temp_username; //TODO check if username exists BEFORE prompting for password
        cout << "Enter your password: "; cin >> temp_password;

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
            cout << "\nUsername not found! Try again." << endl << endl;
        }
        // checking if password is correct
        else if (encryptPassword(temp_password) == passwords[i]){
            successful = true;
        }
        else{
            cout << "\nUsername or password incorrect!" << endl << endl;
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

    cout << "\n----------------------------------------------------------------------------------------------------------" << endl;
    cout << left
         << setw(6)  << "ID"
         << setw(13) << "Type"
         << setw(9)  << "Urgency"
         << setw(14) << "Status"
         << setw(14) << "Worker"
         << setw(13) << "Created"
         << setw(13) << "Completed"
         << "Description" << endl;
    cout << "----------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < taskCount; i++) {
        if (studentUsername[i] == usernames[userIndex]) {
            cout << left
                 << setw(6)  << taskID[i]
                 << setw(13) << taskType[i]
                 << setw(9)  << taskUrgency[i]
                 << setw(14) << taskStatus[i]
                 << setw(14) << workerUsername[i]
                 << setw(13) << dateCreated[i]
                 << setw(13) << dateCompleted[i]
                 << taskDesc[i] << endl;

            temp_count++;
            if (taskStatus[i] == "Pending") pendingCount++;
            else if (taskStatus[i] == "In-Progress" || taskStatus[i] == "Active") inProgressCount++;
            else if (taskStatus[i] == "Completed") completedCount++;
        }
    }

    cout << "----------------------------------------------------------------------------------------------------------" << endl;

    if (temp_count == 0) {
        cout << "You haven't created any tasks yet." << endl;
    } else {
        cout << "Summary -> Total: " << temp_count
             << " | Pending: " << pendingCount
             << " | In-Progress: " << inProgressCount
             << " | Completed: " << completedCount << endl;
    }
}

//TODO humanize this!!
// Pointer-based word counter (also blocks commas to protect tasks.csv)
int countWords(const char* desc){
    int words = 0;
    bool inWord = false;

    while (*desc != '\0'){
        if (*desc == ','){
            return -1; // comma breaks CSV format
        }
        if (*desc == ' ' || *desc == '\t' || *desc == '\n'){
            inWord = false;
        }
        else if (inWord == false){
            inWord = true;
            words++;
        }
        desc++;
    }
    return words;
}

//TODO reordering of functions; doesnt  matter now as prototyped them above
void createTask(int userIndex){
    string temp_taskType, temp_taskDesc;
    int temp_taskUrgency, temp_allowedHours;

    //task type input, validation, and mapping onto fullform
    cout << "\nEnter '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC issues: "; cin >> temp_taskType;
    while (temp_taskType != "1" && temp_taskType != "2" && temp_taskType != "3" && temp_taskType != "4" && temp_taskType != "5"){
        cout << "Try again!\nEnter '1' for Plumbing, '2' for Electrical, '3' for Carpentry, '4' for Network, or '5' for HVAC issues: "; cin >> temp_taskType;
    }

    if (temp_taskType == "1") temp_taskType = "Plumbing"; else if (temp_taskType == "2") temp_taskType = "Electrical"; else if (temp_taskType == "3") temp_taskType = "Carpentry"; else if (temp_taskType == "4") temp_taskType = "Network"; else if (temp_taskType == "5") temp_taskType = "HVAC";

    //task desc
    cout << "Enter a brief description of your issue (<20 words and must not include commas): ";
    cin.ignore(); //ignores left over line by cin
    getline(cin, temp_taskDesc); //input
    int wordCount = countWords(temp_taskDesc.c_str());
    while (wordCount < 1 || wordCount > 20){
        cout << "Try again! Enter 1 to 20 words with no commas: ";
        getline(cin, temp_taskDesc);
        wordCount = countWords(temp_taskDesc.c_str());
    }

    //task urgency; NOTE: urgency scale has been changed from 1-5 to 1-3; thus, the formulae for allowed hours asw
    string temp_urgencyStr;
    cout << "Rate the urgency of your task from 1-3 (1 being the least urgent): "; cin >> temp_urgencyStr;
    while (temp_urgencyStr != "1" && temp_urgencyStr != "2" && temp_urgencyStr != "3"){
        cout << "Try again!\nRate the urgency of your task from 1-3 (1 being the least urgent): "; cin >> temp_urgencyStr;
    }
    temp_taskUrgency = stoi(temp_urgencyStr); //used str for input initially as good practise

    temp_allowedHours = (8-2*temp_taskUrgency)*24; //TODO revise formula


    //add task to array
    taskID[taskCount] = "#" + to_string(taskCount + 1); //TODO might alter this
    studentUsername[taskCount] = usernames[userIndex];
    taskHostel[taskCount] = hostel[userIndex]; //TODO this works on the assumption that a student can only create a task for their own hostel and room
    taskRoom[taskCount] = room[userIndex];
    taskDesc[taskCount] = temp_taskDesc;
    workerUsername[taskCount] = "N/A";
    dateCreated[taskCount] = "DD-MM-YYYY"; //TODO work on date and time using <ctime>; used a placeholder for now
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

//TODO humanize this
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    int day = ltm->tm_mday;
    int month = 1 + ltm->tm_mon;
    int year = 1900 + ltm->tm_year;

    string d = (day < 10 ? "0" : "") + to_string(day);
    string m = (month < 10 ? "0" : "") + to_string(month);
    return d + "-" + m + "-" + to_string(year);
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

    //TODO do this for all later
    // if (complaintCount >= MAX_COMPLAINTS) {
    //     cout << "\nComplaint database is full. Contact Admin." << endl;
    //     return;
    // }

    bool hasTasks = false;
    for (int i = 0; i < taskCount; i++) {
        if (studentUsername[i] == usernames[userIndex]) {
            hasTasks = true;
            break;
        }
    }

    if (!hasTasks) {
        cout << "\nYou have no tasks to file a complaint about." << endl;
        return;
    }

    viewStudentTasks(userIndex);

    string targetTaskID;
    bool validTask = false;
    while (!validTask) {
        cout << "\nEnter the Task ID to complain about (e.g. #1) or '0' to exit: ";
        cin >> targetTaskID;

        if (targetTaskID == "0") {
            cout << "Complaint cancelled." << endl;
            return;
        }

        if (targetTaskID[0] != '#') {
            targetTaskID = "#" + targetTaskID;
        }

        for (int i = 0; i < taskCount; i++) {
            if (taskID[i] == targetTaskID && studentUsername[i] == usernames[userIndex]) {
                validTask = true;
                break;
            }
        }

        if (!validTask) {
            cout << "Invalid Task ID or task does not belong to you. Try again." << endl;
        }
    }

    string temp_feedback;
    cout << "Enter your feedback/complaint (1 to 30 words, no commas): ";
    cin.ignore();
    getline(cin, temp_feedback);

    int wordCount = countWords(temp_feedback.c_str());
    while (wordCount < 1 || wordCount > 30) {
        cout << "Try again! Enter 1 to 30 words with no commas: ";
        getline(cin, temp_feedback);
        wordCount = countWords(temp_feedback.c_str());
    }

    //TODO make these consistent with the rest of the program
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
    // TODO (Turn 2 - Ibrahim): Add task creation and student options

    string temp_option;

    do {
        cout << "\nEnter '1' to create a task, '2' to display created tasks, '3' to register a complaint, or '4' to return to main menu: "; cin >> temp_option;
        while (temp_option != "1" && temp_option != "2" && temp_option != "3"  && temp_option != "4"){
            cout << "Try again!\nEnter '1' to create a task, '2' to load existing tasks, '3' to register a complaint, or '4' to return to main menu: "; cin >> temp_option;
            cout << endl;
        }

        if (temp_option == "1"){
            createTask(userIndex);
        } else if (temp_option == "2") {
            viewStudentTasks(userIndex);
        } else if (temp_option=="3") {
            submitComplaint(userIndex);
        }
    } while (temp_option != "4");

}

void displayWorkerTasks(int userIndex){
    //displays both tasks that are accepted by working and are pending and the tasks that are accepted by the worker and are completed
    loadTasks();

    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (workerUsername[i] == usernames[userIndex]) { //only display tasks created by the same user
            cout << "\n" << taskID[i] << ", " << taskType[i] << ", " << taskDesc[i] << ", " << taskUrgency[i] << ", " << dateCreated[i] << ", " << taskStatus[i] << ", " << dateCompleted[i] << ", " << taskRating[i] << ", " << taskHostel[i] << ", " << taskRoom[i]; //TODO might add/remove some elements from here
            temp_count++;

        }
    }

    if (temp_count == 0) {
        cout << "\nYou havent completed any tasks yet!";
    }

    cout << endl;
}

//TODO use pointer for this
void markAsCompleted(int userIndex){
    loadTasks();

    //dont prompt if worker has no pending/completed tasks; TODO: must be a more efficient way of doing this. too sleepy rn
    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (workerUsername[i] == usernames[userIndex]) {
            temp_count++;
            break;

        }
    }

    if (temp_count != 0) {
        string temp_markAsCompleted;
        cout << "\nEnter '1' if you want to mark an aboved displayed task as completed or '2' to exit: "; cin >> temp_markAsCompleted;
        while (temp_markAsCompleted != "1" && temp_markAsCompleted != "2"){
            cout << "Try again!\nEnter '1' if you want to mark a pending task listed above as completed or '2' to Exit: "; cin >> temp_markAsCompleted;
            cout << endl;
        }

        if (temp_markAsCompleted == "1"){
            string temp_taskID;
            cout << "Enter the TaskID (e.g. #1) of the task you want to mark as completed: "; cin >> temp_taskID;

            bool taskID_found = false;
            for (int i=0; i<taskCount; i++){
                if (taskID[i] == temp_taskID){
                    taskID_found = true;
                    taskStatus[i] = "Completed";
                }
            }

            if (taskID_found == false){
                cout << "\nTaskID not found. Try again!"; //TODO: more validation
            } else {
                cout << "\nTask marked as completed!";
            }

            cout << endl;
        }

        saveTasks();
    }
}

void displayPendingTasks(){
    loadTasks();

    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (taskStatus[i] == "Pending") { //only display pending tasks
            cout << "\n" << taskID[i] << ", " << taskType[i] << ", " << taskDesc[i] << ", " << taskUrgency[i] << ", " << dateCreated[i] << ", " << taskStatus[i] << ", " << taskHostel[i] << ", " << taskRoom[i]; //TODO might add/remove some elements from here
            temp_count++;

        }
    }

    if (temp_count == 0) {
        cout << "\nNo pending tasks found. You are free for now!";
    }

    cout << endl;
}

void markAsActive(int userIndex){
    loadTasks();

    int temp_count = 0;
    for (int i=0; i<taskCount; i++){
        if (taskStatus[i] == "Pending") {
            temp_count++;
            break;

        }
    }

    if (temp_count != 0) {
        string temp_markAsActive;
        cout << "\nEnter '1' if you want to mark an above displayed task as active or '2' to exit: "; cin >> temp_markAsActive;
        while (temp_markAsActive != "1" && temp_markAsActive != "2"){
            cout << "Try again!\nEnter '1' if you want to mark a pending task listed above as completed or '2' to Exit: "; cin >> temp_markAsActive;
            cout << endl;
        }

        if (temp_markAsActive == "1"){
            string temp_taskID;
            cout << "Enter the TaskID of the task you want to mark as active: "; cin >> temp_taskID;

            bool taskID_found = false;
            for (int i=0; i<taskCount; i++){
                if (taskID[i] == temp_taskID){
                    taskID_found = true;
                    taskStatus[i] = "Active";
                    workerUsername[i] = usernames[userIndex];
                }
            }

            if (taskID_found == false){
                cout << "\nTaskID not found. Try again!";
            } else {
                cout << "\nTask marked as active!";
            }

            cout << endl;
        }

        saveTasks();
    }
}

void calculateWorkerStats(int& completedTasks, int& aggRating, int& workerPayout ){
    loadTasks();

    int temp_ratingPoints = 0, temp_totalRating = 0, temp_ratedTasks = 0, temp_lateTasks = 0;

    for (int i=0; i<taskCount; i++){
        if (taskRating[i] != 0){
            temp_totalRating+=taskRating[i];
            temp_ratedTasks++;
        }
        if (taskStatus[i] == "Completed"){
            completedTasks++;
        }
        if (1 == 0){ //TODO fix this check after implementing ctime properly
            temp_lateTasks++;
        }
    }

    if (completedTasks != 0){
        if (temp_ratedTasks != 0){
            aggRating = temp_totalRating/temp_ratedTasks; //TODO fix int conversion
        } else {
            aggRating = 3;
            temp_totalRating = aggRating * completedTasks; //TODO revise default task rating,
        }

        // temp_ratingPoints= (completedTasks*10)+(temp_totalRating*2)-(temp_lateTasks*5);
        // workerPayout = (completedTasks*500)+(temp_ratingPoints*25);
    }
}

void displayWorkerStats(int completedTasks, int aggRating, int workerPayout){
    if (completedTasks != 0){
        //TODO make this a table
        cout<<"\n--- Your Worker Stats ---";
        cout<<"\nTasks Completed: "<<completedTasks;
        cout<<"\nAggregate Rating: "<<aggRating;
        cout<<"\nPayout: "<<workerPayout<<endl;
    } else {
        cout<<"\nYou havent completed any tasks yet!"<<endl;
    }
}

void workerMenu(int userIndex) {
    cout << "\nWelcome Worker: " << usernames[userIndex] << endl;
    // TODO (Turn 4 - Ibrahim): Add worker portal options

    string temp_option;
    do {
        cout << "\nEnter '1' to display your active or completed tasks, '2' to display pending tasks, '3' to view your rating and payout, or '4' to return to main menu: "; cin >> temp_option;
        while (temp_option != "1" && temp_option != "2" && temp_option != "3" && temp_option != "4"){
            cout << "Try again!\nEnter '1' to display your active or completed tasks, '2' to display pending tasks, '3' to view your stats, or '4' to return to main menu: "; cin >> temp_option;
            cout << endl;
        }

        if (temp_option == "1"){
            displayWorkerTasks(userIndex);

            markAsCompleted(userIndex);
        } else if (temp_option == "2") {
            displayPendingTasks();

            markAsActive(userIndex);
        } else if (temp_option == "3") {
            int completedTasks = 0, aggRating = 0, workerPayout = 0;

            calculateWorkerStats(completedTasks, aggRating, workerPayout);
            displayWorkerStats(completedTasks, aggRating, workerPayout);
        }
    } while (temp_option != "4");

}

void adminMenu(int userIndex) {
    cout << "\nWelcome Admin: " << usernames[userIndex] << endl;
    // TODO (Turn 5 - Abdullah): Add admin oversight options

    cout << "\nThis is the admin menu! Stay tuned for further updates." <<endl;

}
