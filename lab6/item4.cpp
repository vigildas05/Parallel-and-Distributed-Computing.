#include<iostream>
#include<omp.h>
using namespace std;
int main()
{
    int t=0;
    #pragma omp parallel for lastprivate(t)
    for(int r=1;r<=5;r++){
    t=r*10;
    printf("Runner %d time=%d\n",r,t);
    }
    printf("Final recorded time=%d\n",t);

}