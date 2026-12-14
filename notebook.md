Momina Ali (30579) · Muhammad Aun Haider (29120)

## Entry 1 — Momina Ali

### 1.1 gdb trace
**Setup:** WSL Ubuntu 24.04, gdb-multiarch 15.1. `usertests -q` passed. Ran `make CPUS=1 qemu-gdb` in one terminal, `gdb-multiarch` in the second.
In gdb: b syscall, then c, and it stopped at kernel/syscall.c:138
Breakpoints set at kernel/syscall.c:143 with conditions on `num`: `b kernel/syscall.c:143 if num == 5` (read), `if num == 16` (write).

Why line 143 and not 142? I tried it but did not give the result because breaking at 143 stops after 142 has run, so num already holds the syscall number from a7. Otherwise it held junk.
**Call 1: read (from sh)**
(gdb) p num            -> 5
(gdb) p p->name        -> "sh"
(gdb) p p->pid         -> 2
(gdb) bt
#0 syscall () at kernel/syscall.c:143
#1 0x000000008000263e in usertrap () at kernel/trap.c:68
#2 0x0000003ffffff09c in ?? ()
(gdb) p p->trapframe->a0   -> 0     (before:fd=0)
(gdb) next                          (waited until something was typed)
(gdb) p p->trapframe->a0   -> 1     (after line 146, 1 byte read)
**Call 2: write (my second call)**
(gdb) p num -> 16
(gdb) bt
#0 syscall () at kernel/syscall.c:143
#1 0x000000008000263e in usertrap () at kernel/trap.c:68
#2 0x0000003ffffff09c in ?? ()
(gdb) p p->trapframe->a0 -> 2 (before: fd 2)
(gdb) next; next
(gdb) p p->trapframe->a0 -> 1 (after: 1 byte written)
pid 3 is a child of the shell. When I typed l, the shell forked a child (pid 3, still named sh) to run it. There's no program called l so exec failed stderr (fd 2).

### Steps from ecall to the first line of sys_getpinfo (after 1.2)
1)A user program calls getpinfo. values in regs-> buf into a0, max into a1.
2)a7 = SYS_getpinfo (23), then ecall.
3)ecall switches to supervisor mode, remembers where the user program was (in sepc),checks scause=8 hence a syscall, and jumps to uservec.
3)uservec (in trampoline.S) saves every user reg into trapframe and switches to the kernel's stack and memory map and jumps to usertrap().
4)usertrap() sees syscall. It moves the saved pc (trapframe->epc) forward by 4 bytes so ecall not repeated. 
5)syscall() reads a7 from the trapframe and gets 23. It looks up 23 in the syscalls[] table, finds sys_getpinfo, and calls it.
6)sys_getpinfo : argaddr(0, &buf) reads buf back out of trapframe->a0

## Entry - 1 Aun Haider
Call: read from sh
    (gdb) break syscall
    (gdb) continue
    Breakpoint 1, syscall () at kernel/syscall.c:138
    (gdb) bt
    #0  syscall () at kernel/syscall.c:138
    #1  0x0000000080002666 in usertrap () at kernel/trap.c:68
    #2  0x0000003ffffff09c in ?? ()
    (gdb) p p->trapframe->a7   ->5   (SYS_read)
    (gdb) p p->name            -> "sh"
    (gdb) finish               -> back in usertrap, trap.c:81
    (gdb) p p->trapframe->a0   -> 1   (one byte read)

