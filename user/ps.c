#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/pinfo.h"
#include "kernel/param.h"


char states[6][10] = {"UNUSED  ", "USED    ", "SLEEPING", "RUNNABLE", "RUNNING ", "ZOMBIE "};

int main(){
    struct pinfo info[NPROC];
    int n = getpinfo(info, NPROC);
    if (n < 0){
        fprintf(2,"ps: error getting process info\n");
        exit(1);
    }
    fprintf(1,"PID\tState\t       Name\tNSYSCALL\tNSCHED\tRTICKS\n");
    for (int i = 0; i< n; i++){
        if (info[i].state <0 || info[i].state >= 6){
            fprintf(2,"ps: invalid state for process %d\n", info[i].pid);
            continue;
        }
        fprintf(1,"%d\t%s\t%s\t%d\t        %d\t    %d\n", info[i].pid, states[info[i].state], info[i].name, info[i].nsyscall, info[i].nsched, info[i].rticks);
    }
    exit(0);
}