# SPDX-License-Identifier: GPL-3.0-only
from pathlib import Path
import sys,shutil
p=Path(sys.argv[1])/'firmware/src'
root=Path(__file__).resolve().parent
for f in ('yard.h','dash.h','runner.h'):shutil.copyfile(root/f,p/f)
def edit(file,a,b,c):
 path=p/file
 s=path.read_text(encoding='utf8')
 i=s.index(a);j=s.index(b,i+len(a)) if b else len(s)
 path.write_text(s[:i]+c+s[j:],encoding='utf8')
local='dream.h' in (p/'fx.c').read_text(encoding='utf8')
edit('fx.c','#include "dream.h"' if local else 'static void mix_block(int32_t *out, uint32_t n)','    fx_buses(send_c, send_d, send_r, wet, n);','''#include "yard.h"
static void mix_block(int32_t *out, uint32_t n)
{
    uint32_t i;
    int perf=0;
    int32_t mg=fx_usb_fixed?MASTER_FULL:(int32_t)song.master_q12;
    events_block(n);
    wg_render(n);
''')
edit('seq.c','static void events_block(uint32_t n)',None,'''static void events_block(uint32_t n)
{
    uint8_t req=transport_req;
    unsigned left=MQ;
    (void)n;
    if(midi_in_overflow){mi_r=mi_w;midi_in_overflow=0;wg_midi=-1;}
    while(mi_r!=mi_w && left--){
        unsigned pkt=midi_in_q[mi_r%MQ],st=(pkt>>8)&255,a=(pkt>>16)&127,b=pkt>>24;
        mi_r++;
        if(st==0xfa||st==0xfb)req=1;
        if(st==0xfc)req=2;
        if(st==0x90&&b){wg_midi=a;wg_vel=b;wg_trig=1;}
        if((st==0x80||(st==0x90&&!b))&&wg_midi==(int)a)wg_midi=-1;
        if(st==0xb0){
          if(a==123||a==120)wg_midi=-1;
          if(a>=20&&a<=23)WV(a-20)=b*100/127;
        }
    }
    if(req){song.playing=req==2?0:1;transport_req=0;}
    if(song.playing)song.tick++;
}
''')
edit('ui_draw.c','#include "sky.h"' if local else 'static void ui_draw_page(uint32_t counting);','static void ui_draw(void)','''#include "dash.h"
static void ui_draw_page(uint32_t counting);
''')
edit('ui_draw.c','    if(ui.uboot) ui_draw_page(counting);' if local else '    ui_draw_page(counting);','    scr_shown();','''    if(ui.uboot) ui_draw_page(counting);
    else if(ui.force || !(ui.frame&1u)) wg_draw();
''')
edit('ui_input.c','    nr_controls(pressed,notes);' if local else '    if (mom.n && !mom_down()) {                         /* MOMENTARY: LFO let go','    home = btn_hold(&ui.home_t0, B_HOME, now, 1);','''    wg_controls(pressed,notes);
    return;
''')
edit('ui_input.c','    if (!ui.layer || FAM_BTN[fam] != layer_btn())','    g = !keys_map ? 0u : grid_on()', '''    (void)fam;
    led_put(nl,panel.btn[wg_buttons[wg_page]],1);
    if(wg_cut)led_put(nl,panel.btn[B_REC],1);
    if(WV(WG_MODE)&&wg_lamp)led_put(nl,panel.btn[B_ARP],1);
    c=fm1_in.notes; br=0; keys_map=0;
    if(song.playing)c|=1u<<wg_marker;
''')
print('WING GREASE / FM-1 performance firmware installed in source tree')


# Wing Grease listing identity and FM-1 1 MiB flash revisions.
def wg_product(tree):
    for name in ['firmware/src/felucca.c','firmware/loader/loader.c','tools/build.py','tools/fm1pkg_make.py']:
        path=tree/name
        data=path.read_text()
        assert 'FM-1_900' in data
        data=data.replace('FM-1_900','FM-1_67492102').replace('PRODUCT = "FM-1_9" + m[1] + m[2]', 'PRODUCT = "FM-1_67492102"')
        data=data.replace('release builds are FM-1_9XY','Wing Grease stable ID').replace('identity FM-1_9XY,','identity FM-1_67492102,')
        path.write_bytes(data.encode())
    path=tree/'firmware/src/project.c'
    data=path.read_text()
    before='flash_ok = FL_FAR(fl_jedec_ram)() == 0x856014u;'
    assert data.count(before)==1
    path.write_bytes(data.replace(before,'uint32_t wg_jedec = FL_FAR(fl_jedec_ram)();\n    flash_ok = (wg_jedec == 0x856014u || wg_jedec == 0xB36014u);').encode())
wg_product(p.parents[1])
