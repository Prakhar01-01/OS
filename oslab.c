**Program 1: CPU Scheduling - FCFS, SJF, Round Robin**

1)FCFS


#include <stdio.h>

int main()
{
    int n, i;
    int pid[20], at[20], bt[20];
    int ct[20], tat[20], wt[20];
    float avg_tat = 0, avg_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\nEnter Arrival Time and Burst Time:\n");

    for(i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("\nProcess P%d\n", pid[i]);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);

        printf("Burst Time: ");
        scanf("%d", &bt[i]);
    }

    ct[0] = at[0] + bt[0];

    for(i = 1; i < n; i++)
    {
        if(at[i] > ct[i-1])
        {
            ct[i] = at[i] + bt[i];
        }
        else
        {
            ct[i] = ct[i-1] + bt[i];
        }
    }

    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avg_tat = avg_tat + tat[i];
        avg_wt = avg_wt + wt[i];
    }

    printf("\n\nFCFS Scheduling\n");

    printf("\n-------------------------------------------------------");
    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT");
    printf("\n-------------------------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("-------------------------------------------------------\n");

    avg_tat = avg_tat / n;
    avg_wt = avg_wt / n;

    printf("\nAverage Turnaround Time = %.2f", avg_tat);
    printf("\nAverage Waiting Time = %.2f\n", avg_wt);

    return 0;
}




--------------------------------------------------------


2)SJF (non-preemptive)


#include <stdio.h>

int main()
{
    int n;
    int pid[20], at[20], bt[20];
    int ct[20], tat[20], wt[20];
    int completed[20] = {0};

    int time = 0;
    int completedCount = 0;
    int i, j;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("\nEnter Arrival Time for P%d: ", pid[i]);
        scanf("%d", &at[i]);

        printf("Enter Burst Time for P%d: ", pid[i]);
        scanf("%d", &bt[i]);
    }

    while(completedCount < n)
    {
        int shortest = -1;

        /* Find process with shortest burst time */
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && completed[i] == 0)
            {
                if(shortest == -1 || bt[i] < bt[shortest])
                {
                    shortest = i;
                }
            }
        }

        /* If no process has arrived */
        if(shortest == -1)
        {
            time++;
        }
        else
        {
            /* Execute selected process completely */
            time = time + bt[shortest];

            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];

            completed[shortest] = 1;
            completedCount++;
        }
    }

    printf("\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i],
               ct[i], tat[i], wt[i]);
    }

    return 0;
}

-------------------------------------------------------------------------------


Round Robin :



#include <stdio.h>

int main()
{
    int n, tq;
    int pid[20], at[20], bt[20];
    int remaining[20], ct[20], tat[20], wt[20];
    int queue[1000];
    int front = 0, rear = 0;
    int visited[20] = {0};
    int time = 0;
    int completed = 0;
    int i, p;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("\nEnter Arrival Time for P%d: ", pid[i]);
        scanf("%d", &at[i]);

        printf("Enter Burst Time for P%d: ", pid[i]);
        scanf("%d", &bt[i]);

        remaining[i] = bt[i];
    }

    printf("\nEnter Time Quantum: ");
    scanf("%d", &tq);

    while(completed < n)
    {
        /* Add newly arrived processes */
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && visited[i] == 0)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        /* If queue is empty, move time forward */
        if(front == rear)
        {
            time++;
            continue;
        }

        /* Get process from front of queue */
        p = queue[front++];

        /* Execute process */
        if(remaining[p] > tq)
        {
            time = time + tq;
            remaining[p] = remaining[p] - tq;
        }
        else
        {
            time = time + remaining[p];
            remaining[p] = 0;
            ct[p] = time;
            completed++;
        }

        /* Add newly arrived processes */
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && visited[i] == 0)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        /* Reinsert unfinished process */
        if(remaining[p] > 0)
        {
            queue[rear++] = p;
        }
    }

    /* Calculate TAT and WT */
    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i],
               ct[i], tat[i], wt[i]);
    }

    return 0;
}


