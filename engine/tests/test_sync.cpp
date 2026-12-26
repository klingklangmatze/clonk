// Live nachgestellt: N Clonks, jeder startet zu einem anderen Zeitpunkt, Noten kommen vektorgenau, 512er Puffer aus 64er Vektoren
#include "PercEngine.hpp"
#include <cstdio>
#include <cmath>
#include <thread>
#include <chrono>
#include <map>
#include <algorithm>
using namespace percsynth;
int main(int c,char**v){int N=atoi(v[2]);double rate=atof(v[3]);bool sync=atoi(v[4]);std::string err;HostConfig h;h.resourceDir=v[1];if(!startHost(h,err))return 1;
 std::vector<Instance*> in;std::vector<Message> o;long T=0;const int V=64,B=512;std::vector<std::vector<float>> out(N);float l[64],r[64];
 std::vector<long> notes;srand(3);long start=(long)(rate*1.5)+N*3000;for(int i=0;i<24;i++)notes.push_back((start+(long)(i*rate*.21973))/V*V);
 long end=notes.back()+rate*.5;auto t0=std::chrono::steady_clock::now();size_t made=0;
 for(;T<end;T+=B){while((int)made<N&&T>=(long)made*2700){auto*x=Instance::create(err);x->configureAudio(rate,V);o.clear();x->command({"route_mode",1},o);x->command({"param",49,1.0},o);x->command({"param",2,0.0},o);x->command({"volume",0.0},o);
     float dl[64],dr[64];int skip=(int)(made*37)%8;for(int k=0;k<skip;k++)x->process(dl,dr,V);in.push_back(x);made++;out[made-1].assign(T,0.f);}
  for(size_t i=0;i<in.size();i++)for(int p=0;p<B;p+=V){long t=T+p;if(sync)in[i]->hostSync(1000000+t);for(long n:notes)if(n==t){in[i]->routedMidi(0x90,36,120);}else if(n+3200/V*V==t)in[i]->routedMidi(0x80,36,0);in[i]->waitFilled();in[i]->process(l,r,V);out[i].insert(out[i].end(),l,l+V);}
  std::this_thread::sleep_until(t0+std::chrono::duration<double>((T+B)/rate));}
 double worst=0,sum=0;int cnt=0;for(long n:notes){std::vector<double> on;for(int i=0;i<N;i++){long k=n;float pk=0;for(long q=n;q<n+(long)(rate*.1);q++)pk=std::max(pk,std::fabs(out[i][q]));while(k<n+(long)(rate*.1)&&std::fabs(out[i][k])<pk*.2)k++;on.push_back(k-n);}
  auto m=std::minmax_element(on.begin(),on.end());double d=(*m.second-*m.first)/rate*1000;worst=std::max(worst,d);sum+=d;cnt++;}
 printf("N=%d %g Hz sync=%d: largest offset %.3f ms, mean %.3f ms |",N,rate,sync,worst,sum/cnt);for(auto*x:in){o.clear();x->command({"syncinfo"},o);printf(" %g/%g",o[0][4].num(),o[0][6].num());}
 float maxstep=0;for(auto&x:out)for(size_t i=1;i<x.size();i++)maxstep=std::max(maxstep,std::fabs(x[i]-x[i-1]));long un=0;for(auto*x:in)un+=x->stats().underruns;printf(" | Aussetzer %ld\n",un);
 // identisch?
 double md=0;for(int i=1;i<N;i++)for(long q=notes[0];q<end-V;q++)md=std::max(md,(double)std::fabs(out[i][q]-out[0][q]));printf("   Unterschied der Wellenformen max %.4f\n",md);fflush(stdout);_exit(0);}
