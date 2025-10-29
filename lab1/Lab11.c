#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

long long compute_sum(int n)
{
    if (n < 0) return 0;
    return ((long long)n * (n + 1)) / 2;
}

int main()
{
    int arr[]={5,10,3000,10000};

    for(int N=0;N<4;N++)
    {
        clock_t start_time, end_time;
        double cpu_time;
        start_time = clock();

        pid_t pid = fork();

        if (pid < 0) {
            fprintf(stderr, "Fork failed\n");
            exit(1);
        } 
        else if (pid == 0) { /* child */
            printf("child process ID: %d\n", getpid());
            printf("parent process ID: %d\n", getppid());

            long long sum = compute_sum(arr[N]);
            printf("sum of natural numbers is %lld\n", sum);

            exit(0);
        } 
        else { /* parent */
            wait(NULL);
            printf("parent process ID: %d\n", getpid());
            printf("child process ID: %d\n", pid);

            long long sum = compute_sum(arr[N]);

            end_time = clock();
            cpu_time = (double)(end_time - start_time) / (double)CLOCKS_PER_SEC;
            printf("sum of natural numbers is %lld\n", sum);
            printf("total time : %lf s\n", cpu_time);
        }
        printf("\n\n\n\n");
    }

    return 0;
}
