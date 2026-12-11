#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"

#define SEED 30579//erp momina ali

static struct spinlock randlock;
static uint64 state;

void
randinit(void)
{
  initlock(&randlock, "rand");
  state = SEED;
}

// xorshift64: returns a pseudo-random number
uint64
rand(void)
{
  uint64 x;

  acquire(&randlock);
  x = state;
  x ^= x << 13;
  x ^= x >> 7;
  x ^= x << 17;
  state = x;
  release(&randlock);
  return x;
}
