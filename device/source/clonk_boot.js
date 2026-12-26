autowatch=0;inlets=2;outlets=3;
var phase=0,buffer={},queue=[],task=null,timeout=null;
function boot(){if(inlet!==0||phase!==0)return;phase=1;task=new Task(probe,this);task.schedule(40);}
function probe(){task=null;timeout=new Task(fail,this);timeout.schedule(3000);outlet(0,"version");}
function fail(){timeout=null;if(phase===1){phase=-1;outlet(1,"error","Engine not ready");}}
function playready(){if(inlet===0&&phase===3)outlet(2,1);}
function drain(){
 task=null;
 if(queue.length){var s=queue.shift(),v=buffer[s];delete buffer[s];outlet(0,s,v);task=new Task(drain,this);task.schedule(15);return;}
 for(var k in buffer)if(buffer.hasOwnProperty(k))queue.push(k);
 if(queue.length){task=new Task(drain,this);task.schedule(15);return;}
 phase=3;outlet(1,"start");
}
function anything(){
 var s=messagename,a=Array.prototype.slice.call(arguments);
 if(inlet===1){
  if(s==="version"&&phase===1&&/^1\.0\.\d+/.test(String(a[0]))){
   if(timeout)timeout.cancel();timeout=null;phase=2;
   buffer.delay_send=100;buffer.reverb_send=100;
   for(var k in buffer)if(buffer.hasOwnProperty(k))queue.push(k);
   task=new Task(drain,this);task.schedule(30);
  }return;
 }
 if(a.length!==1||!isFinite(Number(a[0])))return;
 if(s==="delay_filter")a[0]=Math.min(11000,Number(a[0]));
 if(phase===3)outlet(0,s,a[0]);else buffer[s]=a[0];
}
function notifydeleted(){if(task)task.cancel();if(timeout)timeout.cancel();}
