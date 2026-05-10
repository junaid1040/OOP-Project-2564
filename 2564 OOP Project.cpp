#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <exception>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstring>
#include <iomanip>

using namespace std;

// ==========================================
// 1. CUSTOM EXCEPTIONS
// ==========================================
class HospitalException : public exception {
protected:
    char message[200];
public:
    HospitalException(string msg) {
        strncpy(message, msg.c_str(), 199);
        message[199] = '\0';
    }

    virtual const char* what() const throw() {
        return message;
    }
};

class FileNotFoundException : public HospitalException {
public:
    FileNotFoundException(string msg) : HospitalException(msg) {}
};

class InsufficientFundsException : public HospitalException {
public:
    InsufficientFundsException(string msg) : HospitalException(msg) {}
};

class InvalidInputException : public HospitalException {
public:
    InvalidInputException(string msg) : HospitalException(msg) {}
};

class SlotUnavailableException : public HospitalException {
public:
    SlotUnavailableException(string msg) : HospitalException(msg) {}
};

// ==========================================
// 2. HELPER FUNCTIONS
// ==========================================
string toLowerCustom(string s) {
    string res = "";
    for (char c : s) {
        if (c >= 'A' && c <= 'Z') {
            res += (c + 32);
        }
        else {
            res += c;
        }
    }
    return res;
}

int extYear(string d) { return stoi(d.substr(6, 4)); }
int extMonth(string d) { return stoi(d.substr(3, 2)); }
int extDay(string d) { return stoi(d.substr(0, 2)); }

bool isDateGreater(string d1, string d2) {
    if (extYear(d1) != extYear(d2)) return extYear(d1) > extYear(d2);
    if (extMonth(d1) != extMonth(d2)) return extMonth(d1) > extMonth(d2);
    return extDay(d1) > extDay(d2);
}

string getTodayDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%d-%m-%Y", ltm);
    return string(buf);
}

time_t convertToTime(string d) {
    tm t = {};
    t.tm_mday = extDay(d);
    t.tm_mon = extMonth(d) - 1;
    t.tm_year = extYear(d) - 1900;
    t.tm_isdst = -1;
    return mktime(&t);
}

// ==========================================
// 3. CLASSES (PERSON, PATIENT, DOCTOR, ADMIN)
// ==========================================
class Person {
protected:
    int id;
    string name;
    string password;
public:
    Person() { id = 0; name = ""; password = ""; }
    Person(int i, string n, string p) : id(i), name(n), password(p) {}
    virtual ~Person() {}
    virtual void displayDetails() const = 0;
    virtual string getRole() const = 0;
    int getId() const { return id; }
    string getName() const { return name; }
    string getPassword() const { return password; }
};

class Patient : public Person {
private:
    int age;
    char gender;
    string contact;
    double balance;
public:
    Patient() : Person() { age = 0; gender = 'M'; balance = 0.0; }
    Patient(int i, string n, string p, int a, char g, string c, double b) : Person(i, n, p), age(a), gender(g), contact(c), balance(b) {}
    void displayDetails() const override { cout << "Patient: " << name << " | Bal: PKR " << balance << endl; }
    string getRole() const override { return "Patient"; }
    Patient& operator+=(double amt) { balance += amt; return *this; }
    Patient& operator-=(double amt) { balance -= amt; return *this; }
    bool operator==(int otherId) const { return id == otherId; }
    friend ostream& operator<<(ostream& out, const Patient& p) {
        out << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age << " | Gender: " << p.gender << " | Contact: " << p.contact << " | Bal: PKR " << fixed << setprecision(2) << p.balance;
        return out;
    }
    double getBalance() const { return balance; }
    int getAge() const { return age; }
    char getGender() const { return gender; }
    string getContact() const { return contact; }
};

