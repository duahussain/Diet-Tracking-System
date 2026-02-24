#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <stack>
#include <queue>
#include <algorithm>
using namespace std;

struct UserProfile {
    string username;
    char gender;
    int age;
    float height;
    float weight;
    string goal;
    int totalCalories = 0;
    int burnedCalories = 0;
    int waterGlasses = 0;

};

struct Action {
    string type;
    string detail;
    int calories;
};

float calculateBMI(float weight, float height) {
    if (height <= 0) return 0;
    return weight / (height * height);
}

int dailyCalories(char gender, float weight, const string& goal) {
    int cal;
    if (gender == 'M' || gender == 'm')
        cal = int(weight * 24);
    else
        cal = int(weight * 22);

    if (goal == "lose")
        cal -= 300;
    else if (goal == "gain")
        cal += 300;

    return cal > 1200 ? cal : 1200;
}

bool saveUserCredentials(const string& username, const string& password) {
    ofstream file("users.txt", ios::app);
    if (!file) {
        cerr << "Error: Cannot open users.txt for writing.\n";
        return false;
    }
    file << username << " " << password << "\n";
    return true;
}

bool verifyUserCredentials(const string& username, const string& password) {
    ifstream file("users.txt");
    if (!file) {
        cerr << "Error: Cannot open users.txt for reading.\n";
        return false;
    }
    string u, p;
    while (file >> u >> p) {
        if (u == username && p == password) {
            return true;
        }
    }
    return false;
}

bool saveUserProfile(const UserProfile& user) {
    ifstream infile("profiles.txt");
    map<string, UserProfile> profiles;
    if (infile) {
        string line;
        while (getline(infile, line)) {
            istringstream iss(line);
            UserProfile temp;
            if (!(iss >> temp.username >> temp.gender >> temp.age >> temp.height >> temp.weight >> temp.goal)) {
                continue;
            }
            profiles[temp.username] = temp;
        }
        infile.close();
    }

    profiles[user.username] = user;

    ofstream outfile("profiles.txt");
    if (!outfile) {
        cerr << "Error: Cannot open profiles.txt for writing.\n";
        return false;
    }
    for (const auto& p : profiles) {
        const UserProfile& u = p.second;
        outfile << u.username << " " << u.gender << " " << u.age << " "
                << u.height << " " << u.weight << " " << u.goal << "\n";
    }
    return true;
}

bool loadUserProfile(const string& username, UserProfile& user) {
    ifstream file("profiles.txt");
    if (!file) {
        cerr << "Error: Cannot open profiles.txt for reading.\n";
        return false;
    }
    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        UserProfile temp;
        if (!(iss >> temp.username >> temp.gender >> temp.age >> temp.height >> temp.weight >> temp.goal)) {
            continue;
        }
        if (temp.username == username) {
            user = temp;
            return true;
        }
    }
    return false;
}

bool saveDailyData(const UserProfile& user) {
    string filename = user.username + "_daily.txt";
    ofstream file(filename);
    if (!file) {
        cerr << "Error: Cannot open " << filename << " for writing.\n";
        return false;
    }
    file << user.totalCalories << " " << user.burnedCalories << " " << user.waterGlasses << "\n";
    return true;
}

bool loadDailyData(UserProfile& user) {
    string filename = user.username + "_daily.txt";
    ifstream file(filename);
    if (!file) {
        user.totalCalories = 0;
        user.burnedCalories = 0;
        user.waterGlasses = 0;
        return false;
    }
    file >> user.totalCalories >> user.burnedCalories >> user.waterGlasses;
    return true;
}

bool signUp(string& username) {
    string password;
    cout << "\n   SIGN UP   \n";
    cout << "Create Username: ";
    cin >> username;
    cout << "Create Password: ";
    cin >> password;

    ifstream infile("users.txt");
    string u, p;
    while (infile >> u >> p) {
        if (u == username) {
            cout << "Username already exists! Try signing in.\n";
            return false;
        }
    }

    if (!saveUserCredentials(username, password))
        return false;

    cout << "Account created successfully!\n";
    return true;
}

