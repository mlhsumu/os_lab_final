#include <iostream>
using namespace std;

int main() {

    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resource types: ";
    cin >> m;

    int allocation[10][10];
    int max[10][10];
    int need[10][10];
    int available[10];
    int work[10];
    bool finish[10] = {false};
    int safeSequence[10];

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "Process P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];
        }
    }

    cout << "\nEnter Max Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "Process P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> max[i][j];
        }
    }

    cout << "\nEnter Available Resources: ";
    for (int i = 0; i < m; i++) {
        cin >> available[i];
        work[i] = available[i];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    int count = 0;

    while (count < n) {

        bool found = false;

        for (int i = 0; i < n; i++) {

            if (!finish[i]) {

                bool possible = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        possible = false;
                        break;
                    }
                }

                if (possible) {

                    for (int j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                    }

                    safeSequence[count] = i;
                    finish[i] = true;
                    count++;
                    found = true;
                }
            }
        }

        if (!found) {
            break;
        }
    }

    if (count == n) {
        cout << "\nSystem is in SAFE state.\n";
        cout << "Safe Sequence: ";

        for (int i = 0; i < n; i++) {
            cout << "P" << safeSequence[i];
            if (i != n - 1)
                cout << " -> ";
        }
    } else {
        cout << "\nSystem is NOT in safe state.\n";
    }

    return 0;
}