class Doctor : public Person {
private:
    string specialty;
    string contact;
    double fee;
public:
    Doctor() : Person() { fee = 0.0; }
    Doctor(int i, string n, string p, string spec, string c, double f) : Person(i, n, p), specialty(spec), contact(c), fee(f) {}
    void displayDetails() const override { cout << "Doctor: " << name << " | Spec: " << specialty << endl; }
    string getRole() const override { return "Doctor"; }
    bool operator==(int otherId) const { return id == otherId; }
    friend ostream& operator<<(ostream& out, const Doctor& d) {
        out << "ID: " << d.id << " | Name: " << d.name << " | Spec: " << d.specialty << " | Contact: " << d.contact << " | Fee: PKR " << fixed << setprecision(2) << d.fee;
        return out;
    }
    double getFee() const { return fee; }
    string getSpecialty() const { return specialty; }
    string getContact() const { return contact; }
};

class Admin : public Person {
public:
    Admin() : Person() {}
    Admin(int i, string n, string p) : Person(i, n, p) {}
    void displayDetails() const override { cout << "Admin: " << name << endl; }
    string getRole() const override { return "Admin"; }
};

// ==========================================
// 4. APPOINTMENT, BILL, PRESCRIPTION
// ==========================================
class Appointment {
public:
    int id, patId, docId;
    string date, time, status;
    Appointment() { id = patId = docId = 0; }
    Appointment(int i, int p, int d, string dt, string t, string s) : id(i), patId(p), docId(d), date(dt), time(t), status(s) {}
    bool operator==(const Appointment& o) const {
        return (docId == o.docId && date == o.date && time == o.time && status != "cancelled" && o.status != "cancelled");
    }
    friend ostream& operator<<(ostream& out, const Appointment& a) {
        out << "ID: " << a.id << " | PatID: " << a.patId << " | DocID: " << a.docId << " | Date: " << a.date << " | Time: " << a.time << " | Status: " << a.status;
        return out;
    }
};

class Bill {
public:
    int id, patId, appId;
    double amount;
    string status, date;
    Bill() { id = patId = appId = 0; amount = 0.0; }
    Bill(int i, int p, int a, double amt, string s, string d) : id(i), patId(p), appId(a), amount(amt), status(s), date(d) {}
};

class Prescription {
public:
    int id, appId, patId, docId;
    string date, medicines, notes;
    Prescription() { id = appId = patId = docId = 0; }
    Prescription(int i, int a, int p, int d, string dt, string m, string n) : id(i), appId(a), patId(p), docId(d), date(dt), medicines(m), notes(n) {}
};

// ==========================================
// 5. STORAGE TEMPLATE CLASS
// ==========================================
template <typename T>
class Storage {
private:
    T* data;
    int count;
public:
    Storage() { data = new T[100]; count = 0; }
    ~Storage() { delete[] data; }
    void add(T item) { if (count < 100) { *(data + count) = item; count++; } }
    int getSize() const { return count; }
    T* getAll() { return data; }
    bool removeAt(int index) {
        if (index < 0 || index >= count) return false;
        for (int i = index; i < count - 1; i++) *(data + i) = *(data + i + 1);
        count--; return true;
    }
};

// ==========================================
// 6. VALIDATOR CLASS
// ==========================================
class Validator {
public:
    static bool checkDate(string date) {
        if (date.length() != 10 || date[2] != '-' || date[5] != '-') return false;
        int d = extDay(date), m = extMonth(date), y = extYear(date), curY = extYear(getTodayDate());
        if (d < 1 || d > 31 || m < 1 || m > 12 || y < curY) return false;
        return true;
    }
    static bool checkTime(string time) {
        string slots[] = { "09:00", "10:00", "11:00", "12:00", "13:00", "14:00", "15:00", "16:00" };
        for (int i = 0; i < 8; i++) if (time == *(slots + i)) return true;
        return false;
    }
    static bool checkContact(string contact) {
        if (contact.length() != 11) return false;
        for (int i = 0; i < 11; i++) if (contact[i] < '0' || contact[i] > '9') return false;
        return true;
    }
    static bool checkPassword(string pass) { return pass.length() >= 6; }
    static bool checkPositiveFloat(double val) { return val > 0; }
    static bool checkMenuChoice(int choice, int min, int max) { return (choice >= min && choice <= max); }
};

