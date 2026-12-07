# AI Use Log
MA: used an AI assistant to review my getpinfo code (1.2) and help fix compile errors.
Milestone 1, task 1.2
## 2026-12-7 [MA]
Tool: Claude, Opus 5.5
Asked: (1) the "think about these" questions for 1.2.
Got: Explanations only, no code. buf is a user address, so the kernel must use copyout(). Read state/pid under p->lock, then copyout after releasing it. Bad pointer or max <= 0 returns -1. user.h = user prototype, defs.h = kernel only, pinfo.h = shared struct. Suggested fstat as a model.
Verified: yes, read copyout() in kernel/vm.c, the lock comment in kernel/proc.h, and the fstat path(all the .h and .c files) in our tree.
Used: wrote getpinfo myself following the fstat structure; most of the function was written using code/logic/format of relevant parts from other functions.
