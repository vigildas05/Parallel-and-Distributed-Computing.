#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel
    {
        #pragma omp critical(A) 
        printf("Counter A by T%d\n",omp_get_thread_num());

        #pragma omp critical(B)
        printf("Counter B by T%d\n",omp_get_thread_num());
    }

}