#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    int bal=100;
    #pragma omp parallel for
    for(int i=0;i<5;i++){
    #pragma omp critical
    {
        bal-=10;
        printf("T%d withdraws, balance=%d\n",omp_get_thread_num(),bal);
    }
    }

}