// SPDX-License-Identifier: GPL-3.0-only
static const char *const wg_titles[]={"FENCE HOP","STEPDAD","FRY OIL","LAST BUS","AXLE ROT","TIN TEETH","DOG BITE","CITY LIMIT","CURB STOMP","HOT HONEY","GUTTER DUB","ZAP TRAP","BONE SAW","NIGHT SHIFT","GRILL MARK","TRASH SURF","PIT STOP","FRYER FIRE"};
static const char *const wg_pages[]={"HOME","EDIT","ENV","LFO","FX","SEQ","ARP","SCL","GLO","TONE"};
static const uint8_t wg_buttons[]={B_HOME,B_EDIT,B_ENV,B_LFO,B_FX,B_SEQ,B_ARP,B_SCL,B_GLO,B_EDIT};
static const char *const wg_labels[WG_N]={
 "GREASE","PALM","RUST","BAND", "CHORD","TWIN","PICK","CAB",
 "RISE","RING","SAG","SUB", "RATE","BEND","CHOP","HISS",
 "BITS","ECHO","ROOM","WIDE", "BEAT","SWING","FILL","LEN",
 "MODE","DIV","SPAN","GATE", "KEY","SCALE","OCT","RIFF",
 "KICK","SNARE","HATS","IRON","VOICE","MIX","COLOR","CHO"};
