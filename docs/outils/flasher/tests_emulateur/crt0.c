/* crt0 du banc : appelle main puis quitte proprement (svc 0, r7=1).
 * L'interpréteur Thumb du flasheur traite ce même svc comme « fin ». */
extern int main(void);
void _debut(void) {
  main();
  register int r0 __asm__("r0") = 0;
  __asm__ volatile("movs r7, #1\n svc 0" : : "r"(r0) : "r7", "memory");
  for (;;) {}
}
