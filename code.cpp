#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <iomanip>

using namespace std;

// Utility functions
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\n\r\f\v");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r\f\v");
    return s.substr(start, end - start + 1);
}

vector<string> split(const string& s, char delim) {
    vector<string> parts;
    stringstream ss(s);
    string item;
    while (getline(ss, item, delim)) {
        parts.push_back(trim(item));
    }
    return parts;
}

string join(const vector<string>& v, char delim) {
    if (v.empty()) return "";
    string res = v[0];
    for (size_t i = 1; i < v.size(); ++i) {
        res += delim + v[i];
    }
    return res;
}

// Doctor Class
class Doctor {
public:
    int id;
    string name;
    string specialization;

    Doctor() : id(0) {}
    Doctor(int i, const string& n, const string& spec) : id(i), name(n), specialization(spec) {}

    string serialize() const {
        return to_string(id) + "|" + name + "|" + specialization;
    }

    static Doctor deserialize(const string& line) {
        vector<string> parts = split(line, '|');
        if (parts.size() >= 3) {
            return Doctor(stoi(parts[0]), parts[1], parts[2]);
        }
        return Doctor();
    }

    void printShort() const {
        cout << "ID: " << id << " | Doctor | Name: " << name 
             << " | Specialization: " << specialization << endl;
    }

    void printFull() const {
        cout << "Doctor ID      : " << id << endl;
        cout << "Name           : " << name << endl;
        cout << "Specialization : " << specialization << endl;
        cout << "----------------------------------------" << endl;
    }
};

// Base Patient class
class Patient {
public:
    int id, age, doctorId;
    string name, gender, medicalHistory, prescriptions, type;

    Patient() : id(0), age(0), doctorId(0) {}
    virtual ~Patient() {}

    virtual void inputExtras() {}
    virtual void printShortExtra() const {}
    virtual void printFullExtra() const {}
    virtual string serialize() const { return ""; }

    void printShort() const {
        cout << "ID: " << id << " | Patient | Name: " << name 
             << " | Age: " << age << " | DoctorID: " << doctorId;
        printShortExtra();
        cout << endl;
    }

    void printFull() const {
        cout << "Patient ID       : " << id << endl;
        cout << "Type             : " << (type == "IN" ? "InPatient" : "OutPatient") << endl;
        cout << "Name             : " << name << endl;
        cout << "Age              : " << age << endl;
        cout << "Gender           : " << gender << endl;
        cout << "Medical History  : " << medicalHistory << endl;
        cout << "Prescriptions    : " << prescriptions << endl;
        cout << "Treating DoctorID: " << doctorId << endl;
        printFullExtra();
        cout << "----------------------------------------" << endl;
    }

    int getId() const { return id; }
    string getName() const { return name; }
    string getType() const { return type; }
};

// InPatient class
class InPatient : public Patient {
public:
    string ward;
    int bedNumber;
    string admissionDate;

    InPatient() { type = "IN"; }

    void inputExtras() override {
        cout << "Enter ward: ";
        getline(cin >> ws, ward);
        cout << "Enter bed number: ";
        cin >> bedNumber;
        cin.ignore();
        cout << "Enter admission date (dd-mm-yyyy): ";
        getline(cin, admissionDate);
    }

    void printShortExtra() const override {
        cout << " | Type: InPatient | Ward: " << ward << " | Bed: " << bedNumber;
    }

    void printFullExtra() const override {
        cout << "Ward            : " << ward << endl;
        cout << "Bed Number      : " << bedNumber << endl;
        cout << "Admission Date  : " << admissionDate << endl;
    }

    string serialize() const override {
        vector<string> fields = {
            "IN", to_string(id), name, to_string(age), gender,
            medicalHistory, prescriptions, to_string(doctorId),
            ward, to_string(bedNumber), admissionDate
        };
        return join(fields, '|');
    }
};

// OutPatient class
class OutPatient : public Patient {
public:
    string visitDate, appointmentTime;

    OutPatient() { type = "OUT"; }

    void inputExtras() override {
        cout << "Enter visit date (dd-mm-yyyy): ";
        getline(cin >> ws, visitDate);
        cout << "Enter appointment time (hh:mm): ";
        getline(cin, appointmentTime);
    }

