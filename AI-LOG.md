# AI Use Log
MA: used an AI assistant to review my getpinfo code (1.2) and help fix compile errors.
Milestone 1, task 1.2
## 2026-12-7 [MA]
Tool: Claude (Anthropic), Opus 5.5
Asked: (1) the "think about these" questions for 1.2: why the kernel cannot write through buf directly, which lock protects p->state and p->pid, and how to handle a bad address or max <= 0; (2) how user/user.h, kernel/defs.h, kernel/syscall.h and kernel/pinfo.h differ, and why the user-side getpinfo takes arguments while sys_getpinfo takes none.
Got:Got: Explanations only, no code. buf is a user address, so the kernel must use copyout(). Read state/pid under p->lock, then copyout after releasing it. Bad pointer or max <= 0 returns -1. user.h = user prototype, defs.h = kernel only, pinfo.h = shared struct. Suggested fstat as a model.
Verified: yes, rad copyout() in kernel/vm.c, the lock comment in kernel/proc.h, and the fstat path (user.h, usys.pl, syscall.h, syscall.c, sys_fstat in sysfile.c, filestat in file.c, stat.h) in our tree.
Used: wrote getpinfo myself following the fstat structure; the reasoning is in my notebook.
Link: <paste shared-conversation link>
