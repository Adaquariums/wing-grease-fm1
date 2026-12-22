// SPDX-License-Identifier: GPL-3.0-only
// WING GREASE   02   /   FM-1   /   December 2026
enum {
 WG_FUZZ,WG_MUTE,WG_RUST,WG_BAND, WG_INTV,WG_TWIN,WG_PICK,WG_CAB,
 WG_ATK,WG_TAIL,WG_SAG,WG_SUB, WG_RATE,WG_VIB,WG_CHOP,WG_BUZZ,
 WG_BITS,WG_ECHO,WG_ROOM,WG_WIDE, WG_BEAT,WG_SWING,WG_FILL,WG_LEN,
 WG_MODE,WG_DIV,WG_SPAN,WG_GATE, WG_KEY,WG_SCALE,WG_OCT,WG_RIFF,
 WG_KICK,WG_SNR,WG_HAT,WG_IRON, WG_MOTOR,WG_MIX,WG_COLOR,WG_CHO,WG_N
};
typedef struct {uint8_t v[WG_N];} wg_patch;
static const uint8_t wg_max[WG_N]={
 100,100,100,100, 5,100,100,100, 100,100,100,100, 100,100,100,100,
 100,100,100,100, 17,50,100,16, 4,3,3,100, 26,4,3,17, 100,100,100,100, 5,100,100,100};