    void printShortExtra() const override {
        cout << " | Type: OutPatient | Visit: " << visitDate;
    }

    void printFullExtra() const override {
        cout << "Visit Date      : " << visitDate << endl;
        cout << "Appointment Time: " << appointmentTime << endl;
    }

    string serialize() const override {
        vector<string> fields = {
            "OUT", to_string(id), name, to_string(age), gender,
            medicalHistory, prescriptions, to_string(doctorId),
            visitDate, appointmentTime
        };
        return join(fields, '|');
    }
};

// Hospital class
class Hospital {
private:
    vector<Patient*> patients;
    vector<Doctor> doctors;
    int nextPatientId = 1;
    int nextDoctorId = 1;
    string patientsFile = "patients.dat";
    string doctorsFile = "doctors.dat";

public:
    Hospital() {
        loadData();
    }

    ~Hospital() {
        saveData();
        for (Patient* p : patients) delete p;
    }

    void loadData() {
        loadDoctors();
        loadPatients();
    }

    void saveData() {
        saveDoctors();
        savePatients();
    }

    // Doctor operations
    void addDoctor() {
        Doctor d(nextDoctorId++, "", "");
        cout << "\n----- Add Doctor -----" << endl;
        cout << "Enter doctor name: ";
        getline(cin >> ws, d.name);
        cout << "Enter specialization: ";
        getline(cin, d.specialization);
        doctors.push_back(d);
        cout << "Doctor added with ID: " << d.id << endl;
    }

    void listDoctors() const {
        cout << "\n----- Doctors List -----" << endl;
        if (doctors.empty()) {
            cout << "No doctors found." << endl;
            return;
        }
        for (const auto& d : doctors) d.printShort();
    }

    const Doctor* findDoctor(int id) const {
        for (const auto& d : doctors)
            if (d.id == id) return &d;
        return nullptr;
    }

    // Patient operations
    void addPatient() {
        cout << "\n----- Add Patient -----" << endl;
        cout << "1. InPatient" << endl << "2. OutPatient" << endl;
        cout << "Choose (1-2): ";
        int choice; cin >> choice; cin.ignore();

        Patient* p = nullptr;
        cout << "Enter name: "; string name; getline(cin >> ws, name);
        cout << "Enter age: "; int age; cin >> age; cin.ignore();
        cout << "Enter gender: "; string gender; getline(cin, gender);
        cout << "Enter medical history: "; string hist; getline(cin, hist);
        cout << "Enter prescriptions: "; string presc; getline(cin, presc);
        cout << "Enter doctor ID: "; int docId; cin >> docId; cin.ignore();

        if (choice == 1) {
            p = new InPatient();
            static_cast<InPatient*>(p)->inputExtras();
        } else {
            p = new OutPatient();
            static_cast<OutPatient*>(p)->inputExtras();
        }

        p->id = nextPatientId++;
        p->name = name;
        p->age = age;
        p->gender = gender;
        p->medicalHistory = hist;
        p->prescriptions = presc;
        p->doctorId = docId;

        patients.push_back(p);
        cout << "Patient added with ID: " << p->id << endl;
    }

    Patient* findPatient(int id) const {
        for (auto p : patients)
            if (p->getId() == id) return p;
        return nullptr;
    }

    void displayAllShort() const {
        cout << "\n----- All Patients (Short) -----" << endl;
        if (patients.empty()) {
            cout << "No patients." << endl;
            return;
        }
        for (const auto p : patients) p->printShort();
    }

    void displayFullById() const {
        cout << "Enter patient ID: "; int id; cin >> id; cin.ignore();
        Patient* p = findPatient(id);
        if (p) p->printFull();
        else cout << "Patient not found." << endl;
    }

    void searchByName() const {
        cout << "Enter name (partial): "; string name; getline(cin >> ws, name);
        bool found = false;
        for (const auto p : patients) {
            if (p->getName().find(name) != string::npos) {
                p->printShort();
                found = true;
            }
        }
        if (!found) cout << "No patients found." << endl;
    }

    void updatePatient() {
        cout << "Enter patient ID: "; int id; cin >> id; cin.ignore();
        Patient* p = findPatient(id);
        if (!p) {
            cout << "Patient not found." << endl;
            return;
        }
        p->printFull();
        cout << "New name (Enter to skip): "; string n; getline(cin >> ws, n);
        if (!n.empty()) p->name = n;
        cout << "New age (0 to skip): "; int a; cin >> a; cin.ignore();
        if (a > 0) p->age = a;
        cout << "Changes saved." << endl;
    }

