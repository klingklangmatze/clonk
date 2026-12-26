/* only for the display when a drum is auditioned by click; percsynth3~ handles the notes themselves */
autowatch=0;inlets=1;outlets=2;
var notes=[60,62,71,48,64,67,69],selected=0;
var status=0,data=[],systemLeft=0,sysex=false,active={};
function emit(n){outlet(0,n);}
function message(s,n,v){emit(s);emit(n);emit(v);}
function mappedNote(v,n){
 if(v!==3)return notes[v];
 var t=Math.max(0,Math.min(127,n-12));
 return t>=60&&t<=71?59:t;
}
/* kit mode: one drum per key, tuned toms */
var kit=0,kitActive={};
var kitMap={36:0,38:1,39:2,42:4,46:5,49:6,41:3,43:3,45:3,47:3,48:3,50:3};
function mode(n){n=Number(n)===1?1:0;if(n===kit)return;clear();kit=n;}
function sounding(note){for(var k in kitActive)if(kitActive.hasOwnProperty(k)&&kitActive[k]===note)return true;return false;}
function kitNote(type,src,val){
 var drum=kitMap[src],key=(status&15)+":"+src,on=type===144&&val>0;
 if(on){
  if(drum===undefined)return;
  var note=drum===3?src:notes[drum];
  kitActive[key]=note;outlet(1,"velocity",drum,val,60);message(status,note,val);
 }else if(kitActive.hasOwnProperty(key)){
  var held=kitActive[key];
  if(type===160){message(status,held,val);return;}
  delete kitActive[key];if(!sounding(held))message(status,held,val);
 }
}
function clear(){var done={};for(var k in kitActive)if(kitActive.hasOwnProperty(k)&&!done[kitActive[k]]){done[kitActive[k]]=true;message(128,kitActive[k],0);}kitActive={};clearVoice();}
function clearVoice(){for(var c in active)if(active.hasOwnProperty(c))message(128+Number(c),active[c].note,0);active={};}
function voice(v){v=Number(v);if(v!==Math.floor(v)||v<0||v>=notes.length)return;if(v!==selected){if(!kit)clear();selected=v;}}
function msg_int(n){
 n=Number(n);if(n!==Math.floor(n)||n<0||n>255)return;
 if(n>=248){emit(n);return;}
 if(n>=128){data=[];systemLeft=0;if(n<240){status=n;sysex=false;return;}
 status=0;sysex=n===240;emit(n);if(n===241||n===243)systemLeft=1;if(n===242)systemLeft=2;return;}
 if(sysex){emit(n);return;}if(systemLeft){emit(n);systemLeft--;return;}
 if(!status)return;data.push(n);
 var type=status&240,c=status&15,need=(type===192||type===208)?1:2;
 if(data.length!==need)return;
 if(kit&&(type===128||type===144||type===160)){kitNote(type,data[0],data[1]);data=[];return;}
 if(type===144&&data[1]>0){

  if(active.hasOwnProperty(c))message(128+c,active[c].note,0);
  var note=mappedNote(selected,data[0]);outlet(1,"velocity",selected,data[1],data[0]);active[c]={source:data[0],note:note};message(status,note,data[1]);
 }else if(type===128||type===144){
  if(active.hasOwnProperty(c)&&active[c].source===data[0]){message(status,active[c].note,data[1]);delete active[c];}
 }else if(type===160){
  if(active.hasOwnProperty(c)&&active[c].source===data[0])message(status,active[c].note,data[1]);
 }else{
  emit(status);for(var i=0;i<data.length;i++)emit(data[i]);
  if(type===176&&(data[0]===120||data[0]===123)){delete active[c];kitActive={};}
 }
 data=[];
}
function raw(s,n,v){msg_int(s);msg_int(n);msg_int(v);}
function list(){for(var i=0;i<arguments.length;i++)msg_int(arguments[i]);}
