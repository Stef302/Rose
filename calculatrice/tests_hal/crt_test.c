/* crt_test.c -- entrée minimale pour qemu-arm-static (Linux EABI, ARM). */
void main(void);

static void sortir(int code) {
  __asm__ volatile("mov r0, %0\n movs r7, #1\n svc 0" : : "r"(code) : "r0", "r7");
  __builtin_unreachable();
}

void _start(void) {
  main();
  sortir(0);
}
