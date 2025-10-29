#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
int main()
{
    int N,oddCount=0,EvenCount=0;
    printf("enter number of elements : ");
    scanf("%d",&N);
    int arr[N];
    printf("Enter the elements : \n");
    for(int i=0;i<N;i++)
    {
        scanf("%d",&arr[i]);
        if((arr[i])%2==0)
        {
            EvenCount++;
        }
        else
        {
            oddCount++;
        }
    }
    int evenArray[EvenCount],oddArray[oddCount];
    int j=0,k=0;
    for(int i=0;i<N;i++)
    {
        if((arr[i])%2==0)
        {
            evenArray[j]=arr[i];
            j++;
        }
        else
        {
            oddArray[k]=arr[i];
            k++;
        }
    }
    int fd[2];
    if(pipe(fd)==-1)
    {
        perror("pipe failed\n");
        return 1;
    }
    clock_t startTime,endTime;
    startTime=clock();
    pid_t pid = fork();
    if(pid<0)
    {
        perror("forking failed");
        return 1;
    }
    else if (pid == 0)
    {
        close(fd[0]);
        int childSum=0;
        for(int i=0;i<EvenCount;i++)
        {
            childSum+=evenArray[i];
        }
        write(fd[1],&childSum,sizeof(childSum));
        close(fd[1]);
    }
    else
    {
        close(fd[1]);
        int parentSum=0;
        for(int i=0;i<oddCount;i++)
        {
            parentSum+=oddArray[i];
        }
        int fromChild;
        read(fd[0],&fromChild,sizeof(fromChild));
        close(fd[0]);

        wait(NULL); // to prevent zombie children (childs without parents);

        int totalsum=parentSum+fromChild;
        
        endTime=clock();
        
        double executionTime=(double)(endTime-startTime)/CLOCKS_PER_SEC;
        printf("Even sum is : %d\n",fromChild);
        printf("odd sum is : %d\n",parentSum);
        printf("Total sum is : %d\n",totalsum);
        printf("Total execution time : %lf\n",executionTime);

    }
    return 0;
}