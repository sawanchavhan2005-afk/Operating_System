function createTable(){

let n=document.getElementById("num").value;

let html="<table>";
html+="<tr><th>Process</th><th>Arrival Time</th><th>Burst Time</th></tr>";

for(let i=1;i<=n;i++){

html+="<tr>";
html+="<td>P"+i+"</td>";
html+="<td><input type='number' id='at"+i+"'></td>";
html+="<td><input type='number' id='bt"+i+"'></td>";
html+="</tr>";

}

html+="</table>";

document.getElementById("inputTable").innerHTML=html;

}



function compare(){

let n=document.getElementById("num").value;

let at=[];
let bt=[];

for(let i=1;i<=n;i++){

at.push(parseInt(document.getElementById("at"+i).value));
bt.push(parseInt(document.getElementById("bt"+i).value));

}

document.getElementById("result").innerHTML="";
document.getElementById("avgTable").innerHTML=
"<tr><th>Algorithm</th><th>Average Waiting Time</th><th>Average Turnaround Time</th></tr>";

if(document.getElementById("fcfs").checked){
runFCFS(at,bt,n);
}

if(document.getElementById("sjf").checked){
runSJF(at,bt,n);
}

if(document.getElementById("rr").checked){
let q=parseInt(document.getElementById("quantum").value);
runRR(bt,n,q);
}

}



function runFCFS(at,bt,n){

let wt=new Array(n);
let tat=new Array(n);

wt[0]=0;

for(let i=1;i<n;i++){
wt[i]=wt[i-1]+bt[i-1];
}

for(let i=0;i<n;i++){
tat[i]=wt[i]+bt[i];
}

displayTable("FCFS",bt,wt,tat,n);

}



function runSJF(at,bt,n){

let index=[...Array(n).keys()];

index.sort((a,b)=>bt[a]-bt[b]);

let wt=new Array(n);
let tat=new Array(n);

wt[0]=0;

for(let i=1;i<n;i++){
wt[i]=wt[i-1]+bt[index[i-1]];
}

for(let i=0;i<n;i++){
tat[i]=wt[i]+bt[index[i]];
}

let newBT=[];
for(let i=0;i<n;i++){
newBT.push(bt[index[i]]);
}

displayTable("SJF",newBT,wt,tat,n);

}



function runRR(bt,n,q){

let rem=[...bt];
let wt=new Array(n).fill(0);
let t=0;

while(true){

let done=true;

for(let i=0;i<n;i++){

if(rem[i]>0){

done=false;

if(rem[i]>q){

t+=q;
rem[i]-=q;

}else{

t+=rem[i];
wt[i]=t-bt[i];
rem[i]=0;

}

}

}

if(done) break;

}

let tat=[];

for(let i=0;i<n;i++){
tat[i]=bt[i]+wt[i];
}

displayTable("Round Robin",bt,wt,tat,n);

}



function displayTable(name,bt,wt,tat,n){

let html="<h3>"+name+"</h3>";

html+="<table>";
html+="<tr><th>Process</th><th>Burst</th><th>Waiting</th><th>Turnaround</th></tr>";

let totalWT=0;
let totalTAT=0;

for(let i=0;i<n;i++){

html+="<tr>";
html+="<td>P"+(i+1)+"</td>";
html+="<td>"+bt[i]+"</td>";
html+="<td>"+wt[i]+"</td>";
html+="<td>"+tat[i]+"</td>";
html+="</tr>";

totalWT+=wt[i];
totalTAT+=tat[i];

}

html+="</table>";

document.getElementById("result").innerHTML+=html;

let avgWT=(totalWT/n).toFixed(2);
let avgTAT=(totalTAT/n).toFixed(2);

document.getElementById("avgTable").innerHTML+=
"<tr><td>"+name+"</td><td>"+avgWT+"</td><td>"+avgTAT+"</td></tr>";

}