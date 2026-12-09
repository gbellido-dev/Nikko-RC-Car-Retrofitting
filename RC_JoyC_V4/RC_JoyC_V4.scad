// RC JoyC V5.2 - mm. Parametric prototype. Y+ = top; Z+ = front.
// V5 "slim": JoyC almost on the floor (its battery holder desoldered), battery / charger / ESP32 moved
// to the upper band, OLED between the levers. Body top_z thick, two raised pods over the levers.
// V4.7: no encoder, the levers drive the menus.
part="assembly";
$fn=48;
W=126; H=102; R=10; wall=2.5; floor_t=2.8; eps=.05;
// JoyC: holder removed, PCB joy_under above the floor (through-hole pins). Bottom edge 0.5 from the wall.
joy_under=3.5; joy_z=floor_t+joy_under; joy_y=-H/2+wall+.5+28.5; joy_holder=false;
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
// Cover: flat deck at top_z, two round pods (pod_d) over the levers up to pod_z, slots in the pods.
top_z=25; top_t=2.8; gate_th=top_t; top_chamfer=3; pod_z=joy_z+26; pod_d=36; pod_ch=2;
seam=19; // base / cover joint (above switch body and antenna seat)
// Charger (left) and ESP32 (right) in the upper band, USB-C through the side walls.
charger_w=23.5; charger_l=19; charger_usb_offset=5.5; charger_x=-W/2+wall+.4+charger_l/2; charger_y=16;
esp_w=18; esp_l=22.52; esp_x=W/2-wall-.4-esp_l/2; esp_y=14; usb_z=8.4; usb_w=13.8; usb_h=8;
pcb_z=5.7; pcb_t=1.6;
switch_x=-44; switch_z=10; switch_w=19.6; switch_h=13.2; // switch_w/h only kept for reference
// Mini toggle DPDT (MTS-202 family): panel hole, body 11.6 x 12.8, body depth 8.9 + 1.3, pins 4.
switch_hole_d=6.4; sw_body=[11.6,10.2,12.8]; sw_pins=4; ant_x=44; ant_z=10; ant_d=6.6;
case_x=55; case_y=H/2-11;
// External 1S LiPo 603450 (52 x 35 x 6), long side along X in the upper band, tabs towards the charger.
bat_w=35; bat_l=52; bat_t=7; bat_clear=.6; bat_pad=1; bat_rib_h=4; bat_notch=14; bat_rb=1.6;
bat_x=0; bat_y0=joy_y+28.5+.6+bat_rb; bat_y=bat_y0+(bat_w+2*bat_clear)/2;
bat_post_x=(bat_l+2*bat_clear)/2+bat_rb+3.1;
// V5.1: OLED above the battery, under its own raised bezel (oled_top), window with rounded edges.
oled_y=bat_y; oled_x=0; oled_pcb=[27.5,27.8]; oled_pitch=[23.5,23.8]; oled_window=[24.2,13.3]; oled_window_dy=2.098;
oled_top=28; oled_pod=[34,34.5]; oled_pod_r=5;
// V5.2: rounded edges (radii) instead of chamfers.
top_round=3; pod_round=2.5; oled_round=1.5; pod_fillet=2; slot_round=1; base_round=1.5; win_r=2; win_fillet=1.6; oled_post_z=oled_top-top_t-3.7;
 bat_post_d=5.6; strap_th=2.4; strap_w=7; strap_z=floor_t+bat_pad+bat_t+.5; join_z=seam-2.27; // cover posts start level with its lip (both on the print bed) insert_d=4.2; insert_depth=5.2;
