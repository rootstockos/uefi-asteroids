// SPDX-License-Identifier: MIT
// asteroids: the way back from a loader that stops. SEC marks the restart cell of the power chip ("bootloader") and arms the hypervisor's
// watchdog; a loader or an early kernel that stops is then restarted into the bootloader. After UniXNU/uefi-sheng 511add6c (ShengBootGuard),
// with two differences: a step that fails leaves the watchdog off and never resets (this phone's flash holds another system), and nothing pings
// on a timer, because a ping from a timer interrupt would hide a loop.
// The kernel takes the watchdog over (UniXNU-asteroids, package/BootReset.c).
#ifndef ASTEROIDS_BOOT_GUARD_H
#define ASTEROIDS_BOOT_GUARD_H

#include "BootResetCore.h"

enum {
  GuardWdtControl = 0x86000005u, GuardWdtStatus = 0x86000006u, GuardWdtPing = 0x86000007u, GuardWdtSetTime = 0x86000008u,
  GuardWdtDisable = 2, GuardWdtEnable = 3,
  // The hypervisor's times are 16 bits of milliseconds, above 0x8000 reserved. The kernel uses the same time.
  GuardTimeoutMs  = 30000
};

// What GuardArm answers. The cell's steps keep the number br_set_bootloader gives: 11, 12 reading, 21, 22 writing, 31, 32 reading back,
// 40 read back with another value.
enum {
  GuardArmed = 0, GuardNoWatchdog = 1, GuardNoCell = 2, GuardForeignCell = 3, GuardNoTime = 4, GuardNoEnable = 5, GuardNoPing = 6
};

// SEC's report for BootGuardDxe (gSecPlatformReport): this and the answer in the low byte.
#define GUARD_REPORT  0x4755415244000000ULL

// The arbiter's windows, as in the device tree (spmi@c400000) and in ShengKeyInputDxe.
#define GUARD_SPMI_CORE    0x0C400000UL
#define GUARD_SPMI_CNFG    0x0C42D000UL
#define GUARD_SPMI_OBSRVR  0x0C440000UL
#define GUARD_SPMI_CHNLS   0x0C500000UL

#ifndef GUARD_HOST_TEST
#define GUARD_REGISTERS(Address)  ((volatile uint32_t *)(UINTN)(Address))

// x0 comes back; Since gets x2, for GuardWdtStatus the milliseconds since the last ping. Function is 32 bits wide on purpose: enums are signed in
// this build (CLANGPDB, Windows rules), so a 64-bit parameter would send 0xffffffff86000005.
static inline int64_t
GuardCall (uint32_t Function, uint64_t Arg1, uint64_t Arg2, uint64_t *Since)
{
  register uint64_t X0 __asm__ ("x0") = Function;
  register uint64_t X1 __asm__ ("x1") = Arg1;
  register uint64_t X2 __asm__ ("x2") = Arg2;
  register uint64_t X3 __asm__ ("x3") = 0;

  __asm__ volatile ("smc #0" : "+r" (X0), "+r" (X1), "+r" (X2), "+r" (X3) :: "memory", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12",
                    "x13", "x14", "x15", "x16", "x17");
  if (Since != 0) {
    *Since = X2;
  }

  return (int64_t)X0;
}
#endif

static inline void
GuardOff (void)
{
  GuardCall (GuardWdtControl, GuardWdtDisable, 0, 0);
}

// The cell first: a restart that finds it unmarked would start the system on flash. Anything but GuardArmed: the watchdog is off.
static inline int
GuardArm (void)
{
  struct br_arbiter  Arbiter = { GUARD_REGISTERS (GUARD_SPMI_CORE), GUARD_REGISTERS (GUARD_SPMI_CNFG), 0 };
  struct br_found    Found;
  uint8_t            Before = 0xff, After = 0xff;
  int                Step;

  if (GuardCall (GuardWdtStatus, 0, 0, 0) != 0) {
    return GuardNoWatchdog;
  }

  if (br_find (&Arbiter, &Found) != 0) {
    return GuardNoCell;
  }

  if (Found.owner != Arbiter.ee) {
    return GuardForeignCell;
  }

  Step = br_set_bootloader (GUARD_REGISTERS (GUARD_SPMI_OBSRVR), GUARD_REGISTERS (GUARD_SPMI_CHNLS), &Arbiter, Found.apid, &Before, &After);
  if (Step != 0) {
    return Step;
  }

  GuardOff ();                                                    // the time can only be set while it is off
  if (GuardCall (GuardWdtSetTime, GuardTimeoutMs, GuardTimeoutMs, 0) != 0) {
    Step = GuardNoTime;
  } else if (GuardCall (GuardWdtControl, GuardWdtEnable, 0, 0) != 0) {
    Step = GuardNoEnable;
  } else if (GuardCall (GuardWdtPing, 0, 0, 0) != 0) {
    Step = GuardNoPing;
  } else {
    return GuardArmed;
  }

  GuardOff ();
  return Step;
}
#endif
