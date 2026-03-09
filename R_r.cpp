#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Passenger {
public:
    string name;
    int age;
    char gender;
    int seatNumber;
    string pnr;
    string trainName;
    string travelClass;

    void inputPassengerDetails(int seat, string tName, string tClass, string pnrCode) {
        seatNumber = seat;
        trainName = tName;
        travelClass = tClass;
        pnr = pnrCode;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Gender (M/F): ";
        cin >> gender;
    }

    void displayPassenger() {
        cout << left << setw(10) << seatNumber 
             << setw(20) << name 
             << setw(5) << age 
             << setw(8) << gender 
             << setw(15) << travelClass 
             << setw(15) << pnr 
             << setw(20) << trainName << endl;
    }
};

class Train {
public:
    string trainName;
    int totalSeats;
    int bookedSeats;

    Train(string name, int seats) {
        trainName = name;
        totalSeats = seats;
        bookedSeats = 0;
    }

    bool checkAvailability() {
        return bookedSeats < totalSeats;
    }

    int bookSeat() {
        if (checkAvailability()) {
            bookedSeats++;
            return bookedSeats; // Seat number
        }
        return -1; // No seat available
    }

    void cancelSeat() {
        if (bookedSeats > 0)
            bookedSeats--;
    }
};

class RailwayReservation {
public:
    void bookTicket() {
        ofstream fout("reservations.txt", ios::app);
        string trainName, travelClass;
        Train train1("Express", 5); // For simplicity 1 train
        cout << "Enter Train Name (Express): ";
        cin >> trainName;
        cout << "Enter Class (Sleeper/AC): ";
        cin >> travelClass;

        if (!train1.checkAvailability()) {
            cout << "No seats available!" << endl;
            return;
        }

        Passenger p;
        string pnrCode = "PNR" + to_string(rand() % 10000 + 1000); // simple PNR generation
        int seat = train1.bookSeat();
        p.inputPassengerDetails(seat, trainName, travelClass, pnrCode);

        fout << p.seatNumber << "," << p.name << "," << p.age << "," << p.gender << "," 
             << p.travelClass << "," << p.pnr << "," << p.trainName << endl;
        fout.close();

        cout << "Ticket Booked! PNR: " << pnrCode << endl;
    }

    void displayReservations() {
        ifstream fin("reservations.txt");
        string seat, name, age, gender, tClass, pnr, tName, line;

        cout << left << setw(10) << "Seat" << setw(20) << "Name" 
             << setw(5) << "Age" << setw(8) << "Gender" 
             << setw(15) << "Class" << setw(15) << "PNR" 
             << setw(20) << "Train" << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        while (getline(fin, line)) {
            stringstream ss(line);
            getline(ss, seat, ',');
            getline(ss, name, ',');
            getline(ss, age, ',');
            getline(ss, gender, ',');
            getline(ss, tClass, ',');
            getline(ss, pnr, ',');
            getline(ss, tName, ',');

            cout << left << setw(10) << seat 
                 << setw(20) << name 
                 << setw(5) << age 
                 << setw(8) << gender 
                 << setw(15) << tClass 
                 << setw(15) << pnr 
                 << setw(20) << tName << endl;
        }
        fin.close();
    }

    void cancelTicket() {
        string cancelPNR;
        cout << "Enter PNR to cancel: ";
        cin >> cancelPNR;

        ifstream fin("reservations.txt");
        ofstream fout("temp.txt");
        string line;
        bool found = false;

        while (getline(fin, line)) {
            if (line.find(cancelPNR) == string::npos) {
                fout << line << endl;
            } else {
                found = true;
            }
        }

        fin.close();
        fout.close();
        remove("reservations.txt");
        rename("temp.txt", "reservations.txt");

        if (found) cout << "Ticket canceled successfully!" << endl;
        else cout << "PNR not found!" << endl;
    }
};

int main() {
    RailwayReservation rr;
    int choice;

    do {
        cout << "\n--- Railway Reservation System ---\n";
        cout << "1. Book Ticket\n2. Cancel Ticket\n3. Display Reservations\n4. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: rr.bookTicket(); break;
            case 2: rr.cancelTicket(); break;
            case 3: rr.displayReservations(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 4);

    return 0;
}