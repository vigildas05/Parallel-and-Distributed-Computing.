#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel for ordered
    for(int r=1;r<=5;r++)
    {
        #pragma omp ordered
        printf("Student roll %d viva\n",r);
    }   

}