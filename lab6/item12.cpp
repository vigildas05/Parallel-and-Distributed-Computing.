#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel
    {
        #pragma omp sections nowait
        {
            #pragma omp section
            printf("Doctor checks patients (T%d)\n",omp_get_thread_num());
            #pragma omp section
            printf("Doctor prepares medicines (T%d)\n",omp_get_thread_num());
        }
        printf("T%d continues work\n",omp_get_thread_num());
    }

}