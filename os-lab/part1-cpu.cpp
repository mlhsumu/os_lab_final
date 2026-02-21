
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int waiting;
    int turnaround;
    int completion;
    int remaining;
};

void printResults(vector<Process> &p) {
    float totalWT = 0, totalTAT = 0;

    cout << "\nPID\tAT\tBT\tWT\tTAT\n";
    for (int i = 0; i < p.size(); i++) {
        cout << p[i].id << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << p[i].waiting << "\t"
             << p[i].turnaround << endl;

        totalWT += p[i].waiting;
        totalTAT += p[i].turnaround;
    }

    cout << "\nAverage Waiting Time = " << totalWT / p.size();
    cout << "\nAverage Turnaround Time = " << totalTAT / p.size();
}

/*FCFS*/
void fcfs(vector<Process> p) {

    cout << "\n\n===== FCFS Scheduling =====\n";

    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.arrival < b.arrival;
    });

    int time = 0;

    for (int i = 0; i < p.size(); i++) {

        if (time < p[i].arrival)
            time = p[i].arrival;

        p[i].waiting = time - p[i].arrival;
        time += p[i].burst;

        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
    }

    printResults(p);
}

/*SJF (Non Preemptive)*/
void sjf(vector<Process> p) {

    cout << "\n\nSJF Scheduling\n";

    int n = p.size();
    vector<bool> done(n, false);
    int completed = 0;
    int time = 0;

    while (completed < n) {

        int index = -1;
        int minBurst = 9999;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time && p[i].burst < minBurst) {
                minBurst = p[i].burst;
                index = i;
            }
        }

        if (index == -1) {
            time++;
            continue;
        }

        p[index].waiting = time - p[index].arrival;
        time += p[index].burst;

        p[index].completion = time;
        p[index].turnaround = p[index].completion - p[index].arrival;

        done[index] = true;
        completed++;
    }

    printResults(p);
}

/*Round Robin*/
void roundRobin(vector<Process> p, int quantum) {

    cout << "\n\n RR Scheduling\n";

    int n = p.size();
    int time = 0, completed = 0;

    for (int i = 0; i < n; i++)
        p[i].remaining = p[i].burst;

    while (completed < n) {

        bool executed = false;

        for (int i = 0; i < n; i++) {

            if (p[i].remaining > 0 && p[i].arrival <= time) {

                executed = true;

                if (p[i].remaining > quantum) {
                    time += quantum;
                    p[i].remaining -= quantum;
                } else {
                    time += p[i].remaining;
                    p[i].remaining = 0;

                    p[i].completion = time;
                    p[i].turnaround = time - p[i].arrival;
                    p[i].waiting = p[i].turnaround - p[i].burst;
                    completed++;
                }
            }
        }

        if (!executed)
            time++;
    }

    printResults(p);
}

/*-MAIN*/
int main() {

    int n, quantum;

    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;

        cout << "\nProcess " << i + 1 << endl;
        cout << "Arrival Time: ";
        cin >> processes[i].arrival;
        cout << "Burst Time: ";
        cin >> processes[i].burst;
    }

    cout << "\nEnter Time Quantum for Round Robin: ";
    cin >> quantum;

    fcfs(processes);
    sjf(processes);
    roundRobin(processes, quantum);

    return 0;
}

