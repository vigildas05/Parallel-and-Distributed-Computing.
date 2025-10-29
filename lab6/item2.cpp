#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    int sheet=0;
    #pragma omp parallel private(sheet)
    {
    sheet=omp_get_thread_num();
    printf("Student %d sheet %d\n",omp_get_thread_num(),sheet);
    }

}