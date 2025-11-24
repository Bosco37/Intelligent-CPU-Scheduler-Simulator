#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

struct Process {
    int id, arrival_time, burst_time, priority;
    int waiting_time, turnaround_time, remaining_time;
};

// Function to print Gantt Chart
void printGanttChart(vector<int> &gantt) {
    cout << "\nGantt Chart: ";
    for (int id : gantt) cout << "| P" << id << " ";
    cout << "|\n";
}

// Function to calculate average times
void calculateTimes(vector<Process> &processes) {
    float total_wt = 0, total_tat = 0;
    cout << "\nProcesses  Arrival  Burst  Waiting  Turnaround\n";
    for (auto &p : processes) {
        cout << " " << p.id << "\t" << p.arrival_time << "\t" << p.burst_time
             << "\t" << p.waiting_time << "\t" << p.turnaround_time << endl;
        total_wt += p.waiting_time;
        total_tat += p.turnaround_time;
    }
    cout << "\nAverage Waiting Time: " << (total_wt / processes.size()) << endl;
    cout << "Average Turnaround Time: " << (total_tat / processes.size()) << endl;
}

// First-Come, First-Served Scheduling
void fcfs(vector<Process> &processes) {
    sort(processes.begin(), processes.end(), [](Process a, Process b) {
        return a.arrival_time < b.arrival_time;
    });
    int time = 0;
    vector<int> gantt;
    for (auto &p : processes) {
        if (time < p.arrival_time) time = p.arrival_time;
        p.waiting_time = time - p.arrival_time;
        p.turnaround_time = p.waiting_time + p.burst_time;
        time += p.burst_time;
        gantt.push_back(p.id);
    }
    printGanttChart(gantt);
    calculateTimes(processes);
}

// Shortest Job First (Non-Preemptive)
void sjf(vector<Process> &processes) {
    sort(processes.begin(), processes.end(), [](Process a, Process b) {
        return a.arrival_time < b.arrival_time;
    });
    vector<int> gantt;
    int time = 0, completed = 0;
    while (completed < processes.size()) {
        int idx = -1, min_bt = 1e9;
        for (int i = 0; i < processes.size(); i++) {
            if (processes[i].arrival_time <= time && processes[i].remaining_time > 0 && processes[i].burst_time < min_bt) {
                min_bt = processes[i].burst_time;
                idx = i;
            }
        }
        if (idx == -1) {
            time++;
            continue;
        }
        auto &p = processes[idx];
        p.waiting_time = time - p.arrival_time;
        time += p.burst_time;
        p.turnaround_time = time - p.arrival_time;
        p.remaining_time = 0;
        gantt.push_back(p.id);
        completed++;
    }
    printGanttChart(gantt);
    calculateTimes(processes);
}

// Round Robin Scheduling
void roundRobin(vector<Process> &processes, int quantum) {
    queue<int> q;
    int time = 0, completed = 0;
    vector<int> gantt;
    for (int i = 0; i < processes.size(); i++) q.push(i);
    while (completed < processes.size()) {
        int i = q.front(); q.pop();
        auto &p = processes[i];
        if (p.remaining_time > quantum) {
            time += quantum;
            p.remaining_time -= quantum;
            q.push(i);
        } else {
            time += p.remaining_time;
            p.waiting_time = time - p.arrival_time - p.burst_time;
            p.turnaround_time = time - p.arrival_time;
            p.remaining_time = 0;
            completed++;
        }
        gantt.push_back(p.id);
    }
    printGanttChart(gantt);
    calculateTimes(processes);
}

// Priority Scheduling (Non-Preemptive)
void priorityScheduling(vector<Process> &processes) {
    sort(processes.begin(), processes.end(), [](Process a, Process b) {
        return a.priority < b.priority;
    });
    int time = 0;
    vector<int> gantt;
    for (auto &p : processes) {
        if (time < p.arrival_time) time = p.arrival_time;
        p.waiting_time = time - p.arrival_time;
        p.turnaround_time = p.waiting_time + p.burst_time;
        time += p.burst_time;
        gantt.push_back(p.id);
    }
    printGanttChart(gantt);
    calculateTimes(processes);
}

int main() {
    int n, choice, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> processes(n);
    cout << "Enter Arrival Time, Burst Time, and Priority:\n";
    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        cin >> processes[i].arrival_time >> processes[i].burst_time >> processes[i].priority;
        processes[i].remaining_time = processes[i].burst_time;
    }

    cout << "\nSelect Scheduling Algorithm:\n";
    cout << "1. FCFS\n2. SJF\n3. Round Robin\n4. Priority Scheduling\nEnter choice: ";
    cin >> choice;
    switch (choice) {
        case 1: fcfs(processes); break;
        case 2: sjf(processes); break;
        case 3:
            cout << "Enter Time Quantum: ";
            cin >> quantum;
            roundRobin(processes, quantum);
            break;
        case 4: priorityScheduling(processes); break;
        default: cout << "Invalid Choice!"; return 0;
    }
    return 0;
}
