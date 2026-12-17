/*
 * P02 : Round-Robin Answer-Script Evaluation   (Topic: Queue applications)
 * A department has ONE evaluator. Scripts arrive at different times and each
 * needs a certain number of minutes of evaluation. The evaluator works on a
 * script for at most one time-quantum, then moves it to the back of a
 * CIRCULAR QUEUE if it is not finished.
 */
#include <stdio.h>
#include <string.h>

#define MAXN 100

typedef struct {
    int data[MAXN];
    int front, rear, count;
} CQueue;

static void qinit(CQueue *q)          { q->front = 0; q->rear = -1; q->count = 0; }
static int  qempty(const CQueue *q)   { return q->count == 0; }
static int  qfull(const CQueue *q)    { return q->count == MAXN; }
static void enqueue(CQueue *q, int x) {
    if (qfull(q)) return;
    q->rear = (q->rear + 1) % MAXN;
    q->data[q->rear] = x;
    q->count++;
}
static int dequeue(CQueue *q) {
    int x = q->data[q->front];
    q->front = (q->front + 1) % MAXN;
    q->count--;
    return x;
}

typedef struct {
    char id[16];
    int arrival, burst, remaining, completion;
} Script;

int main(void) {
    int n, quantum;
    Script s[MAXN];

    if (scanf("%d %d", &n, &quantum) != 2 || n < 1 || n > MAXN || quantum < 1) {
        printf("ERROR: need 1<=n<=%d and quantum>=1\n", MAXN);
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (scanf("%15s %d %d", s[i].id, &s[i].arrival, &s[i].burst) != 3 ||
            s[i].arrival < 0 || s[i].burst < 1) {
            printf("ERROR: bad data for script %d\n", i + 1);
            return 1;
        }
        s[i].remaining = s[i].burst;
        s[i].completion = 0;
    }

    /* stable insertion sort by arrival time */
    for (int i = 1; i < n; i++) {
        Script key = s[i];
        int j = i - 1;
        while (j >= 0 && s[j].arrival > key.arrival) { s[j + 1] = s[j]; j--; }
        s[j + 1] = key;
    }

    CQueue q;
    qinit(&q);
    int time = 0, next = 0, done = 0;

    printf("Timeline (quantum = %d)\n", quantum);
    while (done < n) {
        while (next < n && s[next].arrival <= time) enqueue(&q, next++);

        if (qempty(&q)) {                       /* evaluator idle */
            printf("  t=%3d..%3d  idle\n", time, s[next].arrival);
            time = s[next].arrival;
            continue;
        }

        int i = dequeue(&q);
        int run = s[i].remaining < quantum ? s[i].remaining : quantum;
        printf("  t=%3d..%3d  %s\n", time, time + run, s[i].id);
        time += run;
        s[i].remaining -= run;

        /* scripts that arrived during this slice join BEFORE the preempted one */
        while (next < n && s[next].arrival <= time) enqueue(&q, next++);

        if (s[i].remaining > 0) enqueue(&q, i);
        else { s[i].completion = time; done++; }
    }

    double sumT = 0, sumW = 0;
    printf("\n%-8s %7s %6s %11s %11s %8s\n",
           "Script", "Arrive", "Burst", "Completion", "Turnaround", "Waiting");
    for (int i = 0; i < n; i++) {
        int tat = s[i].completion - s[i].arrival;
        int wt  = tat - s[i].burst;
        sumT += tat; sumW += wt;
        printf("%-8s %7d %6d %11d %11d %8d\n", s[i].id, s[i].arrival,
               s[i].burst, s[i].completion, tat, wt);
    }
    printf("\nAverage turnaround time = %.2f\n", sumT / n);
    printf("Average waiting time    = %.2f\n", sumW / n);
    return 0;
}
