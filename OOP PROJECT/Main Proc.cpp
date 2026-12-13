#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <iomanip>
using namespace std;

int getInt(string msg) {
    int x;
    cout << msg;

    while (!(cin >> x)) {
        cout << "Invalid input! Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

double getDouble(string msg) {
    double x;
    cout << msg;

    while (!(cin >> x) || x < 0) {
        cout << "Invalid input! Enter a positive value: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string getText(string msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

class Person {
protected:
    int id, age;
    string name, gender, contact;

public:
    Person() {
        id = age = 0;
    }

    virtual void display() = 0;

    virtual ~Person() {}
};

class Patient : public Person {
public:
    string diagnosis, prescription;
    double bill;

    Patient() {
        bill = 0;
        diagnosis = "Not diagnosed";
        prescription = "None";
    }

    void addPatient() {
        id = getInt("Patient ID: ");
        name = getText("Name: ");
        age = getInt("Age: ");
        gender = getText("Gender: ");
        contact = getText("Contact: ");
    }

    void display() override {
        cout << "\nPatient ID: " << id
             << "\nName: " << name
             << "\nAge: " << age
             << "\nGender: " << gender
             << "\nContact: " << contact
             << "\nDiagnosis: " << diagnosis
             << "\nPrescription: " << prescription
             << "\nTotal Bill: Rs. " << bill << "\n";
    }

    friend class Hospital;
};

class Doctor : public Person {
public:
    string specialization;
    double fee;

    Doctor() {
        fee = 0;
    }

    void addDoctor() {
        id = getInt("Doctor ID: ");
        name = getText("Name: ");
        age = getInt("Age: ");
        gender = getText("Gender: ");
        contact = getText("Contact: ");
        specialization = getText("Specialization: ");
        fee = getDouble("Consultation Fee: ");
    }

    void display() override {
        cout << "\nDoctor ID: " << id
             << "\nName: " << name
             << "\nSpecialization: " << specialization
             << "\nContact: " << contact
             << "\nConsultation Fee: Rs. " << fee << "\n";
    }

    friend class Hospital;
};

class Medicine {
public:
    int id, quantity;
    string name, expiry;
    double price;

    Medicine() {
        id = quantity = 0;
        price = 0;
    }

    void addMedicine() {
        id = getInt("Medicine ID: ");
        name = getText("Medicine Name: ");
        quantity = getInt("Quantity: ");
        price = getDouble("Price: ");
        expiry = getText("Expiry Date: ");
    }

    void display() {
        cout << "\nMedicine ID: " << id
             << "\nName: " << name
             << "\nQuantity: " << quantity
             << "\nPrice: Rs. " << price
             << "\nExpiry: " << expiry << "\n";
    }
};

class Appointment {
public:
    int id, patientID, doctorID;
    string date, status;

    Appointment() {
        id = patientID = doctorID = 0;
        status = "Booked";
    }

    void display() {
        cout << "\nAppointment ID: " << id
             << "\nPatient ID: " << patientID
             << "\nDoctor ID: " << doctorID
             << "\nDate: " << date
             << "\nStatus: " << status << "\n";
    }
};

class Room {
public:
    int id, patientID;
    bool occupied;

    Room() {
        id = patientID = 0;
        occupied = false;
    }
};

class Hospital {
private:
    Patient patients[100];
    Doctor doctors[50];
    Medicine medicines[100];
    Appointment appointments[200];
    Room rooms[20];

    int pc, dc, mc, ac;

    int findPatient(int id) {
        for (int i = 0; i < pc; i++)
            if (patients[i].id == id)
                return i;

        return -1;
    }

    int findDoctor(int id) {
        for (int i = 0; i < dc; i++)
            if (doctors[i].id == id)
                return i;

        return -1;
    }

    int findMedicine(int id) {
        for (int i = 0; i < mc; i++)
            if (medicines[i].id == id)
                return i;

        return -1;
    }

    bool appointmentExists(int id) {
        for (int i = 0; i < ac; i++)
            if (appointments[i].id == id)
                return true;

        return false;
    }

public:
    Hospital() {
        pc = dc = mc = ac = 0;

        for (int i = 0; i < 20; i++)
            rooms[i].id = i + 1;

        loadData();
    }

    // PATIENT MANAGEMENT

    void addPatient() {
        if (pc >= 100) {
            cout << "Patient limit reached!\n";
            return;
        }

        Patient p;
        p.addPatient();

        if (p.id <= 0 || findPatient(p.id) != -1) {
            cout << "Invalid or duplicate Patient ID!\n";
            return;
        }

        patients[pc++] = p;
        saveData();

        cout << "Patient registered successfully!\n";
    }

    void showPatients() {
        if (pc == 0) {
            cout << "No patients found!\n";
            return;
        }

        for (int i = 0; i < pc; i++)
            patients[i].display();
    }

    void searchPatient() {
        int id = getInt("Enter Patient ID: ");
        int i = findPatient(id);

        if (i == -1)
            cout << "Patient not found!\n";
        else
            patients[i].display();
    }

    void medicalRecord() {
        int id = getInt("Enter Patient ID: ");
        int i = findPatient(id);

        if (i == -1) {
            cout << "Patient not found!\n";
            return;
        }

        patients[i].diagnosis = getText("Enter Diagnosis: ");
        patients[i].prescription = getText("Enter Prescription: ");

        saveData();
        cout << "Medical record updated!\n";
    }

    // DOCTOR MANAGEMENT

    void addDoctor() {
        if (dc >= 50) {
            cout << "Doctor limit reached!\n";
            return;
        }

        Doctor d;
        d.addDoctor();

        if (d.id <= 0 || findDoctor(d.id) != -1) {
            cout << "Invalid or duplicate Doctor ID!\n";
            return;
        }

        doctors[dc++] = d;
        saveData();

        cout << "Doctor added successfully!\n";
    }

    void showDoctors() {
        if (dc == 0) {
            cout << "No doctors found!\n";
            return;
        }

        for (int i = 0; i < dc; i++)
            doctors[i].display();
    }

    // APPOINTMENT MANAGEMENT

    void bookAppointment() {
        if (ac >= 200) {
            cout << "Appointment limit reached!\n";
            return;
        }

        int p = getInt("Patient ID: ");
        int d = getInt("Doctor ID: ");

        int pi = findPatient(p);
        int di = findDoctor(d);

        if (pi == -1 || di == -1) {
            cout << "Invalid Patient or Doctor ID!\n";
            return;
        }

        Appointment a;
        a.id = getInt("Appointment ID: ");

        if (a.id <= 0 || appointmentExists(a.id)) {
            cout << "Invalid or duplicate Appointment ID!\n";
            return;
        }

        a.patientID = p;
        a.doctorID = d;
        a.date = getText("Appointment Date and Time: ");
        a.status = "Booked";

        appointments[ac++] = a;
        patients[pi].bill += doctors[di].fee;

        saveData();

        cout << "Appointment booked successfully!\n";
    }

    void showAppointments() {
        if (ac == 0) {
            cout << "No appointments found!\n";
            return;
        }

        for (int i = 0; i < ac; i++)
            appointments[i].display();
    }

    void cancelAppointment() {
        int id = getInt("Appointment ID: ");

        for (int i = 0; i < ac; i++) {
            if (appointments[i].id == id &&
                appointments[i].status == "Booked") {

                int p = findPatient(appointments[i].patientID);
                int d = findDoctor(appointments[i].doctorID);

                if (p != -1 && d != -1)
                    patients[p].bill -= doctors[d].fee;

                appointments[i].status = "Cancelled";

                saveData();

                cout << "Appointment cancelled!\n";
                return;
            }
        }

        cout << "Active appointment not found!\n";
    }

    // PHARMACY MANAGEMENT

    void addMedicine() {
        if (mc >= 100) {
            cout << "Medicine limit reached!\n";
            return;
        }

        Medicine m;
        m.addMedicine();

        if (m.id <= 0 || findMedicine(m.id) != -1 ||
            m.quantity < 0) {
            cout << "Invalid or duplicate Medicine ID/quantity!\n";
            return;
        }

        medicines[mc++] = m;
        saveData();

        cout << "Medicine added successfully!\n";
    }

    void showMedicines() {
        if (mc == 0) {
            cout << "No medicines found!\n";
            return;
        }

        for (int i = 0; i < mc; i++)
            medicines[i].display();
    }

    void sellMedicine() {
        int p = getInt("Patient ID: ");
        int m = getInt("Medicine ID: ");
        int qty = getInt("Quantity: ");

        int pi = findPatient(p);
        int mi = findMedicine(m);

        if (pi == -1 || mi == -1) {
            cout << "Invalid ID!\n";
            return;
        }

        if (qty <= 0 || medicines[mi].quantity < qty) {
            cout << "Insufficient stock or invalid quantity!\n";
            return;
        }

        double total = medicines[mi].price * qty;

        medicines[mi].quantity -= qty;
        patients[pi].bill += total;

        saveData();

        cout << "Medicine sold successfully!\n";
        cout << "Total: Rs. " << total << "\n";
    }

    // ROOM MANAGEMENT

    void showRooms() {
        for (int i = 0; i < 20; i++) {
            cout << "\nRoom " << rooms[i].id << " : ";

            if (rooms[i].occupied)
                cout << "Occupied by Patient "
                     << rooms[i].patientID;
            else
                cout << "Available";
        }

        cout << "\n";
    }

    void allocateRoom() {
        int p = getInt("Patient ID: ");

        if (findPatient(p) == -1) {
            cout << "Patient not found!\n";
            return;
        }

        for (int i = 0; i < 20; i++) {
            if (rooms[i].occupied && rooms[i].patientID == p) {
                cout << "Patient already has a room!\n";
                return;
            }
        }

        for (int i = 0; i < 20; i++) {
            if (!rooms[i].occupied) {
                rooms[i].occupied = true;
                rooms[i].patientID = p;

                saveData();

                cout << "Room " << rooms[i].id
                     << " allocated successfully!\n";
                return;
            }
        }

        cout << "No rooms available!\n";
    }

    void dischargePatient() {
        int room = getInt("Enter Room ID: ");
        int i = room - 1;

        if (i < 0 || i >= 20 || !rooms[i].occupied) {
            cout << "Invalid or vacant room!\n";
            return;
        }

        int p = findPatient(rooms[i].patientID);
        int days = getInt("Number of days: ");

        if (days <= 0 || p == -1) {
            cout << "Invalid information!\n";
            return;
        }

        double charge = days * 2000.0;
        patients[p].bill += charge;

        rooms[i].occupied = false;
        rooms[i].patientID = 0;

        saveData();

        cout << "Patient discharged successfully!\n";
        cout << "Room Charges: Rs. " << charge << "\n";
    }

    // BILLING MANAGEMENT

    void generateBill() {
        int id = getInt("Enter Patient ID: ");
        int i = findPatient(id);

        if (i == -1) {
            cout << "Patient not found!\n";
            return;
        }

        cout << "\n========== PATIENT BILL ==========\n";
        cout << "Patient: " << patients[i].name << "\n";
        cout << "Patient ID: " << id << "\n";
        cout << "Total Amount: Rs. "
             << patients[i].bill << "\n";
        cout << "==================================\n";

        int paid = getInt("Mark bill as paid? (1=Yes, 0=No): ");

        if (paid == 1) {
            patients[i].bill = 0;
            saveData();
            cout << "Payment completed!\n";
        }
        else {
            cout << "Payment pending!\n";
        }
    }

    // HOSPITAL REPORTS

    void reports() {
        int occupied = 0;
        double revenue = 0;

        for (int i = 0; i < 20; i++)
            if (rooms[i].occupied)
                occupied++;

        for (int i = 0; i < pc; i++)
            revenue += patients[i].bill;

        cout << "\n========== HOSPITAL REPORT ==========\n";
        cout << "Total Patients: " << pc << "\n";
        cout << "Total Doctors: " << dc << "\n";
        cout << "Total Appointments: " << ac << "\n";
        cout << "Total Medicines: " << mc << "\n";
        cout << "Occupied Rooms: " << occupied << "/20\n";
        cout << "Outstanding Bills: Rs. " << revenue << "\n";
        cout << "=====================================\n";
    }

    // FILE HANDLING

    void saveData() {
        ofstream f;

        f.open("patients.txt");
        for (int i = 0; i < pc; i++) {
            f << patients[i].id << "|"
              << patients[i].name << "|"
              << patients[i].age << "|"
              << patients[i].gender << "|"
              << patients[i].contact << "|"
              << patients[i].diagnosis << "|"
              << patients[i].prescription << "|"
              << patients[i].bill << "\n";
        }
        f.close();

        f.open("doctors.txt");
        for (int i = 0; i < dc; i++) {
            f << doctors[i].id << "|"
              << doctors[i].name << "|"
              << doctors[i].age << "|"
              << doctors[i].gender << "|"
              << doctors[i].contact << "|"
              << doctors[i].specialization << "|"
              << doctors[i].fee << "\n";
        }
        f.close();

        f.open("medicines.txt");
        for (int i = 0; i < mc; i++) {
            f << medicines[i].id << "|"
              << medicines[i].name << "|"
              << medicines[i].quantity << "|"
              << medicines[i].price << "|"
              << medicines[i].expiry << "\n";
        }
        f.close();

        f.open("appointments.txt");
        for (int i = 0; i < ac; i++) {
            f << appointments[i].id << "|"
              << appointments[i].patientID << "|"
              << appointments[i].doctorID << "|"
              << appointments[i].date << "|"
              << appointments[i].status << "\n";
        }
        f.close();

        f.open("rooms.txt");
        for (int i = 0; i < 20; i++) {
            f << rooms[i].id << "|"
              << rooms[i].patientID << "\n";
        }
        f.close();
    }

    void loadData() {
        string line, a, b, c;
        stringstream ss;

        ifstream f("patients.txt");

        while (pc < 100 && getline(f, line)) {
            if (line.empty()) continue;

            try {
                ss.clear();
                ss.str(line);

                Patient &p = patients[pc];

                getline(ss, a, '|');
                getline(ss, p.name, '|');
                getline(ss, b, '|');
                getline(ss, p.gender, '|');
                getline(ss, p.contact, '|');
                getline(ss, p.diagnosis, '|');
                getline(ss, p.prescription, '|');
                getline(ss, c);

                p.id = stoi(a);
                p.age = stoi(b);
                p.bill = stod(c);

                pc++;
            }
            catch (...) {
                cout << "Invalid patient record skipped.\n";
            }
        }
        f.close();

        f.open("doctors.txt");

        while (dc < 50 && getline(f, line)) {
            if (line.empty()) continue;

            try {
                ss.clear();
                ss.str(line);

                Doctor &d = doctors[dc];

                getline(ss, a, '|');
                getline(ss, d.name, '|');
                getline(ss, b, '|');
                getline(ss, d.gender, '|');
                getline(ss, d.contact, '|');
                getline(ss, d.specialization, '|');
                getline(ss, c);

                d.id = stoi(a);
                d.age = stoi(b);
                d.fee = stod(c);

                dc++;
            }
            catch (...) {
                cout << "Invalid doctor record skipped.\n";
            }
        }
        f.close();

        f.open("medicines.txt");

        while (mc < 100 && getline(f, line)) {
            if (line.empty()) continue;

            try {
                ss.clear();
                ss.str(line);

                Medicine &m = medicines[mc];

                getline(ss, a, '|');
                getline(ss, m.name, '|');
                getline(ss, b, '|');
                getline(ss, c, '|');
                getline(ss, m.expiry);

                m.id = stoi(a);
                m.quantity = stoi(b);
                m.price = stod(c);

                mc++;
            }
            catch (...) {
                cout << "Invalid medicine record skipped.\n";
            }
        }
        f.close();

        f.open("appointments.txt");

        while (ac < 200 && getline(f, line)) {
            if (line.empty()) continue;

            try {
                ss.clear();
                ss.str(line);

                Appointment &a1 = appointments[ac];

                getline(ss, a, '|');
                getline(ss, b, '|');
                getline(ss, c, '|');
                getline(ss, a1.date, '|');
                getline(ss, a1.status);

                a1.id = stoi(a);
                a1.patientID = stoi(b);
                a1.doctorID = stoi(c);

                ac++;
            }
            catch (...) {
                cout << "Invalid appointment record skipped.\n";
            }
        }
        f.close();

        f.open("rooms.txt");

        while (getline(f, line)) {
            if (line.empty()) continue;

            try {
                ss.clear();
                ss.str(line);

                getline(ss, a, '|');
                getline(ss, b);

                int roomID = stoi(a);
                int patientID = stoi(b);

                if (roomID >= 1 && roomID <= 20) {
                    rooms[roomID - 1].patientID = patientID;
                    rooms[roomID - 1].occupied = (patientID != 0);
                }
            }
            catch (...) {
                cout << "Invalid room record skipped.\n";
            }
        }
        f.close();
    }
};

int main() {
    string username, password;

    cout << "========== HOSPITAL LOGIN ==========\n";

    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);

    if (username != "Hannan" || password != "1234") {
        cout << "Access Denied!\n";
        return 0;
    }

    Hospital h;
    int choice;

    do {
        cout << "\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n";
        cout << "1.  Register Patient\n";
        cout << "2.  View Patients\n";
        cout << "3.  Search Patient\n";
        cout << "4.  Add Doctor\n";
        cout << "5.  View Doctors\n";
        cout << "6.  Book Appointment\n";
        cout << "7.  View Appointments\n";
        cout << "8.  Cancel Appointment\n";
        cout << "9.  Update Medical Record\n";
        cout << "10. Add Medicine\n";
        cout << "11. View Medicines\n";
        cout << "12. Sell Medicine\n";
        cout << "13. View Rooms\n";
        cout << "14. Allocate Room\n";
        cout << "15. Discharge Patient\n";
        cout << "16. Generate Bill\n";
        cout << "17. Hospital Reports\n";
        cout << "0.  Exit\n";
        cout << "================================================\n";

        choice = getInt("Enter Choice: ");

        switch (choice) {
            case 1: h.addPatient(); break;
            case 2: h.showPatients(); break;
            case 3: h.searchPatient(); break;
            case 4: h.addDoctor(); break;
            case 5: h.showDoctors(); break;
            case 6: h.bookAppointment(); break;
            case 7: h.showAppointments(); break;
            case 8: h.cancelAppointment(); break;
            case 9: h.medicalRecord(); break;
            case 10: h.addMedicine(); break;
            case 11: h.showMedicines(); break;
            case 12: h.sellMedicine(); break;
            case 13: h.showRooms(); break;
            case 14: h.allocateRoom(); break;
            case 15: h.dischargePatient(); break;
            case 16: h.generateBill(); break;
            case 17: h.reports(); break;
            case 0:
                cout << "Thank you for using the system!\n";
                break;
            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}