#include "common.h"
#include <stdalign.h>
#include <immintrin.h>
struct S1{char a;int b;char c;};
struct S2{int b;char a;char c;};
struct S3{char a;double d;char c;};
struct S4{double d;char a;char c;};
struct __attribute__((packed)) S5{char a;int b;char c;};
struct S6{char a[3];short s;};
struct S7{_Alignas(64) int x;};
#define P(T) printf("%-10s sizeof=%-3zu alignof=%zu\n",#T,sizeof(T),alignof(T))

__attribute__((noinline)) float sum(const float*p,size_t n){
    __m256 s0=_mm256_setzero_ps(),s1=_mm256_setzero_ps();
    for(size_t i=0;i<n;i+=16){s0=_mm256_add_ps(s0,_mm256_loadu_ps(p+i));s1=_mm256_add_ps(s1,_mm256_loadu_ps(p+i+8));}
    s0=_mm256_add_ps(s0,s1);float t[8];_mm256_storeu_ps(t,s0);float r=0;for(int i=0;i<8;i++)r+=t[i];return r;}
static void bench(const char*name,size_t n,int reps,int off){
    char*raw=aligned_alloc(64,n*4+128);
    float*p=(float*)(raw+off);
    for(size_t i=0;i<n;i++)p[i]=1;
    double t[7];volatile float sink;
    for(int r=0;r<8;r++){double q=now();for(int k=0;k<reps;k++)sink=sum(p,n);double e=now()-q;if(r)t[r-1]=e;}
    double m=median(t,7);printf("%-22s off=%-2d  %8.3f нс/float  (%6.2f ГБ/с)\n",name,off,m*1e9/((double)n*reps),(double)n*4*reps/m/1e9);
    free(raw);
}
int main(void){
    P(struct S1);P(struct S2);P(struct S3);P(struct S4);P(struct S5);P(struct S6);P(struct S7);
    printf("char=%zu short=%zu int=%zu long=%zu float=%zu double=%zu long double=%zu\n",sizeof(char),sizeof(short),sizeof(int),sizeof(long),sizeof(float),sizeof(double),sizeof(long double));
    printf("--- сумма float, AVX2 loadu ---\n");
    struct{const char*nm;size_t n;int reps;}c[]={{"4 КБ (в L1)",1024,200000},{"512 КБ (в L2)",131072,1500},{"64 МБ (в памяти)",16777216,6}};
    for(int k=0;k<3;k++){bench(c[k].nm,c[k].n,c[k].reps,0);bench(c[k].nm,c[k].n,c[k].reps,4);}
    printf("--- то же, но malloc(n) без явного выравнивания: адрес %% 64 ---\n");
    void*q=malloc(1<<20);printf("malloc: %p  %% 64 = %lu\n",q,(unsigned long)q%64);
}
