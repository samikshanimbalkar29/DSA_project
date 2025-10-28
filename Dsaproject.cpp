#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <sstream>

using namespace std;

struct Edge {
    string dest;
    int capacity;
};

class WaterSupplySystem {
private:
    unordered_map<string, int> waterLevel;
    unordered_map<string, vector<Edge>> pipelines;
    priority_queue<pair<int, string>> priorityQueue;

public:
    void inputZones() {
        int n;
        cout << "Enter number of zones: ";
        cin >> n;
        cin.ignore(); // clear newline

        for (int i = 1; i <= n; i++) {
            string zone;
            int level, priority;
            cout << "\nZone " << i << " Name: ";
            getline(cin, zone);
            cout << "Initial Water Level (L): ";
            cin >> level;
            cout << "Priority (1 = Low, 2 = Medium, 3 = High): ";
            cin >> priority;
            cin.ignore(); // clear newline

            waterLevel[zone] = level;
            priorityQueue.push({priority, zone});
        }
    }

    void inputPipelines() {
        int m;
        cout << "\nEnter number of pipelines: ";
        cin >> m;
        cin.ignore();
        cout << "Enter each pipeline (From To Capacity):\n";
        for (int i = 1; i <= m; i++) {
            string line, from, to;
            int capacity;
            cout << "Pipeline " << i << ": ";
            getline(cin, line);
            stringstream ss(line);
            ss >> from >> to >> capacity;

            pipelines[from].push_back({to, capacity});
            pipelines[to].push_back({from, capacity}); // undirected
        }
    }

    void updateWaterLevels() {
        cout << "\nUpdate water levels:\n";
        for (auto &zone : waterLevel) {
            int newLevel;
            cout << "Enter new water level for " << zone.first << ": ";
            cin >> newLevel;

            if (newLevel < zone.second - 10) {
                cout << "Leakage Detected in " << zone.first << "!\n";
            }
            if (newLevel < 20) {
                cout << "Low Water in " << zone.first << ", allocating more water...\n";
                allocateWater(zone.first);
            }
            if (newLevel > 100) {
                cout << "Overflow Detected in " << zone.first << "!\n";
            }

            zone.second = newLevel;
        }
    }

    void allocateWater(const string &zone) {
        queue<string> q;
        unordered_map<string, bool> visited;
        q.push(zone);
        visited[zone] = true;

        while (!q.empty()) {
            string current = q.front();
            q.pop();

            for (auto &edge : pipelines[current]) {
                if (!visited[edge.dest] && waterLevel[edge.dest] > 50) {
                    int transfer = min(50, waterLevel[edge.dest]);
                    waterLevel[current] += transfer;
                    waterLevel[edge.dest] -= transfer;
                    cout << "Transferred " << transfer << "L from " << edge.dest << " to " << current << "\n";
                    return;
                }
                visited[edge.dest] = true;
                q.push(edge.dest);
            }
        }
        cout << "No water available to allocate for " << zone << "\n";
    }

    void displayWaterStatus() {
        cout << "\nCurrent Water Levels:\n";
        for (auto &zone : waterLevel) {
            cout << zone.first << ": " << zone.second << "L\n";
        }
    }
};

int main() {
    WaterSupplySystem system;

    system.inputZones();
    system.inputPipelines();

    char choice;
    do {
        system.updateWaterLevels();
        system.displayWaterStatus();
        cout << "\nDo you want to update water levels again? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    return 0;
}
