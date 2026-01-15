#include <bits/stdc++.h>
using namespace std;


class Process {
public:
    int pid;
    int arrival;
    int burst;

    Process(int id, int arr, int bur) {
        pid = id;
        arrival = arr;
        burst = bur;
    }
};


class CPUScheduler {
private:
    vector<Process> processes;

public:
    CPUScheduler(vector<Process> p) {
        processes = p;
    }

    void FCFS() {
        int tm = 0;
        int tWait = 0;
        int tTurnaround = 0;

        sort(processes.begin(), processes.end(), [](Process a, Process b) {
            return a.arrival < b.arrival;
        });
        

        for (int i = 0; i < processes.size(); i++) {
            if (tm < processes[i].arrival) {
                tm = processes[i].arrival;
            }

            int wait = tm - processes[i].arrival;
            tm += processes[i].burst;
            int tat = wait + processes[i].burst;

            tWait += wait;
            tTurnaround += tat;
            cout << "Process " << processes[i].pid << " - WT: " << wait << " TAT: " << tat << endl;
        }
        cout << "Average WT: " << (float)tWait / processes.size() << endl;
        cout << "Average TAT: " << (float)tTurnaround / processes.size() << endl;
    }

    void SJF() {
        int tm = 0;
        int completed = 0;
        int tWait = 0;
        int tTurnaround = 0;
        int n = processes.size();
        vector<bool> done(n, false);
        

        while (completed < n) {
            int idx = -1;
            int minBurst = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!done[i] && processes[i].arrival <= tm && processes[i].burst < minBurst) {
                    minBurst = processes[i].burst;
                    idx = i;
                }
            }

            if (idx == -1) {
                tm++;
                continue;
            }

            int wait = tm - processes[idx].arrival;
            tm += processes[idx].burst;
            int tat = wait + processes[idx].burst;

            tWait += wait;
            tTurnaround += tat;

            done[idx] = true;
            completed++;
            cout << "Process " << processes[idx].pid << " - WT: " << wait << " TAT: " << tat << endl;
        }
        cout << "Average WT: " << (float)tWait / n << endl;
        cout << "Average TAT: " << (float)tTurnaround / n << endl;
    }
};


class CacheSimulator {
private:
    vector<int> pages;
    int capacity;

public:
    CacheSimulator(vector<int> p, int c) {
        pages = p;
        capacity = c;
    }

    void FIFO() {
        queue<int> q;
        unordered_set<int> s;
        int hits = 0;

        for (int i = 0; i < pages.size(); i++) {
            int p = pages[i];

            if (s.count(p)) {
                hits++;
            } else {
                if (q.size() == capacity) {
                    s.erase(q.front());
                    q.pop();
                }
                q.push(p);
                s.insert(p);
            }
        }
        cout << "\nFIFO Cache Hit Ratio: " << (float)hits / pages.size() << endl;
    }

    void LRU() {
        list<int> l;
        unordered_map<int, list<int>::iterator> mp;
        int hits = 0;

        for (int i = 0; i < pages.size(); i++) {
            int p = pages[i];

            if (mp.count(p)) {
                hits++;
                l.erase(mp[p]);
            } else {
                if (l.size() == capacity) {
                    int removed = l.back();
                    l.pop_back();
                    mp.erase(removed);
                }
            }

            l.push_front(p);
            mp[p] = l.begin();
        }
        cout << "LRU Cache Hit Ratio: " << (float)hits / pages.size() << endl;
    }
};

int main() {
    
    vector<Process> processes = {
        Process(1, 0, 5),
        Process(2, 1, 3),
        Process(3, 2, 8),
        Process(4, 3, 6)
    };
    CPUScheduler cpu(processes);
    cpu.FCFS();
    cpu.SJF();

    vector<int> pages = {1, 3, 0, 3, 5, 6, 3};
    int capacity = 3;
    CacheSimulator cache(pages, capacity);
    cache.FIFO();
    cache.LRU();

    return 0;
}
