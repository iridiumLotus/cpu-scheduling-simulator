#include <stdio.h>
#include <string.h>
#include <limits.h>

#define SEG_W 8  // width of each segment in Gantt chart

typedef struct {
    int pid;
    int priority;
    int arrival_time;
    int burst_time;
    int start_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
} Process;

typedef struct {
    int pid;
    int start;
    int end;
} Segment;

Segment rr_segments[1000];
int rr_seg_count = 0;

typedef struct {
    char alg[32];
    double avg_wt;
    double avg_tat;
} Summary;

Summary summary_list[16];
int summary_count = 0;

int get_number_of_processes() {
    int number_of_processes;
    while (1) {
        printf("Enter the number of processes: ");
        if (scanf("%d", &number_of_processes) != 1 || number_of_processes <= 0) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        printf("Number of processes: %d\n", number_of_processes);
        break;
    }
    return number_of_processes;
}

void get_process_details(Process p[], int number_of_processes) {
    printf("Enter process details:\n");
    for (int i = 0; i < number_of_processes; i++) {
        p[i].pid = i + 1;
        while (1) {
            printf("PROCESS %d ARRIVAL TIME: ", p[i].pid);
            if (scanf("%d", &p[i].arrival_time) != 1 || p[i].arrival_time < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Please enter a non-negative integer.\n");
                continue;
            }
            break;
        }
        while (1) {
            printf("PROCESS %d BURST TIME: ", p[i].pid);
            if (scanf("%d", &p[i].burst_time) != 1 || p[i].burst_time <= 0) {
                while (getchar() != '\n');
                printf("Invalid input. Please enter a positive integer.\n");
                continue;
            }
            break;
        }
        while (1) {
            printf("PROCESS %d PRIORITY: ", p[i].pid);
            if (scanf("%d", &p[i].priority) != 1 || p[i].priority < 0) {
                while (getchar() != '\n');
                printf("Invalid input. Please enter a non-negative integer.\n");
                continue;
            }
            break;
        }
    }
}

