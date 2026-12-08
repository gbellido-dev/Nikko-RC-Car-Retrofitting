// RC JoyC V4.6 - mm. Parametric prototype. Y+ = top; Z+ = front.
part="assembly";
$fn=48;
W=126; H=96; R=10; wall=2.5; floor_t=2.8; Z=31; face=2.8; seam=Z-face; eps=.05;
joy_y=-12.5; joy_z=18; // V4.5: JoyC lowered 5 mm; its battery holder (15.1 below the PCB) ends 0.1 above the floor
 joy_clear=.65; joy_mount_pitch_x=28; joy_mount_pitch_y=38; joy_hole_d=1.65;
joy_hole_y=[23.5,-14.5]; joy_cap_d=16.5; joy_cap_h=4;
// V4.6: the JoyC plastic stick tops (dome + cap) are removed and replaced by thin Nikko-style levers
// on the joystick stem. joy_caps=true shows the original plastics in the mock.
// STEM DATA ARE ASSUMPTIONS: measure the bare stem (section, height) and set stem_* before printing.
joy_caps=false; pivot_z=joy_z+16.2; stem_z=joy_z+16.7; stem_hole=[3.6,2.6]; stem_depth=4.5;
lever_hub_d=9; lever_hub_h=5; lever_rod_d=5; lever_tip_d=8; lever_above=18;
// Slot acts on the rod: play across (total), travel along (each side, at skin level).
slot_play=1.2; slot_travel=6.5;
gate_width=lever_rod_d+slot_play; gate_length=lever_rod_d+2*slot_travel; gate_spacing=50;
// V4.4: closed top cover (hood). Skin top_t thick ends at top_z; stick limiters are cut in it, with
// a local pad gate_th thick around each slot. V4.6: thin levers, skin just above the lever hub.
top_z=joy_z+26; top_t=2.8; gate_th=top_t; top_chamfer=3; 
oled_y=31; oled_x=0; oled_pcb=[27.5,27.8]; oled_pitch=[23.5,23.8]; oled_window=[24.2,13.3]; oled_window_dy=2.098; oled_post_z=top_z-top_t-3.7;
enc_x=34; enc_y=31; enc_pcb_x=36; enc_mount_d=7.6; enc_clip_z=top_z-top_t-8-1.6; // encoder clamped by its nut, body against the cover inner face
 enc_pitch_x=30; enc_pitch_y=23.4;
charger_x=-37; charger_w=23.5; charger_l=19; charger_y=-35.6; charger_usb_offset=5.5;
esp_x=37; esp_w=18; esp_l=22.52; esp_y=-33.84; usb_z=8.4; usb_w=13.8; usb_h=8;
pcb_z=5.7; pcb_t=1.6; clip_y_ch=-35.6; clip_y_esp=-34;
switch_x=-36; switch_z=15.5; switch_w=19.6; switch_h=13.2; // V4.2: switch_w/h only kept for reference
// V4.2: mini toggle DPDT (MTS-202 family): panel hole, body 11.6 x 12.8, body depth 8.9 + 1.3, pins 4.
switch_hole_d=6.4; sw_body=[11.6,10.2,12.8]; sw_pins=4; ant_x=44; ant_z=13; ant_d=6.6;
case_x=55; case_y=37;
// V4.2: external 1S LiPo 603450 (52 x 35 x 6) replaces the JoyC cell. bat_t = max thickness allowed.
bat_w=35; bat_l=52; bat_t=7; bat_x=-40.1; bat_y=3.3; bat_clear=.6; bat_pad=1; bat_rib_h=4; bat_notch=14;
bat_post_x=-19.2; bat_hook_l=3.5; // V4.4: left end of the strap is a tongue under a hook on the wall (no screw)
 bat_post_d=5.6; strap_th=2.4; strap_w=7; strap_z=floor_t+bat_pad+bat_t+.5; join_z=23; insert_d=4.2; insert_depth=5.2;