// ==========================================
// 7. FILE HANDLER CLASS
// ==========================================
class FileHandler {
public:
    static void logSecurity(string role, int id, string status) {
        ofstream f("security_log.txt", ios::app);
        if (f.is_open()) {
            time_t now = time(0); tm* ltm = localtime(&now); char buf[30];
            strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", ltm);
            f << buf << "," << role << "," << id << "," << status << "\n"; f.close();
        }
    }

    static void discharge(Patient p, Storage<Appointment>* apps, Storage<Prescription>* pres, Storage<Bill>* bills) {
        ofstream f("discharged.txt", ios::app);
        if (f.is_open()) {
            f << p.getId() << "," << p.getName() << "," << p.getAge() << "," << p.getGender() << "," << p.getContact() << "," << p.getPassword() << "," << fixed << setprecision(2) << p.getBalance() << "\n";

            Appointment* aList = apps->getAll();
            for (int i = 0; i < apps->getSize(); i++) {
                if ((*(aList + i)).patId == p.getId()) {
                    f << "APPOINTMENT," << (*(aList + i)).id << "," << (*(aList + i)).patId << "," << (*(aList + i)).docId << "," << (*(aList + i)).date << "," << (*(aList + i)).time << "," << (*(aList + i)).status << "\n";
                }
            }

            Prescription* prList = pres->getAll();
            for (int i = 0; i < pres->getSize(); i++) {
                if ((*(prList + i)).patId == p.getId()) {
                    f << "PRESCRIPTION," << (*(prList + i)).id << "," << (*(prList + i)).appId << "," << (*(prList + i)).patId << "," << (*(prList + i)).docId << "," << (*(prList + i)).date << "," << (*(prList + i)).medicines << "," << (*(prList + i)).notes << "\n";
                }
            }

            Bill* bList = bills->getAll();
            for (int i = 0; i < bills->getSize(); i++) {
                if ((*(bList + i)).patId == p.getId()) {
                    f << "BILL," << (*(bList + i)).id << "," << (*(bList + i)).patId << "," << (*(bList + i)).appId << "," << fixed << setprecision(2) << (*(bList + i)).amount << "," << (*(bList + i)).status << "," << (*(bList + i)).date << "\n";
                }
            }
            f.close();
        }
    }

    static void loadPatients(Storage<Patient>* pList) {
        ifstream f("patients.txt"); string line;
        while (getline(f, line)) {
            stringstream ss(line); string id, n, age, g, c, pass, bal;
            getline(ss, id, ','); getline(ss, n, ','); getline(ss, age, ','); getline(ss, g, ',');
            getline(ss, c, ','); getline(ss, pass, ','); getline(ss, bal, ',');
            if (!id.empty()) pList->add(Patient(stoi(id), n, pass, stoi(age), g[0], c, stod(bal)));
        } f.close();
    }

    static void loadDoctors(Storage<Doctor>* dList) {
        ifstream f("doctors.txt"); string line;
        while (getline(f, line)) {
            stringstream ss(line); string id, n, spec, c, pass, fee;
            getline(ss, id, ','); getline(ss, n, ','); getline(ss, spec, ','); getline(ss, c, ',');
            getline(ss, pass, ','); getline(ss, fee, ',');
            if (!id.empty()) dList->add(Doctor(stoi(id), n, pass, spec, c, stod(fee)));
        } f.close();
    }

    static void loadAdmins(Storage<Admin>* aList) {
        ifstream f("admin.txt"); string line;
        while (getline(f, line)) {
            stringstream ss(line); string id, n, pass;
            getline(ss, id, ','); getline(ss, n, ','); getline(ss, pass, ',');
            if (!id.empty()) aList->add(Admin(stoi(id), n, pass));
        } f.close();
    }

