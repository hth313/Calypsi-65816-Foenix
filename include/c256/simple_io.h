struct SimpleIO {
  char _skip0[0x60];              // $AF:1000..$AF:105F
  struct _PS2 ps2;                // $AF:1060..$AF:1064 (or +3 pad = 8 bytes)
  char _skip1[0x3F8 - 0x60 - sizeof(struct _PS2)]; // $AF:1068..$AF:13F7
  struct _UART16550 uart;         // $AF:13F8..$AF:13FF (8 bytes)
};
