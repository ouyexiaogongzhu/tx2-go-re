
undefined8 func_a54200(undefined8 *param_1,undefined8 param_2,int param_3)

{
  char cVar1;
  dword dVar2;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  undefined1 auStack_68 [24];
  int iStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  while (&puStack_38 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (*(int *)(param_3 + 0x18) < 4) {
    dVar2 = 0xffffffff;
  }
  else {
    dVar2 = **(dword **)(param_3 + 0x10);
  }
  if (((sdword)dVar2 < 0) || (*(int *)(param_3 + 0x18) != 4)) {
    return 0;
  }
  uStack_40 = param_2;
  iStack_50 = func_0x007ee040(dVar2 - 0x100000 & 0xffffff);
  if (iStack_50 == 0) {
    uStack_20 = func_0x0040aa80(dVar2);
    puStack_28 = &UNK_00c423e0;
    uStack_10 = func_0x0040aa80(dVar2 & 0xffffff);
    puStack_18 = &UNK_00c423e0;
    auVar3 = func_0x004cc9c0(&UNK_00d47cec,0x7a,&puStack_28,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return 0;
  }
  uStack_30 = func_0x0040ab80(*(undefined8 *)(iStack_50 + 0x10),*(undefined8 *)(iStack_50 + 0x18));
  puStack_38 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00cf94e1,0x1e,&puStack_38,1,1);
  uStack_48 = auVar3._0_8_;
  func_0x00465cc0(auStack_68,iStack_50 + 0x30,0x18);
  cVar1 = func_0x00a540a0(puStack0000000000000008,uStack_40,dVar2,uStack_48,auVar3._8_8_);
  if (cVar1 == '\0') {
    return 0;
  }
  uStack_20 = func_0x0040aa80(dVar2);
  puStack_28 = &UNK_00c423e0;
  uStack_10 = func_0x0040ab80(*(undefined8 *)(iStack_50 + 0x10),*(undefined8 *)(iStack_50 + 0x18));
  puStack_18 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d1df4b,0x42,&puStack_28,2,2);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  return 1;
}

