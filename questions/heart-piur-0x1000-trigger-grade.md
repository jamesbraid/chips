# HEART PIUR_ACC_ERR: is the write to offset 0x1000 established or inferred

devices/heart/README.md grades the trigger "established by a public source": Linux's header comment on the
`undefined` field at offset 0x1000 says a write to it triggers PIUR_ACC_ERR (arch/mips/include/asm/sgi/heart.h at
db2ddb87143519e20a95aa36c60b36107b736a58, the struct comment for the field between the 0x1000 pad and the 0x10000
IMR block).

- Reading A: established. The public Linux header states it, as the README says.
- Reading B: inferred. It is one driver comment, not a measurement, and Linux never writes the register. The chips
  rule is that a public Linux header counts as established once the IRIX source confirms it. The IRIX the HEART error code
  comment for PIUR_AccessErr describes an access to an undefined register or an illegal access type, but not the
  offset.

Routes tried: the Linux header, the IRIX the HEART error code comment. Next: the diagnostic's PIU access test in the
stripped `ide.IP30` (the README's own next step), which would show whether offset 0x1000 is tested.