static int wg_wrap(int x,int n){return (x%n+n)%n;}
static wg_patch wg_slots[18];
static unsigned wg_saved,wg_notice,wg_reset;
static void wg_load(int i){
 int k;const wg_patch *p=(wg_saved&(1u<<i))?&wg_slots[i]:&wg_factory[i];
 wg_scene=i;for(k=0;k<WG_N;k++)WV(k)=p->v[k];
}
static void wg_controls(unsigned pressed,unsigned notes){
 int s[7],j,k,change=0,down=(fm1_in.buttons>>panel.btn[B_REC])&1;
 unsigned keys=fm1_in.notes&0x7ffffffu;
 for(j=0;j<7;j++){s[j]=panel_enc(j);if(s[j])change=1;}
 if(pressed&(1u<<panel.btn[B_PLAY]))transport_req=song.playing?2:1;
 if(wg_cut&&!down&&song.playing){wg_city=(wg_city+1)%5;change=1;}
 wg_cut=down;
 for(j=0;j<9;j++)if(pressed&(1u<<panel.btn[wg_buttons[j]]))wg_page=(j==1&&wg_page==1)?9:j;
 if(s[EN_ALGO])wg_page=wg_wrap(wg_page+s[EN_ALGO],10);
 if(s[EN_PRESET])wg_load(wg_wrap(wg_scene+s[EN_PRESET],18));
 if(s[EN_SELECT])wg_bpm=clamp(wg_bpm+s[EN_SELECT],55,245);
 for(j=0;j<4;j++){
  k=4*wg_page+j;
  if(s[EN_K1+j])WV(k)=clamp(WV(k)+s[EN_K1+j]*(wg_max[k]==100?2:1),wg_min[k],wg_max[k]);
 }
 if((pressed>>panel.btn[B_OCTUP])&1)WV(WG_OCT)=clamp(WV(WG_OCT)+1,0,3);
 if((pressed>>panel.btn[B_OCTDN])&1)WV(WG_OCT)=clamp(WV(WG_OCT)-1,0,3);
 if(pressed&(1u<<panel.btn[B_SAVE])){
  wg_reset=(fm1_in.buttons>>panel.btn[B_HOME])&1;
  if(wg_reset){wg_saved&=~(1u<<wg_scene);wg_load(wg_scene);}
  else{for(k=0;k<WG_N;k++)wg_slots[wg_scene].v[k]=WV(k);wg_saved|=1u<<wg_scene;}
  wg_notice=ui.frame+70;
 }
 if(notes||keys){
  unsigned bits=notes?notes:keys;
  for(j=26;j>0&&!(bits&(1u<<j));j--){}
  if(notes||wg_key!=j){wg_key=j;WV(WG_KEY)=j;wg_trig=1;}
 }else wg_key=-1;
 if(pressed||notes||change)ui.force=1;
}
static char *wg_num(char *p,unsigned n){
 int k=0;if(n>=100)p[k++]='0'+n/100;if(n>=10)p[k++]='0'+n/10%10;
 p[k++]='0'+n%10;p[k]=0;return p;
}
static const char *wg_val(int k,int v,char *n){
 static const char *const ints[]={"UNI","5TH","8VA","TRI","2ND","4TH"};
 static const char *const modes[]={"OFF","UP","DN","ZIG","RND"};
 static const char *const scales[]={"RAW","MIN","PUNK","BLUE","HEX"};
 static const char *const oct[]={"-1","0","+1","+2"};
 static const char *const m[]={"DUB","BELL","ACID","KEYS","TINE","RING"};
 if(k==WG_MOTOR)return m[v];
 if(k==WG_INTV)return ints[v];
 if(k==WG_MODE)return modes[v];
 if(k==WG_SCALE)return scales[v];
 if(k==WG_OCT)return oct[v];
 return wg_num(n,v+(k==WG_BEAT||k==WG_RIFF||k==WG_KEY||k==WG_DIV));
}
static void wg_disk(int x,int y,int r,int c){
 int i,j=r;for(i=0;i<=r;i++){
  while(j*j+i*i>r*r)j--;
  cv_rect(x-j,y+i,j*2+1,1,c);if(i)cv_rect(x-j,y-i,j*2+1,1,c);
 }
}
#include "runner.h"
static void wg_stamp(int x,int y,const uint8_t *pic){
 int h=pic[3],w=pic[2],i,j;
 x+=(int8_t)pic[0];y+=(int8_t)pic[1];pic+=4;
 for(j=0;j<h;j++){
  if(y+j>=0&&y+j<120)for(i=0;i<w;i++){
   int col=(pic[i>>1]>>((i&1)?0:4))&15;
   if(col&&x+i>=0&&x+i<240)cv_px[(y+j)*240+x+i]=swap16(wg_ink[col]);
  }
  pic+=w>>1;
 }
}
static void wg_limb(int x,int y,int a,int b,int u,int v){
 int i;for(i=-3;i<=3;i++){
  cv_line_t(x+i,y-3,a+i,b-3,wg_ink[1],7);
  cv_line_t(a+i,b-3,u+i,v-3,wg_ink[1],7);
 }
 cv_line_t(x,y-2,a,b-2,0xac79,2);
 cv_line_t(a,b-2,u,v-2,0xac79,2);
}
static void wg_drop(int x,int y,int n){
 int j;
 for(j=0;j<2;j++){
  int c=wg_ink[j?7:1],r=4-j;
  cv_rect(x-r+1,y,2*r-1,n,c);wg_disk(x,y+n,r,c);
 }
 cv_rect(x-2,y+n-2,2,3,wg_ink[8]);cv_rect(x-1,y,2,n-2,wg_ink[6]);
}
static void wg_runner(int x,int t,int f){
 // Each frame stores a bent knee and ankle in screen pixels, with the shoe angle.
 static const int8_t pose[12][5]={
  {18,6,33,17,1},{17,8,24,25,1},{12,11,12,26,0},{6,12,0,25,0},
  {-3,10,-11,24,2},{-10,9,-24,15,2},{-15,10,-34,7,3},{-14,10,-34,1,3},
  {-6,11,-26,5,3},{3,11,-12,14,3},{12,3,3,19,2},{18,2,21,19,1}};
 static const int8_t bob[]={0,2,5,6,4,1},sw[]={-17,-14,-7,1,9,16,18,13,6,-3,-11,-16};
 const uint8_t *shoe[]={wg_shoe0,wg_shoe1,wg_shoe2,wg_shoe3};
 const uint8_t *tie[]={wg_tie0,wg_tie1,wg_tie2};
 int y=29+bob[f%6],j,k,d=sw[f],a,b,tx,ty;
 if(!song.playing)y=30+(t/7)%2;
 // planted feet, rear arm, flying band
 for(j=1;j>=0;j--){
  int q=(f+6*j)%12;const int8_t *p=pose[q];
  tx=x+p[2];ty=y+41+p[3];
  if(q==2||q==3)ty=101;
  wg_limb(x-1,y+37,x+p[0],y+41+p[1],tx,ty);wg_stamp(tx,ty,shoe[p[4]]);
 }
 a=x+39-d/2;b=y+36+d/2;
 wg_limb(x+12,y+30,x+27,y+39,a,b);wg_stamp(a,b,wg_fist);
 wg_stamp(x-23,y+15,tie[(t/2)%3]);
 wg_stamp(x-33,y,wg_wing);
 wg_drop(x-16,y+38,6+(t%8));
 wg_drop(x-2,y+44,7+(t+3)%7);
 wg_drop(x-25,y+35,2+(t+2)%5);
 // close arm punches across the wing as the opposite leg extends
 a=x-29+d;b=y+33-d/2;
 wg_limb(x-20,y+30,x-38+d/2,y+29+(d+17)/4,a,b);wg_stamp(a,b,wg_fist);
 for(k=0;k<4;k++){
  int p=(t*2+k*13)%34,h=y+26+k*4+(p*p>>6);
  wg_disk(x-38-p,h,3,0x2104);wg_disk(x-38-p,h,2,wg_ink[7]);
  cv_line(x-38-p,h-1,x-33-p,h-2,wg_ink[8]);
 }
}
static void wg_world(int pg){
 // sky, horizon, distant city, sun, neon accent
 static const uint16_t sky[6][5]={
 {0xf9a8,0xfda8,0x9930,0xff2b,0x6f56},{0x60f0,0xfbac,0x68d0,0xff76,0x77da},
 {0x1297,0x871b,0x32d4,0xff91,0xff2b},{0x182b,0x5194,0x302d,0xb71e,0xfab0},
 {0xb928,0xfb65,0x70ea,0xff08,0xb7ee},{0x214f,0x3496,0x2171,0xfbb4,0x77fa}};
 static const char *const road[]={"YARD","8 MILE","I-75","EXIT 69","FREE!"};
 static unsigned dist,last,phase,sub;
 unsigned delta=fm1_ms-last;int i,j,x,y,p,f,h,t;last=fm1_ms;
 const uint16_t *pal=sky[wg_scene%6];int ink=wg_ink[1];
 if(delta>100)delta=33;
 if(song.playing){
  sub+=delta*wg_bpm*(wg_cut?3:2);
  dist+=sub/1000;sub%=1000;
  phase=(phase+delta*wg_bpm*(wg_cut?3:2))%120000;
 }
 t=(song.playing?dist/10:fm1_ms/100)%60000;f=song.playing?phase/10000:0;
 for(i=0;i<13;i++)cv_rect(0,23+i*6,240,6,ux_mix(pal[0],pal[1],i*8));
 wg_disk(194,54,27,pal[3]);for(i=0;i<5;i++)cv_rect(166,51+i*5,57,1+i/2,ux_mix(pal[0],pal[1],38+i*6));
 for(i=0;i<15;i++){
  x=260-(i*79+dist/6)%300;y=28+(i*11)%38;
  cv_rect(x,y,5+i%5*5,1,ux_mix(pal[3],pal[0],54));
 }
 for(i=0;i<24;i++){
  p=(i+dist/48)%31;x=i*12-(dist/4)%12;h=(p*13+p*p*3)%24;
  cv_rect(x,76-h,11,26+h,pal[2]);cv_rect(x+3,72-h,5,6,pal[2]);
  for(j=0;j<h/7;j++)cv_rect(x+3,79-h+5*j,4,2,pal[1]);
 }
 for(i=0;i<5;i++){
  x=i*76-(dist/2)%76;p=(i+dist/152)%3;
  if(!p){
   cv_rect(x,61,17,13,ink);cv_rect(x+3,58,11,4,ink);cv_rect(x+6,56,5,3,ink);
   cv_line_t(x+2,73,x,94,ink,2);cv_line_t(x+14,73,x+16,94,ink,2);
   cv_line(x+1,74,x+15,87,ink);cv_line(x+15,74,x+1,87,ink);
  }else if(p==1){
   for(j=0;j<2;j++){
    int u=x+j*15,v=48+j*10;
    cv_rect(u,v,6,44,ink);cv_rect(u-1,v,8,3,ink);
    cv_rect(u,v+5,6,2,pal[0]);
    for(h=0;h<6;h++)wg_disk(u+3+h*4,v-4-2*h,2+h/2,pal[2]);
   }
  }else{
   cv_rect(x,54,3,40,ink);cv_rect(x-6,58,15,2,ink);
   cv_line(x,58,x+30,66,ink);cv_line(x+30,66,x+76,70,ink);
  }
  cv_rect(x-8,81,40,15,ink);
  for(j=0;j<6;j++)cv_rect(x-4+j*5,84,3,4,pal[1]);
 }
 cv_rect(0,92,240,28,0x4129);
 for(i=0;i<13;i++)cv_rect(i*22-(dist%22),95,12,3,pal[2]);
 cv_rect(0,100,240,1,pal[0]);
 cv_rect(0,103,240,10,0x3928);
 for(i=0;i<6;i++)cv_rect(i*56-(dist%56),114,32,3,pal[3]);
 cv_rect(88,109,89,3,ink);cv_rect(100,107,64,6,ink);
 cv_rect(5,30,57,21,ink);cv_rect(7,32,53,17,pal[4]);cv_text_in(7,32,53,&AF_S,road[wg_city],ink,pal[4]);
 cv_rect(11,51,3,42,ink);cv_rect(53,51,3,42,ink);
 for(i=0;i<5;i++)cv_rect(7+i*11,53,9,3,i<=(int)wg_city?pal[4]:ink);
 if(song.playing)for(i=0;i<6;i++)cv_rect(65-(t+i*19)%100,61+i*8,14+i*3,1+(i%2),i&1?pal[3]:pal[1]);
 wg_runner(132+(wg_cut?8:0),t,f);
 (void)pg;
}


