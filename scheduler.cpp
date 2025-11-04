#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <queue>
#include <fstream> // For file I/O
#include <string>  // For using std::string

using namespace std;

// Structure to represent a process
struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;
    int remainingTime;
    int waitingTime = 0;
    int turnaroundTime = 0;
    int completionTime = 0;
};

// Forward declaration of the reporting function
void printAndGenerateReport(vector<Process>& processes, const vector<pair<int, int>>& ganttChart,
                            const string& algorithmName, const vector<Process>& initialProcesses, int tq);


/**
 * @brief Generates a detailed HTML report from simulation results.
 * 
 * @param processes The list of processes after simulation (with calculated times).
 * @param ganttChart The execution sequence data for the Gantt chart.
 * @param algorithmName The name of the scheduling algorithm used.
 * @param avgWaitingTime The calculated average waiting time.
 * @param avgTurnaroundTime The calculated average turnaround time.
 * @param initialProcesses The original list of processes as input.
 * @param timeQuantum The time quantum used (for Round Robin, -1 for others).
 */
void generateHtmlReport(const vector<Process>& processes, const vector<pair<int, int>>& ganttChart, 
                        const string& algorithmName, float avgWaitingTime, float avgTurnaroundTime,
                        const vector<Process>& initialProcesses, int timeQuantum) {
    
    ofstream reportFile("report.html");
    if (!reportFile.is_open()) {
        cerr << "Error: Could not create report.html file." << endl;
        return;
    }

    // --- Write the HTML Head and CSS link using a raw string literal ---
    reportFile << R"(<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>CPU Scheduling Simulator Report</title>
    <link rel="stylesheet" href="style.css">
    <link href="https://fonts.googleapis.com/css2?family=Roboto:wght@300;400;700&display=swap" rel="stylesheet">
</head>
<body>
    <div class="container">
        <header>
            <h1>CPU Scheduling Simulator</h1>
            <p class="subtitle">A visual report of algorithm performance.</p>
        </header>
        <main>
)";

    // --- Section 1: Input Process Data Table ---
    reportFile << R"(<section class="card">
                <h2>Input Process Data</h2>
                <table>
                    <thead>
                        <tr>
                            <th>Process ID</th>
                            <th>Arrival Time</th>
                            <th>Burst Time</th>
                            <th>Priority</th>
                        </tr>
                    </thead>
                    <tbody>
)";
    for (const auto& p : initialProcesses) {
        reportFile << "<tr><td>P" << p.pid << "</td><td>" << p.arrivalTime << "</td><td>" << p.burstTime << "</td><td>" << p.priority << "</td></tr>\n";
    }
    reportFile << R"(</tbody></table></section>)";


    // --- Section 2: Results Table and Gantt Chart ---
    reportFile << R"(<section class="card"><h2>Results: )" << algorithmName;
    if (timeQuantum != -1) {
        reportFile << " (Time Quantum = " << timeQuantum << ")";
    }
    reportFile << R"(</h2><table>
                    <thead>
                        <tr>
                            <th>Process</th><th>Arrival</th><th>Burst</th><th>Waiting Time</th><th>Turnaround Time</th><th>Completion Time</th>
                        </tr>
                    </thead>
                    <tbody>
)";
    for (const auto& p : processes) {
        reportFile << "<tr><td>P" << p.pid << "</td><td>" << p.arrivalTime << "</td><td>" << p.burstTime << "</td><td>" << p.waitingTime << "</td><td>" << p.turnaroundTime << "</td><td>" << p.completionTime << "</td></tr>\n";
    }
    reportFile << R"(</tbody></table>)";

    // --- Summary Metrics ---
    reportFile << R"(<div class="summary-metrics">
                    <p><strong>Average Waiting Time:</strong> )" << fixed << setprecision(2) << avgWaitingTime << R"(</p>
                    <p><strong>Average Turnaround Time:</strong> )" << fixed << setprecision(2) << avgTurnaroundTime << R"(</p>
                </div>)";

    // --- Gantt Chart ---
    reportFile << R"(<h3>Gantt Chart</h3>
                <div class="gantt-chart-container">
                    <div class="gantt-chart">
)";
    // Gantt Blocks - Use PID for CSS class to assign color
    for (const auto& segment : ganttChart) {
        reportFile << "<div class=\"gantt-block p" << (segment.first % 3) + 1 << "\" style=\"flex-grow: " << segment.second << ";\">P" << segment.first << "</div>\n";
    }
    reportFile << R"(</div><div class="gantt-timeline">)";
    
    // Gantt Timeline Markers
    int timeline_marker = 0;
    for (const auto& segment : ganttChart) {
        timeline_marker += segment.second;
        reportFile << "<span style=\"flex-grow: " << segment.second << ";\">" << timeline_marker << "</span>\n";
    }
    reportFile << R"(</div><div class="start-time">0</div></div></section>)";


    // --- Close HTML Body and Main ---
    reportFile << R"(
        </main>
        <footer>
            <p>Static visual report generated from the C++ CPU Scheduler.</p>
        </footer>
    </div>
