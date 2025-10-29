#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    #pragma omp parallel for collapse(2)
    for(int row=0;row<2;row++)
    for(int seat=0;seat<3;seat++)
        printf("Row %d Seat %d by T%d\n",row,seat,omp_get_thread_num());

}