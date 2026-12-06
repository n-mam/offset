#ifndef UM_H
#define UM_H

#define KM_DEVICE_NAME L"\\Device\\KmdControl"
#define KM_SYMBOLIC_NAME L"\\DosDevices\\KmdControl"
#define KM_WIN32_NAME L"\\\\.\\KmdControl"

#define IOCTL_MINIMAL_TEST CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)

#endif