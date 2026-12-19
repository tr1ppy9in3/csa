#include "common.h"
#define BASE 32
void transpose_naive(float *dst, const float *src, int n){
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) dst[(size_t)j*n+i]=src[(size_t)i*n+j];
}
void transpose_block(float *dst, const float *src, int n, int b){
    for(int ii=0;ii<n;ii+=b) for(int jj=0;jj<n;jj+=b){
        int ie=ii+b<n?ii+b:n, je=jj+b<n?jj+b:n;
        for(int i=ii;i<ie;i++) for(int j=jj;j<je;j++) dst[(size_t)j*n+i]=src[(size_t)i*n+j];
    }
}
static void rec(float*dst,const float*src,int n,int i0,int i1,int j0,int j1){
    int di=i1-i0,dj=j1-j0;
    if(di<=BASE&&dj<=BASE){
        for(int i=i0;i<i1;i++) for(int j=j0;j<j1;j++) dst[(size_t)j*n+i]=src[(size_t)i*n+j];
    } else if(di>=dj){int m=i0+di/2;rec(dst,src,n,i0,m,j0,j1);rec(dst,src,n,m,i1,j0,j1);}
    else {int m=j0+dj/2;rec(dst,src,n,i0,i1,j0,m);rec(dst,src,n,i0,i1,m,j1);}
}
void transpose_rec(float *dst, const float *src, int n){rec(dst,src,n,0,n,0,n);}

static int check(const float*d,const float*s,int n){
    for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(d[(size_t)j*n+i]!=s[(size_t)i*n+j])return 0;return 1;}

int main(int argc,char**argv){
    int n=argc>1?atoi(argv[1]):4096;
    int mode=argc>2?atoi(argv[2]):0;
    float*s=aligned_alloc(64,(size_t)n*n*4),*d=aligned_alloc(64,(size_t)n*n*4);
    for(size_t i=0;i<(size_t)n*n;i++)s[i]=(float)i;
    memset(d,0,(size_t)n*n*4);
    if(mode==4){printf("только инициализация\n");return 0;}
    if(mode==1){transpose_naive(d,s,n);printf("done d[1]=%g\n",d[1]);return 0;}
    if(mode==2){transpose_block(d,s,n,64);printf("done d[1]=%g\n",d[1]);return 0;}
    if(mode==3){transpose_rec(d,s,n);printf("done d[1]=%g\n",d[1]);return 0;}
    const int R=7; double t[R];
    printf("n=%d, матрица %.0f МБ\n",n,(double)n*n*4/1048576);
    #define RUN(label,call) do{ for(int r=0;r<R+1;r++){memset(d,0,(size_t)n*n*4);double a=now();call;double e=now()-a;if(r)t[r-1]=e;} \
        printf("%-14s %8.2f мс  correct=%d\n",label,median(t,R)*1e3,check(d,s,n)); }while(0)
    RUN("naive",transpose_naive(d,s,n));
    RUN("recursive",transpose_rec(d,s,n));
    int bs[]={1,2,4,7,8,13,16,24,32,48,50,64,77,100,128,200,256,333,512,1024,2048};
    printf("--- блочная, по размеру блока b ---\n");
    for(unsigned k=0;k<sizeof bs/sizeof*bs;k++){char l[32];snprintf(l,32,"block b=%d",bs[k]);RUN(l,transpose_block(d,s,n,bs[k]));}
    return 0;
}
