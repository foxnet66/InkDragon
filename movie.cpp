#include "base.h"
#include "earth.h"
#include "sky.h"
#include "serpent.h"
#include "seal.h"
void init(){initArt();extra();}
void run(int fr,vector<byte1>& bytes){
 Frame f(min(1110,fr));
 terrain(f);
 if(fr<215){macro(f);spray(f);}
 if(fr>=175&&fr<330)cranes(f);
 if(fr>=845)ring(f);
 if(fr>=269&&fr<=1020)dragon(f);
 if(fr>=820)finishTitle(f);
 f.finish(bytes);
}
int main(int argc,char**argv){
 if(argc<4)return 1;
 W=atoi(argv[1]);H=W*9/16;K=W/1920.f;IK=1/K;
 init();int n=atoi(argv[2]);double now=omp_get_wtime();
 if(n==0){
 #pragma omp parallel for schedule(dynamic) num_threads(6)
 for(int i=3;i<argc;i++){
  int fr=atoi(argv[i]);
  vector<byte1> pixels;run(fr,pixels);char name[128];sprintf(name,"frames/p%04d.ppm",fr);ofstream out(name,ios::binary);out<<"P6\n"<<W<<" "<<H<<"\n255\n";out.write((char*)pixels.data(),pixels.size());
 }
 }else{
 int a=atoi(argv[3]),b=atoi(argv[4]);
 #pragma omp parallel for ordered schedule(dynamic,1) num_threads(n)
 for(int fr=a;fr<b;fr++){
  vector<byte1>pixels;run(fr,pixels);
  #pragma omp ordered
  {
  if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())abort();
  if(fr%30==0)cerr<<"frame "<<fr<<" +"<<omp_get_wtime()-now<<"s\n";
  }
 }
 }
 cerr<<omp_get_wtime()-now<<" seconds\n";
}