static const uint8_t wg_min[WG_N]={[WG_LEN]=3,[WG_SPAN]=1,[WG_GATE]=5};
#define WG_FIRST {{64,58,18,83, 1,34,77,61, 2,67,38,62, 33,7,0,11, 0,6,15,81, 0,3,25,16, 0,1,1,78, 4,0,1,0, 88,83,67,39, 0,0,44,0}}
static const wg_patch wg_factory[18]={
 WG_FIRST,
 {{89,88,10,87, 1,19,94,42, 0,32,69,84, 41,0,0,8, 3,0,6,59, 1,0,52,16, 0,0,1,67, 2,2,1,1, 97,87,58,25, 0,7,28,0}},
 {{42,18,41,77, 2,53,61,71, 5,83,20,45, 39,20,9,28, 19,31,38,94, 2,21,40,16, 0,1,1,88, 7,1,1,2, 84,78,69,79, 1,18,44,15}},
 {{78,65,26,89, 1,62,87,64, 0,48,44,75, 51,7,0,23, 7,0,11,80, 3,0,66,16, 0,1,1,73, 5,0,1,3, 90,86,71,41, 4,10,69,3}},
 {{96,15,51,79, 4,75,78,33, 6,98,78,90, 16,32,4,23, 22,14,32,99, 4,8,15,16, 0,1,1,97, 0,2,1,4, 99,94,45,68, 0,17,72,8}},
 {{57,46,65,74, 0,41,72,58, 3,58,17,57, 57,14,49,12, 43,40,27,80, 5,13,52,16, 3,0,2,64, 4,3,1,5, 86,74,65,95, 1,13,51,9}},
 {{83,71,37,91, 3,22,100,80, 0,37,53,60, 65,4,24,32, 14,3,14,64, 6,0,64,16, 0,0,1,58, 3,2,1,6, 84,92,74,60, 2,9,57,0}},
 {{53,28,19,81, 5,63,54,66, 9,90,27,79, 27,19,12,7, 0,26,31,95, 7,5,29,16, 0,1,2,93, 9,1,1,7, 86,83,55,30, 3,16,57,18}},
 // CURB STOMP / sub-heavy half-time mosh
 {{87,72,14,86, 1,27,98,52, 0,46,57,92, 28,3,0,7, 0,5,11,70, 8,4,36,16, 0,0,1,81, 2,0,1,8, 97,88,54,18, 0,32,67,0}},
 // HOT HONEY / tremolo garage organ
 {{39,27,5,73, 5,44,53,70, 4,82,22,54, 38,8,31,5, 0,15,20,85, 9,24,21,16, 0,1,1,89, 7,0,1,9, 86,82,67,45, 3,80,61,21}},
 // GUTTER DUB / offbeat tape bass
 {{34,47,0,83, 0,19,46,32, 4,90,49,40, 24,8,0,0, 0,70,31,69, 10,19,17,16, 0,1,1,80, 7,0,0,10, 96,79,67,51, 0,79,38,9}},
 // ZAP TRAP / high glass mallets
 {{18,33,10,81, 2,25,69,60, 1,71,38,29, 22,3,0,0, 0,40,45,70, 11,7,38,16, 0,1,1,79, 4,0,2,11, 100,78,64,36, 1,91,30,23}},
 // BONE SAW / resonant pulse and kick
 {{55,69,14,77, 0,41,94,72, 1,51,65,68, 53,4,5,8, 7,21,9,68, 12,7,24,16, 0,0,1,74, 8,2,1,12, 94,75,70,40, 2,78,61,9}},
 // NIGHT SHIFT / slow electric piano
 {{21,17,2,52, 1,53,48,48, 12,99,9,47, 21,16,11,0, 0,52,71,90, 13,20,13,16, 0,2,2,97, 9,0,1,13, 93,63,47,23, 4,86,24,35}},
 // GRILL MARK / broken industrial metal
 {{84,78,59,84, 3,64,100,58, 0,37,41,73, 70,4,14,23, 47,8,19,79, 14,0,57,16, 0,0,1,61, 1,0,1,14, 91,83,63,88, 5,46,83,4}},
 // TRASH SURF / quick surf tremolo
 {{48,32,13,77, 1,35,97,78, 1,76,19,52, 58,18,26,11, 0,29,54,97, 15,0,39,16, 0,0,1,86, 4,0,2,15, 85,90,65,53, 4,29,72,22}},
 // PIT STOP / syncopated electro
 {{30,54,15,84, 0,26,71,58, 2,72,74,76, 39,7,16,0, 12,34,22,82, 16,23,43,16, 0,1,1,69, 5,0,1,16, 94,84,72,75, 5,74,40,14}},
 // FRYER FIRE / octave hardcore finale
 {{94,51,28,90, 1,57,91,65, 1,69,49,58, 35,8,6,14, 0,10,18,90, 17,0,52,16, 0,0,1,85, 4,0,1,17, 92,82,60,49, 3,25,71,8}}
};
static volatile wg_patch wg_p=WG_FIRST;
#define WV(i) (wg_p.v[i])
static volatile int wg_bpm=168,wg_scene,wg_page,wg_cut,wg_lamp,wg_key=-1,wg_trig,wg_marker;
static volatile unsigned wg_step,wg_city,wg_hits,wg_bar;
static int wg_midi=-1,wg_vel=110;
static unsigned wg_random=719933;
static inline int wg_rand(void){
 wg_random=wg_random*1664525u+1013904223u;return (int)(wg_random>>16)-32768;
}
static const int8_t wg_line[18][16]={
// -1 rest, -2 tie. Other numbers are semitones above the played key.
 {0,-2,0,-1,3,-2,0,0,-1,0,5,-2,3,-2,1,-1},
 {0,0,-1,0,0,-1,0,-1,0,0,-1,0,6,-1,5,3},
 {0,-2,-1,7,-2,5,-1,3,0,-2,-1,3,-2,5,6,7},
 {0,-2,0,0,7,-2,7,-2,10,-2,5,5,3,-2,3,-2},
 {0,-2,-2,-2,-2,-1,1,-2,-2,-1,0,-1,6,-2,-2,-1},
 {0,-1,7,0,-1,12,-1,3,0,-1,10,7,-1,6,5,-1},
 {0,1,0,-1,6,-1,0,0,1,0,-1,6,0,-1,3,1},
 {0,-2,7,-2,12,-2,10,-2,3,-2,7,-2,5,-2,3,-2},
 {0,-1,-1,0,-2,-1,0,-1,-1,-1,1,-2,0,0,-1,-1},
 {0,-2,-1,7,10,-2,-1,12,-1,10,9,-1,7,-2,3,5},
 {0,-2,-2,-1,-1,-1,12,-1,-1,7,-2,-1,5,-2,-1,3},
 {0,-2,-1,7,-1,-1,15,-2,-2,-1,12,-1,-1,10,-1,-1},
 {0,0,-1,12,-2,0,3,-1,0,-1,7,0,1,-2,12,-1},
 {0,-2,-2,-2,7,-2,-1,14,-2,-2,-1,10,-2,-2,-2,-1},
 {0,6,-1,0,-1,1,0,-1,6,-2,0,-1,1,-1,0,6},
 {12,12,10,8,7,-2,5,7,8,7,5,3,1,-2,0,-2},
 {0,-2,-1,12,-1,0,-1,3,-2,-1,7,-1,10,-1,-1,7},
 {0,0,7,-1,0,0,10,-2,12,-2,7,7,3,-1,1,-1}};