module rr(w,h,r){offset(r=r)square([w-2*r,h-2*r],center=true);}
module outline(i=0){rr(W-2*i,H-2*i,max(1,R-i));}
module slab(w,h,r,t){linear_extrude(t)rr(w,h,r);}
module at(x,y,z){translate([x,y,z])children();}
module cyl(x,y,z,d,h){at(x,y,z)cylinder(d=d,h=h);}
module box(x,y,z,w,l,h){at(x,y,z)translate([-w/2,-l/2,0])cube([w,l,h]);}
module case_xy(){for(x=[-case_x,case_x],y=[-case_y,case_y])at(x,y,0)children();}
module joy_mounts(){for(x=[-joy_mount_pitch_x/2,joy_mount_pitch_x/2],dy=joy_hole_y)at(x,joy_y+dy,0)children();}
module oled_mounts(){for(x=[-oled_pitch[0]/2,oled_pitch[0]/2],y=[-oled_pitch[1]/2,oled_pitch[1]/2])at(oled_x+x,oled_y+y,0)children();}
module joy_profile(){union(){for(x=[-33,33])translate([x,0])circle(d=40);polygon([[-33,-19.5],[-22,-19.5],[-12.5,-28.5],[12.5,-28.5],[22,-19.5],[33,-19.5],[33,19.5],[22,19.5],[12.5,28.5],[-12.5,28.5],[-22,19.5],[-33,19.5]]);}}
module pcb_cradle(x,y,w,l,cy){
 for(s=[-1,1]){
  box(x+s*(w/2-0.8),y,floor_t-eps,1.8,l-1,pcb_z-floor_t+eps);
  box(x+s*(w/2+1.05),y,floor_t-eps,1.4,l-1,pcb_z+pcb_t-floor_t+eps);
  cyl(x+s*(w/2+2.9),cy,floor_t-eps,5.4,pcb_z+pcb_t-floor_t+eps);
  box(x+s*(w/2-1.6),y+l/2+.6,floor_t-eps,3.2,1.2,pcb_z+pcb_t-floor_t+eps);
 }
}
// Battery bay in the upper band: four low ribs, two posts for the printed strap. Cell on a foam pad.
module battery_bay(){
 iw=bat_l+2*bat_clear; il=bat_w+2*bat_clear; rb=bat_rb;
 for(s=[-1,1]){box(bat_x+s*(iw/2+rb/2),bat_y,floor_t-eps,rb,il+2*rb,bat_rib_h+eps);
  box(bat_x,bat_y+s*(il/2+rb/2),floor_t-eps,iw+2*rb,rb,bat_rib_h+eps);
  cyl(bat_x+s*bat_post_x,bat_y,floor_t-eps,bat_post_d,strap_z-floor_t+eps);}
}
module bat_strap(){p=2*bat_post_x;difference(){hull(){for(x=[0,p])cyl(x,0,0,strap_w,strap_th);}for(x=[0,p])cyl(x,0,-eps,2.4,strap_th+2*eps);}}
// Rotated board frames: charger USB to the left wall, ESP32 USB to the right wall.
module ch_frame(){at(charger_x,charger_y,0)rotate([0,0,-90])children();}
module esp_frame(){at(esp_x,esp_y,0)rotate([0,0,90])children();}
module base(){difference(){union(){
 difference(){at(0,0,seam)mirror([0,0,1])rtop(seam,base_round,6)outline();at(0,0,floor_t)linear_extrude(seam-floor_t+eps)outline(wall);}
 case_xy()at(0,0,floor_t-eps)cylinder(d=8.4,h=join_z-floor_t+eps);
 joy_mounts(){at(0,0,floor_t-eps)cylinder(d=6.2,h=joy_z-floor_t+eps);at(0,0,floor_t-eps)cylinder(d1=9,d2=6.2,h=joy_z-floor_t);}
 ch_frame()pcb_cradle(0,0,charger_w,charger_l,0);
 esp_frame()pcb_cradle(0,0,esp_w,esp_l,0);
 // Top antenna seat: 3.6 mm total wall.
 box(ant_x,H/2-wall-.45,ant_z-6,10.5,1.3,12);
 battery_bay();
 }
 case_xy(){at(0,0,-eps)cylinder(d=3.5,h=join_z+2*eps);at(0,0,-eps)cylinder(d=6.6,h=2.05);}
 joy_mounts()at(0,0,.6)cylinder(d=joy_hole_d,h=joy_z);
 for(s=[-1,1])cyl(bat_x+s*bat_post_x,bat_y,strap_z-7,1.65,7+eps);
 for(s=[-1,1]){ch_frame()cyl(s*(charger_w/2+2.9),0,pcb_z+pcb_t-5,1.7,5+eps);esp_frame()cyl(s*(esp_w/2+2.9),0,pcb_z+pcb_t-5,1.7,5+eps);}
 at(switch_x,H/2+1,switch_z)rotate([90,0,0])cylinder(d=switch_hole_d,h=wall+4);
 at(ant_x,H/2+1,ant_z)rotate([90,0,0])cylinder(d=ant_d,h=wall+4);
 // Wire notch in the battery rib facing the charger.
 box(bat_x-(bat_l/2+bat_clear+bat_rb/2),bat_y-8,floor_t,bat_rb+1,bat_notch,bat_rib_h+1);
 // USB-C through the side walls, with outer relief for the plug moulding.
 for(i=[0,1]){x=i==0?-W/2:W/2;y=i==0?charger_y-charger_usb_offset:esp_y;
  at(x+(i==0?1:-1)*wall/2,y,usb_z)cube([wall+2,usb_w,usb_h],center=true);
  at(x+(i==0?1:-1)*.6,y,usb_z)cube([1.4,16,9.5],center=true);
  at(x+(i==0?.3:-.3),y,usb_z+7.2)rotate([90,0,i==0?-90:90])linear_extrude(1.2,center=true)text(i==0?"CHARGE":"PROG",size=2.8,halign="center",valign="center");
  at(i==0?-50:50,y,-eps)mirror([1,0,0])linear_extrude(.55+eps)text(i==0?"CHG":"PROG",size=3.5,halign="center",valign="center");}
 // Vent slots beside the charger; inspection opening for an optional light pipe (LED position provisional).
 for(y=[20,24,28])at(-W/2+wall/2,y,9)cube([wall+2,2.1,7],center=true);
 at(-W/2+wall/2,charger_y-charger_usb_offset+10,13.8)cube([wall+2,4,2.4],center=true);
}}
// One-piece cover: flat deck with chamfered edge, two raised pods over the levers (slots in the pods),
// OLED posts hanging from the deck, M3 inserts at the foot of the four corner posts (M3x18 from below).
module hood_shell(){rtop(top_z-seam,top_round,10)outline();}
module pod(){rtop(pod_z-top_z,pod_round)circle(d=pod_d,$fn=96);rfoot(pod_fillet)circle(d=pod_d,$fn=96);}
// Convex 2D profile extruded to h with a quarter-round of radius rd on its top edge.
module rtop(h,rd,n=8){hull(){linear_extrude(h-rd)children();for(i=[1:n]){a=90*i/n;at(0,0,h-rd+rd*sin(a)-.01)linear_extrude(.01)offset(delta=-(rd-rd*cos(a)))children();}}}
// Concave fillet of radius rd at the foot of a convex 2D profile standing on z=0.
module rfoot(rd,n=6){for(i=[0:n-1])hull(){for(k=[i,i+1]){z=rd*k/n;at(0,0,z)linear_extrude(.01)offset(delta=rd-sqrt(rd*rd-(rd-z)*(rd-z)))children();}}}
module oled_pod(){rtop(oled_top-top_z,oled_round)rr(oled_pod[0],oled_pod[1],oled_pod_r);rfoot(pod_fillet)rr(oled_pod[0],oled_pod[1],oled_pod_r);}
// Window: rounded corners (win_r) and a quarter-round edge (win_fillet) on the outer face. Origin: outer face.
module oled_window_cut(){n=8;
 at(0,0,-top_t-eps)linear_extrude(top_t+2*eps)rr(oled_window[0],oled_window[1],win_r);
 for(i=[0:n-1])hull(){for(k=[i,i+1]){d=win_fillet*k/n;o=win_fillet-sqrt(win_fillet*win_fillet-(win_fillet-d)*(win_fillet-d));
  at(0,0,-d-eps)linear_extrude(.01)rr(oled_window[0]+2*o,oled_window[1]+2*o,win_r+o);}}
 at(0,0,-eps)linear_extrude(1)rr(oled_window[0]+2*win_fillet,oled_window[1]+2*win_fillet,win_r+win_fillet);
}
module slot_cut(axis){
 at(0,0,-eps)linear_extrude(gate_th+2*eps)rotate([0,0,axis])capsule(gate_width,gate_length);
 at(0,0,-.05)linear_extrude(.6,scale=.95)rotate([0,0,axis])capsule(gate_width+.9,gate_length+.9);
 // rounded outer edge of the slot
 for(i=[0:5])hull(){for(k=[i,i+1]){d=slot_round*k/6;o=slot_round-sqrt(slot_round*slot_round-(slot_round-d)*(slot_round-d));
  at(0,0,gate_th-d)linear_extrude(.01)rotate([0,0,axis])capsule(gate_width+2*o,gate_length+2*o);}}
 at(0,0,gate_th-eps)linear_extrude(1)rotate([0,0,axis])capsule(gate_width+2*slot_round,gate_length+2*slot_round);
}
module front_assembled(){difference(){union(){
  difference(){at(0,0,seam)hood_shell();at(0,0,seam-eps)linear_extrude(top_z-top_t-seam+eps)outline(wall);}
  for(x=[-33,33])at(x,joy_y,top_z-eps)pod();
  at(oled_x,oled_y,top_z-eps)oled_pod();
  at(0,0,seam-2.15)difference(){linear_extrude(2.15+eps)outline(wall+.35);at(0,0,-eps)linear_extrude(2.15+3*eps)outline(wall+.35+1.2);}
  case_xy()at(0,0,join_z+0.12)cylinder(d=8.4,h=top_z-top_t-join_z-.12+eps);
  oled_mounts()at(0,0,oled_post_z)cylinder(d=4.3,h=oled_top-top_t-oled_post_z+eps);
  }
  for(x=[-33,33])at(x,joy_y,top_z-top_t-eps)cylinder(d=pod_d-2*wall,h=pod_z-top_t-top_z+top_t+eps);
  for(i=[0,1])at(i==0?-33:33,joy_y,pod_z-gate_th)slot_cut(i*90);
  difference(){at(oled_x,oled_y,top_z-top_t-eps)linear_extrude(oled_top-top_z+eps)rr(oled_pod[0]-2*wall,oled_pod[1]-2*wall,max(1,oled_pod_r-wall));oled_mounts()cylinder(d=4.3,h=oled_top);}
  at(oled_x,oled_y+oled_window_dy,oled_top)oled_window_cut();
  oled_mounts()at(0,0,oled_post_z-eps)cylinder(d=1.65,h=oled_top-top_t-oled_post_z-.25);
  // relief so the posts land on the OLED PCB corners without touching the glass.
  box(oled_x,oled_y+2,oled_post_z-eps,26.7+.6,19.26+.6,2.2+.4);
  case_xy()at(0,0,join_z+0.1)cylinder(d=insert_d,h=insert_depth+.05);
}}
// V5: printed outer face UP, standing on the lip and the four posts; short supports only inside.
module front_print(){translate([0,0,-(seam-2.15)])front_assembled();}
module capsule(w,l){hull(){for(y=[-(l-w)/2,(l-w)/2])translate([0,y])circle(d=w);}}
module pcb_clip(){difference(){hull(){cylinder(d=5.6,h=2.1);box(4,0,0,2.6,5.2,2.1);}cyl(0,0,-eps,2.2,2.1+2*eps);}}
// V4.6: thin lever. Hub on the bare joystick stem, rod through the slot, round tip.
// Origin at the hub bottom (stem_z in the assembly). Prints upright, hub on the bed.
function lever_len()=pod_z+lever_above-stem_z;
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
module joy_mock(){color("#1c634b")at(0,joy_y,joy_z)linear_extrude(4.5)joy_profile();if(joy_holder)color("#777777")box(0,joy_y,joy_z-15.1,19,44,15.1);for(x=[-33,33]){color("#333940")cyl(x,joy_y,joy_z+4.5,40,3.7);for(a=[0:30:330])color("#26a9ec")at(x+17*cos(a),joy_y+17*sin(a),joy_z+8.2)cylinder(d=2.5,h=.7);color("#24272d")cyl(x,joy_y,joy_z+8.2,13.5,8);if(joy_caps){color("#343942")at(x,joy_y,joy_z+16.2)scale([1,1,.62])sphere(d=25);color("#999999")cyl(x,joy_y,joy_z+24,6,6);color("#454b50")cyl(x,joy_y,joy_z+30,joy_cap_d,4);}
 else color("#999999")at(x,joy_y,pivot_z)linear_extrude(stem_z+stem_depth-pivot_z)square(stem_hole-[.1,.1],center=true);}}