module rr(w,h,r){offset(r=r)square([w-2*r,h-2*r],center=true);}
module outline(i=0){rr(W-2*i,H-2*i,max(1,R-i));}
module slab(w,h,r,t){linear_extrude(t)rr(w,h,r);}
module at(x,y,z){translate([x,y,z])children();}
module cyl(x,y,z,d,h){at(x,y,z)cylinder(d=d,h=h);}
module box(x,y,z,w,l,h){at(x,y,z)translate([-w/2,-l/2,0])cube([w,l,h]);}
module case_xy(){for(x=[-case_x,case_x],y=[-case_y,case_y])at(x,y,0)children();}
module joy_mounts(){for(x=[-joy_mount_pitch_x/2,joy_mount_pitch_x/2],dy=joy_hole_y)at(x,joy_y+dy,0)children();}
module oled_mounts(){for(x=[-oled_pitch[0]/2,oled_pitch[0]/2],y=[-oled_pitch[1]/2,oled_pitch[1]/2])at(oled_x+x,oled_y+y,0)children();}
module enc_mounts(){for(x=[-enc_pitch_x/2,enc_pitch_x/2],y=[-enc_pitch_y/2,enc_pitch_y/2])at(enc_pcb_x+x,enc_y+y,0)children();}
module joy_profile(){union(){for(x=[-33,33])translate([x,0])circle(d=40);polygon([[-33,-19.5],[-22,-19.5],[-12.5,-28.5],[12.5,-28.5],[22,-19.5],[33,-19.5],[33,19.5],[22,19.5],[12.5,28.5],[-12.5,28.5],[-22,19.5],[-33,19.5]]);}}
module pcb_cradle(x,y,w,l,cy){
 for(s=[-1,1]){
  box(x+s*(w/2-0.8),y,floor_t-eps,1.8,l-1,pcb_z-floor_t+eps);
  box(x+s*(w/2+1.05),y,floor_t-eps,1.4,l-1,pcb_z+pcb_t-floor_t+eps);
  cyl(x+s*(w/2+2.9),cy,floor_t-eps,5.4,pcb_z+pcb_t-floor_t+eps);
  box(x+s*(w/2-1.6),y+l/2+.5,floor_t-eps,3.2,1.2,pcb_z+pcb_t-floor_t+eps);
 }
}
module cable_saddle(x,y,rot=0){at(x,y,floor_t-eps)rotate([0,0,rot])for(s=[-1,1])box(s*3,0,0,1.7,7,4.2);}
// Battery bay under the left joystick, beside the charger: three low ribs (outer wall is
// the fourth side) and two posts for the printed strap. Cell on foam/double-sided pad.
module battery_bay(){
 iw=bat_w+2*bat_clear; il=bat_l+2*bat_clear; rb=1.6;
 box(bat_x+iw/2+rb/2,bat_y,floor_t-eps,rb,il+2*rb,bat_rib_h+eps);
 for(s=[-1,1])box(bat_x-2,bat_y+s*(il/2+rb/2),floor_t-eps,iw+4,rb,bat_rib_h+eps);
 cyl(bat_post_x,bat_y,floor_t-eps,bat_post_d,strap_z-floor_t+eps);
 // hook: short roof on the side wall; the strap tongue slides under it.
 box(-W/2+wall+bat_hook_l/2-eps,bat_y,strap_z+strap_th+.3,bat_hook_l+2*eps,strap_w+4,2);
}
// Origin at the screw post; the tongue reaches to 0.6 mm from the side wall, 3 mm under the hook.
module bat_strap(){L=bat_post_x-(-W/2+wall+.6);difference(){hull(){cylinder(d=strap_w,h=strap_th);box(-L+1.5,0,0,3,strap_w,strap_th);}cyl(0,0,-eps,2.4,strap_th+2*eps);}}
module base(){difference(){union(){
 difference(){linear_extrude(seam)outline();at(0,0,floor_t)linear_extrude(seam-floor_t+eps)outline(wall);}
 case_xy()at(0,0,floor_t-eps)cylinder(d=8.4,h=join_z-floor_t+eps);
 joy_mounts(){at(0,0,floor_t-eps)cylinder(d=6.2,h=joy_z-floor_t+eps);at(0,0,floor_t-eps)cylinder(d1=9,d2=6.2,h=5);}
 pcb_cradle(charger_x,charger_y,charger_w,charger_l,clip_y_ch);
 pcb_cradle(esp_x,esp_y,esp_w,esp_l,clip_y_esp);
 // Top antenna seat: 3.6 mm total wall, no long bulkhead sleeve.
 box(ant_x,H/2-wall-.45,ant_z-6,10.5,1.3,12);
 battery_bay();
 cable_saddle(-14.5,-16);cable_saddle(22,3);cable_saddle(4,27,90);
 }
 case_xy(){at(0,0,-eps)cylinder(d=3.5,h=join_z+2*eps);at(0,0,-eps)cylinder(d=6.6,h=2.05);}
 joy_mounts()at(0,0,joy_z-7)cylinder(d=joy_hole_d,h=7+eps);
 cyl(bat_post_x,bat_y,strap_z-7,1.65,7+eps);
 for(s=[-1,1]){
  cyl(charger_x+s*(charger_w/2+2.9),clip_y_ch,pcb_z+pcb_t-5,1.7,5+eps);
  cyl(esp_x+s*(esp_w/2+2.9),clip_y_esp,pcb_z+pcb_t-5,1.7,5+eps);
 }
 // Switch and two separately located USB sockets; outer side extra relief for plug moulding.
 at(switch_x,H/2+1,switch_z)rotate([90,0,0])cylinder(d=switch_hole_d,h=wall+4);
 // Wire notch in the battery bay rib facing the charger B+/B- pads.
 box(bat_x,bat_y-bat_l/2-bat_clear-.8,floor_t,bat_notch,1.8,bat_rib_h+1);
 at(ant_x,H/2+1,ant_z)rotate([90,0,0])cylinder(d=ant_d,h=wall+4);
 for(x=[charger_x+charger_usb_offset,esp_x]){
  at(x,-H/2+wall/2,usb_z)cube([usb_w,wall+2,usb_h],center=true);
  at(x,-H/2+.6,usb_z)cube([16,1.4,9.5],center=true);
 }
 // Side vent slots near charger (not over cell); no vent directly beneath battery.
 for(y=[-17,-12,-7])at(-W/2+wall/2,y,9)cube([wall+2,2.1,7],center=true);
 // Inspection opening for optional light pipe; actual LED alignment provisional.
 at(-44,-H/2+wall/2,13.8)cube([7,wall+2,3],center=true);
 // Side port markings, visible from the USB edge.
 for(i=[0,1])at(i==0?charger_x+charger_usb_offset:esp_x,-H/2+.5,18.3)rotate([90,0,0])linear_extrude(.6)text(i==0?"CHARGE":"PROG",size=3.1,halign="center",valign="center");
 // External port markings recessed in bottom face near sockets.
 for(i=[0,1])at(i==0?charger_x+charger_usb_offset:esp_x,-41,-eps)mirror([1,0,0])linear_extrude(.55+eps)text(i==0?"CHG":"PROG",size=3.5,halign="center",valign="center");
}}
// V4.4: one-piece top cover closing all electronics (Nikko-style box). Walls from the seam to top_z,
// chamfered top edge, limiters integrated in the skin, OLED posts and encoder hanging from the skin,
// M3 inserts at the foot of the four corner posts (base screws M3x25 from below, unchanged).
module hood_shell(){hull(){linear_extrude(top_z-seam-top_chamfer)outline();linear_extrude(top_z-seam)outline(top_chamfer);}}
module slot_cut(axis){
 at(0,0,-eps)linear_extrude(gate_th+2*eps)rotate([0,0,axis])capsule(gate_width,gate_length);
 for(z=[-.05,gate_th-.55])at(0,0,z)linear_extrude(.6,scale=z<0?.95:1.05)rotate([0,0,axis])capsule(z<0?gate_width+.9:gate_width,gate_length+(z<0?.9:0));
}
module front_assembled(){difference(){union(){
  difference(){at(0,0,seam)hood_shell();at(0,0,seam-eps)linear_extrude(top_z-top_t-seam+eps)outline(wall);}
  at(0,0,seam-2.15)difference(){linear_extrude(2.15+eps)outline(wall+.35);at(0,0,-eps)linear_extrude(2.15+3*eps)outline(wall+.35+1.2);}
  case_xy()at(0,0,join_z+0.12)cylinder(d=8.4,h=top_z-top_t-join_z-.12+eps);
  // limiter pads: the skin grows to gate_th around each slot.
  for(i=[0,1])at(i==0?-33:33,joy_y,top_z-gate_th)linear_extrude(gate_th-top_t+eps)rotate([0,0,i*90])capsule(gate_width+8,gate_length+8);
  oled_mounts()at(0,0,oled_post_z)cylinder(d=4.3,h=top_z-top_t-oled_post_z+eps);
  }
  for(i=[0,1])at(i==0?-33:33,joy_y,top_z-gate_th)slot_cut(i*90);
  at(oled_x,oled_y+oled_window_dy,top_z-top_t-eps)slab(oled_window[0],oled_window[1],.45,top_t+2*eps);
  oled_mounts()at(0,0,oled_post_z-eps)cylinder(d=1.65,h=top_z-top_t-oled_post_z-.25);
  // relief so the posts land on the OLED PCB corners without touching the glass.
  box(oled_x,oled_y+2,oled_post_z-eps,26.7+.6,19.26+.6,2.2+.4);
  cyl(enc_x,enc_y,top_z-top_t-eps,enc_mount_d,top_t+2*eps);
  case_xy()at(0,0,join_z+0.1)cylinder(d=insert_d,h=insert_depth+.05);
  at(-33,-41.5,top_z-.45)linear_extrude(.5)text("ESC",size=3,halign="center",valign="center");
  at(33,-41.5,top_z-.45)linear_extrude(.5)text("SERVO",size=3,halign="center",valign="center");
  at(-34,32,top_z-.45)linear_extrude(.5)text("ESP-NOW",size=4,halign="center",valign="center");
}}
module front_print(){translate([0,0,top_z])rotate([180,0,0])front_assembled();}
module capsule(w,l){hull(){for(y=[-(l-w)/2,(l-w)/2])translate([0,y])circle(d=w);}}
module pcb_clip(){difference(){hull(){cylinder(d=5.6,h=2.1);box(4,0,0,2.6,5.2,2.1);}cyl(0,0,-eps,2.2,2.1+2*eps);}}
module enc_bar(){difference(){slab(enc_pitch_x+5.4,5.2,1.2,2.5);for(s=[-1,1])cyl(s*enc_pitch_x/2,0,-eps,2.2,2.5+2*eps);}}
module knob(){difference(){union(){cylinder(d=19,h=11);for(a=[0:15:345])rotate([0,0,a])at(9.2,0,0)cylinder(d=1.6,h=10);}
 intersection(){cyl(0,0,-eps,6.2,8.5);box(-.75,0,-eps,5.3,8,8.5);}
}}
// V4.6: thin lever. Hub on the bare joystick stem, rod through the slot, round tip.
// Origin at the hub bottom (stem_z in the assembly). Prints upright, hub on the bed.
function lever_len()=top_z+lever_above-stem_z;
module lever(){difference(){union(){
  cylinder(d=lever_hub_d,h=lever_hub_h);
  at(0,0,lever_hub_h-eps)cylinder(d1=lever_hub_d,d2=lever_rod_d,h=1.5);
  cylinder(d=lever_rod_d,h=lever_len()-lever_tip_d/2);
  at(0,0,lever_len()-lever_tip_d/2)sphere(d=lever_tip_d);
 }
 at(0,0,-eps)linear_extrude(stem_depth+eps)square(stem_hole,center=true);
 at(0,0,-eps)linear_extrude(.5,scale=[stem_hole[0]/(stem_hole[0]+.8),stem_hole[1]/(stem_hole[1]+.8)])square([stem_hole[0]+.8,stem_hole[1]+.8],center=true);
}}
module lever_print(){lever();}
module levers(){for(x=[-33,33])at(x,joy_y,stem_z)lever();}
// V4.6: stem-fit test: three hubs with the socket at -0.2 / nominal / +0.2 mm.
module gauge(){for(i=[0:2]){d=(i-1)*.2;at(-12+i*12,0,0)difference(){union(){cylinder(d=lever_hub_d,h=lever_hub_h);for(k=[0:i])rotate([0,0,-90+(k-i/2)*30])at(lever_hub_d/2,0,0)cylinder(d=1.6,h=1.5);}
  at(0,0,-eps)linear_extrude(stem_depth+eps)square([stem_hole[0]+d,stem_hole[1]+d],center=true);}}}