static void wg_draw(void){
 const uint16_t ink=0x1083,oil=0x2105,mud=0x5166,fire=0xfa43,gold=0xfe24,paper=0xff98,mint=0x874e;

 int i,x,k,v,pg=wg_page;
 char num[8];uint8_t mono=ux.mono;
 ux.mono=0;cv_oy=0;
 cv_begin(240,120,ink);
 for(i=0;i<3;i++)cv_rect(4+i*4,6,2,11,i==0?fire:i==1?gold:mint);
 cv_text(21,0,&AF_M,"WING",paper);
 cv_text(66,0,&AF_M,"GREASE",gold);
 cv_text(151,4,&AF_S,wg_num(num,wg_bpm),paper);cv_text(178,4,&AF_S,"BPM",paper);
 cv_text(212,4,&AF_S,song.playing?">>":"II",song.playing?mint:fire);
 wg_world(pg);
 cv_blit(0,0);
 cv_begin(240,120,ink);
 cv_text(6,1,&AF_M,wg_titles[wg_scene],paper);
 cv_rect(169,3,65,20,gold);
 cv_text_in(169,4,65,&AF_S,wg_cut?"BREAK":wg_notice>ui.frame?(wg_reset?"RESET":"IN RAM"):wg_pages[pg],ink,gold);
 for(i=0;i<16;i++){
  int on=song.playing&&i==wg_marker;
  cv_rect(6+i*14,29,12,6,on?mint:i>=WV(WG_LEN)?oil:wg_line[WV(WG_RIFF)][i]>=0?fire:mud);
 }
 for(i=0;i<4;i++){
  x=6+57*i;k=pg*4+i;v=WV(k);
  cv_rect(x,41,54,52,oil);
  cv_text_in(x,44,54,&AF_S,wg_labels[k],gold,oil);
  cv_text_in(x,61,54,&AF_M,wg_val(k,v,num),paper,oil);
  cv_rect(x+4,86,46,3,mud);cv_rect(x+4,86,46*v/wg_max[k],3,mint);
 }
 cv_text(6,98,&AF_S,"P",gold);cv_text(16,98,&AF_S,wg_num(num,wg_scene+1),paper);
 cv_text(38,98,&AF_S,"KEY",gold);cv_text(68,98,&AF_S,wg_num(num,WV(WG_KEY)+1),paper);
 cv_text(93,98,&AF_S,"OCT",gold);cv_text(124,98,&AF_S,wg_val(WG_OCT,WV(WG_OCT),num),paper);
 cv_text(155,98,&AF_S,WV(WG_MODE)?"ARP":"RIFF",gold);
 cv_text(194,98,&AF_S,WV(WG_MODE)?wg_val(WG_MODE,WV(WG_MODE),num):wg_num(num,WV(WG_RIFF)+1),paper);
 cv_blit(0,120);ux.mono=mono;ui.force=0;
}
