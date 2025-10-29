#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel
    {
        printf("student (T%d) leaves\n",omp_get_thread_num());
        #pragma omp single
        printf("One student (T%d) switch off lights and leaves\n",omp_get_thread_num());
    }

}