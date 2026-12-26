autowatch=0;inlets=1;outlets=1;
mgraphics.init();mgraphics.relative_coords=0;mgraphics.autofill=0;
var selected=0,model=0,hover=-1,W=182,H=26;
var voices=[0,1,3,4,5,6,2],slots=7;
/* same order as the MIDI notes and the menu: Kick, Snare, Perc, Tom, Closed Hat, Open Hat, Cymbal (position -> drawing) */
var order=[0,1,6,2,3,4,5],macroOn=0;
function percmacro(n){n=Number(n)===1?1:0;if(n!==macroOn){macroOn=n;mgraphics.redraw();}}
/* small M on the Perc icon: the type comes from a macro right now, not from the dial */
function macroBadge(x){
 rgba([.1,.1,.1,1]);mgraphics.rectangle_rounded(x+1.6,14.6,9.4,9,2.4,2.4);mgraphics.fill();
 rgba([1,1,1,1]);mgraphics.set_line_width(1.15);mgraphics.set_line_cap("round");mgraphics.set_line_join("round");
 path([[x+4.1,21.4],[x+4.1,16.9],[x+6.3,19.7],[x+8.5,16.9],[x+8.5,21.4]]);
}
function set(n){n=Number(n);if(n>=0&&n<7&&n===Math.floor(n)){selected=n;mgraphics.redraw();}}
function percmodel(n){n=Number(n);if(n>=0&&n<=4&&n===Math.floor(n)){model=n;mgraphics.redraw();}}
/* frame clock: runs only while something is still moving, and restarts itself if it ever stalls */
var frameTask=null,lastFrame=0,FRAME_MS=33;
function animate(){var now=Date.now();mgraphics.redraw();if(frameTask&&now-lastFrame<250)return;if(frameTask)frameTask.cancel();lastFrame=now;frameTask=new Task(frame,this);frameTask.schedule(FRAME_MS);}
function frame(){lastFrame=Date.now();mgraphics.redraw();if(moving())frameTask.schedule(FRAME_MS);else frameTask=null;}
function notifydeleted(){if(frameTask)frameTask.cancel();frameTask=null;}
/* last hit per icon: time and strength */
var hitAt=[-10000,-10000,-10000,-10000,-10000,-10000,-10000],hitVel=[0,0,0,0,0,0,0],DECAY=[340,300,340,240,700,850,420];
function velocity(voice,v){var s=voices.indexOf(Number(voice));v=Number(v);if(s<0||!isFinite(v)||v<1||v>127)return;hitAt[s]=Date.now();hitVel[s]=.45+.55*v/127;if(Date.now()-lastSwing[s]>8)swing[s]++;lastSwing[s]=Date.now();animate();}
function energy(s){var t=(Date.now()-hitAt[s])/DECAY[s];return t<0||t>=1?0:hitVel[s]*(1-t)*(1-t);}
function moving(){var now=Date.now();for(var s=0;s<slots;s++)if(energy(s)>0||hitAt[s]>now)return true;return false;}
/* notes straight from the MIDI input, frame clock from qmetro */
var kitOn=0,wasMoving=false,kitMap={36:0,38:1,39:2,42:4,46:5,49:6,41:3,43:3,45:3,47:3,48:3,50:3};
function mode(n){kitOn=Number(n)===1?1:0;}
function clear(){}
function tick(){var m=moving();if(m||wasMoving)mgraphics.redraw();wasMoving=m;}
function voice(n){set(n);}
function note(n,v){var d=kitOn?kitMap[Number(n)]:selected;if(d!==undefined)velocity(d,v);}
/* start-up check: every icon flashes once, one after the other */
function demo(){var now=Date.now();for(var q=0;q<slots;q++){var s=order[q];hitAt[s]=now+q*70;hitVel[s]=1;}animate();}
function activeSlot(){return voices.indexOf(selected);}
function theme(id,f){try{var c=max.getcolor(id);if(c&&c.length>=4&&c[3]>0)return c;}catch(e){}return f;}
function rgba(c){mgraphics.set_source_rgba(c[0],c[1],c[2],c[3]);}
function blend(a,b,t){return [a[0]*(1-t)+b[0]*t,a[1]*(1-t)+b[1]*t,a[2]*(1-t)+b[2]*t,1];}
function line(x1,y1,x2,y2){mgraphics.move_to(x1,y1);mgraphics.line_to(x2,y2);mgraphics.stroke();}
function oval(x,y,w,h){mgraphics.ellipse(x,y,w,h);mgraphics.stroke();}
function curve(x,y,x1,y1,x2,y2,x3,y3){mgraphics.move_to(x,y);mgraphics.curve_to(x1,y1,x2,y2,x3,y3);mgraphics.stroke();}
function path(a){mgraphics.move_to(a[0][0],a[0][1]);for(var i=1;i<a.length;i++)mgraphics.line_to(a[i][0],a[i][1]);mgraphics.stroke();}
/* scenes: k=1 at the moment of the hit, falls to 0 (rest). a=decay, v=hit strength, w=swing */
var swing=[0,0,0,0,0,0,0],lastSwing=[0,0,0,0,0,0,0];
function since(s){return Date.now()-hitAt[s];}
function progress(s){var t=since(s)/DECAY[s];return t<0||t>=1?1:t;}
function strike(p){if(p<.1)return 1;var q=(1-p)/.9;return q*q*(3-2*q);}
function disc(x,y,r){mgraphics.ellipse(x-r,y-r,2*r,2*r);mgraphics.fill();}
function rays(x,y,r,len,from,to,n){for(var j=0;j<n;j++){var g=from+(to-from)*(n<2?.5:j/(n-1)),c=Math.cos(g),d=Math.sin(g);line(x+c*r,y+d*r,x+c*(r+len),y+d*(r+len));}}
/* stick: px,py grip, angle rest->hit, head drawn as a dot */
function stick(px,py,len,rest,hitA,k,head){var g=rest+(hitA-rest)*k,x=px+Math.cos(g)*len,y=py+Math.sin(g)*len;mgraphics.set_line_width(1.25);line(px,py,x,y);disc(x,y,head);mgraphics.set_line_width(.9);}
function drum(y,rx,depth,dent){
 var ry=1.9;oval(-rx,y-ry,2*rx,2*ry);
 mgraphics.move_to(-rx,y);mgraphics.line_to(-rx+.3,y+depth);mgraphics.curve_to(-rx*.55,y+depth+2.3,rx*.55,y+depth+2.3,rx-.3,y+depth);mgraphics.line_to(rx,y);mgraphics.stroke();
 if(dent>.05)curve(-rx*.6,y,-rx*.2,y+1.6*dent,rx*.2,y+1.6*dent,rx*.6,y);
}
function plate(y,w,up){curve(-w,y,-w*.45,y-2.3*up,w*.45,y-2.3*up,w,y);line(-w,y,w,y);}
function hand(side,gap,tilt,c){
 mgraphics.save();mgraphics.translate(side*gap,1.4);mgraphics.scale(side,1);mgraphics.rotate(tilt);
 /* palm inside, curved back of the hand outside, finger tips slightly inwards */
 mgraphics.move_to(.5,4.6);mgraphics.curve_to(.1,2.4,.9,-1.8,.1,-5.6);mgraphics.curve_to(-.1,-7.2,1.7,-7.5,2.3,-6);mgraphics.curve_to(3.4,-3.2,4.6,.8,3.6,4.6);mgraphics.line_to(.5,4.6);mgraphics.fill();
 mgraphics.set_line_width(1.3);line(.6,6.2,3.7,6.2);
 /* thumb: spread towards the centre when open, in front of the hand when clapping */
 var tx=-2.1+3.5*c,ty=-1.5-.9*c,bx=1.7+.4*c,by=2.4;
 if(c>.3){rgba(tileColor);mgraphics.set_line_width(2.9);line(bx,by,tx,ty);rgba(glyphColor);}
 mgraphics.set_line_width(1.6);line(bx,by,tx,ty);mgraphics.set_line_width(.9);
 mgraphics.restore();
}
var tileColor=[0,0,0,1],glyphColor=[1,1,1,1];
function scene(s){
 var p=progress(s),k=strike(p),a=(1-p)*(1-p),v=hitVel[s],ms=since(s),w=p<1?Math.cos(ms*.036)*a:0,left=swing[s]%2===1;
 mgraphics.save();mgraphics.set_line_width(.9);mgraphics.set_line_cap("round");mgraphics.set_line_join("round");
 if(s===0){ /* kick with pedal */
  var push=1.1*k*v,r=5.6+.5*a*v;
  oval(3-r+push*.4,-.9-r,2*r,2*r);oval(3-1.6*(1+.5*a)+push*.4,-.9-1.6*(1+.5*a),3.2*(1+.5*a),3.2*(1+.5*a));
  line(-.6,4,-2,6.9);line(6.6,4,8,6.9);
  stick(-6.6,6.2,7.4,-1.74,-1.15,k,1.4);
  mgraphics.set_line_width(1.3);line(-9.3,6.9-2.2*(1-k),-4.6,6.9);mgraphics.set_line_width(.9);
 }else if(s===1){ /* snare with stick */
  mgraphics.translate(0,.5*k);drum(1.2,6.6,3.2,k);line(-6.2,3.1,6.2,3.1);line(-4.6,7.6,4.6,7.6);
  mgraphics.translate(0,-.5*k);stick(9,-4.4,10,3.62,2.58,k,.95);
  if(a>.25)rays(-.2,.2,3.6,1.8*v,-2.75,-1.75,3);
 }else if(s===2){ /* tom, two mallets taking turns */
  mgraphics.translate(0,.6*k);drum(-.6,5.7,6,k);line(-2.9,1.6,-2.9,5.6);line(2.9,1.6,2.9,5.6);line(-5.4,5.6,-6.8,8.4);line(5.4,5.6,6.8,8.4);
  mgraphics.translate(0,-.6*k);
  stick(-9,-4.6,7,-.5,.62,left?k:0,1.3);stick(9,-4.6,7,Math.PI+.5,Math.PI-.62,left?0:k,1.3);
 }else if(s===3){ /* closed hat: cymbals close, the stick taps */
  var gap=1.5*(1-k);line(0,-5,0,-2.4-gap);plate(-.3-gap,6.6,1);mgraphics.save();mgraphics.translate(0,.9);mgraphics.scale(1,-1);plate(0,6.6,1);mgraphics.restore();line(0,2.8,0,7);line(0,7,-3,8.4);line(0,7,3,8.4);
  stick(9.2,-7.6,7.4,3.35,2.25,k,.85);
 }else if(s===4){ /* open hat: the upper cymbal jumps up and swings */
  line(0,-9,0,8);
  mgraphics.save();mgraphics.translate(0,-2.7-2.1*a*v);mgraphics.rotate(.34*w*v);plate(0,6.8,1);mgraphics.restore();
  mgraphics.save();mgraphics.translate(0,2.6);mgraphics.scale(1,-1);plate(0,6.8,1);mgraphics.restore();line(0,8,-3,8.8);line(0,8,3,8.8);
  if(a>.12){var o=.8*Math.sin(ms*.05);curve(-8.3-o,-1.8,-9.3-o,-.6,-9.3-o,.6,-8.3-o,1.8);curve(8.3+o,-1.8,9.3+o,-.6,9.3+o,.6,8.3+o,1.8);}
 }else if(s===5){ /* cymbal on a stand: the stick hits the edge, the cymbal swings */
  line(0,-.8,0,7);line(0,7,-3.6,8.6);line(0,7,3.6,8.6);
  mgraphics.save();mgraphics.translate(0,-1.6);mgraphics.rotate(-.12+.5*w*v);
  curve(-7.6,0,-3.6,-1.9,3.6,-1.9,7.6,0);curve(-7.6,0,-3.6,1.5,3.6,1.5,7.6,0);curve(-1.7,-1.4,-1.2,-3.6,1.2,-3.6,1.7,-1.4);mgraphics.restore();
  stick(9.3,-7.6,5.6,3.25,2.05,k,.9);
  if(a>.2)rays(-1,-2.4,5.2,1.9*v,-2.6,-1.7,3);
 }else if(model<=1){ /* clapping hands; Clap+ claps twice */
  var c=k;if(model===1&&p<1)c=Math.max(strike(Math.min(1,p*2.6)),p>.36?strike(Math.min(1,(p-.36)/.64)):0);
  var gp=.1+3.6*(1-c),ti=.30*(1-c)+.05;hand(-1,gp,ti,c);hand(1,gp,ti,c);
  if(c>.35&&p<1)rays(0,-4.6,2.7,2.1*v*c,-2.35,-.79,model===1?5:3);
  if(model===1){line(6.6,-8,9.4,-8);line(8,-9.4,8,-6.6);}
 }else if(model===2){ /* maracas shake against each other */
  var q=.34*w*v;for(var m=-1;m<=1;m+=2){mgraphics.save();mgraphics.translate(m*2.9,4.5-1.2*a*(m*w>0?1:0));mgraphics.rotate(m*.42+q);oval(-2.8,-11.2,5.6,7);line(0,-4.2,0,2.6);line(-2.6,-7,2.6,-7);if(a>.05){disc(-1+q*2,-5.6,.5);disc(1+q*2,-5.4,.5);}mgraphics.restore();}
 }else if(model===3){ /* shaker moves back and forth */
  mgraphics.translate(1.9*w*v,-.8*w*v);mgraphics.save();mgraphics.rotate(1.15);mgraphics.rectangle_rounded(-3.3,-6.6,6.6,13.2,2,2);mgraphics.stroke();line(-3.2,-3.9,3.2,-3.9);line(-3.2,3.9,3.2,3.9);
  disc(-1.2,-1.6-2*w,.6);disc(1.1,.2-2.4*w,.6);disc(-.3,1.8-2*w,.6);mgraphics.restore();
  if(a>.2){line(-6,-6.4,-7.6,-7.8);line(6,6.4,7.6,7.8);}
 }else{ /* cowbell with stick */
  mgraphics.save();mgraphics.translate(-1.4,-4.4);mgraphics.rotate(.17*(p<1?Math.sin(ms*.036)*a:0)*v);path([[-2.6,0],[-5.4,10.8],[5.4,10.8],[2.6,0],[-2.6,0]]);curve(-1.5,0,-1.5,-2.8,1.5,-2.8,1.5,0);line(-4.9,8.6,4.9,8.6);mgraphics.restore();
  stick(9.4,-7,8,3.2,2.28,k,.95);
  if(a>.2){line(-7.4,-2,-9,-2.9);line(-8,1,-9.6,.9);}
 }
 mgraphics.restore();
}
function paint(){
 var r=box.rect,sx=(r[2]-r[0])/W,sy=(r[3]-r[1])/H;
 mgraphics.save();mgraphics.scale(sx,sy);
 var bg=theme("live_surface_bg",[.22,.22,.22,1]),fg=theme("live_control_fg",[.92,.92,.92,1]),accent=theme("live_value_arc",fg);
 var lum=function(c){return c[0]*.2126+c[1]*.7152+c[2]*.0722};
 if(Math.abs(lum(bg)-lum(fg))<.32)fg=lum(bg)>.5?[.1,.1,.1,1]:[.93,.93,.93,1];if(Math.abs(lum(bg)-lum(accent))<.2)accent=fg;
 rgba(bg);mgraphics.rectangle(0,0,W,H);mgraphics.fill();
 var active=activeSlot();
 for(var i=0;i<slots;i++){var x=(i+.5)*W/slots,s=order[i],activeTile=s===active;
  var tile=activeTile?accent:blend(bg,fg,i===hover?.20:.09);
  var e=energy(s);if(e>0)tile=activeTile?blend(tile,lum(tile)>.53?[1,1,1,1]:fg,.6*e):blend(tile,accent,Math.min(1,.95*e));
  rgba(tile);mgraphics.rectangle_rounded(x-11.4,1,22.8,23,3,3);mgraphics.fill();
  var glyph=activeTile||e>.35?(lum(tile)>.53?[.08,.08,.08,1]:[.95,.95,.95,1]):fg;
  rgba(glyph);mgraphics.save();mgraphics.translate(x,12.5);mgraphics.scale(1.08,1.08);tileColor=tile;glyphColor=glyph;scene(s);mgraphics.restore();
  if(s===6&&macroOn)macroBadge(x);
 }
 mgraphics.restore();
}
function hit(x){var r=box.rect;return Math.floor(x*slots/(r[2]-r[0]));}
function onclick(x,y){var n=hit(x);if(n>=0&&n<slots)outlet(0,"selectvoice",voices[order[n]]);}
function onidle(x,y){var n=hit(x);if(n!==hover){hover=n;mgraphics.redraw();}}
function onidleout(){hover=-1;mgraphics.redraw();}
function onresize(){mgraphics.redraw();}

function themechanged(){mgraphics.redraw();}
