#include "common.h"
static void ijk(const double*A,const double*B,double*C,int n){
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){double s=0;for(int k=0;k<n;k++)s+=A[(size_t)i*n+k]*B[(size_t)k*n+j];C[(size_t)i*n+j]=s;}}
static void ikj(const double*A,const double*B,double*C,int n){
    memset(C,0,(size_t)n*n*8);
    for(int i=0;i<n;i++)for(int k=0;k<n;k++){double a=A[(size_t)i*n+k];for(int j=0;j<n;j++)C[(size_t)i*n+j]+=a*B[(size_t)k*n+j];}}
int main(int argc,char**argv){
    int n=argc>1?atoi(argv[1]):1024; int mode=argc>2?atoi(argv[2]):0;
    double*A=aligned_alloc(64,(size_t)n*n*8),*B=aligned_alloc(64,(size_t)n*n*8),*C=aligned_alloc(64,(size_t)n*n*8),*D=aligned_alloc(64,(size_t)n*n*8);
    for(size_t i=0;i<(size_t)n*n;i++){A[i]=(i%7)+1;B[i]=(i%5)+1;}
    if(mode==1){ijk(A,B,C,n);printf("C[0]=%g\n",C[0]);return 0;}
    if(mode==2){ikj(A,B,C,n);printf("C[0]=%g\n",C[0]);return 0;}
    double a=now();ijk(A,B,C,n);double t1=now()-a;
    a=now();ikj(A,B,D,n);double t2=now()-a;
    int same=1;for(size_t i=0;i<(size_t)n*n;i++)if(C[i]!=D[i])same=0;
    printf("n=%d  ijk %.3f с   ikj %.3f с   (результаты совпали: %d)\n",n,t1,t2,same);
}
