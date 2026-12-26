/* EQ coefficients adapted from Polyend Tracker CE BiquadFilter.h (MIT); see PS_TrackerCE-LICENSE.txt. */
autowatch=0; inlets=1; outlets=3;
var sr=44100, gains=[0,0,0];
var frequencies=[80,2500,12000];
function coefficients(band,db,rate){
 if(!db)return [1,0,0,0,0];
 db=Math.max(-18,Math.min(18,db));
 var f=Math.min(frequencies[band],rate*.45), w=2*Math.PI*f/rate;
 var A=Math.pow(10,db/40),sn=Math.sin(w),cs=Math.cos(w),beta=Math.sqrt(A+A);
 var a0,a1,a2,b0,b1,b2;
 if(band===0){
  b0=A*((A+1)-(A-1)*cs+beta*sn);
  b1=2*A*((A-1)-(A+1)*cs);
  b2=A*((A+1)-(A-1)*cs-beta*sn);
  a0=(A+1)+(A-1)*cs+beta*sn;
  a1=-2*((A-1)+(A+1)*cs);
  a2=(A+1)+(A-1)*cs-beta*sn;
 }else if(band===1){
  var x=Math.LN2/2*w/sn, alpha=sn*(Math.exp(x)-Math.exp(-x))/2;
  b0=1+alpha*A;b1=-2*cs;b2=1-alpha*A;
  a0=1+alpha/A;a1=-2*cs;a2=1-alpha/A;
 }else{
  b0=A*((A+1)+(A-1)*cs+beta*sn);
  b1=-2*A*((A-1)+(A+1)*cs);
  b2=A*((A+1)+(A-1)*cs-beta*sn);
  a0=(A+1)-(A-1)*cs+beta*sn;
  a1=2*((A-1)-(A+1)*cs);
  a2=(A+1)-(A-1)*cs-beta*sn;
 }
 return [b0/a0,b1/a0,b2/a0,a1/a0,a2/a0];
}
function update(i){outlet(i,coefficients(i,gains[i],sr));}
function samplerate(s){s=Number(s);if(isFinite(s)&&s>=8000){sr=s;for(var i=0;i<3;i++)update(i);}}
function param(id){
 id=Number(id);if(id!==81&&id!==82&&id!==83)return;
 var i=id-81, v=arguments.length>=5?arguments[2]:arguments[1];
 if(v==='off'||arguments.length===1)v=0;
 v=Number(v);if(!isFinite(v))return;
 v=Math.max(-18,Math.min(18,v));
 if(v!==gains[i]){gains[i]=v;update(i);}
}
function anything(){}