void sort_by_arrival(Process p[], int number_of_processes) {
    for (int i = 0; i < number_of_processes - 1; i++) {
        for (int j = 0; j < number_of_processes - i - 1; j++) {
            if (p[j].arrival_time > p[j + 1].arrival_time) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void fcfs_scheduling(Process p[], int number_of_processes) {
    sort_by_arrival(p, number_of_processes);

    int current_time = 0;
    for (int i = 0; i < number_of_processes; i++) {
        if (current_time < p[i].arrival_time) {
            current_time = p[i].arrival_time;
        }
        p[i].start_time = current_time;
        current_time += p[i].burst_time;
        p[i].completion_time = current_time;
        p[i].turnaround_time = p[i].completion_time - p[i].arrival_time;
        p[i].waiting_time = p[i].start_time - p[i].arrival_time;
    }
}

void print_fcfs_table(Process p[], int number_of_processes) {
    printf("\nFCFS Scheduling Table:\n");
    printf("%-5s%-8s%-8s%-8s%-8s%-8s\n", "PID", "AT", "BT", "CT", "TAT", "WT");

    for (int i = 0; i < number_of_processes; i++) {
        printf("%-5d%-8d%-8d%-8d%-8d%-8d\n",
               p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].completion_time,
               p[i].turnaround_time,
               p[i].waiting_time);
    }
}

void print_fcfs_averages(Process p[], int number_of_processes) {
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < number_of_processes; i++) {
        total_waiting_time += p[i].waiting_time;
        total_turnaround_time += p[i].turnaround_time;
    }

    double average_waiting_time = total_waiting_time / number_of_processes;
    double average_turnaround_time = total_turnaround_time / number_of_processes;

    printf("\nAverage Waiting Time    = %.2f\n", average_waiting_time);
    printf("Average Turnaround Time = %.2f\n", average_turnaround_time);
}

void sjf_scheduling(Process p[], int number_of_processes) {
    int completed = 0;
    int current_time = 0;
    int is_completed[number_of_processes];

    for (int i = 0; i < number_of_processes; i++) {
        is_completed[i] = 0;
    }

    while (completed < number_of_processes) {
        int idx = -1;
        int shortest_burst = INT_MAX;

        for (int i = 0; i < number_of_processes; i++) {
            if (p[i].arrival_time <= current_time && !is_completed[i]) {
                if (p[i].burst_time < shortest_burst) {
                    shortest_burst = p[i].burst_time;
                    idx = i;
                } else if (p[i].burst_time == shortest_burst) {
                    if (p[i].arrival_time < p[idx].arrival_time) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            current_time++;
            continue;
        }

        p[idx].start_time = current_time;
        p[idx].waiting_time = p[idx].start_time - p[idx].arrival_time;
        if (p[idx].waiting_time < 0) p[idx].waiting_time = 0;

        current_time += p[idx].burst_time;
        p[idx].completion_time = current_time;
        p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;

        is_completed[idx] = 1;
        completed++;
    }
}

void print_sjf_table(Process p[], int number_of_processes) {
    printf("\nSJF (Non-Preemptive) Scheduling Table:\n");
    printf("%-5s%-8s%-8s%-8s%-8s%-8s\n", "PID", "AT", "BT", "CT", "TAT", "WT");

    for (int i = 0; i < number_of_processes; i++) {
        printf("%-5d%-8d%-8d%-8d%-8d%-8d\n",
               p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].completion_time,
               p[i].turnaround_time,
               p[i].waiting_time
            );
    }
}

void print_sjf_averages(Process p[], int number_of_processes) {
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < number_of_processes; i++) {
        total_waiting_time += p[i].waiting_time;
        total_turnaround_time += p[i].turnaround_time;
    }

    double average_waiting_time = total_waiting_time / number_of_processes;
    double average_turnaround_time = total_turnaround_time / number_of_processes;

    printf("\nAverage Waiting Time    = %.2f\n", average_waiting_time);
    printf("Average Turnaround Time = %.2f\n", average_turnaround_time);
}

void rr_scheduling(Process p[], int number_of_processes, int time_quantum) {
    int remaining_time[number_of_processes];
    int completed = 0;
    int current_time = 0;

    rr_seg_count = 0;
    
    if (time_quantum <= 0) {
    	printf("Invalid time quantum (%d). Aborting RR scheduling.\n", time_quantum);
    	return;
	}

    for (int i = 0; i < number_of_processes; i++) {
        remaining_time[i] = p[i].burst_time;
        p[i].completion_time = 0;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
    }

    while (completed < number_of_processes) {
        int progress = 0;
        for (int i = 0; i < number_of_processes; i++) {
            if (remaining_time[i] > 0 && p[i].arrival_time <= current_time) {
                progress = 1;

                int slice = (remaining_time[i] > time_quantum) ? time_quantum : remaining_time[i];

                // record one RR segment
                rr_segments[rr_seg_count].pid   = p[i].pid;
                rr_segments[rr_seg_count].start = current_time;
                rr_segments[rr_seg_count].end   = current_time + slice;
                rr_seg_count++;

                current_time += slice;
                remaining_time[i] -= slice;

                if (remaining_time[i] == 0) {
                    p[i].completion_time = current_time;
                    completed++;
                }
            }
        }
        if (!progress) {
            current_time++;
        }
    }

    // compute TAT and WT
    for (int i = 0; i < number_of_processes; i++) {
        p[i].turnaround_time = p[i].completion_time - p[i].arrival_time;
        p[i].waiting_time = p[i].turnaround_time - p[i].burst_time;
        if (p[i].waiting_time < 0) p[i].waiting_time = 0;
    }
}

void print_rr_table(Process p[], int number_of_processes) {
    printf("\nRound Robin Scheduling Table:\n");
    printf("%-5s%-8s%-8s%-8s%-8s%-8s\n", "PID", "AT", "BT", "CT", "TAT", "WT");

    for (int i = 0; i < number_of_processes; i++) {
        printf("%-5d%-8d%-8d%-8d%-8d%-8d\n",
               p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].completion_time,
               p[i].turnaround_time,
               p[i].waiting_time);
    }
}

