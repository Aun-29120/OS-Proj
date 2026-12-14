#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/pinfo.h"
#include "kernel/param.h"

#define MAXKIDS 8


int
main(int argc, char *argv[])
{
int T = atoi(argv[1]);
int n = (argc - 2)/2;
int pids[NPROC];
//fork + exec nd save pids
for(int i = 0; i < n; i++){
pids[i] = fork();
 if(pids[i] == 0){
 char *args[] = {argv[2 + 2*i], 0};
 settickets(atoi(argv[3 + 2*i]));
 exec(args[0], args);
 exit(1);
    }
}
//sleep T ticks
  pause(T);

//get pinfo and print CSV
  struct pinfo info[NPROC];
  int cnt = getpinfo(info, NPROC);
  printf("pid,name,tickets,rticks,nsched\n");
  for(int j = 0; j < cnt; j++)
    for(int i = 0; i < n; i++)
      if(info[j].pid == pids[i])
        printf("%d,%s,%d,%d,%d\n", info[j].pid, info[j].name, info[j].tickets, info[j].rticks, info[j].nsched);
//kill
  for(int i = 0; i < n; i++)
    kill(pids[i]);
//reap all
  for(int i = 0; i < n; i++)
    wait(0);

  exit(0);
}
