#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel
    {
        printf("I am %d thread\n",omp_get_thread_num());
        #pragma omp master
        printf("I Manager assigns tasks (T%d)\n",omp_get_thread_num());
    }

}