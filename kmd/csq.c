#include <ntddk.h>

#include <km.h>

VOID CsqInsertIrp(PIO_CSQ Csq, PIRP Irp) {
    PDEVICE_EXTENSION ext =
        CONTAINING_RECORD(Csq, DEVICE_EXTENSION, Csq);
    InsertTailList(
        &ext->IrpQueue,
        &Irp->Tail.Overlay.ListEntry);
}

VOID CsqRemoveIrp(PIO_CSQ Csq, PIRP Irp) {
    UNREFERENCED_PARAMETER(Csq);
    RemoveEntryList(&Irp->Tail.Overlay.ListEntry);
}

PIRP CsqPeekNextIrp(PIO_CSQ Csq, PIRP Irp, PVOID PeekContext) {
    PDEVICE_EXTENSION ext =
        CONTAINING_RECORD(Csq, DEVICE_EXTENSION, Csq);
    PLIST_ENTRY entry;
    UNREFERENCED_PARAMETER(PeekContext);
    entry = (Irp == NULL)
        ? ext->IrpQueue.Flink
        : Irp->Tail.Overlay.ListEntry.Flink;
    if (entry == &ext->IrpQueue) {
        return NULL;
    }
    return CONTAINING_RECORD(
        entry,
        IRP,
        Tail.Overlay.ListEntry);
}

VOID CsqAcquireLock(PIO_CSQ Csq, PKIRQL Irql) {
    PDEVICE_EXTENSION ext =
        CONTAINING_RECORD(Csq, DEVICE_EXTENSION, Csq);
    KeAcquireSpinLock(&ext->QueueLock, Irql);
}

VOID CsqReleaseLock(PIO_CSQ Csq, KIRQL Irql) {
    PDEVICE_EXTENSION ext =
        CONTAINING_RECORD(Csq, DEVICE_EXTENSION, Csq);
    KeReleaseSpinLock(&ext->QueueLock, Irql);
}

VOID CsqCompleteCanceledIrp(PIO_CSQ Csq, PIRP Irp) {
    UNREFERENCED_PARAMETER(Csq);
    Irp->IoStatus.Status = STATUS_CANCELLED;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
}