</body>
</html>
)";

    reportFile.close();
    cout << "\n[Success] Visual report generated as report.html" << endl;
}

/**
 * @brief Prints results to console and triggers HTML report generation.
 */
void printAndGenerateReport(vector<Process>& processes, const vector<pair<int, int>>& ganttChart,
                            const string& algorithmName, const vector<Process>& initialProcesses, int tq = -1) {
    
    // Sort by PID for consistent table output in console and HTML
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.pid < b.pid;
    });

    float totalWaitingTime = 0;
    float totalTurnaroundTime = 0;

    cout << "\n--- Results for " << algorithmName << " ---" << endl;
    cout << "Process | Arrival | Burst | Priority | Waiting | Turnaround | Completion" << endl;
    cout << "--------------------------------------------------------------------------" << endl;
    for (const auto& p : processes) {
        cout << "P" << setw(6) << left << p.pid 
             << "|   " << setw(6) << left << p.arrivalTime 
             << "|  " << setw(5) << left << p.burstTime 
             << "|    " << setw(6) << left << p.priority 
             << "|   " << setw(6) << left << p.waitingTime 
             << "|     " << setw(9) << left << p.turnaroundTime 
             << "|     " << p.completionTime << endl;
        totalWaitingTime += p.waitingTime;
        totalTurnaroundTime += p.turnaroundTime;
    }

    float avgWaitingTime = processes.empty() ? 0 : totalWaitingTime / processes.size();
    float avgTurnaroundTime = processes.empty() ? 0 : totalTurnaroundTime / processes.size();

    cout << "\nAverage Waiting Time: " << fixed << setprecision(2) << avgWaitingTime << endl;
    cout << "Average Turnaround Time: " << fixed << setprecision(2) << avgTurnaroundTime << endl;

    cout << "\nGantt Chart (Console):" << endl;
    for (const auto& entry : ganttChart) {
        cout << "| P" << entry.first;
    }
    cout << "|" << endl;

    generateHtmlReport(processes, ganttChart, algorithmName, avgWaitingTime, avgTurnaroundTime, initialProcesses, tq);
}

// --- Scheduling Algorithm Implementations ---

void run_fcfs(vector<Process> processes) {
    const vector<Process> initialProcesses = processes;
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    vector<pair<int, int>> ganttChart;

    for (auto& p : processes) {
        if (currentTime < p.arrivalTime) {
            currentTime = p.arrivalTime;
        }
        p.waitingTime = currentTime - p.arrivalTime;
        p.completionTime = currentTime + p.burstTime;
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        currentTime = p.completionTime;
        ganttChart.push_back({p.pid, p.burstTime});
    }

    printAndGenerateReport(processes, ganttChart, "First Come First Serve", initialProcesses, -1);
}

