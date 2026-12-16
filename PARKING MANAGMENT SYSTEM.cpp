#include <iostream>
#include <fstream>
#include <ctime>
#include <cmath>
#include <cctype>
#include <cstdio>
using namespace std;

class Parking {
public:

    string toUpper(string s) {
        for (size_t i = 0; i < s.length(); i++)
            s[i] = toupper(s[i]);
        return s;
    }

    string formatTime(int h, int m) {
        string hh = (h < 10 ? "0" : "") + to_string(h);
        string mm = (m < 10 ? "0" : "") + to_string(m);
        return hh + ":" + mm;
    }

    bool isValidNumber(string num) {
        num = toUpper(num);

        if (num.length() != 10) return false;
        if (num[0] != 'O' || num[1] != 'D') return false;
        if (!isdigit(num[2]) || !isdigit(num[3])) return false;
        if (!isalpha(num[4]) || !isalpha(num[5])) return false;

        for (int i = 6; i < 10; i++)
            if (!isdigit(num[i])) return false;

        return true;
    }

    void parkVehicle() {
        string type, number;

        while (true) {
            cout << "Enter Vehicle Type (Car/Bike/Bus): ";
            cin >> type;

            for (size_t i = 0; i < type.length(); i++)
                type[i] = tolower(type[i]);

            if (type == "car" || type == "bike" || type == "bus")
                break;

            cout << "Invalid type! Try again.\n";
        }

        if (type == "car") type = "Car";
        if (type == "bike") type = "Bike";
        if (type == "bus") type = "Bus";

        while (true) {
            cout << "Enter Vehicle Number (OD format): ";
            cin >> number;

            if (isValidNumber(number))
                break;

            cout << "Invalid number! Try again.\n";
        }

        number = toUpper(number);

        // Duplicate check
        ifstream check("parking.txt");
        string n, t;
        int eh, em, xh, xm;
        bool alreadyParked = false;

        while (check >> n >> t >> eh >> em >> xh >> xm) {
            if (toUpper(n) == number && xh == -1)
                alreadyParked = true;
        }
        check.close();

        if (alreadyParked) {
            cout << "Vehicle already inside parking!\n";
            return;
        }

        ofstream file("parking.txt", ios::app);

        time_t now = time(0);
        tm *ltm = localtime(&now);

        file << number << " " << type << " "
             << ltm->tm_hour << " "
             << ltm->tm_min << " "
             << -1 << " " << -1 << endl;

        file.close();

        cout << "Vehicle Parked Successfully!\n";

        // ? Show parking rate
        int rate = (type == "Car") ? 20 :
                   (type == "Bike") ? 10 : 30;

        cout << "Parking Rate: Rs." << rate << " per hour\n";
    }

    void exitVehicle() {
        ifstream file("parking.txt");
        ofstream temp("temp.txt");

        string search, number, type;
        int eh, em, xh, xm;
        bool found = false;

        cout << "Enter Vehicle Number: ";
        cin >> search;
        search = toUpper(search);

        time_t now = time(0);
        tm *ltm = localtime(&now);

        while (file >> number >> type >> eh >> em >> xh >> xm) {

            if (toUpper(number) == search && xh == -1) {

                int entryMin = eh * 60 + em;
                int exitMin  = ltm->tm_hour * 60 + ltm->tm_min;

                int totalMin = exitMin - entryMin;
                if (totalMin <= 0) totalMin = 1;

                int h = totalMin / 60;
                int m = totalMin % 60;

                float hours = totalMin / 60.0;

                int rate = (type == "Car") ? 20 :
                           (type == "Bike") ? 10 : 30;

                int amount = ceil(hours) * rate;

                cout << "\nExit Successful\n";
                cout << "Time Parked: " << h << " hr " << m << " min\n";
                cout << "Amount: Rs." << amount << endl;

                temp << number << " " << type << " "
                     << eh << " " << em << " "
                     << ltm->tm_hour << " " << ltm->tm_min << endl;

                found = true;
            }
            else {
                temp << number << " " << type << " "
                     << eh << " " << em << " "
                     << xh << " " << xm << endl;
            }
        }

        file.close();
        temp.close();

        remove("parking.txt");
        rename("temp.txt", "parking.txt");

        if (!found)
            cout << "Vehicle not found or already exited!\n";
    }

    void searchVehicle() {
        ifstream file("parking.txt");

        string number, type, search;
        int eh, em, xh, xm;

        string lastType;
        int lastEh = 0, lastEm = 0, lastXh = 0, lastXm = 0;
        bool found = false;

        cout << "Enter Vehicle Number: ";
        cin >> search;
        search = toUpper(search);

        while (file >> number >> type >> eh >> em >> xh >> xm) {
            if (toUpper(number) == search) {
                lastType = type;
                lastEh = eh;
                lastEm = em;
                lastXh = xh;
                lastXm = xm;
                found = true;
            }
        }

        if (found) {
            cout << "\nVehicle Found!\n";
            cout << "Type: " << lastType << endl;
            cout << "Entry: " << formatTime(lastEh, lastEm) << endl;

            if (lastXh == -1)
                cout << "Status: Still Parked\n";
            else
                cout << "Exit: " << formatTime(lastXh, lastXm) << endl;
        } else {
            cout << "Vehicle not found!\n";
        }

        file.close();
    }

    void showAllRecords() {
        ifstream file("parking.txt");

        string number, type;
        int eh, em, xh, xm;

        cout << "\n--- All Records ---\n";

        while (file >> number >> type >> eh >> em >> xh >> xm) {
            cout << number << " | " << type
                 << " | Entry: " << formatTime(eh, em);

            if (xh == -1)
                cout << " | Still Parked\n";
            else
                cout << " | Exit: " << formatTime(xh, xm) << endl;
        }

        file.close();
    }
};

int main() {
    Parking p;
    int choice;

    while (true) {
        cout << "\n===== Parking Management System =====\n";
        cout << "1. Park Vehicle\n";
        cout << "2. Exit Vehicle\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Show All Records\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: p.parkVehicle(); break;
            case 2: p.exitVehicle(); break;
            case 3: p.searchVehicle(); break;
            case 4: p.showAllRecords(); break;
            case 5: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
