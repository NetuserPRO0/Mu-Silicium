#include <Library/AslUpdateLib.h>
#include <Library/AcpiTableUpdateLib.h>
#include <Library/AcpiDeviceTableUpdateLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/EFISmem.h>

VOID
UpdateDeviceAcpiTables (VOID)
{
  EFI_STATUS         Status;
  EFI_SMEM_PROTOCOL *mSmemProtocol;

  EFI_ACPI_DESCRIPTION_HEADER *DsdtTable;
  UINTN                        DsdtHandle;

  CHAR8 *Project;
  UINT32 SmemSize = 0;

  // Locate SMEM Protocol
  Status = gBS->LocateProtocol (&gEfiSMEMProtocolGuid, NULL, (VOID **)&mSmemProtocol);
  
  if (EFI_ERROR (Status)) {
    return;
  }

  Status = mSmemProtocol->GetFunc (136, &SmemSize, (VOID **)&Project);
  if (EFI_ERROR (Status)) {
    return;
  }

  // Locate DSDT Table
  Status = LocateTableBySignature (EFI_ACPI_3_0_DIFFERENTIATED_SYSTEM_DESCRIPTION_TABLE_SIGNATURE, &DsdtTable, &DsdtHandle);
  if (EFI_ERROR (Status)) {
    return;
  }

  AslUpdateName (DsdtTable, SIGNATURE_32 ('P', 'R', 'J', 'N'), Project, 6);

  // Reinstall DSDT Table
  ReinstallTable (DsdtTable, &DsdtHandle);
}