void run_sjf(vector<Process> processes) {
    const vector<Process> initialProcesses = processes;
    int n = processes.size();
    vector<Process> completedProcesses;
    vector<pair<int, int>> ganttChart;
    int currentTime = 0;
    int completed = 0;

    while (completed != n) {
        int shortestJobIndex = -1;
        int minBurstTime = 1e9;

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrivalTime <= currentTime && processes[i].remainingTime > 0 && processes[i].burstTime < minBurstTime) {
                minBurstTime = processes[i].burstTime;
                shortestJobIndex = i;
            }
        }

        if (shortestJobIndex == -1) {
            currentTime++;
        } else {
            Process& p = processes[shortestJobIndex];
            p.waitingTime = currentTime - p.arrivalTime;
            p.completionTime = currentTime + p.burstTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            currentTime += p.burstTime;
            p.remainingTime = 0;
            ganttChart.push_back({p.pid, p.burstTime});
            completedProcesses.push_back(p);
            completed++;
        }
    }
    printAndGenerateReport(completedProcesses, ganttChart, "Shortest Job First (Non-Preemptive)", initialProcesses, -1);
}

void run_srtf(vector<Process> processes) {
    const vector<Process> initialProcesses = processes;
    int n = processes.size();
    vector<pair<int, int>> ganttChart;
    int currentTime = 0;
    int completed = 0;

    while (completed != n) {
        int shortestJobIndex = -1;
        int minRemainingTime = 1e9;

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrivalTime <= currentTime && processes[i].remainingTime > 0 && processes[i].remainingTime < minRemainingTime) {
                minRemainingTime = processes[i].remainingTime;
                shortestJobIndex = i;
            }
        }

        if (shortestJobIndex == -1) {
            currentTime++;
        } else {
            Process& p = processes[shortestJobIndex];
            
            if (ganttChart.empty() || ganttChart.back().first != p.pid) {
                ganttChart.push_back({p.pid, 1});
            } else {
                ganttChart.back().second++;
            }
            
            p.remainingTime--;
            currentTime++;

            if (p.remainingTime == 0) {
                completed++;
                p.completionTime = currentTime;
                p.turnaroundTime = p.completionTime - p.arrivalTime;
                p.waitingTime = p.turnaroundTime - p.burstTime;
            }
        }
    }
    printAndGenerateReport(processes, ganttChart, "Shortest Remaining Time First (Preemptive)", initialProcesses, -1);
}

void run_roundRobin(vector<Process> processes, int timeQuantum) {
    const vector<Process> initialProcesses = processes;
    int n = processes.size();
    queue<int> readyQueue;
    vector<pair<int, int>> ganttChart;
    int currentTime = 0;
    vector<int> processInQueue(n + 1, 0);

    // Sort by arrival time to handle initial queueing
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    vector<bool> arrived(n, false);
    int processesAdded = 0;

    while (true) {
        bool allCompleted = true;
        for(const auto& p : processes) {
            if (p.remainingTime > 0) {
                allCompleted = false;
                break;
            }
        }
        if (allCompleted) break;

        // Add newly arrived processes to the queue
        for (int i = 0; i < n; ++i) {
            if (!arrived[i] && processes[i].arrivalTime <= currentTime) {
                readyQueue.push(i);
                arrived[i] = true;
            }
        }

        if (readyQueue.empty()) {
            currentTime++;
            continue;
        }

        int currentProcessIndex = readyQueue.front();
        readyQueue.pop();
        Process& p = processes[currentProcessIndex];

        int executeTime = min(p.remainingTime, timeQuantum);
        ganttChart.push_back({p.pid, executeTime});
        p.remainingTime -= executeTime;
        currentTime += executeTime;

        // Add any processes that arrived during execution
        for (int i = 0; i < n; ++i) {
            if (!arrived[i] && processes[i].arrivalTime <= currentTime) {
                readyQueue.push(i);
                arrived[i] = true;
            }
        }
        
        if (p.remainingTime > 0) {
            readyQueue.push(currentProcessIndex);
        } else {
            p.completionTime = currentTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.waitingTime = p.turnaroundTime - p.burstTime;
        }
    }
    printAndGenerateReport(processes, ganttChart, "Round Robin", initialProcesses, timeQuantum);
}

