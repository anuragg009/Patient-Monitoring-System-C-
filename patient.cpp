#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

using namespace std;

// Structure for patient vitals
struct Vitals {
    int heartRate;
    int bp;       // systolic BP
    int spo2;
};

// Generate random vitals
Vitals generateVitals() {
    Vitals v;
    v.heartRate = rand() % 60 + 50;   // 50–110
    v.bp = rand() % 60 + 100;         // 100–160
    v.spo2 = rand() % 10 + 90;        // 90–100
    return v;
}

// Check alerts
string checkAlerts(Vitals v) {
    if (v.heartRate < 60 || v.heartRate > 100 || v.bp > 140 || v.spo2 < 95) {
        return "CRITICAL";
    }
    return "NORMAL";
}

// Display data
void displayData(int patientID, Vitals v, string status) {
    cout << "\nPatient ID: " << patientID << endl;
    cout << "Heart Rate: " << v.heartRate << endl;
    cout << "BP: " << v.bp << endl;
    cout << "SpO2: " << v.spo2 << endl;

    if (status == "CRITICAL") {
        cout << "⚠ ALERT: Abnormal vitals detected!" << endl;
    }

    cout << "Status: " << status << endl;
}

// Log data to file
void logToFile(int patientID, Vitals v, string status) {
    ofstream file("patient_log.txt", ios::app);

    if (file.is_open()) {
        file << "PatientID: " << patientID
             << " | HR: " << v.heartRate
             << " | BP: " << v.bp
             << " | SpO2: " << v.spo2
             << " | Status: " << status << endl;

        file.close();
    } else {
        cout << "Error opening file!" << endl;
    }
}

// Simple test cases
void runTests() {
    cout << "\nRunning Test Cases...\n";

    Vitals normal = {75, 120, 98};
    Vitals highHR = {110, 120, 98};
    Vitals lowSpO2 = {80, 120, 92};
q
    cout << "Test 1 (Normal): " << checkAlerts(normal) << endl;
    cout << "Test 2 (High HR): " << checkAlerts(highHR) << endl;
    cout << "Test 3 (Low SpO2): " << checkAlerts(lowSpO2) << endl;
}

// Main function
int main() {
    srand(time(0));10

    int patientID;
    int choice;

    cout << "Enter Patient ID: ";
    cin >> patientID;

    do {
        cout << "\n--- Patient Monitoring System ---\n";
        cout << "1. Start Monitoring\n";
        cout << "2. Run Test Cases\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\nMonitoring started... Press Ctrl+C to stop.\n";

            while (true) {
                Vitals v = generateVitals();
                string status = checkAlerts(v);

                displayData(patientID, v, status);
                logToFile(patientID, v, status);

                this_thread::sleep_for(chrono::seconds(2));
            }
        }
        else if (choice == 2) {
            runTests();
        }

    } while (choice != 3);

    return 0;
}