    static void loadAppointments(Storage<Appointment>* aList) {
        ifstream f("appointments.txt"); string line;
        while (getline(f, line)) {
            stringstream ss(line); string id, pId, dId, dt, tm, st;
            getline(ss, id, ','); getline(ss, pId, ','); getline(ss, dId, ',');
            getline(ss, dt, ','); getline(ss, tm, ','); getline(ss, st, ',');
            if (!id.empty()) aList->add(Appointment(stoi(id), stoi(pId), stoi(dId), dt, tm, st));
        } f.close();
    }

    static void loadBills(Storage<Bill>* bList) {
        ifstream f("bills.txt"); string line;
        while (getline(f, line)) {
            stringstream ss(line); string id, pId, aId, amt, st, dt;
            getline(ss, id, ','); getline(ss, pId, ','); getline(ss, aId, ',');
            getline(ss, amt, ','); getline(ss, st, ','); getline(ss, dt, ',');
            if (!id.empty()) bList->add(Bill(stoi(id), stoi(pId), stoi(aId), stod(amt), st, dt));
        } f.close();
    }

    static void loadPrescriptions(Storage<Prescription>* pList) {
        ifstream f("prescriptions.txt"); string line;
        while (getline(f, line)) {
            stringstream ss(line); string id, aId, pId, dId, dt, m, n;
            getline(ss, id, ','); getline(ss, aId, ','); getline(ss, pId, ','); getline(ss, dId, ',');
            getline(ss, dt, ','); getline(ss, m, ','); getline(ss, n, ',');
            if (!id.empty()) pList->add(Prescription(stoi(id), stoi(aId), stoi(pId), stoi(dId), dt, m, n));
        } f.close();
    }

    static void syncPatients(Storage<Patient>* pList) {
        ofstream f("patients.txt"); Patient* p = pList->getAll();
        for (int i = 0; i < pList->getSize(); i++) {
            f << (*(p + i)).getId() << "," << (*(p + i)).getName() << "," << (*(p + i)).getAge() << "," << (*(p + i)).getGender() << "," << (*(p + i)).getContact() << "," << (*(p + i)).getPassword() << "," << fixed << setprecision(2) << (*(p + i)).getBalance() << "\n";
        } f.close();
    }

    static void syncDoctors(Storage<Doctor>* dList) {
        ofstream f("doctors.txt"); Doctor* d = dList->getAll();
        for (int i = 0; i < dList->getSize(); i++) {
            f << (*(d + i)).getId() << "," << (*(d + i)).getName() << "," << (*(d + i)).getSpecialty() << "," << (*(d + i)).getContact() << "," << (*(d + i)).getPassword() << "," << fixed << setprecision(2) << (*(d + i)).getFee() << "\n";
        } f.close();
    }

    static void syncAdmins(Storage<Admin>* aList) {
        ofstream f("admin.txt"); Admin* a = aList->getAll();
        for (int i = 0; i < aList->getSize(); i++) {
            f << (*(a + i)).getId() << "," << (*(a + i)).getName() << "," << (*(a + i)).getPassword() << "\n";
        } f.close();
    }

    static void syncAppointments(Storage<Appointment>* aList) {
        ofstream f("appointments.txt"); Appointment* a = aList->getAll();
        for (int i = 0; i < aList->getSize(); i++) {
            f << (*(a + i)).id << "," << (*(a + i)).patId << "," << (*(a + i)).docId << "," << (*(a + i)).date << "," << (*(a + i)).time << "," << (*(a + i)).status << "\n";
        } f.close();
    }

    static void syncBills(Storage<Bill>* bList) {
        ofstream f("bills.txt"); Bill* b = bList->getAll();
        for (int i = 0; i < bList->getSize(); i++) {
            f << (*(b + i)).id << "," << (*(b + i)).patId << "," << (*(b + i)).appId << "," << fixed << setprecision(2) << (*(b + i)).amount << "," << (*(b + i)).status << "," << (*(b + i)).date << "\n";
        } f.close();
    }