void run_priorityNonPreemptive(vector<Process> processes) {
    const vector<Process> initialProcesses = processes;
    int n = processes.size();
    vector<Process> completedProcesses;
    vector<pair<int, int>> ganttChart;
    int currentTime = 0;
    int completed = 0;
    vector<bool> isCompleted(n, false);

    while (completed != n) {
        int highestPriorityIndex = -1;
        int maxPriority = 1e9;

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrivalTime <= currentTime && !isCompleted[i] && processes[i].priority < maxPriority) {
                maxPriority = processes[i].priority;
                highestPriorityIndex = i;
            }
        }

        if (highestPriorityIndex == -1) {
            currentTime++;
        } else {
            Process& p = processes[highestPriorityIndex];
            p.waitingTime = currentTime - p.arrivalTime;
            p.completionTime = currentTime + p.burstTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            currentTime += p.burstTime;
            ganttChart.push_back({p.pid, p.burstTime});
            isCompleted[highestPriorityIndex] = true;
            completedProcesses.push_back(p);
            completed++;
        }
    }
    printAndGenerateReport(completedProcesses, ganttChart, "Priority (Non-Preemptive)", initialProcesses, -1);
}

void run_priorityPreemptive(vector<Process> processes) {
    const vector<Process> initialProcesses = processes;
    int n = processes.size();
    vector<pair<int, int>> ganttChart;
    int currentTime = 0;
    int completed = 0;

    while (completed != n) {
        int highestPriorityIndex = -1;
        int maxPriority = 1e9; // Lower number means higher priority

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrivalTime <= currentTime && processes[i].remainingTime > 0 && processes[i].priority < maxPriority) {
                maxPriority = processes[i].priority;
                highestPriorityIndex = i;
            }
        }

        if (highestPriorityIndex == -1) {
            currentTime++;
        } else {
            Process& p = processes[highestPriorityIndex];
             if (ganttChart.empty() || ganttChart.back().first != p.pid) {
                ganttChart.push_back({p.pid, 1});
            } else {
                ganttChart.back().second++;
            }
            p.remainingTime--;
            currentTime++;

            if (p.remainingTime == 0) {
                completed++;
                p.completionTime = currentTime;
                p.turnaroundTime = p.completionTime - p.arrivalTime;
                p.waitingTime = p.turnaroundTime - p.burstTime;
            }
        }
    }
    printAndGenerateReport(processes, ganttChart, "Priority (Preemptive)", initialProcesses, -1);
}

// --- Main Function ---

int main() {
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    vector<Process> processes(n);
    for (int i = 0; i < n; ++i) {
        processes[i].pid = i + 1;
        cout << "Enter Arrival Time, Burst Time, and Priority for Process " << i + 1 << ": ";
        cin >> processes[i].arrivalTime >> processes[i].burstTime >> processes[i].priority;
        processes[i].remainingTime = processes[i].burstTime;
    }

    int choice;
    do {
        cout << "\nCPU Scheduling Algorithms:" << endl;
        cout << "1. FCFS" << endl;
        cout << "2. SJF (Non-preemptive)" << endl;
        cout << "3. SRTF (Preemptive)" << endl;
        cout << "4. Round Robin" << endl;
        cout << "5. Priority (Non-preemptive)" << endl;
        cout << "6. Priority (Preemptive)" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                run_fcfs(processes);
                break;
            case 2:
                run_sjf(processes);
                break;
            case 3:
                run_srtf(processes);
                break;
            case 4: {
                int timeQuantum;
                cout << "Enter Time Quantum: ";
                cin >> timeQuantum;
                run_roundRobin(processes, timeQuantum);
                break;
            }
            case 5:
                run_priorityNonPreemptive(processes);
                break;
            case 6:
                run_priorityPreemptive(processes);
                break;
            case 7:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 7);

    return 0;
}