static const uint16_t wg_kit[18][4]={
// kick, snare, sheet metal, loose chain
 {0x4349,0x1010,0x5555,0x4001},{0x1155,0x4444,0x5555,0x0101},
 {0x0921,0x1010,0x5d55,0x2041},{0x4145,0x1410,0x5555,0x1111},
 {0x0441,0x0100,0x4444,0x0041},{0x4929,0x1010,0xd6d6,0xa448},
 {0x5555,0xaaaa,0x5555,0x1111},{0x4141,0x1010,0x5555,0x0401},
 {0x3049,0x0100,0x1155,0x0401},{0x0509,0x1010,0x5555,0x2020},
 {0x0101,0x1010,0x4444,0x0040},{0x0241,0x0100,0xad55,0x0800},
 {0x1111,0x1010,0x4444,0x8080},{0x0201,0x0100,0x0444,0x4000},
 {0x8549,0x1210,0x1515,0x4a42},{0x1445,0x4110,0x5555,0x0101},
 {0x4909,0x1010,0x6566,0x2280},{0x0b33,0x4444,0x5555,0x1101}};
static const uint8_t wg_map[5][12]={
 {0,1,2,3,4,5,6,7,8,9,10,11},{0,0,2,3,3,5,5,7,8,8,10,10},
 {0,1,1,3,3,5,6,7,8,8,10,10},{0,0,3,3,5,5,6,7,7,10,10,10},
 {0,0,2,2,4,4,6,6,8,8,10,10}};