void print_rr_averages(Process p[], int number_of_processes) {
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < number_of_processes; i++) {
        total_waiting_time += p[i].waiting_time;
        total_turnaround_time += p[i].turnaround_time;
    }

    double average_waiting_time = total_waiting_time / number_of_processes;
    double average_turnaround_time = total_turnaround_time / number_of_processes;

    printf("\nAverage Waiting Time    = %.2f\n", average_waiting_time);
    printf("Average Turnaround Time = %.2f\n", average_turnaround_time);
}

void print_rr_gantt(int time_quantum) {
    if (rr_seg_count == 0) { printf("\n(no RR segments)\n"); return; }

    printf("\nGantt Chart (Round Robin, Q=%d):\n ", time_quantum);
    for (int s = 0; s < rr_seg_count; s++) printf("%.*s", SEG_W, "--------");
    printf("\n|");
    for (int s = 0; s < rr_seg_count; s++) {
        printf(" P%-*d|", SEG_W - 3, rr_segments[s].pid);
    }
    printf("\n ");
    for (int s = 0; s < rr_seg_count; s++) printf("%.*s", SEG_W, "--------");
    printf("\n");

    printf("%d", rr_segments[0].start);
    for (int s = 0; s < rr_seg_count; s++) {
        printf("%*d", SEG_W, rr_segments[s].end);
    }
    printf("\n");
}

void priority_scheduling(Process p[], int number_of_processes) {
    int completed = 0;
    int current_time = 0;
    int is_completed[number_of_processes];

    for (int i = 0; i < number_of_processes; i++) {
        is_completed[i] = 0;
    }

    while (completed < number_of_processes) {
        int idx = -1;
        int best_priority = INT_MAX;

        for (int i = 0; i < number_of_processes; i++) {
            if (p[i].arrival_time <= current_time && !is_completed[i]) {
                if (p[i].priority < best_priority) {
                    best_priority = p[i].priority;
                    idx = i;
                } else if (p[i].priority == best_priority) {
                    if (p[i].arrival_time < p[idx].arrival_time) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            current_time++;
            continue;
        }

        p[idx].start_time = current_time;
        p[idx].waiting_time = p[idx].start_time - p[idx].arrival_time;
        if (p[idx].waiting_time < 0) p[idx].waiting_time = 0;

        current_time += p[idx].burst_time;
        p[idx].completion_time = current_time;
        p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;

        is_completed[idx] = 1;
        completed++;
    }
}

void print_priority_table(Process p[], int number_of_processes) {
    printf("\nPriority Scheduling Table:\n");
    printf("%-5s%-8s%-8s%-8s%-8s%-8s\n", "PID", "AT", "BT", "CT", "TAT", "WT");

    for (int i = 0; i < number_of_processes; i++) {
        printf("%-5d%-8d%-8d%-8d%-8d%-8d\n",
               p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].completion_time,
               p[i].turnaround_time,
               p[i].waiting_time
            );
    }
}

void print_priority_averages(Process p[], int number_of_processes) {
    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < number_of_processes; i++) {
        total_waiting_time += p[i].waiting_time;
        total_turnaround_time += p[i].turnaround_time;
    }

    double average_waiting_time = total_waiting_time / number_of_processes;
    double average_turnaround_time = total_turnaround_time / number_of_processes;

    printf("\nAverage Waiting Time    = %.2f\n", average_waiting_time);
    printf("Average Turnaround Time = %.2f\n", average_turnaround_time);
}