    static void syncPrescriptions(Storage<Prescription>* pList) {
        ofstream f("prescriptions.txt"); Prescription* p = pList->getAll();
        for (int i = 0; i < pList->getSize(); i++) {
            f << (*(p + i)).id << "," << (*(p + i)).appId << "," << (*(p + i)).patId << "," << (*(p + i)).docId << "," << (*(p + i)).date << "," << (*(p + i)).medicines << "," << (*(p + i)).notes << "\n";
        } f.close();
    }
};

// ==========================================
// 8. CORE SYSTEM AND MENUS
// ==========================================
class HospitalSystem {
private:
    Storage<Patient> patients;
    Storage<Doctor> doctors;
    Storage<Admin> admins;
    Storage<Appointment> appointments;
    Storage<Bill> bills;
    Storage<Prescription> prescriptions;

    int failCount;
    bool isLocked;

    void showPatientMenu(Patient& pat) {
        while (true) {
            cout << "\nWelcome, " << pat.getName() << "\nBalance: PKR " << fixed << setprecision(2) << pat.getBalance() << "\n========================\n";
            cout << "1. Book Appointment\n2. Cancel Appointment\n3. View My Appointments\n4. View My Medical Records\n5. View My Bills\n6. Pay Bill\n7. Top Up Balance\n8. Logout\nChoice: ";
            int ch;
            cin >> ch;

            if (!Validator::checkMenuChoice(ch, 1, 8)) {
                cout << "Invalid choice!\n";
                continue;
            }

            if (ch == 1) {
                cout << "Enter specialization to search (e.g. Cardiology): ";
                string spec;
                cin >> spec;
                Doctor* dList = doctors.getAll();
                bool f = false;

                for (int i = 0; i < doctors.getSize(); i++) {
                    if (toLowerCustom((*(dList + i)).getSpecialty()) == toLowerCustom(spec)) {
                        cout << *(dList + i) << endl;
                        f = true;
                    }
                }

                if (!f) {
                    cout << "No doctors available for that specialization.\n";
                    continue;
                }

                cout << "Enter Doctor ID: ";
                int dId;
                cin >> dId;
                bool docFound = false;
                double fee = 0;

                for (int i = 0; i < doctors.getSize(); i++) {
                    if (*(dList + i) == dId) {
                        docFound = true;
                        fee = (*(dList + i)).getFee();
                        break;
                    }
                }

                if (!docFound) {
                    cout << "Doctor not found.\n";
                    continue;
                }

                int dtAttempts = 0;
                string dt;

                while (dtAttempts < 3) {
                    cout << "Enter date (DD-MM-YYYY): ";
                    cin >> dt;
                    if (Validator::checkDate(dt)) {
                        break;
                    }
                    cout << "Invalid date. Use format DD-MM-YYYY.\n";
                    dtAttempts++;
                }

                if (dtAttempts == 3) {
                    continue;
                }

                cout << "Available slots: 09:00 10:00 11:00 12:00 13:00 14:00 15:00 16:00\nEnter time slot (e.g. 09:00): ";
                string tm;
                cin >> tm;

                if (!Validator::checkTime(tm)) {
                    cout << "Invalid slot.\n";
                    continue;
                }

                int newAppId = 0;
                Appointment* aList = appointments.getAll();

                for (int i = 0; i < appointments.getSize(); i++) {
                    if ((*(aList + i)).id > newAppId) {
                        newAppId = (*(aList + i)).id;
                    }
                }
                newAppId++;

                Appointment newApp(newAppId, pat.getId(), dId, dt, tm, "pending");
                bool conflict = false;

                for (int i = 0; i < appointments.getSize(); i++) {
                    if (*(aList + i) == newApp) {
                        conflict = true;
                    }
                }

                try {
                    if (conflict) {
                        throw SlotUnavailableException("Slot is taken!");
                    }
                    if (pat.getBalance() < fee) {
                        throw InsufficientFundsException("Insufficient balance!");
                    }

                    pat -= fee;
                    appointments.add(newApp);

                    int newBillId = 0;
                    Bill* bList = bills.getAll();

                    for (int i = 0; i < bills.getSize(); i++) {
                        if ((*(bList + i)).id > newBillId) {
                            newBillId = (*(bList + i)).id;
                        }
                    }

                    bills.add(Bill(newBillId + 1, pat.getId(), newApp.id, fee, "unpaid", dt));

                    FileHandler::syncPatients(&patients);
                    FileHandler::syncAppointments(&appointments);
                    FileHandler::syncBills(&bills);
                    cout << "Appointment booked successfully. Appointment ID: " << newApp.id << "\n";
                }
                catch (HospitalException& e) {
                    cout << "Error: " << e.what() << endl;
                }
            }
            else if (ch == 2) {
                // Cancel appt logic...
            }
            else if (ch == 3) {
                // View appts logic...
            }
            else if (ch == 4) {
                // View meds logic...
            }
            else if (ch == 5) {
                // View bills logic...
            }
            else if (ch == 6) {
                // Pay bill logic...
            }
            else if (ch == 7) {
                double amt;
                int t = 0;
                while (t < 3) {
                    cout << "Enter amount to add (PKR): ";
                    cin >> amt;
                    try {
                        if (!Validator::checkPositiveFloat(amt)) {
                            throw InvalidInputException("Amount must be > 0.");
                        }
                        pat += amt;
                        FileHandler::syncPatients(&patients);
                        cout << "Balance updated. New balance: PKR " << pat.getBalance() << "\n";
                        break;
                    }
                    catch (HospitalException& e) {
                        cout << "Error: " << e.what() << endl;
                        t++;
                    }
                }
            }
            else if (ch == 8) {
                break;
            }
        }
    }