bool signIn(string& username) {
    string password;
    cout << "\n   SIGN IN   \n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    if (verifyUserCredentials(username, password)) {
        cout << "Login successful!\n";
        return true;
    }
    else {
        cout << "Invalid login!\n";
        return false;
    }
}

map<string, pair<int,int>> foodDB = {
    {"Roti", {80, 10}},
    {"Chicken", {250, 5}},
    {"Daal", {180, 8}},
    {"Rice", {200, 7}},
    {"Paratha", {300, 6}},
    {"Egg", {70, 12}}
};

map<string, int> workoutDB = {
    {"walking", 4},
    {"jogging", 8},
    {"pushups", 7},
    {"cycling", 6},
    {"dancing", 5},
    {"squats", 6},
    {"strength", 9}
};

stack<Action> actionStack;
queue<string> workoutQueue;

void showFoodList() {
    cout << "\nAvailable Food:\n";
    int i = 0;
    for (auto &f : foodDB) {
        cout << i++ << ". " << f.first << " - " << f.second.first << " kcal/unit, "
             << f.second.second << " units available\n";
    }
}

void showWorkoutList() {
    cout << "\nAvailable Workouts:\n";
    int i = 0;
    for (auto &w : workoutDB) {
        cout << i++ << ". " << w.first << " (" << w.second << " kcal/min)\n";
    }
}

void addFoodIntake(UserProfile& user) {
    showFoodList();
    int idx, qty;
    cout << "Select food by number: ";
    cin >> idx;
    if (idx < 0 || idx >= (int)foodDB.size()) {
        cout << "Invalid choice!\n";
        return;
    }

    auto it = foodDB.begin();
    advance(it, idx);

    cout << "Enter quantity to eat: ";
    cin >> qty;

    if (qty <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }

    if (qty > it->second.second) {
        cout << "Not enough quantity available! Available: " << it->second.second << "\n";
        return;
    }

    int calories = it->second.first * qty;
    user.totalCalories += calories;
    it->second.second -= qty;

    Action act = { "food", it->first + " x" + to_string(qty), calories };
    actionStack.push(act);

    cout << "You consumed " << calories << " kcal from " << qty << " " << it->first << "(s).\n";
}

void addWorkoutIntake(UserProfile& user) {
    showWorkoutList();
    int idx, minutes;
    cout << "Select workout by number: ";
    cin >> idx;
    if (idx < 0 || idx >= (int)workoutDB.size()) {
        cout << "Invalid choice!\n";
        return;
    }

    auto it = workoutDB.begin();
    advance(it, idx);

    cout << "Enter workout duration in minutes: ";
    cin >> minutes;

    if (minutes <= 0) {
        cout << "Duration must be positive.\n";
        return;
    }

    int burnedCalories = it->second * minutes;
    user.burnedCalories += burnedCalories;

    Action act = { "workout", it->first + " " + to_string(minutes) + " min", -burnedCalories };
    actionStack.push(act);

    cout << "You burned " << burnedCalories << " kcal doing " << it->first << " for "
         << minutes << " minutes.\n";
}

void addFoodToDB() {
    string foodName;
    int cal, qty;
    cout << "Enter new food name: ";
    cin.ignore();
    getline(cin, foodName);
    if (foodDB.find(foodName) != foodDB.end()) {
        cout << "Food already exists!\n";
        return;
    }
    cout << "Enter calories per unit: ";
    cin >> cal;
    cout << "Enter quantity available: ";
    cin >> qty;
    if (cal <= 0 || qty <= 0) {
        cout << "Calories and quantity must be positive.\n";
        return;
    }
    foodDB[foodName] = {cal, qty};
    cout << "Food added successfully.\n";
}