Call 2: Fork a7 = 1
    (gdb) break kernel/syscall.c:142 if p->trapframe->a7 == 1
    (gdb) continue
    (gdb) bt 
    #0  syscall () at kernel/syscall.c:142
    #1  0x0000000080002666 in usertrap () at kernel/trap.c:68
    #2  0x0000003ffffff09c in ?? ()                  
    (gdb) p p->name, p->pid    -> "sh", 2
    (gdb) finish
    (gdb) p p->trapframe->a0   -> 5   (child's pid, returned to the parent)

Task 1.3 ps:
The array containing each process info lives on the user stack and is size 64 because NPROC is 64 which is the maximum number of processes
in user/ps.c we also check that the state is in acceptable range before ptinting the table so we know when to update the code if a new state is incldued
ansd since the states arrive in numbers were mapping it words using the states[] array.

Task 1.4:
The nsyscall variable is decalred in proc.h in the private section of struct proc as this count is different for each process. Its incremented in syscall.c after the num value is saved, reason is so that the failed system calls are also included in this as we have already jumped from userpsace to kernel space. Also its incremented before the handler runs because exit never returns back to syscall so if it was after the handler the exit call would never get counted. Its reset in exec.c before the bad exec so that it doesnt accidently reset the count of the running process. And its first initiallised to 0 in alloc proc when an proc is found. Fork doesnt need any code because the child gets 0 from alloc proc and kfork doesnt copy the field from the parent.
No lock is needed because there is only one writer which is the process itself on its own syscall path. procinfo does hold p->lock while copying the fields but the increment in syscall() doesnt take p->lock so the lock doesnt stop them overlapping, so ps might see a count one behind but thats harmless as its just a count.

$ ps
PID     State          Name     NSYSCALL
1       SLEEPING        init    23
2       SLEEPING        sh      8
3       RUNNING         ps      1

## Entry 2 - Aun Haider

Task 2.1:
nsched and rticks both declared in proc.h, nsched is incremented in scheduler() after it finds a runnable process and marks it state to running. rticks is inrecemneted in both usertrap() and kerneltrap() so the count is never lost. The count is also reset in alloc proc as its a new process.

##Entry 2 - Momina Ali
Task 2.3:
Wrote user/schedtest.c and added in the Makefile. It forks one child per workload(child execs it, exits if exec fails), pauses T ticks, then prints getpinfo's pid,name,tickets,rticks,nsched for its children only(tickets = 0 for now). It then kills all children and calls wait() once per child so no zombies are left. Test (CPUS=1, T=300): spin spin gave 150/150 rticks; iobound showed 0 rticks but 150 nsched because its bursts end before the timer tick.
Task 2.4: Ran schedtest 300 with 1 and 3 cpus. Round robin gives every runnable process equal time, so there is no way to give one process more CPU than another; lottery tickets will fix that. With as many CPUs as busy processes, nobody waits and the scheduler barely matters, so the 1-CPU runs are the real test. iobound runs every tick but shows 0 rticks because its bursts end before the timer fires, so rticks undercounts such processes and hence aren't too trustable in judging lottery fairness


##Entry 3 - Momina Ali
    Task 3.1:
    
## Entry 3 - Momina Ali

Task 3.1:
Added int tickets to struct proc in proc.h. and a bunch of other entries in different header files. The first process gets 10 tickets in userinit, and kfork copies the parent's count to the child so it inherits tickets at fork while exec keeps them unchanged. sys_settickets reads n with argint, returns -1 if n is outside 1-1000, otherwise sets the caller's tickets and returns 0. It only changes the caller, so a process cannot change another process's share, and no process can be left with 0 tickets. 

##Entry 4- Momina Ali
Task 3.2:

Task 3.2:
xorshift64 random number generator. randinit sets up a spinlock and the seed, and rand() shifts and XORs to return the new value. Both are declared in files. Seeded with 030579, the last six digits of my(Momina Ali's) student ID. A spinlock protects the state because several CPUs can call rand() at the same time in the scheduler.


## Entry 3 - Aun Haider
Task 3.3:
SCHED picks up the selection criteria at build time using the user arguments with default its RR. Scehduler has the old RR loop under else so if they dont have SCHED_LOTTERY then its runs the old block. Lottery has two for loops first one counts the total number of tickets for all runnable process and then picks the winning ticket using winning_ticket = rand mod ticket_total and initializes ticket_count. the second one loops over all the runnable process and adds their tickets to ticket_count and find the one process with the winning ticket its where ticket_count > winning_ticket. Also if the ticket_total == 0 it wfi.

Test (CPUS=1, LOTTERY), spin 10 & ; spin 30 & then ps after ~600 ticks:
PID     State          Name     NSYSCALL        NSCHED  RTICKS
6       RUNNABLE        spin    1               483         482
5       RUNNABLE        spin    1               153         149
pid 5 (10 tickets) got 149/631 = 23.6% pid 6 (30 tickets) got 482/631 = 76.4% close to 25/75

Task 3.4:
usertests -q passed under RR and LOTTERY with CPUS=1 and CPUS=3 all 4 runs ALL TESTS PASSED

## Entry 4 - Aun Haider

a) Each process's p -> lock protects its content. As there are two for loops. In both we lock the process first with acquire(&p -> lock) go through the process e.g (summing up the total tickets of all runnable processes) and unlock it before moving to the next so that the cpu can neevr hold two locks at once or deadlocks with other cpu's scheduler. The winner gets checked again that its still RUNNABLE and then set to RUNNING while we still hold its lock and the lock stays held through swtch until the process itself releases it. If another cpu tries to pick the same process it has to acquire the same lock first so by the time it gets it the state is already RUNNING and it just skips it.

b) Bug: when i tested lottery with schedtest the tickets column was 0 for every process and there was no way to give two spins different tickets to check the 25/75 split. I found it by reading schedtest.c the 0 was hardcoded in the printf from 2.3 since tickets didnt exist back then and struct pinfo didnt have a tickets field so getpinfo couldnt return them anyway. Also every child just got 10 tickets from the shell because nothing was calling settickets. Fix was adding tickets to pinfo and procinfo so the real value shows and making spin take an optional ticket count (spin 30) that calls settickets on itself before spinning exec keeps the tickets so it works started both spins on one line with ; so one doesnt get a head start while typing the other.


