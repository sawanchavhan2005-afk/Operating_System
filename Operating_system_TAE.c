
#include <stdio.h>
typedef struct{
    float avg_wt;
    float avg_tat;
} Result;

float avg(int arr[], int n){
    float sum=0;
    for(int i=0;i<n;i++)
        sum+=arr[i];
    return sum/n;
}

Result fcfs(int at[], int bt[], int n){
    int wt[n], tat[n];
    Result r;
    wt[0]=0;
    for(int i=1;i<n;i++){
        int finish = at[i-1]+wt[i-1]+bt[i-1];
        if(finish<at[i]) wt[i]=0;
        else wt[i]=finish-at[i];
    }
    for(int i=0;i<n;i++)
        tat[i]=wt[i]+bt[i];
    printf("\nFCFS Table\nP\tAT\tBT\tWT\tTAT\n");
    for(int i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],wt[i],tat[i]);
    r.avg_wt=avg(wt,n);
    r.avg_tat=avg(tat,n);
    printf("Avg WT = %.2f\nAvg TAT = %.2f\n",r.avg_wt,r.avg_tat);
    return r;
}

Result sjf(int at[], int bt[], int n){
    int wt[n], tat[n], completed[n];
    Result r;
    for(int i=0;i<n;i++) completed[i]=0;
    int t=0, done=0;
    while(done<n){
        int idx=-1,min=9999;
        for(int i=0;i<n;i++){
            if(at[i]<=t && !completed[i]){
                if(bt[i]<min){
                    min=bt[i];
                    idx=i;
                }
            }
        }
        if(idx==-1){ t++; continue; }
        wt[idx]=t-at[idx];
        t+=bt[idx];
        tat[idx]=wt[idx]+bt[idx];
        completed[idx]=1;
        done++;
    }
    printf("\nSJF Table\nP\tAT\tBT\tWT\tTAT\n");
    for(int i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],wt[i],tat[i]);
    r.avg_wt=avg(wt,n);
    r.avg_tat=avg(tat,n);
    printf("Avg WT = %.2f\nAvg TAT = %.2f\n",r.avg_wt,r.avg_tat);
    return r;
}

Result srtf(int at[], int bt[], int n){
    int rem_bt[n], wt[n], tat[n];
    Result r;
    for(int i=0;i<n;i++) rem_bt[i]=bt[i];
    int t=0, done=0;
    while(done<n){
        int idx=-1,min=9999;
        for(int i=0;i<n;i++){
            if(at[i]<=t && rem_bt[i]>0){
                if(rem_bt[i]<min){
                    min=rem_bt[i];
                    idx=i;
                }
            }
        }
        if(idx==-1){ t++; continue; }
        rem_bt[idx]--;
        t++;
        if(rem_bt[idx]==0){
            tat[idx]=t-at[idx];
            wt[idx]=tat[idx]-bt[idx];
            done++;
        }
    }
    printf("\nSRTF Table\nP\tAT\tBT\tWT\tTAT\n");
    for(int i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],wt[i],tat[i]);
    r.avg_wt=avg(wt,n);
    r.avg_tat=avg(tat,n);
    printf("Avg WT = %.2f\nAvg TAT = %.2f\n",r.avg_wt,r.avg_tat);
    return r;
}

Result priorityScheduling(int at[], int bt[], int pr[], int n){
    int wt[n], tat[n], completed[n];
    Result r;
    for(int i=0;i<n;i++) completed[i]=0;
    int t=0, done=0;
    while(done<n){
        int idx=-1,max=-1;
        for(int i=0;i<n;i++){
            if(at[i]<=t && !completed[i]){
                if(pr[i]>max){
                    max=pr[i];
                    idx=i;
                }
            }
        }
        if(idx==-1){ t++; continue; }
        wt[idx]=t-at[idx];
        t+=bt[idx];
        tat[idx]=wt[idx]+bt[idx];
        completed[idx]=1;
        done++;
    }
    printf("\nPriority Table\nP\tAT\tBT\tPR\tWT\tTAT\n");
    for(int i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],pr[i],wt[i],tat[i]);
    r.avg_wt=avg(wt,n);
    r.avg_tat=avg(tat,n);
    printf("Avg WT = %.2f\nAvg TAT = %.2f\n",r.avg_wt,r.avg_tat);
    return r;
}

Result roundRobin(int at[], int bt[], int n, int q){
    int rem_bt[n], wt[n], tat[n];
    Result r;
    for(int i=0;i<n;i++){ rem_bt[i]=bt[i]; wt[i]=0; }
    int t=0;
    while(1){
        int done=1;
        for(int i=0;i<n;i++){
            if(rem_bt[i]>0 && at[i]<=t){
                done=0;
                if(rem_bt[i]>q){ t+=q; rem_bt[i]-=q; }
                else{ t+=rem_bt[i]; wt[i]=t-bt[i]-at[i]; rem_bt[i]=0; }
            }
        }
        if(done==1) break;
        int idle=1;
        for(int i=0;i<n;i++)
            if(rem_bt[i]>0 && at[i]<=t) idle=0;
        if(idle) t++;
    }
    for(int i=0;i<n;i++) tat[i]=bt[i]+wt[i];
    printf("\nRound Robin Table\nP\tAT\tBT\tWT\tTAT\n");
    for(int i=0;i<n;i++)
        printf("P%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],wt[i],tat[i]);
    r.avg_wt=avg(wt,n);
    r.avg_tat=avg(tat,n);
    printf("Avg WT = %.2f\nAvg TAT = %.2f\n",r.avg_wt,r.avg_tat);
    return r;
}

int main(){
    int n;
    printf("Enter number of processes: ");
    scanf("%d",&n);
    int at[n], bt[n], pr[n], tq;
    printf("Enter Arrival Times:\n");
    for(int i=0;i<n;i++) scanf("%d",&at[i]);
    printf("Enter Burst Times:\n");
    for(int i=0;i<n;i++) scanf("%d",&bt[i]);
    printf("Enter Priorities:\n");
    for(int i=0;i<n;i++) scanf("%d",&pr[i]);
    printf("Enter Time Quantum: ");
    scanf("%d",&tq);
    Result r1,r2,r3,r4,r5;
    r1=fcfs(at,bt,n);
    r2=sjf(at,bt,n);
    r3=srtf(at,bt,n);
    r4=priorityScheduling(at,bt,pr,n);
    r5=roundRobin(at,bt,n,tq);
    printf("\n\nFINAL COMPARISON\nAlgorithm\tAvg WT\tAvg TAT\n");
    printf("FCFS\t\t%.2f\t%.2f\n",r1.avg_wt,r1.avg_tat);
    printf("SJF\t\t%.2f\t%.2f\n",r2.avg_wt,r2.avg_tat);
    printf("SRTF\t\t%.2f\t%.2f\n",r3.avg_wt,r3.avg_tat);
    printf("Priority\t%.2f\t%.2f\n",r4.avg_wt,r4.avg_tat);
    printf("RoundRobin\t%.2f\t%.2f\n",r5.avg_wt,r5.avg_tat);
    return 0;
}