----------------------------------------------------------------------------------------

Program 2.1: Non-preemptive priority


#include <stdio.h>

int main()
{
    int n, i, j;
    int pid[20], at[20], bt[20], pr[20];
    int ct[20], tat[20], wt[20];
    int time = 0, completed = 0, min, pos;
    float avg_tat = 0, avg_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        pid[i] = i + 1;
        ct[i] = 0;

        printf("Enter AT, BT and Priority for P%d: ", pid[i]);
        scanf("%d%d%d", &at[i], &bt[i], &pr[i]);
    }

    while(completed < n)
    {
        min = 9999;
        pos = -1;

        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && ct[i] == 0)
            {
                if(pr[i] < min)
                {
                    min = pr[i];
                    pos = i;
                }
            }
        }

        if(pos == -1)
        {
            time++;
        }
        else
        {
            time = time + bt[pos];

            ct[pos] = time;
            tat[pos] = ct[pos] - at[pos];
            wt[pos] = tat[pos] - bt[pos];

            completed++;
        }
    }

    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], pr[i],
               ct[i], tat[i], wt[i]);

        avg_tat = avg_tat + tat[i];
        avg_wt = avg_wt + wt[i];
    }

    avg_tat = avg_tat / n;
    avg_wt = avg_wt / n;

    printf("\nAverage Turnaround Time = %.2f", avg_tat);
    printf("\nAverage Waiting Time = %.2f\n", avg_wt);

    return 0;
}

-------------------------------------------------------------------------

Program 2.2: Preemptive priority




#include <stdio.h>

int main()
{
    int n, i;
    int pid[20], at[20], bt[20], rem[20], pr[20];
    int ct[20], tat[20], wt[20];
    int time = 0, completed = 0;
    int pos, min;
    float avg_tat = 0, avg_wt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("Enter AT, BT and Priority for P%d: ", pid[i]);
        scanf("%d%d%d", &at[i], &bt[i], &pr[i]);

        rem[i] = bt[i];
        ct[i] = 0;
    }

    while(completed < n)
    {
        min = 9999;
        pos = -1;

        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rem[i] > 0)
            {
                if(pr[i] < min)
                {
                    min = pr[i];
                    pos = i;
                }
            }
        }

        if(pos == -1)
        {
            time++;
        }
        else
        {
            rem[pos]--;
            time++;

            if(rem[pos] == 0)
            {
                ct[pos] = time;
                completed++;
            }
        }
    }

    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avg_tat = avg_tat + tat[i];
        avg_wt = avg_wt + wt[i];
    }

    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], pr[i],
               ct[i], tat[i], wt[i]);
    }

    avg_tat = avg_tat / n;
    avg_wt = avg_wt / n;

    printf("\nAverage Turnaround Time = %.2f", avg_tat);
    printf("\nAverage Waiting Time = %.2f\n", avg_wt);

    return 0;
}

------------------------------------------------------------------------------

Program 3: Multithreading with pthreads
  

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 10000000
#define NUM_THREADS 4

int array[SIZE];
long long total_sum = 0;
pthread_mutex_t lock;

/* Structure to store thread information */
typedef struct
{
    int start;
    int end;
} ThreadData;

/* Function executed by each thread */
void *calculate_sum(void *arg)
{
    ThreadData *data = (ThreadData *)arg;
    long long local_sum = 0;

    for (int i = data->start; i < data->end; i++)
    {
        local_sum += array[i];
    }

    /* Critical Section */
    pthread_mutex_lock(&lock);
    total_sum += local_sum;
    pthread_mutex_unlock(&lock);

    pthread_exit(NULL);
}

/* Single-threaded calculation */
long long single_thread_sum()
{
    long long sum = 0;

    for (int i = 0; i < SIZE; i++)
    {
        sum += array[i];
    }

    return sum;
}

