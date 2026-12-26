autowatch=0;inlets=1;outlets=2;
var bpm=120,free=500,synced=1,division=12,last=-1,lastInfo="";

var beats=[4,3,2,1.5,4/3,1.25,1,.75,2/3,.5,.375,1/3,.25,.1875,1/6,.125,1/12,.0625,1/24];
function clamp(v,l,h){return Math.max(l,Math.min(h,v));}
function apply(){
 var requested=Math.round(synced?60000/bpm*beats[division]:free),ms=clamp(requested,1,3500);
 var info=synced+":"+ms+":"+(requested>3500?1:0);if(info!==lastInfo){lastInfo=info;outlet(1,"syncactual",synced,ms,requested>3500?1:0);}
 if(ms!==last){last=ms;outlet(0,"delay_time",ms);}
}
function init(){outlet(0,"delay_sync",0);last=-1;apply();}
function tempo(v){v=Number(v);if(isFinite(v)&&v>0){bpm=v;apply();}}
function time(v){v=Number(v);if(!isFinite(v))return;free=clamp(Math.round(v),1,3500);outlet(1,"fxval",1001,free);apply();}
function sync(v){v=Number(v);if(!isFinite(v))return;synced=v>=.5?1:0;outlet(1,"fxval",1003,synced);apply();}
function rate(v){v=Number(v);if(!isFinite(v))return;division=clamp(Math.round(v),0,18);outlet(1,"fxval",1004,division);apply();}
