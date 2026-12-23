// SPDX-License-Identifier: BSD-2-Clause-Patent
// The boot guard's part in DXE: says whether SEC armed the watchdog, and gives the kernel its full time when the loader ends.
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Guid/EventGroup.h>
#include "../../Include/BootGuard.h"

STATIC
VOID
EFIAPI
OnExitBootServices (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  // The only ping of the loader. ExitBootServices may be tried again; each try gets the time once more.
  GuardCall (GuardWdtPing, 0, 0, NULL);
}

EFI_STATUS
EFIAPI
BootGuardDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_EVENT  Exit;
  VOID       *Hob;
  UINT64     Report = 0;
  UINT64     Since  = 0;

  //
  // SEC's own word. The age of the last ping proves nothing: the bootloader pings too, about 21 s before a start by hand gets here.
  //
  Hob = GetFirstGuidHob (&gSiliciumPlatformReportHobGuid);
  if (Hob != NULL) {
    Report = *(UINT64 *)GET_GUID_HOB_DATA (Hob);
  }

  if (Report != (GUARD_REPORT | GuardArmed)) {
    if ((Report & ~0xFFULL) == GUARD_REPORT) {
      DEBUG ((DEBUG_ERROR, "Boot guard: OFF, step %u failed; a loader that stops stays there\n", (UINT32)(Report & 0xFF)));
    } else {
      DEBUG ((DEBUG_ERROR, "Boot guard: OFF, no word from SEC; a loader that stops stays there\n"));
    }

    return EFI_UNSUPPORTED;
  }

  GuardCall (GuardWdtStatus, 0, 0, &Since);
  DEBUG ((DEBUG_ERROR, "Boot guard: armed %Lu ms ago, %u s; a loader that stops ends in the bootloader\n", Since, GuardTimeoutMs / 1000));
  return gBS->CreateEventEx (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, OnExitBootServices, NULL, &gEfiEventExitBootServicesGuid, &Exit);
}