/* Calculate time difference */
double time_difference(struct timespec start,
                       struct timespec end)
{
    return (end.tv_sec - start.tv_sec) +
           (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main()
{
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    struct timespec start, end;
    double single_time, multi_time;

    /* Initialize array */
    for (int i = 0; i < SIZE; i++)
    {
        array[i] = 1;
    }

    /* Single-threaded execution */
    clock_gettime(CLOCK_MONOTONIC, &start);

    long long single_sum = single_thread_sum();

    clock_gettime(CLOCK_MONOTONIC, &end);

    single_time = time_difference(start, end);

    /* Multithreaded execution */
    total_sum = 0;

    pthread_mutex_init(&lock, NULL);

    clock_gettime(CLOCK_MONOTONIC, &start);

    int portion = SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_data[i].start = i * portion;

        if (i == NUM_THREADS - 1)
            thread_data[i].end = SIZE;
        else
            thread_data[i].end = (i + 1) * portion;

        pthread_create(&threads[i],
                       NULL,
                       calculate_sum,
                       &thread_data[i]);
    }

    /* Wait for all threads */
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    multi_time = time_difference(start, end);

    pthread_mutex_destroy(&lock);

    /* Display Results */
    printf("\n========== RESULTS ==========\n");

    printf("Single-threaded Sum : %lld\n", single_sum);
    printf("Multithreaded Sum   : %lld\n", total_sum);

    printf("\nSingle-threaded Time : %f seconds\n",
           single_time);

    printf("Multithreaded Time   : %f seconds\n",
           multi_time);

    if (multi_time < single_time)
    {
        printf("\nMultithreading is faster.\n");
    }
    else
    {
        printf("\nSingle-threaded execution is faster.\n");
    }

    return 0;
}

-------------------------------------------------------------------------------------------------

Program 4: Producer-Consumer using semaphores



#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

sem_t empty, full, mutex;

int buffer;

void *producer(void *arg)
{
    sem_wait(&empty);
    sem_wait(&mutex);

    buffer = 10;

    printf("Producer produced: %d\n", buffer);

    sem_post(&mutex);
    sem_post(&full);

    return NULL;
}

void *consumer(void *arg)
{
    sem_wait(&full);
    sem_wait(&mutex);

    printf("Consumer consumed: %d\n", buffer);

    sem_post(&mutex);
    sem_post(&empty);

    return NULL;
}

int main()
{
    pthread_t p, c;

    sem_init(&empty, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    return 0;
}

------------------------------------------------------------------------------------------------------------

Program 5: Banker's Algorithm


#include <stdio.h>

int main()
{
    int n, m;
    int allocation[10][10], max[10][10];
    int need[10][10], available[10];
    int finish[10] = {0};
    int safeSequence[10];
    int i, j, k, count = 0, found;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    // Read Allocation Matrix
    printf("\nEnter Allocation Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            scanf("%d", &allocation[i][j]);
        }
    }

    // Read Maximum Matrix
    printf("\nEnter Maximum Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            scanf("%d", &max[i][j]);
        }
    }

    // Calculate Need Matrix
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    // Read Available Resources
    printf("\nEnter Available Resources:\n");

    for(j = 0; j < m; j++)
    {
        scanf("%d", &available[j]);
    }

    // Display Need Matrix
    printf("\nNeed Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            printf("%d ", need[i][j]);
        }

