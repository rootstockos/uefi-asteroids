// SPDX-License-Identifier: BSD-2-Clause-Patent
// LanaiPkg's PlatformSecLib with the boot guard in front of it.
#include <Library/PlatformSecLib.h>
#include <Library/ArmSmmuDetachLib.h>
#include "../../Include/BootGuard.h"

extern UINT64  gSecPlatformReport;

VOID
PlatformInitialize (VOID)
{
  // Set MDP SIDs
  CONST UINT16  MdpStreams[] = { 0x1C00, 0x1C01, 0x1C04, 0x1C06 };

  // No text here: SEC has no console yet. BootGuardDxe says what came of it.
  gSecPlatformReport = GUARD_REPORT | (UINT8)GuardArm ();

  // Detach IOMMU Domains
  ArmSmmuDetach (MdpStreams, ARRAY_SIZE (MdpStreams));
}