module joy_shim(h=1){difference(){cylinder(d=6,h=h);cyl(0,0,-eps,2.3,h+2*eps);}}
module joy_gauge(){difference(){linear_extrude(2)difference(){rr(36,46,3);rr(19,31,2);}for(x=[-14,14],y=[-19,19])cyl(x,y,-eps,2.4,2+2*eps);}}
module switch_gauge(){difference(){slab(32,25,2,wall);at(0,0,-eps)cube([switch_w,switch_h,wall+2*eps],center=false);}}
module gauge_ports(){difference(){slab(60,25,2,wall);cyl(-18,0,-eps,switch_hole_d,wall+2*eps);cyl(4,0,-eps,ant_d,wall+2*eps);at(20,0,-eps)linear_extrude(wall+2*eps)square([usb_w,usb_h],center=true);}}
// Approximate envelopes are not printable geometry. Used to review packaging.
module joy_mock(){color("#1c634b")at(0,joy_y,joy_z)linear_extrude(4.5)joy_profile();color("#777777")box(0,joy_y,joy_z-15.1,19,44,15.1);for(x=[-33,33]){color("#333940")cyl(x,joy_y,joy_z+4.5,40,3.7);for(a=[0:30:330])color("#26a9ec")at(x+17*cos(a),joy_y+17*sin(a),joy_z+8.2)cylinder(d=2.5,h=.7);color("#24272d")cyl(x,joy_y,joy_z+8.2,13.5,8);if(joy_caps){color("#343942")at(x,joy_y,joy_z+16.2)scale([1,1,.62])sphere(d=25);color("#999999")cyl(x,joy_y,joy_z+24,6,6);color("#454b50")cyl(x,joy_y,joy_z+30,joy_cap_d,4);}
 else color("#999999")at(x,joy_y,pivot_z)linear_extrude(stem_z+stem_depth-pivot_z)square(stem_hole-[.1,.1],center=true);}}
