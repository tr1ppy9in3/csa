#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/resource.h>

static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static uint64_t bytes_read, bytes_written, n_reads, n_writes;
static void die(const char*m){perror(m);exit(1);}

static void rd(int fd, void*p, size_t n, off_t off){
    char*c=p; size_t got=0;
    while(got<n){ssize_t r=pread(fd,c+got,n-got,off+got); if(r<=0)die("pread"); got+=r;}
    bytes_read+=n; n_reads++;
}
static void wr(int fd, const void*p, size_t n){
    const char*c=p; size_t put=0;
    while(put<n){ssize_t r=write(fd,c+put,n-put); if(r<=0)die("write"); put+=r;}
    bytes_written+=n; n_writes++;
}
static int cmpu(const void*a,const void*b){uint64_t x=*(const uint64_t*)a,y=*(const uint64_t*)b;return (x>y)-(x<y);}

static uint64_t rng=88172645463325252ULL;
static inline uint64_t next(void){rng^=rng>>12;rng^=rng<<25;rng^=rng>>27;return rng*2685821657736338717ULL;}

static void sums(const uint64_t*a,size_t n,uint64_t*s,uint64_t*x){for(size_t i=0;i<n;i++){*s+=a[i];*x^=a[i];}}

static int do_gen(const char*f,uint64_t n){
    int fd=open(f,O_WRONLY|O_CREAT|O_TRUNC,0644); if(fd<0)die("open");
    size_t C=1<<17; uint64_t*b=malloc(C*8); uint64_t s=0,x=0;
    for(uint64_t d=0;d<n;){size_t m=n-d<C?n-d:C;for(size_t i=0;i<m;i++)b[i]=next();sums(b,m,&s,&x);wr(fd,b,m*8);d+=m;}
    close(fd); printf("gen n=%llu sum=%llu xor=%llu\n",(unsigned long long)n,(unsigned long long)s,(unsigned long long)x);
    return 0;
}
static int do_check(const char*f){
    int fd=open(f,O_RDONLY); if(fd<0)die("open");
    off_t sz=lseek(fd,0,SEEK_END); uint64_t n=sz/8; size_t C=1<<17; uint64_t*b=malloc(C*8);
    uint64_t s=0,x=0,prev=0; int ok=1;
    for(uint64_t d=0;d<n;){size_t m=n-d<C?n-d:C;rd(fd,b,m*8,(off_t)d*8);
        for(size_t i=0;i<m;i++){if(b[i]<prev)ok=0;prev=b[i];}sums(b,m,&s,&x);d+=m;}
    printf("check n=%llu sorted=%s sum=%llu xor=%llu\n",(unsigned long long)n,ok?"yes":"NO",(unsigned long long)s,(unsigned long long)x);
    return !ok;
}
static int do_dump(const char*f){
    int fd=open(f,O_RDONLY); if(fd<0)die("open");
    off_t sz=lseek(fd,0,SEEK_END); uint64_t n=sz/8; size_t C=1<<17; uint64_t*b=malloc(C*8);
    static char out[1<<16]; size_t o=0;
    for(uint64_t d=0;d<n;){size_t m=n-d<C?n-d:C;rd(fd,b,m*8,(off_t)d*8);
        for(size_t i=0;i<m;i++){o+=sprintf(out+o,"%llu\n",(unsigned long long)b[i]);if(o>sizeof out-32){fwrite(out,1,o,stdout);o=0;}}d+=m;}
    fwrite(out,1,o,stdout); return 0;
}

typedef struct{uint64_t*buf;size_t pos,len;uint64_t off,end;}Run;
static int fdin; static size_t B;
static void refill(Run*r){
    size_t n=r->end-r->off; if(n>B)n=B;
    if(n) rd(fdin,r->buf,n*8,(off_t)r->off*8);
    r->off+=n; r->pos=0; r->len=n;
}
static Run*R; static int*heap; static int hn;
static inline uint64_t key(int i){return R[i].buf[R[i].pos];}
static void sift(int i){
    int x=heap[i];uint64_t kx=key(x);
    for(;;){
        int c=2*i+1; if(c>=hn)break;
        if(c+1<hn&&key(heap[c+1])<key(heap[c]))c++;
        if(key(heap[c])>=kx)break;
        heap[i]=heap[c]; i=c;
    }
    heap[i]=x;
}

