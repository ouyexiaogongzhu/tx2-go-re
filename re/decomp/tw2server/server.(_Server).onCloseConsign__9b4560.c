
void func_9b4560(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 uVar2;
  char extraout_BL;
  undefined8 uVar3;
  int unaff_R14;
  undefined1 auVar4 [16];
  undefined1 uStack0000000000000000;
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000020 = param_4;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iVar1 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  uVar3 = *(undefined8 *)(iStack0000000000000010 + 0xc0);
  uVar2 = *(undefined8 *)(iStack0000000000000010 + 200);
  if ((extraout_BL != '\0') && (iVar1 != 0)) {
    uVar3 = *(undefined8 *)(iVar1 + 0x50);
    uVar2 = *(undefined8 *)(iVar1 + 0x58);
  }
  uStack_20 = func_0x0040ab80(uVar3,uVar2);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab00(uStack0000000000000020);
  puStack_18 = &UNK_00c42360;
  auVar4 = func_0x004cc9c0(&UNK_00d37645,0x5f,&puStack_28,2,2);
  func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
  return;
}

