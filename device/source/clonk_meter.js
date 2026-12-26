autowatch=0;inlets=1;outlets=0;
mgraphics.init();mgraphics.relative_coords=0;mgraphics.autofill=0;
var last=0,seen=false,hitTime=-10000,HOLD=90,FALL=450,W=142,H=25;
function color(name,fallback){try{var c=max.getcolor(name);if(c&&c.length>=4&&c[3]>0)return c;}catch(e){}return fallback;}
function lum(c){return c[0]*.2126+c[1]*.7152+c[2]*.0722;}
function mix(a,b,x){return [a[0]*(1-x)+b[0]*x,a[1]*(1-x)+b[1]*x,a[2]*(1-x)+b[2]*x,1];}
function rgba(c){mgraphics.set_source_rgba(c[0],c[1],c[2],c[3]);}
function round(x,y,w,h,r,c){if(w<=0||h<=0)return;r=Math.min(r,w*.5,h*.5);rgba(c);mgraphics.rectangle_rounded(x,y,w,h,r,r);mgraphics.fill();}
function text(t,x,y,size,c){rgba(c);mgraphics.select_font_face("Arial Bold");mgraphics.set_font_size(size);mgraphics.move_to(x,y);mgraphics.show_text(String(t));}
/* frame clock: runs only while something is still moving, and restarts itself if it ever stalls */
var frameTask=null,lastFrame=0,FRAME_MS=33;
function animate(){var now=Date.now();mgraphics.redraw();if(frameTask&&now-lastFrame<250)return;if(frameTask)frameTask.cancel();lastFrame=now;frameTask=new Task(frame,this);frameTask.schedule(FRAME_MS);}
function frame(){lastFrame=Date.now();mgraphics.redraw();if(moving())frameTask.schedule(FRAME_MS);else frameTask=null;}
function notifydeleted(){if(frameTask)frameTask.cancel();frameTask=null;}
function level(){var t=Date.now()-hitTime;return t<HOLD?1:Math.max(0,1-(t-HOLD)/FALL);}
function moving(){return level()>0||demoLevel()>0;}
function velocity(voice,v){v=Number(v);if(!isFinite(v)||v<1||v>127)return;last=v;seen=true;hitTime=Date.now();animate();}
/* notes straight from the MIDI input, frame clock from qmetro */
var kitOn=0,wasMoving=false,kitMap={36:0,38:1,39:2,42:4,46:5,49:6,41:3,43:3,45:3,47:3,48:3,50:3};
function mode(n){kitOn=Number(n)===1?1:0;}
function clear(){}
function tick(){var m=moving();if(m||wasMoving)mgraphics.redraw();wasMoving=m;}
function voice(){}
function note(n,v){if(kitOn&&kitMap[Number(n)]===undefined)return;velocity(0,v);}
/* start-up check: the LEDs run up and down once */
var demoAt=-10000,DEMO=900;
function demo(){demoAt=Date.now();animate();}
function demoLevel(){var t=(Date.now()-demoAt)/DEMO;return t<0||t>=1?0:Math.sin(Math.PI*t);}
function themechanged(){mgraphics.redraw();}
function onresize(){mgraphics.redraw();}
function paint(){
 var r=box.rect;mgraphics.save();mgraphics.scale((r[2]-r[0])/W,(r[3]-r[1])/H);
 var bg=color("live_surface_bg",[.22,.22,.22,1]),fg=color("live_control_fg",lum(bg)>.5?[.1,.1,.1,1]:[.93,.93,.93,1]),accent=color("live_value_arc",fg);
 if(Math.abs(lum(bg)-lum(fg))<.32)fg=lum(bg)>.5?[.09,.09,.09,1]:[.93,.93,.93,1];
 if(Math.abs(lum(bg)-lum(accent))<.18)accent=fg;
 round(0,0,W,H,3,mix(bg,fg,.09));
 text("Velocity",5,11,9,fg);
 var label=seen?String(last):"--";var measure=mgraphics.text_measure(label),tw=measure&&measure[0]>0?measure[0]:label.length*5;text(label,W-6-tw,11,9,fg);
 var shown=Math.max(last*level(),127*demoLevel());
 for(var i=0;i<16;i++){var x=5+i*8.3,fill=Math.max(0,Math.min(1,shown/127*16-i));round(x,15,6.8,5.6,1.3,mix(bg,fg,.17));if(fill>0)round(x,15,6.8*fill,5.6,1.1,accent);}
 mgraphics.restore();
}