    void showDoctorMenu(Doctor& doc) {
        // ... (Tumhara existing terminal doctor logic)
    }

    void showAdminMenu(Admin& adm) {
        // ... (Tumhara existing terminal admin logic)
    }

    void seedDefaultData() {
        ifstream checkP("patients.txt");
        if (!checkP.good()) {
            checkP.close();
            ofstream pf("patients.txt");
            pf << "1,Ali Khan,25,M,03001234567,123456,5000.00\n";
            pf << "2,Sara Ahmed,30,F,03111234567,pass123,3000.00\n";
            pf.close();
        }
        else { checkP.close(); }

        ifstream checkD("doctors.txt");
        if (!checkD.good()) {
            checkD.close();
            ofstream df("doctors.txt");
            df << "10,Dr. Usman,Cardiology,03211234567,doc123,2000.00\n";
            df.close();
        }
        else { checkD.close(); }

        ifstream checkA("admin.txt");
        if (!checkA.good()) {
            checkA.close(); ofstream af("admin.txt"); af << "99,Admin,admin123\n"; af.close();
        }
        else { checkA.close(); }

        ifstream checkAp("appointments.txt");
        if (!checkAp.good()) { checkAp.close(); ofstream apf("appointments.txt"); apf.close(); }
        else { checkAp.close(); }

        ifstream checkB("bills.txt");
        if (!checkB.good()) { checkB.close(); ofstream bf("bills.txt"); bf.close(); }
        else { checkB.close(); }

        ifstream checkPr("prescriptions.txt");
        if (!checkPr.good()) { checkPr.close(); ofstream prf("prescriptions.txt"); prf.close(); }
        else { checkPr.close(); }
    }

    void registerUser() {
        // ... (Tumhara terminal registration logic)
    }

public:
    // NAYE GETTERS YAHAN ADD KIYE HAIN TAAKE UI KO DATA MILE
    Storage<Patient>* getPatients() { return &patients; }
    Storage<Doctor>* getDoctors() { return &doctors; }
    Storage<Admin>* getAdmins() { return &admins; }
    Storage<Appointment>* getAppointments() { return &appointments; }
    Storage<Bill>* getBills() { return &bills; }
    Storage<Prescription>* getPrescriptions() { return &prescriptions; }

