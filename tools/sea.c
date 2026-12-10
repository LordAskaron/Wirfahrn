#include <stdio.h>
#include <stdint.h>
#include "fm1_sea.h"
#include "sea_encode.h"
#include "rl_dqt.c"
int main(void){static int16_t in[1<<22],out[320];unsigned n=fread(in,2,1<<22,stdin),b=(n+319)/320;
uint8_t*e=fm1_sea_encode(in,n,RL_DQT);for(unsigned k=0;k<b;k++){if(fm1_sea_decode(e+228*k,228,5,RL_DQT,out))return 1;fwrite(out,2,320,stdout);}return 0;}
