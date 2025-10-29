#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel
    {
    #pragma omp for nowait
    for(int i=0;i<3;i++)
        printf("Registration by T%d\n",omp_get_thread_num());

    #pragma omp for nowait
    for(int i=0;i<3;i++)
        printf("Room allocation by T%d\n",omp_get_thread_num());
    }
}