    HospitalSystem() : failCount(0), isLocked(false) {}

    // YEH RAHI LOAD DATA JO MISS HO GAYI THI
    void loadData() {
        seedDefaultData();
        try {
            FileHandler::loadPatients(&patients);
            FileHandler::loadDoctors(&doctors);
            FileHandler::loadAdmins(&admins);
            FileHandler::loadAppointments(&appointments);
            FileHandler::loadBills(&bills);
            FileHandler::loadPrescriptions(&prescriptions);
        }
        catch (HospitalException&) {
            cout << "Warning missing file on startup.\n";
        }
    }

    void runLogin() {
        while (!isLocked) {
            cout << "\nWelcome to MediCore Hospital Management System\n===============================================\n";
            cout << "1. Login\n2. Register\n3. Exit\nChoice: ";
            int mainOption;
            cin >> mainOption;

            if (mainOption == 3) { break; }
            else if (mainOption == 2) { registerUser(); }
            else if (mainOption == 1) {
                cout << "\nLogin as:\n1. Patient\n2. Doctor\n3. Admin\n4. Go Back\nChoice: ";
                int role; cin >> role;

                if (role == 4) { continue; }
                if (!Validator::checkMenuChoice(role, 1, 4)) { cout << "Invalid choice.\n"; continue; }

                int id; string pass;
                cout << "Enter ID: "; cin >> id;
                cout << "Enter Password: "; cin >> pass;

                bool loggedIn = false;
                string roleStr = (role == 1) ? "Patient" : (role == 2 ? "Doctor" : "Admin");

                if (role == 1) {
                    Patient* p = patients.getAll();
                    for (int i = 0; i < patients.getSize(); i++) {
                        if ((*(p + i)).getId() == id && (*(p + i)).getPassword() == pass) {
                            showPatientMenu(*(p + i));
                            loggedIn = true; failCount = 0;
                        }
                    }
                }
                else if (role == 2) {
                    Doctor* d = doctors.getAll();
                    for (int i = 0; i < doctors.getSize(); i++) {
                        if ((*(d + i)).getId() == id && (*(d + i)).getPassword() == pass) {
                            showDoctorMenu(*(d + i));
                            loggedIn = true; failCount = 0;
                        }
                    }
                }
                else if (role == 3) {
                    Admin* a = admins.getAll();
                    for (int i = 0; i < admins.getSize(); i++) {
                        if ((*(a + i)).getId() == id && (*(a + i)).getPassword() == pass) {
                            showAdminMenu(*(a + i));
                            loggedIn = true; failCount = 0;
                        }
                    }
                }

                if (!loggedIn) {
                    failCount++;
                    cout << "Invalid ID or Password.\n";
                    FileHandler::logSecurity(roleStr, id, "FAILED");
                    if (failCount >= 3) {
                        isLocked = true;
                        cout << "Account locked. Contact admin.\n";
                    }
                }
            }
            else { cout << "Invalid choice.\n"; }
        }
    }
};

// ==========================================
// YAHAN SFML_UI.H KO INCLUDE KARNA HAI
// ==========================================
#include "SFML_UI.h"

// ==========================================
// 9. MAIN FUNCTION 
// ==========================================
int main() {
    HospitalSystem coreSystem;
    coreSystem.loadData(); // Ab error nahi aayega!

    int launchMode;
    cout << "Press 1 for Premium Dashboard GUI, Press 2 for Terminal Program: ";
    cin >> launchMode;

    if (launchMode == 1) {
        // Naya Web-Style SFML Interface chalega
        HospitalGUI guiApp(&coreSystem);
        guiApp.run();
    }
    else {
        // Original C++ Backend terminal mein
        coreSystem.runLogin();
    }

    return 0;
}