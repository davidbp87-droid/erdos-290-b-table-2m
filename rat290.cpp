// Exact rational incremental b(a), OEIS convention. Own bigint base 1e9.
#include <bits/stdc++.h>
using namespace std;
using Big=vector<uint32_t>; const uint32_t BASE=1000000000;
static long long llgcd(long long a,long long b){ while(b){ long long t=a%b;a=b;b=t;} return a; }
static void trim(Big&x){ while(x.size()>1&&x.back()==0)x.pop_back(); }
static uint32_t mod_small(const Big&x,uint32_t m){ uint64_t r=0; for(int i=(int)x.size()-1;i>=0;--i) r=(r*BASE+x[i])%m; return (uint32_t)r; }
static void div_small(Big&out,const Big&x,uint64_t d){ out.assign(x.size(),0); uint64_t r=0; for(int i=(int)x.size()-1;i>=0;--i){ uint64_t cur=r*BASE+x[i]; out[i]=(uint32_t)(cur/d); r=cur%d; } trim(out); }
static void mul_small_add(Big&out,const Big&x,uint64_t m,const Big&y){
 out.assign(max(x.size(),y.size())+2,0); uint64_t carry=0;
 for(size_t i=0;i<out.size();++i){ uint64_t cur=carry+(i<y.size()?y[i]:0)+(i<x.size()?x[i]*m:0); out[i]=(uint32_t)(cur%BASE); carry=cur/BASE; }
 trim(out);
}
int main(int argc,char**argv){
 long long A1=atoll(argv[1]), A2=atoll(argv[2]);
 auto t0=chrono::steady_clock::now(); string out; out.reserve((A2-A1+1)*16);
 Big u,v,v1,w,t,un,vn;
 for(long long a=A1;a<=A2;++a){
   u={1}; v={(uint32_t)(a%BASE)}; if(a>=BASE)v.push_back((uint32_t)(a/BASE));
   for(long long b=a+1;;++b){
     long long d=llgcd(mod_small(v,(uint32_t)b),b);
     div_small(v1,v,(uint64_t)d); long long b1=b/d;
     mul_small_add(w,u,(uint64_t)b1,v1);
     long long g2=(d==1)?1:llgcd(mod_small(w,(uint32_t)d),d);
     long long g=d*g2;
     mul_small_add(t,u,(uint64_t)b,v); div_small(un,t,(uint64_t)g);
     mul_small_add(t,v,(uint64_t)b,Big{0}); div_small(vn,t,(uint64_t)g);
     bool drop = g>b;
     u.swap(un); v.swap(vn);
     if(drop && b>=a+2){ out+=to_string(a)+" "+to_string(b-1)+"\n"; break; }
     if(b-a>100000){ fprintf(stderr,"too long a=%lld\n",a); return 1; }
   }
 }
 fputs(out.c_str(),stdout);
 fprintf(stderr,"rat290 %lld %lld time=%.3fs\n",A1,A2,chrono::duration<double>(chrono::steady_clock::now()-t0).count());
}
