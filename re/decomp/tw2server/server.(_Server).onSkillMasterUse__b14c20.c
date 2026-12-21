
void func_b14c20(undefined8 *param_1,int param_2,undefined8 *param_3,undefined4 param_4)

{
  int iVar1;
  char extraout_BL;
  int unaff_R14;
  undefined1 auVar2 [16];
  undefined1 uStack0000000000000000;
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 *puStack0000000000000018;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  iVar1 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar1 == 0)) {
    uStack_20 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040ab00(*puStack0000000000000018);
    puStack_18 = &UNK_00c42360;
    auVar2 = func_0x004cc9c0(&UNK_00d1bc76,0x3f,&puStack_28,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar2._0_8_,auVar2._8_8_);
    return;
  }
  func_0x00b14460(puStack0000000000000008,iStack0000000000000010,iVar1,puStack0000000000000018,
                  param_4,&UNK_00cd9823,0xc);
  return;
}

