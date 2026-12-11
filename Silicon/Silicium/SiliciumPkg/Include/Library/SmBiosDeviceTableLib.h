#ifndef _SMBIOS_DEVICE_TABLE_LIB_H_
#define _SMBIOS_DEVICE_TABLE_LIB_H_

/**
  This Function Applies Device Specific Updates to the Passed SMBIOS Tables.

  @param[in, out] SmBiosTables             - The SMBIOS Tables.
**/
VOID
DeviceUpdateSmBiosTables (
  IN OUT EFI_SMBIOS_TABLES *SmBiosTables
  );

/**
  This Function does Device Specific Clean Up.

  @param[in, out] SmBiosTables             - The SMBIOS Tables.
**/
VOID
DeviceSmBiosCleanUp (
  IN OUT EFI_SMBIOS_TABLES *SmBiosTables
  );

#endif /* _SMBIOS_DEVICE_TABLE_LIB_H_ */
