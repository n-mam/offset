#ifndef CSQ_H
#define CSQ_H

VOID CsqInsertIrp(PIO_CSQ Csq, PIRP Irp);
VOID CsqRemoveIrp(PIO_CSQ Csq, PIRP Irp);
VOID CsqReleaseLock(PIO_CSQ Csq, KIRQL Irql);
VOID CsqAcquireLock(PIO_CSQ Csq, PKIRQL Irql);
VOID CsqCompleteCanceledIrp(PIO_CSQ Csq, PIRP Irp);
PIRP CsqPeekNextIrp(PIO_CSQ Csq, PIRP Irp, PVOID PeekContext);

// Suppose you have a worker thread processing queued requests.
// You can dequeue the next IRP like this:
// PIRP irp = IoCsqRemoveNextIrp(&ext->Csq, NULL);
// if (irp != nullptr) {
//     // Process request
//     irp->IoStatus.Status = STATUS_SUCCESS;
//     irp->IoStatus.Information = 0;
//     IoCompleteRequest(irp, IO_NO_INCREMENT);
// }
#endif