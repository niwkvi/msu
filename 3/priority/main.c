#include <stdio.h>
#include <stdlib.h>

#pragma warning(disable : 4996)

typedef struct {
    int id;
    int burst_time;
    int waiting_time;
    int turn_around_time;
    int remaining_time;
    char *status;
    int priority;
} Process;

void find_waiting_time(Process *data, int num) {
    data[0].waiting_time = 0;

    for (int i = 1; i < num; i++) data[i].waiting_time = data[i - 1].waiting_time + data[i - 1].burst_time;
}

void find_turn_around_time(Process *data, int num) {
    for (int i = 0; i < num; i++) data[i].turn_around_time = data[i].waiting_time + data[i].burst_time;
}

void priority(FILE *fout, Process *data, int num) {
    find_waiting_time(data, num);
    find_turn_around_time(data, num);

    int time = 0;

    for (int i = 0; i < num; i++) {
        data[i].remaining_time = data[i].burst_time;
        time += data[i].burst_time;
    }

    for (int i = 0; i < num; i++) {
        data[i].status = (char *)malloc((time + 1) * sizeof(char));
        data[i].status[time] = '\0';
    }

    int k = 0;

    for (int i = 0; i < time; i++) {
        k = 0;

        for (int j = 1; j < num; j++)
            if (data[k].remaining_time == 0) k = j;

        for (int j = 0; j < num; j++) {
            if (j == k) {
                data[j].status[i] = 'E';
                data[j].remaining_time--;
            } else if (data[j].remaining_time != 0)
                data[j].status[i] = '.';
            else
                data[j].status[i] = ' ';
        }
    }

    for (int i = 0; i < num; i++) fprintf(fout, "%s : Process %d\n", data[i].status, data[i].id);

    for (int i = 0; i < num; i++) free(data[i].status);

    int total_waiting_time = 0, total_turn_around_time = 0;

    fprintf(fout, "\nDetailed information:\n\n");

    for (int i = 0; i < num; i++) {
        total_waiting_time = total_waiting_time + data[i].waiting_time;
        total_turn_around_time = total_turn_around_time + data[i].turn_around_time;

        fprintf(fout, "Process %d:\n", data[i].id);
        fprintf(fout, "- Burst time: %d\n", data[i].burst_time);
        fprintf(fout, "- Waiting time: %d\n", data[i].waiting_time);
        fprintf(fout, "- Turn around time: %d\n", data[i].turn_around_time);
        fprintf(fout, "- Priority: %d\n\n", data[i].priority);
    }

    fprintf(fout, "Average waiting time: %.2f\n", (double)total_waiting_time / num);
    fprintf(fout, "Average turn around time: %.2f\n", (double)total_turn_around_time / num);
}

void sort(Process *data, int num) {
    Process temp;

    for (int i = 0; i < num - 1; i++)
        for (int j = 0; j < num - i - 1; j++)
            if (data[j].priority > data[j + 1].priority) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
}

int main(int argc, char *argv[]) {
    if (argc != 3) return -1;

    FILE *fin;
    fin = fopen(argv[1], "r");
    FILE *fout;
    fout = fopen(argv[2], "w");

    if ((fin == NULL) || (fout == NULL)) return -1;

    int num = 0;
    if (fscanf(fin, "%d", &num) != 1 || num <= 0) return -1;

    Process *data;
    data = (Process *)malloc(num * sizeof(Process));

    for (int i = 0; i < num; i++) {
        if (fscanf(fin, "%d %d %d", &data[i].id, &data[i].burst_time, &data[i].priority) != 3) return -1;
        if (data[i].burst_time < 0) return -1;
    }

    sort(data, num);
    priority(fout, data, num);

    free(data);
    data = NULL;

    fclose(fin);
    fclose(fout);

    return 0;
}