void print_gantt_nonpreemptive(Process p[], int n, const char *title) {
    // sort by start_time into order[]
    int order[n];
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n-1; i++) {
        int mi = i;
        for (int j = i+1; j < n; j++)
            if (p[order[j]].start_time < p[order[mi]].start_time) mi = j;
        int tmp = order[i]; order[i] = order[mi]; order[mi] = tmp;
    }

    printf("\nGantt Chart (%s):\n ", title);
    for (int i = 0; i < n; i++) printf("%.*s", SEG_W, "--------");
    printf("\n|");
    for (int i = 0; i < n; i++) {
        int idx = order[i];
        // center pid label in segment
        printf(" P%-*d|", SEG_W - 3, p[idx].pid);
    }
    printf("\n ");
    for (int i = 0; i < n; i++) printf("%.*s", SEG_W, "--------");
    printf("\n");

    if (n > 0) {
        int first = order[0];
        printf("%d", p[first].start_time);
        for (int i = 0; i < n; i++) {
            int idx = order[i];
            printf("%*d", SEG_W, p[idx].completion_time);
        }
        printf("\n");
    }
}

void print_additional_metrics(Process p[], int n) {
    int first_arrival = INT_MAX;
    int last_completion = 0;
    int total_burst = 0;

    for (int i = 0; i < n; i++) {
        if (p[i].arrival_time < first_arrival) first_arrival = p[i].arrival_time;
        if (p[i].completion_time > last_completion) last_completion = p[i].completion_time;
        total_burst += p[i].burst_time;
    }

    int makespan = last_completion - first_arrival;
    double throughput = (makespan > 0) ? ((double)n / makespan) : n;
    double cpu_util = (makespan > 0) ? ((double)total_burst / makespan) * 100.0 : 100.0;

    printf("\nThroughput            = %.2f processes/unit-time\n", throughput);
    printf("CPU Utilization       = %.2f%%\n", cpu_util);
}

void record_summary_in_memory(const char *algorithm, Process p[], int n) {
    double total_wt = 0.0, total_tat = 0.0;
    for (int i = 0; i < n; i++) {
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
    }
    double avg_wt = total_wt / n;
    double avg_tat = total_tat / n;

    if (summary_count < (int)(sizeof(summary_list)/sizeof(summary_list[0]))) {
        strncpy(summary_list[summary_count].alg, algorithm, sizeof(summary_list[0].alg)-1);
        summary_list[summary_count].alg[sizeof(summary_list[0].alg)-1] = '\0';
        summary_list[summary_count].avg_wt = avg_wt;
        summary_list[summary_count].avg_tat = avg_tat;
        summary_count++;
    } else {
        printf("Warning: summary_list is full; can't record more summaries.\n");
    }
}

void flush_summaries_to_results(const char *filename) {
    if (summary_count == 0) return; // nothing to write

    FILE *f = fopen(filename, "a");
    if (!f) {
        printf("Warning: could not open %s to append summaries.\n", filename);
        return;
    }

    fprintf(f, "\n");

    fprintf(f, "# Summary\n");
    fprintf(f, "Algorithm,Avg_Waiting_Time,Avg_Turnaround_Time\n");

    for (int i = 0; i < summary_count; i++) {
        fprintf(f, "%s,%.2f,%.2f\n",
                summary_list[i].alg,
                summary_list[i].avg_wt,
                summary_list[i].avg_tat);
    }
    fclose(f);
}

void create_results_csv(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return;
    fprintf(f, "# Processes\n");
    fprintf(f, "Algorithm,PID,Arrival,Burst,Priority,Completion,Waiting,Turnaround\n");
    fprintf(f, "\n"); // leave space before summary that we'll append later
    fclose(f);
}

void append_process_row_to_results(const char *filename, const char *algorithm, Process p[], int n) {
    FILE *f = fopen(filename, "a");
    if (!f) return;

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%d,%d,%d,%d,%d,%d,%d\n",
            algorithm,
            p[i].pid,
            p[i].arrival_time,
            p[i].burst_time,
            p[i].priority,
            p[i].completion_time,
            p[i].waiting_time,
            p[i].turnaround_time
        );
    }
    fclose(f);
}

