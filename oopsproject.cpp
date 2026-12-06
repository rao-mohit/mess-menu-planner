#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

const int DAYS = 7;
const int MAX_DISHES = 5;

// Structure for Dish
struct Dish {
    string name;
    double costPerStudent;

    Dish() {
        name = "";
        costPerStudent = 0.0;
    }

    Dish(string dishName, double cost) {
        name = dishName;
        costPerStudent = cost;
    }
};

// Class for Daily Menu
class Menu {
private:
    string dayName;
    Dish dishes[MAX_DISHES];
    int dishCount;

public:
    Menu(string name = "") {
        dayName = name;
        dishCount = 0;
    }

    // Add Dish using this pointer
    Menu& addDish(const Dish& dish) {
        if (dishCount < MAX_DISHES) {
            dishes[dishCount] = dish;
            dishCount++;
        }

        return *this;
    }

    string getDayName() const {
        return dayName;
    }

    int getDishCount() const {
        return dishCount;
    }

    Dish getDish(int index) const {
        return dishes[index];
    }

    // Calculate daily cost
    double calculateCostPerStudent() const {
        double total = 0;

        for (int i = 0; i < dishCount; i++) {
            total += dishes[i].costPerStudent;
        }

        return total;
    }

    // Display daily menu
    void displayMenu() const {
        cout << "\n" << dayName << " MENU\n";

        cout << "---------------------------------------------\n";

        if (dishCount == 0) {
            cout << "No dishes added.\n";
            return;
        }

        cout << left << setw(25) << "Dish"
             << right << setw(15) << "Cost/student\n";

        cout << "---------------------------------------------\n";

        for (int i = 0; i < dishCount; i++) {
            cout << left << setw(25) << dishes[i].name
                 << right << setw(10)
                 << fixed << setprecision(2)
                 << dishes[i].costPerStudent << " Rs\n";
        }

        cout << "---------------------------------------------\n";

        cout << "Total cost per student: "
             << fixed << setprecision(2)
             << calculateCostPerStudent() << " Rs\n";
    }
};

// Main Mess Planner Class
class MessPlanner {
private:
    Menu menus[DAYS];

    string dayNames[DAYS] = {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday",
        "Sunday"
    };

    // Compare dish names
    bool sameName(string first, string second) const {

        if (first.length() != second.length()) {
            return false;
        }

        for (int i = 0; i < (int)first.length(); i++) {

            if (tolower((unsigned char)first[i]) !=
                tolower((unsigned char)second[i])) {

                return false;
            }
        }

        return true;
    }

public:

    MessPlanner() {

        for (int i = 0; i < DAYS; i++) {
            menus[i] = Menu(dayNames[i]);
        }
    }

    // Create Weekly Menu
    void inputWeeklyMenus() {

        cout << "\n========== ENTER WEEKLY MESS MENU ==========\n";

        for (int day = 0; day < DAYS; day++) {

            int numberOfDishes;

            cout << "\n" << dayNames[day] << "\n";

            cout << "How many dishes (1-5)? ";

            while (!(cin >> numberOfDishes) ||
                   numberOfDishes < 1 ||
                   numberOfDishes > MAX_DISHES) {

                cout << "Enter a number between 1 and 5: ";

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            for (int i = 0; i < numberOfDishes; i++) {

                string dishName;
                double cost;

                cout << "Enter dish " << i + 1 << " name: ";

                getline(cin, dishName);

                while (dishName.empty()) {

                    cout << "Dish name cannot be empty: ";

                    getline(cin, dishName);
                }

                cout << "Enter cost per student (Rs): ";

                while (!(cin >> cost) || cost < 0) {

                    cout << "Enter valid cost: ";

                    cin.clear();

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                Dish newDish(dishName, cost);

                menus[day].addDish(newDish);
            }
        }
    }

    // Display Weekly Menu
    void displayWeeklyMenu() const {

        cout << "\n========== WEEKLY MESS MENU ==========\n";

        for (int i = 0; i < DAYS; i++) {

            menus[i].displayMenu();
        }
    }

    // Detect Repeated Dishes
    void displayRepeatedDishes() const {

        cout << "\n========== REPEATED DISHES ==========\n";

        bool foundAny = false;

        for (int day1 = 0; day1 < DAYS; day1++) {

            for (int dish1 = 0;
                 dish1 < menus[day1].getDishCount();
                 dish1++) {

                Dish current = menus[day1].getDish(dish1);

                bool appearedEarlier = false;
                bool appearsAgain = false;

                // Check previous dishes
                for (int previousDay = 0;
                     previousDay <= day1;
                     previousDay++) {

                    int limit = (previousDay == day1)
                                ? dish1
                                : menus[previousDay].getDishCount();

                    for (int previousDish = 0;
                         previousDish < limit;
                         previousDish++) {

                        if (sameName(
                            current.name,
                            menus[previousDay].getDish(previousDish).name)) {

                            appearedEarlier = true;
                        }
                    }
                }

                if (appearedEarlier) {
                    continue;
                }

                // Check future dishes
                for (int day2 = day1; day2 < DAYS; day2++) {

                    int start = (day2 == day1) ? dish1 + 1 : 0;

                    for (int dish2 = start;
                         dish2 < menus[day2].getDishCount();
                         dish2++) {

                        if (sameName(
                            current.name,
                            menus[day2].getDish(dish2).name)) {

                            appearsAgain = true;
                        }
                    }
                }

                if (appearsAgain) {

                    cout << "- " << current.name
                         << " (Repeated in the week)\n";

                    foundAny = true;
                }
            }
        }

        if (!foundAny) {
            cout << "No repeated dishes found.\n";
        }
    }

    // Weekly Cost Summary
    void displayWeeklyCostSummary() const {

        cout << "\n========== COST SUMMARY ==========\n";

        cout << left << setw(15) << "Day"
             << right << setw(20) << "Cost per student\n";

        cout << "-----------------------------------\n";

        double weeklyTotal = 0;

        for (int i = 0; i < DAYS; i++) {

            double dailyCost = menus[i].calculateCostPerStudent();

            cout << left << setw(15) << menus[i].getDayName()
                 << right << setw(12)
                 << fixed << setprecision(2)
                 << dailyCost << " Rs\n";

            weeklyTotal += dailyCost;
        }

        cout << "-----------------------------------\n";

        cout << "Total for all 7 days: "
             << fixed << setprecision(2)
             << weeklyTotal << " Rs\n";

        cout << "Average daily cost: "
             << fixed << setprecision(2)
             << weeklyTotal / DAYS << " Rs\n";
    }
};

// Main Function
int main() {

    MessPlanner planner;

    int choice;

    do {

        cout << "\n========================================\n";

        cout << "   MESS MENU ROTATION & COST PLANNER\n";

        cout << "========================================\n";

        cout << "1. Enter / Create Weekly Menu\n";

        cout << "2. Display Weekly Menu\n";

        cout << "3. Show Repeated Dishes\n";

        cout << "4. Show Cost Summary\n";

        cout << "5. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input. Enter a number.\n";

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (choice) {

            case 1:

                planner.inputWeeklyMenus();

                cout << "\nWeekly menu created successfully!\n";

                break;

            case 2:

                planner.displayWeeklyMenu();

                break;

            case 3:

                planner.displayRepeatedDishes();

                break;

            case 4:

                planner.displayWeeklyCostSummary();

                break;

            case 5:

                cout << "Thank you for using Mess Menu Planner!\n";

                break;

            default:

                cout << "Please select a valid option (1-5).\n";
        }

    } while (choice != 5);

    return 0;
}