static int wg_pitch(int note){
 int t=note%12;
 return clamp(note-t+wg_map[WV(WG_SCALE)][t],24,88);
}
// Three continuously damped, fractionally tuned strings. Delay lengths are Q12 samples.
static const unsigned wg_period[65]={5523424,5213418,4920811,4644627,4383944,4137892,3905650,3686443,3479539,3284247,3099917,2925932,2761712,2606709,2460405,2322314,2191972,2068946,1952825,1843221,1739769,1642124,1549958,1462966,1380856,1303354,1230203,1161157,1095986,1034473,976413,921611,869885,821062,774979,731483,690428,651677,615101,580578,547993,517237,488206,460805,434942,410531,387490,365741,345214,325839,307551,290289,273997,258618,244103,230403,217471,205265,193745,182871,172607,162919,153775,145145,136998};
typedef struct {int16_t ring[2048]; unsigned wr,period;int prev,delay,ex,age;} wg_string;
static wg_string wg_strings[3];
static unsigned wg_base,wg_counter,wg_limit,wg_bend;
static int wg_env,wg_amp,wg_gate,wg_note,wg_lastcut,wg_crash;
static int wg_dr[4],wg_snap,wg_snAge,wg_open;
static void wg_strike(int key,int velocity){
 static const int offsets[6]={0,7,12,6,1,5};
 int i,note=wg_pitch(key);
 wg_note=note;
 wg_base=2147483648u/(wg_period[note-24]>>6);
 for(i=0;i<3;i++){
  wg_string *s=wg_strings+i;
  int of=i==1?offsets[WV(WG_INTV)]:i==2?12:0;
  int d=wg_period[clamp(note+of-24,0,64)];
  if(i)d+=((d>>10)*(int)WV(WG_TWIN)*(i==1?1:-1))>>4;
  s->period=(unsigned)d;
  s->delay=i*(7+(100-WV(WG_PICK))/2);
  s->age=0;s->ex=(d+2048)>>12;
 }
 wg_gate=1;wg_env=32760;wg_amp=velocity*250;wg_bend=31000;
}
static inline int wg_string_tick(wg_string *s,int bend,int damping,int sustain,int pick,int noise){
 int d=(int)s->period+(((int)s->period>>10)*bend>>5)-2048;
 unsigned index=s->wr-((unsigned)d>>12);
 int x=s->ring[index&2047],y=s->ring[(index-1)&2047];
 int a=x+(((y-x)*(d&4095))>>12);
 int b=a+mulq15(s->prev-a,damping);s->prev=a;
 int z=mulq15(b,sustain);
 if(s->delay)s->delay--;
 else if(s->age<s->ex){
  // Seed the loop over one period, with a pick edge followed by a ramp.
  int p=(s->age++*32768)/s->ex;
  int wave=p<5600? p*5-14000 : 14000-(p-5600);
  z=wave+((noise*pick)>>9)+(z>>3);
 }
 s->ring[s->wr++&2047]=(int16_t)z;
 return z;
}
static int wg_sat(int x){
 int a=clamp(x,-24576,24576);
 return a-(((a*a)>>15)*a>>16);
}
static void wg_clock(void){
 static const uint8_t rates[]={1,2,3,4};
 static const int8_t intervals[4][4]={{0,3,7,10},{0,4,7,12},{0,3,6,10},{0,5,6,7}};
 unsigned step=wg_step,bit=1u<<step,k;
 int roll=wg_cut,fill=(wg_bar&3)==3&&step>=12&&WV(WG_FILL)>0;
 int chord=WV(WG_MODE),div=rates[WV(WG_DIV)],riff=WV(WG_RIFF);
 int v=wg_line[riff][step],root=(wg_midi>=0?wg_midi:24+WV(WG_KEY)+12*WV(WG_OCT));
 int drum=WV(WG_BEAT),accent=!(step&3);
 int ghost=(wg_rand()+32768)*100/65536<WV(WG_FILL);
 wg_marker=step;wg_hits++;wg_lamp=accent?92:38;
 for(k=0;k<4;k++){
  if(wg_kit[drum][k]&bit){
   wg_dr[k]=(accent||k==1||k==0?31300:22400)+(wg_rand()>>5);
   if(k==1)wg_snAge=0;
   if(k==2)wg_open=(step==14||step==6)&&(drum==9||drum==10||drum==12||drum==15||drum==16);
   if(k==0){wg_snap=32767;wg_dr[k]=31900;}
  }
 }
 if(roll|| (fill&&ghost)){wg_snAge=0;wg_dr[1]=(step&1)?17900:30400;wg_dr[3]=22000;}
 if(ghost&&step%4==3)wg_dr[2]=15400;
 if(!roll&&wg_lastcut){wg_crash=31200;wg_dr[0]=31000;wg_snap=32767;}
 wg_lastcut=roll;
 if(chord){
  unsigned a=(wg_bar*WV(WG_LEN)+step)/div;int span=WV(WG_SPAN)*4;
  if((wg_bar*WV(WG_LEN)+step)%div==0){
   int q=a%span;
   if(chord==2)q=span-1-q;
   if(chord==3){q=a%(span*2-2);if(q>=span)q=span*2-2-q;}
   if(chord==4)q=(wg_rand()+32768)%span;
   v=intervals[riff%4][q%4]+12*(q/4);
  }else v=-2;
 }
 if(roll||v==-1)wg_gate=0;
 if(!roll&&v>=0){
  int turn=(!chord&&(wg_bar&3)==3&&step>=12&&ghost)?5:0;
  int dur=chord?div:1;
  if(!chord)while(step+dur<WV(WG_LEN)&&wg_line[riff][step+dur]==-2)dur++;
  wg_strike(root+v+turn,wg_midi>=0?wg_vel:accent?126:103+(wg_rand()>>12));
  wg_limit=(unsigned)(6615*WV(WG_GATE)*dur);
 }
 wg_step++;if(wg_step>=WV(WG_LEN)){wg_step=0;wg_bar++;}
}
// Six pitched colors. Phase modulation avoids a hard-edged digital saw.
static inline int wg_color(int mode,unsigned sub,int tone,int env,int edge){
 unsigned ph=sub*2u;
 int root=osc_sine(ph),oct=osc_sine(ph*2u),mod,body;
 switch(mode){
 case 0: // DUB: octave bass, increasingly fuzzy as the color opens
  return wg_sat((osc_sine(sub)*(tone+42))>>6)*3/4+(root>>2)+(osc_sine(sub*3u)>>3);
 case 1: // BELL: struck inharmonic pair
  mod=mulq15(osc_sine(ph*3u+sub),env);
  body=osc_sine(ph+(unsigned)mod*(4800+tone*320u));
  return (body>>1)+(osc_sine(ph*5u)>>3);
 case 2: // ACID: the resonant sweep closes after every attack
  mod=mulq15(root,(env>>2)+(edge>>1)+3600);
  return wg_sat(osc_sine(ph+(unsigned)mod*(tone*635u+19000u)));
 case 3: // KEYS: drawbar stack
  return (root>>1)+(oct*tone>>9)+(osc_sine(ph*3u)>>3)+(osc_sine(ph*4u)*tone>>10);
 case 4: // TINE: bright hammer and a rounded fundamental
  mod=mulq15(osc_sine(ph*4u),edge+(env>>3));
  return (osc_sine(ph+(unsigned)mod*(16000u+tone*1000u))>>1)+(oct>>3);
 default: // RING: carrier multiplied by a second resonator
  mod=osc_sine(ph*2u+(unsigned)oct*(3000+tone*270u));
  return (mulq15(root,mod)>>1)+(root>>2);
 }
}
static void wg_render(unsigned n){
 static unsigned active,kp,sp,hp,ip,ip2,sub,feed,lfo;
 static int head,cab1,cab2,sl,sr,dc1,dc2,air,hatprev,level,hum;
 unsigned i;
 int held=wg_key>=0||wg_midi>=0,playing=song.playing;
 int bite=WV(WG_PICK),palm=WV(WG_MUTE),fuzz=WV(WG_FUZZ),rust=WV(WG_RUST);
 int cab=4400+WV(WG_CAB)*138,drive=14+fuzz*fuzz/38;
 int vib=mulq15(osc_sine(lfo),WV(WG_VIB)*9);
 int trem=32767-(((32767-osc_sine(lfo))*WV(WG_CHOP))>>8);
 int damp=13300+palm*135-bite*74;
 int retain=32744-((palm*palm)>>3)-(100-WV(WG_TAIL))*3;
 int room=WV(WG_ROOM)*265,echo=WV(WG_ECHO)*204,side=WV(WG_WIDE)*168;
 int crush=WV(WG_BITS)/8;
 static int lastIn,lastSide,blend,smooth,slop,drumLP,sizzle,snareLP,smGain;
 int tone=WV(WG_COLOR),model=WV(WG_MOTOR),cho=WV(WG_CHO)*150;
 int target=WV(WG_MIX)*327;
 int rise=1+3000/(4+WV(WG_ATK)*3);
 int fall=1000+WV(WG_TAIL)*91;
 int hatDecay=520+WV(WG_HAT)*4,tail=1740+WV(WG_ROOM)*13;
 int kit=WV(WG_BEAT);
 int bass=kit==10||kit==11||kit==16;
 int kickTail=bass?5980:kit==6||kit==17?2510:3560;
 int clap=kit==9||kit==11||kit==12||kit==16;
 if(kit==13)tail=3040;
 if(kit==10)tail=854;
 if(kit==8||kit==14)tail=1470;
 if(wg_open)hatDecay=2540;
 if(kit==2||kit==15)hatDecay+=520;
 blend+=(target-blend)/6;if(target-blend<6&&blend-target<6)blend=target;
 lfo+=n*(16000u+WV(WG_RATE)*12400u);
 song.g[G_BPM]=wg_bpm;
 if(playing&&!active){wg_counter=0;wg_step=wg_bar=wg_hits=0;wg_lastcut=0;wg_clock();}
 if(!playing){
  if(active)wg_gate=0;
  if(wg_trig||(active&&held)){
   wg_strike(wg_midi>=0?wg_midi:24+12*WV(WG_OCT)+(wg_key<0?WV(WG_KEY):wg_key),wg_midi>=0?wg_vel:118);
  }else if(!held)wg_gate=0;
 }else{
  int sw=WV(WG_SWING)*3600;
  unsigned threshold=661500+((wg_hits&1)?sw:-sw);
  if(wg_counter>=threshold){wg_counter-=threshold;wg_clock();}
  wg_counter+=n*wg_bpm;
  if(wg_limit>n*wg_bpm)wg_limit-=n*wg_bpm;else wg_gate=0;
 }
 wg_trig=0;active=playing;
 if(wg_lamp)wg_lamp--;
 if(wg_cut)wg_gate=0;
 for(i=0;i<n;i++){
  int noise=wg_rand(),hi=noise-hatprev;
  int bend=vib-((wg_bend*bite)>>13),a,b,c,amp,outL,outR,low,kick,sn,hat,metal,drums,mono,squeal;
  int sag=32767-((wg_dr[0]*WV(WG_SAG))>>8);
  int mask=(1<<crush)-1;
  hatprev=noise;air+=(noise-air)>>2;
  a=wg_string_tick(wg_strings,bend,damp,retain,bite,noise);
  b=wg_string_tick(wg_strings+1,bend,damp,retain,bite,wg_rand());
  c=wg_string_tick(wg_strings+2,bend,damp,retain,bite,wg_rand());
  wg_bend-=(wg_bend+459)/460;
  if(wg_gate){
   if(level<wg_amp)level+=rise;else level-=(level-wg_amp+31)>>5;
   if(!(i&3))wg_env-=(wg_env+fall-1)/fall;
  }else{level-=(level+157)/158;wg_env-=(wg_env+399)/400;}

  amp=mulq15(mulq15(level,wg_env),mulq15(trem,sag));
  sub+=wg_base<<6;
  feed+=wg_base*(1079+rust);
  squeal=mulq15(osc_sine(feed+(unsigned)(a*29000)),rust*rust);
  hum=mulq15(noise-air,WV(WG_BUZZ)*21);
  mono=a+(b*11>>4)+(c>>2)+squeal+hum;
  dc1+=(mono-dc1)>>6;
  // Two evaluations per sample soften the corners before the cab filters.
  smGain+=((drive<<7)-smGain)>>7;
  {int now=((mono-dc1)*(smGain>>7))>>5;
   head=(wg_sat(now)+wg_sat((now+lastIn)>>1))>>1;lastIn=now;}
  head=(head&~mask);
  cab1+=mulq15(head-cab1,cab);cab2+=mulq15(cab1-cab2,cab);
  dc2+=(cab2-dc2)>>7;
  {int now=((a-b)*(smGain>>7))>>6;
   int wide=(wg_sat(now)+wg_sat((lastSide+now)>>1))>>1;lastSide=now;
   sl+=mulq15(wide-sl,cab);}
  sr+=mulq15(sl-sr,cab);
  low=mulq15(osc_sine(sub),WV(WG_SUB)*119);
  {
   int g=cab2-dc2;
   int color=wg_color(model,sub,tone,wg_env,wg_bend);
   smooth+=mulq15(color-smooth,12400+tone*141);
   mono=mulq15(g+mulq15(smooth-g,blend)+low,amp);
   sr=clamp(sr,-21500,21500);
  }
  {int w=mulq15(mulq15(sr,side),mulq15(amp,32767-(blend*3>>2)));
   outL=mono+w;outR=mono-w;}
  if(wg_snap==32767)kp=0;
  kp+=(bass?4030000u:4890000u)+wg_snap*(bass?382u:463u);
  sp+=(kit==14?22400000u:kit==13?14900000u:kit==10?40000000u:kit==8?16300000u:17500000u)+wg_dr[1]*163u;
  hp+=586000000u;ip+=79600000u;ip2+=135780000u;
  kick=mulq15(osc_sine(kp)>>1,wg_dr[0])+mulq15(noise>>(bass?5:4),wg_snap);
  snareLP+=(air-snareLP)>>4;
  sizzle+=(hi-sizzle)>>1;
  sn=mulq15((osc_sine(sp)>>2)+(osc_sine(sp*2)>>4)+air-snareLP+(noise>>4),wg_dr[1]);
  if(kit==10)sn=mulq15((osc_sine(sp)>>1)+(osc_sine(sp*3u)>>3)+(air>>1),wg_dr[1]);
  if(kit==13)sn=mulq15((air-snareLP)+(sizzle>>3),wg_dr[1]);
  if(clap){
   int a1=(wg_snAge<128|| (wg_snAge>=359&&wg_snAge<494)||wg_snAge>785)?wg_dr[1]:wg_dr[1]>>2;
   sn=mulq15(air-snareLP+(air>>1)+(noise>>3)+(osc_sine(sp)>>4),a1);
  }
  if(wg_snAge<1024)wg_snAge++;
  hat=mulq15((sizzle>>2)+(osc_sine(hp+(unsigned)(noise*9400))>>4),wg_dr[2]);
  metal=mulq15((osc_sine(ip)>>3)+(osc_sine(ip2)>>3)+(hi>>4),wg_dr[3])+mulq15(hi>>3,wg_crash);
  if(kit==13||kit==10||kit==8)metal=mulq15((osc_sine(ip)>>3)+(hi>>5),wg_dr[3])+mulq15(hi>>3,wg_crash);
  wg_snap-=(wg_snap+319)/320;wg_dr[0]-=(wg_dr[0]+kickTail-1)/kickTail;
  wg_dr[1]-=(wg_dr[1]+tail-1)/tail;wg_dr[2]-=(wg_dr[2]+hatDecay-1)/hatDecay;
  wg_dr[3]-=(wg_dr[3]+1859)/1860;wg_crash-=(wg_crash+8219)/8220;
  drums=(kick*WV(WG_KICK)+sn*WV(WG_SNR)+hat*WV(WG_HAT)+metal*WV(WG_IRON))>>6;
  drumLP+=(drums-drumLP)>>1;
  slop+=((WV(WG_BAND)*312)-slop)/80;if(!WV(WG_BAND)&&slop<80)slop=0;
  drums=mulq15((drums+drumLP)>>1,slop);
  mix_l[i]=outL+drums;mix_r[i]=outR+drums;
  send_c[i]=mulq15(mono,cho);send_d[i]=mulq15(mono,echo);
  send_r[i]=mulq15(mono+(drums>>1),room);
 }
}
