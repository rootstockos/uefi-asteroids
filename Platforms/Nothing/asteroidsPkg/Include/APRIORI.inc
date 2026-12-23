APRIORI DXE {
  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF QcomPkg/Drivers/IortDtDxe/IortDtDxe.inf

  INF Binaries/asteroids/QcomPkg/Drivers/EnvDxe/EnvDxeEnhanced.inf

  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf
  INF MdeModulePkg/Universal/StatusCodeHandler/RuntimeDxe/StatusCodeHandlerRuntimeDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF EmbeddedPkg/MetronomeDxe/MetronomeDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf
!if $(BOOT_GUARD) == 1
  INF asteroidsPkg/Drivers/BootGuardDxe/BootGuardDxe.inf
!endif

  INF Binaries/asteroids/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/IPCCDxe/IPCCDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/Smp2pDxe/Smp2pDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/SSRDxe/SSRDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/PwrUtilsDxe/PwrUtilsDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/VcsDxe/VcsDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/ICBDxe/ICBDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/ShmBridgeDxe/ShmBridgeDxeLA.inf
  INF Binaries/asteroids/QcomPkg/Drivers/TzDxe/ScmDxeCompat.inf
  INF Binaries/asteroids/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/I2CDxe/I2CDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf

  INF MdeModulePkg/Universal/ResetSystemRuntimeDxe/ResetSystemRuntimeDxe.inf

  # Disabled for bring-up: PmicDxe hits a blocked SPMI channel (0x0C74D008) under Gunyah.
  # INF Binaries/asteroids/QcomPkg/Drivers/PmicDxe/PmicDxeLa.inf
  INF Binaries/asteroids/MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF Binaries/asteroids/MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf

  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

  INF Binaries/asteroids/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
  # Disabled for bring-up: the UFS LUs are stopped after ABL exits (sense 02/04/02) and UFSDxe asserts.
  # INF Binaries/asteroids/QcomPkg/Drivers/UFSDxe/UFSDxe.inf

  INF FatPkg/EnhancedFatDxe/Fat.inf

  INF Binaries/asteroids/QcomPkg/Drivers/TzDxe/TzDxeLA.inf

  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableRuntimeDxe.inf

  INF Binaries/asteroids/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
  # Disabled for bring-up: loads TrustZone apps or firmware from partitions, unavailable while UFSDxe is off.
  # INF Binaries/asteroids/QcomPkg/Drivers/FeatureEnablerDxe/FeatureEnablerDxe.inf
  # Disabled for bring-up: loads TrustZone apps or firmware from partitions, unavailable while UFSDxe is off.
  # INF Binaries/asteroids/QcomPkg/Drivers/PILProxyDxe/PILProxyDxe.inf
  # Disabled for bring-up: loads TrustZone apps or firmware from partitions, unavailable while UFSDxe is off.
  # INF Binaries/asteroids/QcomPkg/Drivers/PILDxe/PILDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/GLinkDxe/GLinkDxe.inf

  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf
  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf
  INF EmbeddedPkg/EmbeddedMonotonicCounter/EmbeddedMonotonicCounter.inf
  INF EmbeddedPkg/RealTimeClockRuntimeDxe/RealTimeClockRuntimeDxe.inf
  INF MdeModulePkg/Universal/PrintDxe/PrintDxe.inf
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf
  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf

  INF Binaries/asteroids/QcomPkg/Drivers/SPIDxe/SPIDxe.inf
  # Disabled for bring-up: PmicDxe hits a blocked SPMI channel (0x0C74D008) under Gunyah.
  # INF Binaries/asteroids/QcomPkg/Drivers/PmicGlinkDxe/PmicGlinkDxe.inf
  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
  # Disabled for bring-up: PmicDxe hits a blocked SPMI channel (0x0C74D008) under Gunyah.
  # INF Binaries/asteroids/QcomPkg/Drivers/QcomChargerDxe/QcomChargerDxeLA.inf
  # Disabled for bring-up: PmicDxe hits a blocked SPMI channel (0x0C74D008) under Gunyah.
  # INF Binaries/asteroids/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf
  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/XhciPciEmulationDxe/XhciPciEmulationDxe.inf
  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/XhciDxe/XhciDxe.inf

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
  # Disabled for bring-up: without PmicDxe, UsbConfigDxe falls back to an unknown platform and faults on 0x221C8300.
  # INF Binaries/asteroids/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
  # Disabled for bring-up: PmicDxe hits a blocked SPMI channel (0x0C74D008) under Gunyah.
  # INF Binaries/asteroids/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/TsensDxe/TsensDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/asteroids/QcomPkg/Drivers/DisplayDxe/DisplayDxe.inf
!else
  INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

  INF Binaries/asteroids/QcomPkg/Drivers/LimitsDxe/LimitsDxe.inf
!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
  INF Binaries/asteroids/QcomPkg/Drivers/CPRDxe/CPRDxe.inf
!endif
  INF Binaries/asteroids/QcomPkg/Drivers/GpiDxe/GpiDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/UCDxe/UCDxe.inf
  INF Binaries/asteroids/QcomPkg/Drivers/RNGDxe/RngDxe.inf

  INF EmbeddedPkg/SimpleTextInOutSerial/SimpleTextInOutSerial.inf
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf

}
