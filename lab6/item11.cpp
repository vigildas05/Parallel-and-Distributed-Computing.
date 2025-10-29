#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel
    {
    #pragma omp sections
        {
            #pragma omp section
            printf("Starters by T%d\n",omp_get_thread_num());
            #pragma omp section
            printf("Main course by T%d\n",omp_get_thread_num());
            #pragma omp section
            printf("Dessert by T%d\n",omp_get_thread_num());
        }
    }

}