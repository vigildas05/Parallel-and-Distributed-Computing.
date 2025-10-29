#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    int prob=100;
    #pragma omp parallel firstprivate(prob)
    {
    printf("Student %d got %d\n",omp_get_thread_num(),prob);
    prob+=omp_get_thread_num();
    printf("Student %d solved %d\n",omp_get_thread_num(),prob);
    }

}