void addWorkoutToDB() {
    string workoutName;
    int calBurn;
    cout << "Enter new workout name: ";
    cin.ignore();
    getline(cin, workoutName);
    if (workoutDB.find(workoutName) != workoutDB.end()) {
        cout << "Workout already exists!\n";
        return;
    }
    cout << "Enter calories burned per minute: ";
    cin >> calBurn;
    if (calBurn <= 0) {
        cout << "Calories burned per minute must be positive.\n";
        return;
    }
    workoutDB[workoutName] = calBurn;
    cout << "Workout added successfully.\n";
}

void manageFood(UserProfile& user) {
    int choice;
    do {
        cout << "\n   Food Management   \n";
        cout << "1. Add Food Intake\n";
        cout << "2. Add New Food\n";
        cout << "0. Back to Main Menu\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addFoodIntake(user);
                break;
            case 2:
                addFoodToDB();
                break;
            case 0:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

void manageWorkout(UserProfile& user) {
    int choice;
    do {
        cout << "\n   Workout Management   \n";
        cout << "1. Add Workout\n";
        cout << "2. Add New Workout\n";
        cout << "0. Back to Main Menu\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addWorkoutIntake(user);
                break;
            case 2:
                addWorkoutToDB();
                break;
            case 0:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

void undoLastAction(UserProfile& user) {
    if (actionStack.empty()) {
        cout << "Nothing to undo!\n";
        return;
    }
    Action last = actionStack.top();
    actionStack.pop();

    if (last.type == "food") {
        user.totalCalories -= last.calories;
        string foodName = last.detail.substr(0, last.detail.find(" x"));
        int qty = stoi(last.detail.substr(last.detail.find(" x") + 2));
        foodDB[foodName].second += qty;

        cout << "Undid food intake: " << last.detail << "\n";
    }
    else if (last.type == "workout") {
        user.burnedCalories -= (-last.calories);
        cout << "Undid workout: " << last.detail << "\n";
    }
}

void addWaterIntake(UserProfile& user) {
    int glasses;
    cout << "Enter number of water glasses to add: ";
    cin >> glasses;
    if (glasses <= 0) {
        cout << "Must add at least one glass.\n";
        return;
    }

    const int MAX_WATER_GLASSES = 15;
    if (user.waterGlasses + glasses > MAX_WATER_GLASSES) {
        cout << "Adding " << glasses << " glasses exceeds the daily maximum (" << MAX_WATER_GLASSES << ").\n";
        cout << "You can add up to " << (MAX_WATER_GLASSES - user.waterGlasses) << " more glasses today.\n";
        return;
    }

    user.waterGlasses += glasses;
    cout << "Total water intake today: " << user.waterGlasses << " glasses.\n";

    if (user.waterGlasses < 8)
        cout << "You should drink more water for better hydration.\n";
    else if (user.waterGlasses <= 12)
        cout << "Good job! Your water intake is adequate.\n";
    else
        cout << "You are drinking a lot of water. Keep it balanced.\n";
}

void viewBMIAndGoal(const UserProfile& user) {
    float bmi = calculateBMI(user.weight, user.height);
    float heightFeet = user.height * 3.28084f;
    cout << "\nBMI: " << bmi << "\n";
    cout << "Goal: " << user.goal << "\n";
    cout << "Height: " << user.height << " meters (" << heightFeet << " feet)\n";
    cout << "Daily Calorie Requirement: " << dailyCalories(user.gender, user.weight, user.goal) << " kcal\n";
}

void viewDailyStatus(const UserProfile& user) {
    int calNeeded = dailyCalories(user.gender, user.weight, user.goal);
    int netCal = user.totalCalories - user.burnedCalories;

    cout << "\n   DAILY STATUS   \n";
    cout << "Calories Eaten: " << user.totalCalories << "\n";
    cout << "Calories Burned: " << user.burnedCalories << "\n";
    cout << "Net Calories: " << netCal << "\n";
    cout << "Water Intake: " << user.waterGlasses << " glasses\n";
    cout << "Allowed Calories: " << calNeeded << "\n";

    if (netCal > calNeeded)
        cout << "You exceeded your calorie limit!\n";
    else
        cout << "You are within your calorie limit. Great job!\n";
}

void addWorkoutReminder() {
    string wrk;
    cout << "Enter workout to schedule: ";
    cin.ignore();
    getline(cin, wrk);
    workoutQueue.push(wrk);
    cout << "Workout added to schedule: " << wrk << "\n";

    if (!workoutQueue.empty()) {
        cout << "Next workout reminder: " << workoutQueue.front() << "\n";
    }
}

void viewNextWorkoutReminder() {
    if (workoutQueue.empty()) {
        cout << "No scheduled workouts.\n";
    }
    else {
        cout << "Next workout: " << workoutQueue.front() << "\n";
    }
}

void completeNextWorkoutReminder() {
    if (workoutQueue.empty()) {
        cout << "No scheduled workouts.\n";
    }
    else {
        cout << "Completed workout: " << workoutQueue.front() << "\n";
        workoutQueue.pop();
    }
}

int main() {
    string username;
    int accChoice;
    bool loggedIn = false;

    cout << "   DIET TRACKING SYSTEM   \n";
    while (true) {
        cout << "1. Sign Up\n2. Sign In\nChoose: ";
        cin >> accChoice;

        if (accChoice == 1) {
            if (signUp(username)) {
                loggedIn = true;
                break;
            }
        }
        else if (accChoice == 2) {
            if (signIn(username)) {
                loggedIn = true;
                break;
            }
        }
        else {
            cout << "Invalid option!\n";
        }
    }

    if (!loggedIn) return 0;

    UserProfile user;
    user.username = username;

    if (!loadUserProfile(username, user)) {
        cout << "Enter Gender (M/F): ";
        cin >> user.gender;
        cout << "Enter Age: ";
        cin >> user.age;
        cout << "Enter Height (meters): ";
        cin >> user.height;
        cout << "Enter Weight (kg): ";
        cin >> user.weight;
        cout << "Enter Goal (lose/gain/maintain): ";
        cin >> user.goal;

        if (!saveUserProfile(user)) {
            cerr << "Failed to save user profile.\n";
        }
    }

    loadDailyData(user);

    int choice;
    do {
        cout << "\n      MENU     \n";
        cout << "1. Manage Food\n";
        cout << "2. Manage Workout\n";
        cout << "3. View BMI / Goal Status\n";
        cout << "4. Add Water Intake\n";
        cout << "5. Update Weight\n";
        cout << "6. View Daily Status\n";
        cout << "7. Undo Last Action\n";
        cout << "8. Add Workout Reminder\n";
        cout << "9. View Next Workout Reminder\n";
        cout << "10. Complete Next Workout Reminder\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manageFood(user);
                break;
            case 2:
                manageWorkout(user);
                break;
            case 3:
                viewBMIAndGoal(user);
                break;
            case 4:
                addWaterIntake(user);
                break;
            case 5: {
                float newWeight;
                cout << "Enter updated weight (kg): ";
                cin >> newWeight;
                user.weight = newWeight;
                cout << "Weight updated!\n";
                break;
            }
            case 6:
                viewDailyStatus(user);
                break;
            case 7:
                undoLastAction(user);
                break;
            case 8:
                addWorkoutReminder();
                break;
            case 9:
                viewNextWorkoutReminder();
                break;
            case 10:
                completeNextWorkoutReminder();
                break;
            case 0:
                cout << "Saving data... Goodbye! \n";
                if (!saveUserProfile(user))
                    cerr << "Warning: Failed to save user profile.\n";
                if (!saveDailyData(user))
                    cerr << "Warning: Failed to save daily data.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
