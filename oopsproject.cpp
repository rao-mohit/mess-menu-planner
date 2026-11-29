#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// ==========================================
// BASE CLASS: STAFF
// ==========================================

class Staff {

protected:
    int id;
    string name;
    int workingDays;
    int extraDutyDays;

    const double baseDailyAllowance;

public:

    Staff(int i, string n, int days, int extra, double base)
        : id(i), name(n), workingDays(days),
          extraDutyDays(extra), baseDailyAllowance(base) {}

    virtual double allowance() const = 0;

    virtual void display() const {

        cout << "\nStaff ID        : " << id;
        cout << "\nStaff Name      : " << name;
        cout << "\nWorking Days    : " << workingDays;
        cout << "\nExtra Duty Days : " << extraDutyDays;
        cout << "\nDaily Allowance : Rs. " << baseDailyAllowance;
    }

    int getID() const {
        return id;
    }

    string getName() const {
        return name;
    }

    virtual ~Staff() {}
};


// ==========================================
// DOCTOR STAFF CLASS
// ==========================================

class DoctorStaff : public Staff {

public:

    DoctorStaff(int i, string n, int days, int extra)
        : Staff(i, n, days, extra, 1000) {}

    double allowance() const override {

        return (workingDays * baseDailyAllowance)
             + (extraDutyDays * 500);
    }

    void display() const override {

        cout << "\nStaff Role        : DOCTOR";

        Staff::display();

        cout << "\nOn-Call Rate      : Rs. 500";

        cout << "\nTotal Allowance   : Rs. "
             << allowance() << endl;
    }
};


// ==========================================
// NURSE STAFF CLASS
// ==========================================

class NurseStaff : public Staff {

public:

    NurseStaff(int i, string n, int days, int extra)
        : Staff(i, n, days, extra, 600) {}

    double allowance() const override {

        return (workingDays * baseDailyAllowance)
             + (extraDutyDays * 300);
    }

    void display() const override {

        cout << "\nStaff Role        : NURSE";

        Staff::display();

        cout << "\nNight Duty Rate   : Rs. 300";

        cout << "\nTotal Allowance   : Rs. "
             << allowance() << endl;
    }
};


// ==========================================
// TECHNICIAN STAFF CLASS
// ==========================================

class TechnicianStaff : public Staff {

public:

    TechnicianStaff(int i, string n, int days, int extra)
        : Staff(i, n, days, extra, 500) {}

    double allowance() const override {

        return (workingDays * baseDailyAllowance)
             + (extraDutyDays * 250);
    }

    void display() const override {

        cout << "\nStaff Role        : TECHNICIAN";

        Staff::display();

        cout << "\nRisk Duty Rate    : Rs. 250";

        cout << "\nTotal Allowance   : Rs. "
             << allowance() << endl;
    }
};


// ==========================================
// ALLOWANCE DESK CLASS
// ==========================================

class AllowanceDesk {

private:

    static const int MAX_STAFF = 5;

    Staff* staff[MAX_STAFF];

    int staffCount;

public:

    AllowanceDesk() {

        staffCount = 0;

        for (int i = 0; i < MAX_STAFF; i++) {
            staff[i] = nullptr;
        }
    }


    // INPUT FUNCTION - STATIC

