#include <stdio.h>

#define MAX 20
#define BIG 10000

int choice;
int processes;
float averageWT; // average wating time
float averageTT; // average turnaround time

int at[MAX], bt[MAX], pr[MAX];           // input data 
int ct[MAX], wt[MAX], tt[MAX];           // results  

int gPid[BIG], gStart[BIG], gEnd[BIG];   // Gantt chart blocks 
int gCount;

int dqueue[BIG];

int startd;
int endd;
int sized;
void addDeque(int);
int removeDeque(void);

void getProcessData(); // AT BT PR
void resetGantt();
void printGantt();
void printTable();
void getAverageWT();
void getAverageTT();
void recordExecution(int idx, int *current_time, int *completed, int is_completed[]);

void printResult();
void FCFS();
void SJFS();
void PRIORITY();
void RR();


int main(){

    printf("\nEnter the number of processes: ");
    scanf("%d", &processes);
    getProcessData();
    do{
        printf("\n");
        printf("1. First Come First Serve (FCFS)\n");
        printf("2. Shortest Job First (Non-Preemptive)\n");
        printf("3. Priority Scheduling (Non-Preemptive)\n");
        printf("4. Round Robin (RR)\n");
        printf("5. Exit\n");

        printf("Enter your choice: "); scanf("%d", &choice);
        printf("\n");
        if(choice > 5 || choice < 0)   printf("Enter number between 1 to 5\n");

        switch (choice){
            case 1: FCFS();     break;
            case 2: SJFS();     break;
            case 3: PRIORITY(); break;
            case 4: RR();       break;
            case 5:             break;
        }

    }while(choice != 5);

    return 0;
}

void getProcessData() {
    printf("Enter details for %d processes (AT BT Priority):\n", processes);
    for(int i = 0; i < processes; i++) {
        printf("Process %d: ", i + 1);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
    }
}

void resetGantt() {
    gCount = 0;
}

void addDeque(int pid) {
    dqueue[++endd] = pid;
    sized++;
}

int removeDeque() {
    int pid = dqueue[startd++];
    sized--;
    return pid;
}

void printGantt() {
    printf("\n--- Gantt Chart ---\n");
    for(int i = 0; i < gCount; i++) {
        printf("| P%d ", gPid[i]);
    }
    printf("|\n");
    for(int i = 0; i < gCount; i++) {
        printf("%d    ", gStart[i]);
    }
    printf("%d\n", gEnd[gCount - 1]);
}

void printTable() {
    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for(int i = 0; i < processes; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n", 
               i + 1, at[i], bt[i], pr[i], ct[i], tt[i], wt[i]);
    }
}

void getAverageWT() {
    int sum = 0;
    for(int i = 0; i < processes; i++) sum += wt[i];
    averageWT = (float)sum / processes;
}

void getAverageTT() {
    int sum = 0;
    for(int i = 0; i < processes; i++) sum += tt[i];
    averageTT = (float)sum / processes;
}

void printResult() {
    printGantt();
    printTable();
    getAverageWT();
    getAverageTT();
    printf("\nAverage Waiting Time: %.2f", averageWT);
    printf("\nAverage Turnaround Time: %.2f\n", averageTT);
}

void recordExecution(int idx, int *current_time, int *completed, int is_completed[]) {
    gPid[gCount] = idx + 1;
    gStart[gCount] = *current_time;
    *current_time += bt[idx];
    gEnd[gCount] = *current_time;
    gCount++;

    ct[idx] = *current_time;
    tt[idx] = ct[idx] - at[idx];
    wt[idx] = tt[idx] - bt[idx];
    
    is_completed[idx] = 1;
    (*completed)++;
}

void FCFS() {
    resetGantt();
    
    int is_completed[MAX] = {0};
    int current_time = 0;
    int completed = 0;

    while(completed != processes) {
        int min_at = BIG;
        int min_idx = -1;
        for(int i = 0; i < processes; i++) {
            if(!is_completed[i] && at[i] < min_at) {
                min_at = at[i];
                min_idx = i;
            }
        }
        
        if(current_time < min_at) {
            current_time = min_at;
        }

        recordExecution(min_idx, &current_time, &completed, is_completed);
    }
    printResult();
}

void SJFS() {
    resetGantt();

    int is_completed[MAX] = {0};
    int current_time = 0;
    int completed = 0;

    while(completed != processes) {
        int min_bt = BIG;
        int min_idx = -1;
        
        for(int i = 0; i < processes; i++) {
            if(!is_completed[i] && at[i] <= current_time && bt[i] < min_bt) {
                min_bt = bt[i];
                min_idx = i;
            }
        }

        if(min_idx == -1) {
            current_time++;
            continue;
        }

        recordExecution(min_idx, &current_time, &completed, is_completed);
    }
    printResult();
}

void PRIORITY() {
    resetGantt();

    int is_completed[MAX] = {0};
    int current_time = 0;
    int completed = 0;

    while(completed != processes) {
        int min_pr = BIG;
        int min_idx = -1;
        
        for(int i = 0; i < processes; i++) {
            if(!is_completed[i] && at[i] <= current_time && pr[i] < min_pr) {
                min_pr = pr[i];
                min_idx = i;
            }
        }

        if(min_idx == -1) {
            current_time++;
            continue;
        }

        recordExecution(min_idx, &current_time, &completed, is_completed);
    }
    printResult();
}

void RR() {
    resetGantt();

    int tq;
    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int rem_bt[MAX];
    int is_in_queue[MAX] = {0};
    for(int i = 0; i < processes; i++) {
        rem_bt[i] = bt[i];
    }

    startd = 0; endd = -1; sized = 0;
    int current_time = 0;
    int completed = 0;

    int min_at = BIG;
    for(int i = 0; i < processes; i++) {
        if(at[i] < min_at) {
            min_at = at[i];
        }
    }
    current_time = min_at;

    for(int i = 0; i < processes; i++) {
        if(at[i] == current_time) {
            addDeque(i);
            is_in_queue[i] = 1;
        }
    }

    while(completed != processes) {
        if(sized == 0) {
            current_time++;
            for(int i = 0; i < processes; i++) {
                if(at[i] == current_time && !is_in_queue[i] && rem_bt[i] > 0) {
                    addDeque(i);
                    is_in_queue[i] = 1;
                }
            }
            continue;
        }

        int curr_proc = removeDeque();
        int time_spent = (rem_bt[curr_proc] > tq) ? tq : rem_bt[curr_proc];

        gPid[gCount] = curr_proc + 1;
        gStart[gCount] = current_time;
        current_time += time_spent;
        gEnd[gCount] = current_time;
        gCount++;

        rem_bt[curr_proc] -= time_spent;

        for(int i = 0; i < processes; i++) {
            if(at[i] > (current_time - time_spent) && at[i] <= current_time && !is_in_queue[i] && rem_bt[i] > 0) {
                addDeque(i);
                is_in_queue[i] = 1;
            }
        }

        if(rem_bt[curr_proc] > 0) {
            addDeque(curr_proc);
        } else {
            ct[curr_proc] = current_time;
            tt[curr_proc] = ct[curr_proc] - at[curr_proc];
            wt[curr_proc] = tt[curr_proc] - bt[curr_proc];
            completed++;
        }
    }
    printResult();
}
