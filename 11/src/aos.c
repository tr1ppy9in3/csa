#include "common.h"
typedef struct { float x, y, z; } PointAoS;
typedef struct { float *x, *y, *z; } PointsSoA;
__attribute__((noinline)) float sum_x_aos(const PointAoS *p, size_t n){float s=0;for(size_t i=0;i<n;i++)s+=p[i].x;return s;}
__attribute__((noinline)) float sum_x_soa(const PointsSoA *p, size_t n){float s=0;for(size_t i=0;i<n;i++)s+=p->x[i];return s;}
__attribute__((noinline)) float sum_xyz_aos(const PointAoS *p, size_t n){float s=0;for(size_t i=0;i<n;i++)s+=p[i].x+p[i].y+p[i].z;return s;}
__attribute__((noinline)) float sum_xyz_soa(const PointsSoA *p, size_t n){float s=0;for(size_t i=0;i<n;i++)s+=p->x[i]+p->y[i]+p->z[i];return s;}
int main(void){
    size_t n=10000000; const int R=9; double t[R];
    PointAoS*a=aligned_alloc(64,n*sizeof*a); PointsSoA s={aligned_alloc(64,n*4),aligned_alloc(64,n*4),aligned_alloc(64,n*4)};
    for(size_t i=0;i<n;i++){a[i].x=s.x[i]=1;a[i].y=s.y[i]=2;a[i].z=s.z[i]=3;}
    volatile float sink;
    #define T(label,call) do{for(int r=0;r<R+1;r++){double q=now();sink=call;double e=now()-q;if(r)t[r-1]=e;}printf("%-14s %7.2f мс  (%.3f нс/точку, sum=%g)\n",label,median(t,R)*1e3,median(t,R)*1e9/n,(double)sink);}while(0)
    printf("n=%zu, sizeof(PointAoS)=%zu\n",n,sizeof(PointAoS));
    T("sum_x_aos",sum_x_aos(a,n)); T("sum_x_soa",sum_x_soa(&s,n));
    T("sum_xyz_aos",sum_xyz_aos(a,n)); T("sum_xyz_soa",sum_xyz_soa(&s,n));
}