    static int getNumber(string message, int min, int max) {

        int value;

        while (true) {

            cout << message;

            if (cin >> value) {

                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                if (value >= min && value <= max) {
                    return value;
                }
            }

            else {

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );
            }

            cout << "Invalid Input! Please try again.\n";
        }
    }


    // DUPLICATE ID CHECK

    bool isDuplicate(int id) const {

        for (int i = 0; i < staffCount; i++) {

            if (staff[i]->getID() == id) {
                return true;
            }
        }

        return false;
    }


    // ADD STAFF

    void addStaff() {

        if (staffCount >= MAX_STAFF) {

            cout << "\nMaximum Staff Limit Reached!\n";
            return;
        }

        int id, days, extra, choice;

        string name;

        cout << "\n============================================\n";
        cout << "              STAFF REGISTRATION\n";
        cout << "============================================\n";

        id = getNumber("Enter Staff ID: ", 1, 999999);

        if (isDuplicate(id)) {

            cout << "\nStaff ID Already Exists!\n";
            return;
        }

        cout << "Enter Staff Name: ";
        getline(cin, name);

        if (name.empty()) {

            cout << "\nName Cannot Be Empty!\n";
            return;
        }

        cout << "\nSelect Staff Department:\n";

        cout << "1. Doctor\n";
        cout << "2. Nurse\n";
        cout << "3. Technician\n";

        choice = getNumber("Enter Choice: ", 1, 3);

        days = getNumber(
            "Enter Working Days (0-31): ", 0, 31
        );

        extra = getNumber(
            "Enter Extra Duty Days: ", 0, days
        );

        if (choice == 1) {

            staff[staffCount] =
                new DoctorStaff(id, name, days, extra);
        }

        else if (choice == 2) {

            staff[staffCount] =
                new NurseStaff(id, name, days, extra);
        }

        else {

            staff[staffCount] =
                new TechnicianStaff(id, name, days, extra);
        }

        staffCount++;

        cout << "\nStaff Registered Successfully!\n";
    }


    // VIEW ALL STAFF

    void viewStaff() const {

        if (staffCount == 0) {

            cout << "\nNo Staff Records Available!\n";
            return;
        }

        cout << "\n============================================\n";
        cout << "               ALL STAFF RECORDS\n";
        cout << "============================================\n";

        for (int i = 0; i < staffCount; i++) {

            cout << "\nStaff Record: " << i + 1;

            cout << "\n--------------------------------------------";

            staff[i]->display();

            cout << "\n--------------------------------------------\n";
        }
    }


    // SEARCH STAFF

    void searchStaff() const {

        if (staffCount == 0) {

            cout << "\nNo Staff Records Available!\n";
            return;
        }

        int searchID = getNumber(
            "Enter Staff ID to Search: ", 1, 999999
        );

        for (int i = 0; i < staffCount; i++) {

            if (staff[i]->getID() == searchID) {

                cout << "\nStaff Found Successfully!\n";

                staff[i]->display();

                return;
            }
        }

        cout << "\nStaff Not Found!\n";
    }


    // INDIVIDUAL ALLOWANCE

    void individualAllowance() const {

        if (staffCount == 0) {

            cout << "\nNo Staff Records Available!\n";
            return;
        }

        int searchID = getNumber(
            "Enter Staff ID: ", 1, 999999
        );

        for (int i = 0; i < staffCount; i++) {

            if (staff[i]->getID() == searchID) {

                cout << "\n============================================\n";
                cout << "            INDIVIDUAL ALLOWANCE\n";
                cout << "============================================\n";

                cout << "\nStaff Name: " << staff[i]->getName();

                cout << "\nTotal Allowance: Rs. "
                     << staff[i]->allowance() << endl;

                return;
            }
        }

        cout << "\nStaff ID Not Found!\n";
    }


    // MONTHLY REPORT

    void monthlyReport() const {

        if (staffCount == 0) {

            cout << "\nNo Staff Records Available!\n";
            return;
        }

        double total = 0;

        cout << "\n============================================================\n";

        cout << "                 MONTHLY ALLOWANCE REPORT\n";

        cout << "============================================================\n";

        cout << fixed << setprecision(2);

        cout << left
             << setw(12) << "Staff ID"
             << setw(20) << "Staff Name"
             << setw(18) << "Allowance (Rs.)"
             << endl;

        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < staffCount; i++) {

            cout << left
                 << setw(12) << staff[i]->getID()
                 << setw(20) << staff[i]->getName()
                 << setw(18) << staff[i]->allowance()
                 << endl;

            total += staff[i]->allowance();
        }

        cout << "------------------------------------------------------------\n";

        cout << "\nTotal Registered Staff: " << staffCount;

        cout << "\nTotal Hospital Allowance: Rs. "
             << total << endl;

        cout << "============================================================\n";
    }


    // TOTAL ALLOWANCE

    void totalAllowance() const {

        double total = 0;

        for (int i = 0; i < staffCount; i++) {

            total += staff[i]->allowance();
        }

        cout << "\n============================================\n";

        cout << "          TOTAL HOSPITAL ALLOWANCE\n";

        cout << "============================================\n";

        cout << fixed << setprecision(2);

        cout << "\nTotal Staff: " << staffCount;

        cout << "\nTotal Allowance: Rs. "
             << total << endl;

        cout << "============================================\n";
    }


    // DESTRUCTOR

    ~AllowanceDesk() {

        for (int i = 0; i < staffCount; i++) {

            delete staff[i];

            staff[i] = nullptr;
        }
    }
};


// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    AllowanceDesk desk;

    int choice;

    cout << "\n";
    cout << "================================================\n";

    cout << "          HOSPITAL MANAGEMENT SYSTEM\n";

    cout << "          STAFF DUTY ALLOWANCE ENGINE\n";

    cout << "================================================\n";

    cout << "\nWelcome to Hospital Staff Allowance System!\n";


    do {

        cout << "\n\n";

        cout << "================================================\n";

        cout << "                   MAIN MENU\n";

        cout << "================================================\n";

        cout << "\n1. Add New Staff";

        cout << "\n2. View All Staff";

        cout << "\n3. Search Staff";

        cout << "\n4. Calculate Individual Allowance";

        cout << "\n5. Monthly Allowance Report";

        cout << "\n6. Total Hospital Allowance";

        cout << "\n7. Exit";

        cout << "\n\n================================================\n";

        choice = AllowanceDesk::getNumber(
            "Enter Your Choice: ", 1, 7
        );


        switch (choice) {

            case 1:
                desk.addStaff();
                break;

            case 2:
                desk.viewStaff();
                break;

            case 3:
                desk.searchStaff();
                break;

            case 4:
                desk.individualAllowance();
                break;

            case 5:
                desk.monthlyReport();
                break;

            case 6:
                desk.totalAllowance();
                break;

            case 7:

                cout << "\nThank You For Using Hospital Staff System!\n";

                cout << "System Closed Successfully.\n";

                break;
        }

    } while (choice != 7);


    return 0;
}
