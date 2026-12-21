
void func_80d2e0(undefined8 param_1,undefined1 param_2,undefined1 param_3)

{
  undefined1 *extraout_RAX;
  uint extraout_RCX;
  uint extraout_RCX_00;
  int extraout_RBX;
  int unaff_R14;
  undefined1 auVar1 [16];
  int in_stack_00000010;
  int in_stack_00000090;
  undefined8 uStack00000000000000a0;
  undefined1 uStack00000000000000a8;
  undefined1 uStack00000000000000a9;
  undefined1 auStack_50 [24];
  int iStack_38;
  uint uStack_30;
  uint uStack_28;
  int iStack_20;
  undefined1 *puStack_18;
  undefined8 uStack_10;
  
  uStack00000000000000a0 = param_1;
  uStack00000000000000a9 = param_3;
  uStack00000000000000a8 = param_2;
  while (auStack_50 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_30 = in_stack_00000090 + in_stack_00000010 + 6;
  puStack_18 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,uStack_30);
  if (uStack_30 == 0) {
    func_0x0044b020(&UNK_00c42ea0,puStack_18,0,0,1);
    iStack_38 = extraout_RBX + 1;
    puStack_18 = extraout_RAX;
    uStack_30 = extraout_RCX;
  }
  else {
    iStack_38 = 1;
  }
  *puStack_18 = (char)uStack00000000000000a0;
  func_0x00465962();
  auVar1 = func_0x0080d540();
  iStack_20 = auVar1._8_8_;
  uStack_28 = iStack_20 + iStack_38;
  if (uStack_30 < uStack_28) {
    uStack_10 = auVar1._0_8_;
    puStack_18 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puStack_18);
    auVar1._8_8_ = iStack_20;
    auVar1._0_8_ = uStack_10;
    uStack_30 = extraout_RCX_00;
  }
  iStack_20 = auVar1._8_8_;
  func_0x00465cc0(puStack_18 + iStack_38,auVar1._0_8_,iStack_20);
  if (uStack_30 < iStack_20 + iStack_38 + 2U) {
    puStack_18 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puStack_18,uStack_28);
  }
  puStack_18[uStack_28] = uStack00000000000000a8;
  puStack_18[uStack_28 + 1] = uStack00000000000000a9;
  return;
}