## Entry 5 - Momina Ali
Task 4.1: I took K = 79 from my ID (030579), which gave the three spins 10, 40 and 40 tickets, so the expected shares were 11.1%, 44.4% and 44.4%. I changed schedtest so each child sets its own tickets before starting (e.g. spin 10 spin 40 spin 40). I ran it with lottery on 1 CPU for 50, 200 and 1000 ticks, three times each, in one boot so the random draws didn't repeat. Share = a process's rticks / total rticks. One 1000-tick run got messed up by stray typing, so I replaced it with an extra clean run.

Results: mean absolute error was 5.1 percentage points at T=50, 1.3 at T=200 and 1.1 at T=1000. At T=50 single runs were far off (the 10-ticket spin got anywhere from 4% to 23.5%), while at T=1000 it stayed between 11.0% and 11.7%, close to the expected 11.1%. The data is in data/ratio.csv and the two plots are data/observed_vs_expected.png and data/error_vs_length.png.

lottery scheduling is fair in the long run but not in the short run. Every time the scheduler picks a process, it's basically a random draw, so in a short run luck matters a lot. At 50 ticks, the process with 10 tickets sometimes got way more than its share and sometimes way less. When I ran it longer, the lucky and unlucky draws started canceling each other out, and each process ended up close to the share its tickets promised. At 1000 ticks the numbers were almost exactly what I expected. 

## Entry 5 - Aun Haider
Task 4.4: Drafted the initial draft of the report with most of the sections e.g design with the diagram, result and reflection.

##Entry 6- Momina Ali
Task 4.2 and 4.2

## Entry 6 - Momina Ali

Task 4.2 (a):
Gave iobound and spin 10 tickets each (LOTTERY, CPUS=1, T=300, 3 runs, plus one run with iobound on 100). iobound did not get half the CPU: spin got about 300 rticks and iobound 0 every time. The lottery only picks among runnable processes, and iobound is almost always asleep , so spin wins by default. More tickets got iobound picked more often (nsched 150 went to 276), but it still slept before each timer tick, so it showed 0 rticks. Fix: might be compensation tickets, which boost a process that gives up its time slice early. Data in data/iobound_lottery.csv.

Task 4.3:
Asked Gemini how scheduler() and sched() cooperate and checked it against kernel/proc.c. Wrong: it said intena is saved on the CPU stack, but sched() keeps it in a local variable on the process's own kernel stack (proc.c:535, 547-549). Out of date: our tree has kexit(), not exit(). Imprecise: it described one scan, but our lottery build makes two passes. Full write-up in the report.
