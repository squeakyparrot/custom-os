
/* timer runs at 10MHz
 * on the QEMU Virt board, the timer is independent of the
 * clock cycles. It just tickes 10M times per simulated second. */
#define RISCV_ACLINT_DEFAULT_TIMEBASE_FREQ 10000000