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
    double coef;
} Process;

// Гарантированное планирование: выполняется процесс с наименьшим отношением использованного времени
// к положенному. Положенное время time / num у всех одинаково, так как все приходят в момент 0
void find_coef(Process *data, int num, int time) {
    for (int i = 0; i < num; i++) {
        int used = data[i].burst_time - data[i].remaining_time;
        data[i].coef = time == 0 ? 0 : (double)used * num / time;
    }
}

// Выбираем только среди незавершенных процессов
int find_min_coef(Process *data, int num) {
    int min = -1;

    for (int i = 0; i < num; i++) {
        if (data[i].remaining_time > 0 && (min == -1 || data[i].coef < data[min].coef)) min = i;
    }

    return min;
}

void find_waiting_time(Process *data, int num) {
    int time = 0;

    for (int i = 0; i < num; i++) {
        data[i].remaining_time = data[i].burst_time;
        data[i].waiting_time = 0;
        time += data[i].burst_time;
    }

    for (int i = 0; i < num; i++) {
        data[i].status = (char *)malloc((time + 1) * sizeof(char));
        data[i].status[time] = '\0';
    }

    int k = 0;

    for (int i = 0; i < time; i++) {
        find_coef(data, num, i);
        k = find_min_coef(data, num);

        for (int j = 0; j < num; j++) {
            if (j == k) {
                data[j].status[i] = 'E';
                data[j].remaining_time--;
            } else if (data[j].remaining_time != 0) {
                data[j].status[i] = '.';
                data[j].waiting_time++;
            } else
                data[j].status[i] = ' ';
        }
    }
}

void find_turn_around_time(Process *data, int num) {
    for (int i = 0; i < num; i++) data[i].turn_around_time = data[i].waiting_time + data[i].burst_time;
}

void guaranteed(FILE *fout, Process *data, int num) {
    find_waiting_time(data, num);
    find_turn_around_time(data, num);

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
        fprintf(fout, "- Turn around time: %d\n\n", data[i].turn_around_time);
    }

    fprintf(fout, "Average waiting time: %.2f\n", (double)total_waiting_time / num);
    fprintf(fout, "Average turn around time: %.2f\n", (double)total_turn_around_time / num);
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
        if (fscanf(fin, "%d %d", &data[i].id, &data[i].burst_time) != 2) return -1;
        if (data[i].burst_time < 0) return -1;
    }

    guaranteed(fout, data, num);

    free(data);
    data = NULL;

    fclose(fin);
    fclose(fout);

    return 0;
}