void copy_processes(Process dest[], Process src[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];

        // reset computed fields
        dest[i].completion_time = 0;
        dest[i].waiting_time = 0;
        dest[i].turnaround_time = 0;
    }
}

int load_from_file(const char *filename, Process p[], int *n) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Could not open file: %s\n", filename);
        return 0;
    }

    fscanf(f, "%d", n);

    for (int i = 0; i < *n; i++) {
        p[i].pid = i + 1;
        fscanf(f, "%d %d %d",
               &p[i].arrival_time,
               &p[i].burst_time,
               &p[i].priority);
    }

    fclose(f);
    return 1;
}

void menu(Process original[], int n) {
    int choice;
    Process temp[n];
	

    while (1) {
        printf("\n===== CPU Scheduling Menu =====\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. Priority\n");
        printf("4. Round Robin\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        if (choice == 1) {
            copy_processes(temp, original, n);
            fcfs_scheduling(temp, n);
            print_fcfs_table(temp, n);
            print_fcfs_averages(temp, n);
            print_additional_metrics(temp, n);
            print_gantt_nonpreemptive(temp, n, "FCFS");
            append_process_row_to_results("results.csv", "FCFS", temp, n);
			record_summary_in_memory("FCFS", temp, n);
        }
        else if (choice == 2) {
            copy_processes(temp, original, n);
            sjf_scheduling(temp, n);
            print_sjf_table(temp, n);
            print_sjf_averages(temp, n);
            print_additional_metrics(temp, n);
            print_gantt_nonpreemptive(temp, n, "SJF");
            append_process_row_to_results("results.csv", "SJF", temp, n);
			record_summary_in_memory("SJF", temp, n);
        }
        else if (choice == 3) {
            copy_processes(temp, original, n);
            priority_scheduling(temp, n);
            print_priority_table(temp, n);
            print_priority_averages(temp, n);
            print_additional_metrics(temp, n);
            print_gantt_nonpreemptive(temp, n, "Priority");
            append_process_row_to_results("results.csv", "Priority", temp, n);
			record_summary_in_memory("Priority", temp, n);
        }
        else if (choice == 4) {
        	int quantum = 0;
			while (1) {
    			printf("Enter time quantum: ");
    			if (scanf("%d", &quantum) != 1) {
        			while (getchar() != '\n');
        			printf("Invalid input. Please enter a positive integer.\n");
        			continue;
    			}
    			if (quantum <= 0) {
        			printf("Time quantum must be > 0. Try again.\n");
        			continue;
    			}	
    			break;
			}
            copy_processes(temp, original, n);
            rr_scheduling(temp, n, quantum);
            print_rr_table(temp, n);
            print_rr_averages(temp, n);
            print_additional_metrics(temp, n);
            print_rr_gantt(quantum);
            append_process_row_to_results("results.csv", "RR", temp, n);
			record_summary_in_memory("RR", temp, n);
        }
        else {
            printf("Invalid choice.\n");
        }
    }
}

int main() {
    int n;
    Process original[100];

    int mode;
    printf("1. Enter processes manually\n");
    printf("2. Load from input.txt\n");
    printf("Choice: ");
    scanf("%d", &mode);

    if (mode == 1) {
        n = get_number_of_processes();
        get_process_details(original, n);
    }
    else if (mode == 2) {
        if (!load_from_file("input.txt", original, &n)) {
            return 0; // failed to load file
        }
        printf("Loaded %d processes from file.\n", n);
    }
    else {
        printf("Invalid mode.\n");
        return 0;
    }
    
    create_results_csv("results.csv");

    menu(original, n);
    
    flush_summaries_to_results("results.csv");

    return 0;
}