        printf("\n");
    }

    // Banker's Algorithm
    while(count < n)
    {
        found = 0;

        for(i = 0; i < n; i++)
        {
            if(finish[i] == 0)
            {
                for(j = 0; j < m; j++)
                {
                    if(need[i][j] > available[j])
                        break;
                }

                if(j == m)
                {
                    for(k = 0; k < m; k++)
                    {
                        available[k] += allocation[i][k];
                    }

                    safeSequence[count] = i;
                    count++;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0)
            break;
    }

    // Display Result
    if(count == n)
    {
        printf("\nSystem is in SAFE STATE.\n");
        printf("Safe Sequence: ");

        for(i = 0; i < n; i++)
        {
            printf("P%d", safeSequence[i]);

            if(i != n - 1)
                printf(" -> ");
        }
    }
    else
    {
        printf("\nSystem is in UNSAFE STATE.");
        printf("\nSafe sequence does not exist.");
    }

    return 0;
}

===============================================================
SHELL COMMANDS : 
# Save the file
Ctrl + O
Enter

# Exit the editor
Ctrl + X

#Create a file
nano program.sh

#Give execution permission
chmod +x program.sh

#Run the file
./program.sh
===============================================================
Program 6:
********** 1. BASIC UNIX COMMANDS **********

A. DIRECTORY MANAGEMENT

pwd
mkdir Student
cd Student
mkdir CSE DS
ls
ls -l


B. FILE HANDLING

touch file1.txt
cp file1.txt file2.txt
mv file2.txt newfile.txt
rm newfile.txt


C. FILE PERMISSIONS

chmod 755 file1.txt
chmod 777 file1.txt


D. PROCESS MANAGEMENT

ps
ps -ef
top

# For kill demonstration, use your own test process:
sleep 300 &
kill $!

---------–------------------------------------------------------------

Program 7 : addition of 2 numbers

#!/bin/bash

echo "Enter first number:"
read a

echo "Enter second number:"
read b

sum=$((a + b))
echo "Sum = $sum"
 
-----------------------------------------------------------

Program 8.1 : even or odd number 

#!/bin/bash

echo "Enter a number:"
read n

if [ $((n % 2)) -eq 0 ]
then
    echo "Even Number"
else
    echo "Odd Number"
fi
---------------
Program 8.2 : print numbers using loop

#!/bin/bash

i=1
until [ $i -gt 5 ]
do
    echo $i
    i=$((i + 1))
done

------------------------------------------------

Program 9.1 : User-Defined Function to Add Two Numbers

#!/bin/bash

add() {
    sum=$((a + b))
    echo "Sum = $sum"
}

echo "Enter two numbers:"
read a
read b

add
----------
Program 9.2 :  Write a shell script to perform arithmetic operations using functions and a menu.

#!/bin/bash

add() {
    echo "Sum = $((a + b))"
}

sub() {
    echo "Difference = $((a - b))"
}

mul() {
    echo "Product = $((a * b))"
}

echo "Enter two numbers:"
read a
read b

echo "1. Addition"
echo "2. Subtraction"
echo "3. Multiplication"
echo "Enter choice:"
read ch

case $ch in
    1) add ;;
    2) sub ;;
    3) mul ;;
    *) echo "Invalid Choice" ;;
esac

----------------------------------------------------------------------------

# Program 10: Shell Script – Filters and Text Processing

**Aim:** To perform text searching, substitution, sorting, duplicate removal, line slicing and column extraction using grep, sed, sort, uniq, head, tail and awk.

## Step 1: Create students.txt

Open the terminal and enter:


cat > students.txt <<EOF
101 Rahul CSE 85
102 Ananya ECE 90
103 Ravi CSE 75
104 Sneha ISE 88
105 Arun CSE 95
106 Pooja ECE 80
EOF


Press Enter after EOF.

To access and view the file:


cat students.txt


## Step 2: Create names.txt


cat > names.txt <<EOF
Rahul
Ananya
Rahul
Ravi
Ananya
Rahul
EOF


To access and view the file:

cat names.txt


## Step 3: Create the shell script

nano program10.sh

---------------------------------------------------
## Step 4: Complete Program

#!/bin/bash

grep 'CSE' students.txt

sed 's/CSE/Computer Science/g' students.txt

sort students.txt

uniq names.txt

head -n 5 students.txt

tail -n 3 students.txt

awk '{print $2, $4}' students.txt

--------------------------------------------------
## Step 5: Save the program

- Ctrl + O — Save the file.
- Enter — Confirm the filename.
- Ctrl + X — Exit the editor.

## Step 6: Execute the program

bash program10.sh


All seven operations will execute automatically.

**Note:** The uniq command removes only adjacent duplicate lines.

**Result:** Thus, the shell script for filters and text processing was executed successfully.