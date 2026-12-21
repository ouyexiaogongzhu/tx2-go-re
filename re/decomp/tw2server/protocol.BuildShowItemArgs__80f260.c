
void func_80f260(undefined8 param_1)

{
  int extraout_RDI;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000008;
  
  uStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x0080ef40();
  func_0x007eeda0();
  if (extraout_RDI != 0) {
    func_0x0040d440(&UNK_00c45360);
  }
  return;
}

