#include <iostream>
#include <stack>
#include <queue>
#include <vector>
#include <string>
using namespace std;

const int NUM_LANES = 3;
const int LANE_CAPACITY = 3; 

struct Vehicle {
    string licensePlate;
    int durationTag; // 1 = Short Stay, 2 = Long Stay
};

vector<stack<Vehicle>> lanes(NUM_LANES);

string durationLabel(int tag) {
    return (tag == 1) ? "Short Stay" : "Long Stay";
}

void printDivider() {
    cout << "------------------------------------------\n";
}

void vehicleEntry() {
    cout << "\nVEHICLE ENTRY\n";
    string plate;
    int duration;

    cout << "License Plate     : "; cin >> plate;
    cout << "Duration Tag (1=Short / 2=Long) : "; cin >> duration;

    if (duration != 1 && duration != 2) {
        cout << "[ERROR] Invalid duration tag. Use 1 or 2.\n";
        return;
    }

    Vehicle v = {plate, duration};
    int targetLane = -1;

    if (duration == 2) { 
        int minOccupancy = LANE_CAPACITY + 1;
        for (int i = 0; i < NUM_LANES; i++) {
            int occ = lanes[i].size();
            if (occ < LANE_CAPACITY && occ < minOccupancy) {
                minOccupancy = occ;
                targetLane = i;
            }
        }
    } else { 
        for (int i = 0; i < NUM_LANES; i++) {
            if (!lanes[i].empty() && lanes[i].size() < LANE_CAPACITY) {
                targetLane = i;
                break;
            }
        }
        if (targetLane == -1) { 
            for (int i = 0; i < NUM_LANES; i++) {
                if (lanes[i].size() < LANE_CAPACITY) {
                    targetLane = i;
                    break;
                }
            }
        }
    }

    if (targetLane == -1) {
        cout << "[FULL] Parking lot is full.\n";
        return;
    }

    lanes[targetLane].push(v);
    cout << "\n[ENTRY OK] " << plate << " (" << durationLabel(duration) << ") → Lane " << targetLane + 1 << "\n";
}

void vehicleRetrieval() {
    cout << "\nVEHICLE RETRIEVAL\n";
    string targetPlate;
    cout << "Target License Plate: "; cin >> targetPlate;

    int targetLane = -1;
    int depth = 0;

    for (int i = 0; i < NUM_LANES; i++) {
        stack<Vehicle> temp = lanes[i];
        int d = 0;
        while (!temp.empty()) {
            if (temp.top().licensePlate == targetPlate) {
                targetLane = i;
                depth = d;
                break;
            }
            temp.pop();
            d++;
        }
        if (targetLane != -1) break;
    }

    if (targetLane == -1) {
        cout << "[NOT FOUND] Vehicle not found in the lot.\n";
        return;
    }

    cout << "\n[LOCATED] " << targetPlate << " → Lane " << targetLane + 1 << " | Depth: " << depth << "\n";
    printDivider();

    queue<Vehicle> stagingArea;
    int shuffleCount = 0;

    if (depth > 0) cout << "[ PHASE 1 ] Moving blockers to Staging Area...\n";
    for (int i = 0; i < depth; i++) {
        Vehicle blocker = lanes[targetLane].top();
        lanes[targetLane].pop();
        stagingArea.push(blocker);
        shuffleCount++;
        cout << "  STACK → QUEUE  |  " << blocker.licensePlate << "\n";
    }

    printDivider();
    Vehicle target = lanes[targetLane].top();
    lanes[targetLane].pop();
    cout << "[ TARGET EXIT ]  " << target.licensePlate << " has left. ✓\n";
    printDivider();

    if (!stagingArea.empty()) cout << "[ PHASE 2 ] Restoring vehicles to Lane " << targetLane + 1 << "...\n";
    while (!stagingArea.empty()) {
        Vehicle v = stagingArea.front();
        stagingArea.pop();
        lanes[targetLane].push(v);
        shuffleCount++;
        cout << "  QUEUE → STACK  |  " << v.licensePlate << "\n";
    }

    printDivider();
    cout << "RETRIEVAL COMPLETE | Total Shuffles: " << shuffleCount << " move(s)\n";
}

void displayState() {
    cout << "\nPARKING LOT STATE\n";
    printDivider();
    for (int i = 0; i < NUM_LANES; i++) {
        cout << "Lane " << i + 1 << " (" << lanes[i].size() << "/" << LANE_CAPACITY << ") : ";
        if (lanes[i].empty()) {
            cout << "(empty)\n";
            continue;
        }

        stack<Vehicle> temp = lanes[i];
        bool first = true;
        while (!temp.empty()) {
            if (!first) cout << " > ";
            cout << temp.top().licensePlate << "[" << temp.top().durationTag << "]";
            temp.pop();
            first = false;
        }
        cout << "\n";
    }
    printDivider();
}

int main() {
    cout << "HYBRID STACK-QUEUE PARKING SYSTEM\n";

    int choice;
    do {
        cout << "\nMAIN MENU\n";
        cout << " 1. Vehicle Entry\n";
        cout << " 2. Vehicle Retrieval\n";
        cout << " 3. Display Parking State\n";
        cout << " 0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "[!] Invalid input. Numbers only.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:  vehicleEntry();     break;
            case 2:  vehicleRetrieval(); break;
            case 3:  displayState();     break;
            case 0:  cout << "\nSystem closed.\n"; break;
            default: cout << "[!] Invalid option. Enter 0-3.\n";
        }
    } while (choice != 0);

    return 0;
}