int main(int argc,char**argv){
    if(argc>=4&&!strcmp(argv[1],"gen"))return do_gen(argv[2],strtoull(argv[3],0,10));
    if(argc>=3&&!strcmp(argv[1],"check"))return do_check(argv[2]);
    if(argc>=3&&!strcmp(argv[1],"dump"))return do_dump(argv[2]);
    if(argc<8||strcmp(argv[1],"sort")){fprintf(stderr,"usage: see top of file\n");return 2;}
    const char*in=argv[2],*out=argv[3]; size_t M=strtoull(argv[4],0,10); int k=atoi(argv[5]); B=strtoull(argv[6],0,10);
    const char*dir=argv[7];
    char tA[512],tB[512]; snprintf(tA,sizeof tA,"%s/tmpA.bin",dir); snprintf(tB,sizeof tB,"%s/tmpB.bin",dir);

    double t0=now();
    int fi=open(in,O_RDONLY); if(fi<0)die("open in");
    uint64_t N=lseek(fi,0,SEEK_END)/8;
    if(M>N)M=N;
    uint64_t nruns=(N+M-1)/M;
    int merge_passes=0;
    uint64_t*buf=malloc(M*8); if(!buf)die("malloc");
    int fo = nruns==1 ? open(out,O_WRONLY|O_CREAT|O_TRUNC,0644) : open(tA,O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(fo<0)die("open out");
    double tsort=0;
    for(uint64_t r=0;r<nruns;r++){
        size_t m=(r==nruns-1)?N-r*M:M;
        rd(fi,buf,m*8,(off_t)(r*M)*8);
        double a=now(); qsort(buf,m,8,cmpu); tsort+=now()-a;
        wr(fo,buf,m*8);
    }
    close(fo); close(fi); free(buf);
    const char*cur=tA,*oth=tB; uint64_t runlen=M;
    while(nruns>1){
        uint64_t ng=(nruns+k-1)/k; int last=(ng==1);
        fdin=open(cur,O_RDONLY); if(fdin<0)die("open cur");
        int fw=open(last?out:oth,O_WRONLY|O_CREAT|O_TRUNC,0644); if(fw<0)die("open dst");
        R=malloc(k*sizeof(Run)); heap=malloc(k*sizeof(int));
        for(int i=0;i<k;i++)R[i].buf=malloc(B*8);
        uint64_t*ob=malloc(B*8);
        for(uint64_t g=0;g<ng;g++){
            hn=0;
            for(int i=0;i<k;i++){
                uint64_t r=g*k+i; if(r>=nruns)break;
                R[i].off=r*runlen; R[i].end=(r+1)*runlen<N?(r+1)*runlen:N;
                refill(&R[i]); if(R[i].len)heap[hn++]=i;
            }
            for(int i=hn/2-1;i>=0;i--)sift(i);
            size_t on=0;
            while(hn){
                int i=heap[0]; ob[on++]=key(i);
                if(on==B){wr(fw,ob,on*8);on=0;}
                if(++R[i].pos==R[i].len){refill(&R[i]);if(!R[i].len)heap[0]=heap[--hn];}
                if(hn)sift(0);
            }
            if(on)wr(fw,ob,on*8);
        }
        for(int i=0;i<k;i++)free(R[i].buf);
        free(R); free(heap); free(ob);
        close(fdin);close(fw);unlink(cur);
        merge_passes++; nruns=ng; runlen*=k;
        if(!last){const char*t=cur;cur=oth;oth=t;}
    }
    unlink(tA);unlink(tB);
    double t=now()-t0; struct rusage ru; getrusage(RUSAGE_SELF,&ru);
    double gb=N*8/1e9;
    printf("N=%llu M=%zu k=%d B=%zu runs=%llu merge_passes=%d time=%.2f s sort_in_ram=%.2f s user=%.2f s sys=%.2f s read=%.2f GB write=%.2f GB reads=%llu writes=%llu speed=%.3f GB/s\n",
        (unsigned long long)N,M,k,B,(unsigned long long)((N+M-1)/M),merge_passes,t,tsort,
        ru.ru_utime.tv_sec+ru.ru_utime.tv_usec*1e-6,ru.ru_stime.tv_sec+ru.ru_stime.tv_usec*1e-6,
        bytes_read/1e9,bytes_written/1e9,(unsigned long long)n_reads,(unsigned long long)n_writes,gb/t);
    return 0;
}