module pcb_mock(x,y,w,l,usb_dx=0,kind=0){color("#24654f")box(x,y,pcb_z,w,l,pcb_t);color("#b9bfc2")box(x+usb_dx,y-l/2+2,pcb_z+pcb_t,9,7,3.2);color("#32363c")box(x,y+3,pcb_z+pcb_t,kind==0?10:12,10,kind==0?4.7:2.5);}
module oled_mock(){color("#176b83")box(oled_x,oled_y,oled_post_z-1.5,27.5,27.8,1.5);color("#151b22")box(oled_x,oled_y+2,oled_post_z,26.7,19.26,2.2);color("#35a8ce")box(oled_x,oled_y+oled_window_dy,oled_post_z+2.2,21.744,10.864,.1);}
module hardware(){joy_mock();ch_frame()pcb_mock(0,0,charger_w,charger_l,charger_usb_offset);esp_frame()pcb_mock(0,0,esp_w,esp_l,0,1);oled_mock();switch_mock();color("#c6a24e")at(ant_x,H/2-7,ant_z)rotate([-90,0,0])cylinder(d=6,h=11);bat_mock();}
module switch_mock(){color("#c0392b")box(switch_x,H/2-wall-sw_body[1]/2,switch_z-sw_body[2]/2,sw_body[0],sw_body[1],sw_body[2]);color("#bbbbbb")for(i=[-1:1],j=[-1,1])box(switch_x+j*2.4,H/2-wall-sw_body[1]-sw_pins/2,switch_z+i*4.7,.8,sw_pins,.5);}
module bat_mock(){color("#c9c9c9")box(bat_x,bat_y,floor_t+bat_pad,bat_l,bat_w,bat_t);color("#2b6fb3")box(bat_x-bat_l/2+2.5,bat_y,floor_t+bat_pad,5,bat_w-2,bat_t*.6);color("#1976ba")at(bat_x-bat_post_x,bat_y,strap_z)bat_strap();}
module assembly(){color("#353c45")base();hardware();color("#4d5662")front_assembled();color("#2c3138")levers();color("#25282d")at(ant_x,H/2+3,ant_z)rotate([-90,0,0])cylinder(d=9,h=60);}
module interior(){color("#4d5662")base();hardware();}
module exploded(){color("#4d5662")base();hardware();color("#6b7681")at(0,0,40)front_assembled();color("#2c3138")at(0,0,40)levers();}
if(part=="base")base();else if(part=="front")front_print();else if(part=="pcb_clip")pcb_clip();else if(part=="lever")lever_print();else if(part=="joy_shim")joy_shim();else if(part=="bat_strap")bat_strap();else if(part=="joy_gauge")joy_gauge();else if(part=="gauge")gauge();else if(part=="gauge_ports")gauge_ports();else if(part=="interior")interior();else if(part=="front_inside")front_print();else if(part=="exploded")exploded();else if(part=="fitcheck")intersection(){base();front_assembled();box(0,0,-1,W+2,H+2,seam-.02);}else assembly();
