#include "../svetla/engine.h"
#include <iostream>
#include <sstream>
static Config c;
int main(){ std::stringstream ss; ss<<std::cin.rdbuf(); std::string t=ss.str(); char err[96]="";
  if(t=="DEFAULT"){ std::cout<<DEFAULT_CONFIG; return 0; }
  if(!parseConfig(t.c_str(),c,err,sizeof err)){ std::cout<<"ERR "<<err; return 1;}
  std::cout<<"OK "<<c.nLooks<<" "<<c.nFx<<" "<<c.nSongs; for(int i=0;i<c.nSongs;i++){std::cout<<"\n"<<c.songs[i].name<<" "<<c.songs[i].bpm<<":"; for(int j=0;j<c.songs[i].n;j++) std::cout<<" "<<c.songs[i].id[j]<<"["<<c.songs[i].label[j]<<"]";} return 0;}