module pcb_mock(x,y,w,l,usb_dx=0,kind=0){color("#24654f")box(x,y,pcb_z,w,l,pcb_t);color("#b9bfc2")box(x+usb_dx,y-l/2+2,pcb_z+pcb_t,9,7,3.2);color("#32363c")box(x,y+3,pcb_z+pcb_t,kind==0?10:12,10,kind==0?4.7:2.5);}
module oled_mock(){color("#176b83")box(oled_x,oled_y,oled_post_z-1.5,27.5,27.8,1.5);color("#151b22")box(oled_x,oled_y+2,oled_post_z,26.7,19.26,2.2);color("#35a8ce")box(oled_x,oled_y+oled_window_dy,oled_post_z+2.2,21.744,10.864,.1);}
module enc_mock(){color("#255c46")box(enc_pcb_x,enc_y,enc_clip_z,24,20,1.6);color("#a6a7a5")box(enc_x,enc_y,enc_clip_z+1.6,12,12,8);color("#999999")cyl(enc_x,enc_y,enc_clip_z+9.6,7,8);color("#b2b4b6")cyl(enc_x,enc_y,enc_clip_z+17.6,6,9);}
module hardware(){joy_mock();pcb_mock(charger_x,charger_y,charger_w,charger_l,charger_usb_offset);pcb_mock(esp_x,esp_y,esp_w,esp_l,0,1);oled_mock();enc_mock();switch_mock();color("#c6a24e")at(ant_x,H/2-7,ant_z)rotate([-90,0,0])cylinder(d=6,h=11);bat_mock();}
module switch_mock(){color("#c0392b")box(switch_x,H/2-wall-sw_body[1]/2,switch_z-sw_body[2]/2,sw_body[0],sw_body[1],sw_body[2]);color("#bbbbbb")for(i=[-1:1],j=[-1,1])box(switch_x+j*2.4,H/2-wall-sw_body[1]-sw_pins/2,switch_z+i*4.7,.8,sw_pins,.5);}
module bat_mock(){color("#c9c9c9")box(bat_x,bat_y,floor_t+bat_pad,bat_w,bat_l,bat_t);color("#2b6fb3")box(bat_x,bat_y-bat_l/2+2.5,floor_t+bat_pad,bat_w-2,5,bat_t*.6);color("#1976ba")at(bat_post_x,bat_y,strap_z)bat_strap();}
module assembly(){color("#353c45")base();hardware();color("#4d5662")front_assembled();color("#1976ba")at(enc_x,enc_y,enc_clip_z+17.9)knob();color("#2c3138")levers();color("#25282d")at(ant_x,H/2+3,ant_z)rotate([-90,0,0])cylinder(d=9,h=60);}
module interior(){color("#4d5662")base();hardware();}
module exploded(){color("#4d5662")base();hardware();color("#6b7681")at(0,0,40)front_assembled();color("#1976ba")at(enc_x,enc_y,enc_clip_z+17.9+50)knob();color("#2c3138")at(0,0,25)levers();}
if(part=="base")base();else if(part=="front")front_print();else if(part=="pcb_clip")pcb_clip();else if(part=="knob")knob();else if(part=="lever")lever_print();else if(part=="joy_shim")joy_shim();else if(part=="bat_strap")bat_strap();else if(part=="joy_gauge")joy_gauge();else if(part=="gauge")gauge();else if(part=="gauge_ports")gauge_ports();else if(part=="interior")interior();else if(part=="front_inside")front_print();else if(part=="exploded")exploded();else if(part=="fitcheck")intersection(){base();front_assembled();box(0,0,-1,W+2,H+2,seam+.98);}else assembly();
