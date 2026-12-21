
undefined8 func_766cc0(int param_1,int param_2)

{
  undefined8 uVar1;
  int iVar2;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined1 uStack0000000000000000;
  int iStack0000000000000008;
  int iStack0000000000000010;
  
  iStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 != 0) {
    for (iVar2 = 0; iVar2 < iStack0000000000000010; iVar2 = iVar2 + 1) {
      if (0x7f < *(byte *)(iStack0000000000000008 + iVar2)) {
        func_766620();
        auVar3 = func_7663c0();
        if (auVar3._8_8_ == iStack0000000000000010) {
          uVar1 = func_0x004029c0(auVar3._0_8_,iStack0000000000000008,auVar3._8_8_);
        }
        else {
          uVar1 = 0;
        }
        return uVar1;
      }
    }
  }
  return 1;
}