    void deletePatient() {
        cout << "Enter patient ID: "; int id; cin >> id; cin.ignore();
        for (auto it = patients.begin(); it != patients.end(); ++it) {
            if ((*it)->getId() == id) {
                delete *it;
                patients.erase(it);
                cout << "Patient deleted." << endl;
                return;
            }
        }
        cout << "Patient not found." << endl;
    }

    void listInPatients() const {
        cout << "\n----- Currently Admitted InPatients -----" << endl;
        bool found = false;
        for (const auto p : patients) {
            if (p->getType() == "IN") {
                p->printShort();
                found = true;
            }
        }
        if (!found) cout << "No inpatients." << endl;
    }

    int totalPatients() const { return patients.size(); }

    // File operations
    void loadDoctors() {
        ifstream file(doctorsFile);
        if (!file) return;
        string line;
        int maxId = 0;
        while (getline(file, line)) {
            if (line.empty()) continue;
            Doctor d = Doctor::deserialize(line);
            doctors.push_back(d);
            maxId = max(maxId, d.id);
        }
        nextDoctorId = maxId + 1;
    }

    void saveDoctors() {
        ofstream file(doctorsFile);
        for (const auto& d : doctors) {
            file << d.serialize() << endl;
        }
    }

    void loadPatients() {
        for (auto p : patients) delete p;
        patients.clear();
        ifstream file(patientsFile);
        if (!file) return;
        string line;
        int maxId = 0;
        while (getline(file, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, '|');
            if (parts.empty()) continue;
            if (parts[0] == "IN" && parts.size() >= 11) {
                InPatient* p = new InPatient();
                p->id = stoi(parts[1]);
                p->name = parts[2];
                p->age = stoi(parts[3]);
                p->gender = parts[4];
                p->medicalHistory = parts[5];
                p->prescriptions = parts[6];
                p->doctorId = stoi(parts[7]);
                p->ward = parts[8];
                p->bedNumber = stoi(parts[9]);
                p->admissionDate = parts[10];
                patients.push_back(p);
                maxId = max(maxId, p->id);
            } else if (parts[0] == "OUT" && parts.size() >= 10) {
                OutPatient* p = new OutPatient();
                p->id = stoi(parts[1]);
                p->name = parts[2];
                p->age = stoi(parts[3]);
                p->gender = parts[4];
                p->medicalHistory = parts[5];
                p->prescriptions = parts[6];
                p->doctorId = stoi(parts[7]);
                p->visitDate = parts[8];
                p->appointmentTime = parts[9];
                patients.push_back(p);
                maxId = max(maxId, p->id);
            }
        }
        nextPatientId = maxId + 1;
    }

    void savePatients() {
        ofstream file(patientsFile);
        for (const auto p : patients) {
            file << p->serialize() << endl;
        }
    }
};

// Menu system
void showMenu() {
    cout << "1.  Add Patient\n";
    cout << "2.  Display All Patients (Short)\n";
    cout << "3.  Display Patient Full Details (by ID)\n";
    cout << "4.  Search Patients by Name\n";
    cout << "5.  Update Patient\n";
    cout << "6.  Delete Patient\n";
    cout << "7.  Add Doctor\n";
    cout << "8.  List Doctors\n";
    cout << "9.  List Currently Admitted InPatients\n";
    cout << "10. Display Total Patients\n";
    cout << "11. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    Hospital hospital;
    int choice;

    do {
        showMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:  hospital.addPatient(); break;
            case 2:  hospital.displayAllShort(); break;
            case 3:  hospital.displayFullById(); break;
            case 4:  hospital.searchByName(); break;
            case 5:  hospital.updatePatient(); break;
            case 6:  hospital.deletePatient(); break;
            case 7:  hospital.addDoctor(); break;
            case 8:  hospital.listDoctors(); break;
            case 9:  hospital.listInPatients(); break;
            case 10: cout << "\nTotal patients: " << hospital.totalPatients() << endl; break;
            case 11: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 11);

    return 0;
}
