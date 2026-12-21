
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_802c80(undefined8 param_1)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000008;
  
  uStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_802ce0();
  return;
}

