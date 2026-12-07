#ifndef UM_H
#define UM_H

#define KM_DEVICE_NAME L"\\Device\\KmControl"
#define KM_SYMBOLIC_NAME L"\\DosDevices\\KmControl"
#define KM_WIN32_NAME L"\\\\.\\KmControl"

#define IOCTL_MINIMAL_TEST CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)

#endif