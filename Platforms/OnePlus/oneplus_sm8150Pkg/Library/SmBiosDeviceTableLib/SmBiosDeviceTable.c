#include <Library/SmBiosTableLib.h>
#include <Library/SmBiosDeviceTableLib.h>
#include <Library/BaseLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/EFISmem.h>

typedef struct {
  CHAR8 *Project;
  CHAR8 *Codename;
  CHAR8 *Model;
  CHAR8 *Sku;
  BOOLEAN IsSM8150AC;
} ONEPLUS_DEVICE;

STATIC CONST ONEPLUS_DEVICE mOnePlusDevices[] = {
  {"18821", "guacamole", "7 Pro",  "GM1910/GM1911/GM1913/GM1917", FALSE},
  {"19801", "hotdog",    "7T Pro", "HD1910/HD1911/HD1913",        TRUE}
};

VOID
DeviceUpdateSmBiosType1 (IN OUT EFI_SMBIOS_TYPE1 *Type1)
{
  EFI_STATUS         Status;
  EFI_SMEM_PROTOCOL *mSmemProtocol;

  CHAR8     *Project;
  UINT32     SmemSize = 0;
  UINTN      Index;

  // Locate SMEM Protocol
  Status = gBS->LocateProtocol (&gEfiSMEMProtocolGuid, NULL, (VOID **)&mSmemProtocol);

  if (EFI_ERROR (Status)) {
    return;
  }

  mSmemProtocol->GetFunc (136, &SmemSize, (VOID **)&Project);

  for (Index = 0; Index < ARRAY_SIZE (mOnePlusDevices); Index++) {
    if (AsciiStrCmp (mOnePlusDevices[Index].Project, Project) == 0) {
      // Update System Strings
      Type1->Strings[1] = mOnePlusDevices[Index].Model;
      Type1->Strings[2] = mOnePlusDevices[Index].Codename;
      Type1->Strings[4] = mOnePlusDevices[Index].Sku;
    }
  }
}

VOID
DeviceUpdateSmBiosType2 (IN OUT EFI_SMBIOS_TYPE2 *Type2)
{
  EFI_STATUS         Status;
  EFI_SMEM_PROTOCOL *mSmemProtocol;

  CHAR8     *Project;
  UINT32     SmemSize = 0;

  // Locate SMEM Protocol
  Status = gBS->LocateProtocol (&gEfiSMEMProtocolGuid, NULL, (VOID **)&mSmemProtocol);

  if (EFI_ERROR (Status)) {
    return;
  }

  mSmemProtocol->GetFunc (136, &SmemSize, (VOID **)&Project);

  // Update System Strings
  Type2->Strings[1] = Project;
}

VOID
DeviceUpdateSmBiosType4 (IN OUT EFI_SMBIOS_TYPE4 *Type4)
{
  EFI_STATUS         Status;
  EFI_SMEM_PROTOCOL *mSmemProtocol;

  CHAR8     *Project;
  UINT32     SmemSize = 0;
  UINTN      Index;

  // Locate SMEM Protocol
  Status = gBS->LocateProtocol (&gEfiSMEMProtocolGuid, NULL, (VOID **)&mSmemProtocol);

  if (EFI_ERROR (Status)) {
    return;
  }

  mSmemProtocol->GetFunc (136, &SmemSize, (VOID **)&Project);

  for (Index = 0; Index < ARRAY_SIZE (mOnePlusDevices); Index++) {
    if (AsciiStrCmp (mOnePlusDevices[Index].Project, Project) == 0) {
      // Update Processor Strings
      if (mOnePlusDevices[Index].IsSM8150AC) {
        Type4->Strings[2] = "Snapdragon (TM) 855+ @ 2.96 GHz";
        Type4->Strings[5] = "SM8150-AC";
      } else {
        Type4->Strings[2] = "Snapdragon (TM) 855 @ 2.84 GHz";
        Type4->Strings[5] = "SM8150-AB";
      }
    }
  }
}

VOID
DeviceUpdateSmBiosTables (IN OUT EFI_SMBIOS_TABLES *SmBiosTables)
{
  DeviceUpdateSmBiosType1 (SmBiosTables->Type1);
  DeviceUpdateSmBiosType2 (SmBiosTables->Type2);
  DeviceUpdateSmBiosType4 (SmBiosTables->Type4);
}

VOID
DeviceSmBiosCleanUp (IN OUT EFI_SMBIOS_TABLES *SmBiosTables)
{
  return;
}

EFI_STATUS
EFIAPI
SmBiosDeviceTablesLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  return EFI_SUCCESS;
}
