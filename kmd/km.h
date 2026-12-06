#ifndef KM_H
#define KM_H

VOID DriverUnload(PDRIVER_OBJECT DriverObject);
NTSTATUS DispatchCreateClose(PDEVICE_OBJECT DeviceObject, PIRP Irp);
NTSTATUS DispatchDeviceControl(PDEVICE_OBJECT DeviceObject, PIRP Irp);

typedef struct _DEVICE_EXTENSION {
    IO_CSQ Csq;
    LIST_ENTRY IrpQueue;
    KSPIN_LOCK QueueLock;
} DEVICE_EXTENSION, *PDEVICE_EXTENSION;

#endif