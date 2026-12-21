
byte func_9d59e0(int param_1,int param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  uint uVar4;
  int unaff_R14;
  undefined1 auVar5 [16];
  int iStack0000000000000008;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined *puStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  iStack0000000000000008 = param_1;
  while (&uStack_40 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 < 3) {
    auVar5 = func_0x009b8180();
    uStack_70 = func_0x0040ab00(param_2);
    puStack_78 = &UNK_00c42360;
    puStack_68 = &UNK_00c42360;
    puStack_60 = &UNK_0100fbe8;
    uStack_50 = func_0x0040ab80(auVar5._0_8_,auVar5._8_8_);
    puStack_58 = &UNK_00c42c20;
    func_0x004cc9c0(&UNK_00d27b38,0x4d,&puStack_78,3,3);
    return 0;
  }
  uVar4 = param_2 - 3U & -((param_3 - param_2) + 3) >> 0x3f;
  bVar1 = *(byte *)(iStack0000000000000008 + uVar4);
  bVar2 = *(byte *)(iStack0000000000000008 + 1 + uVar4);
  uVar3 = *(undefined1 *)(iStack0000000000000008 + 2 + uVar4);
  if (3 < bVar1) {
    auVar5 = func_0x009b8180(iStack0000000000000008,param_2,param_3);
    uStack_70 = func_0x0040ab00(bVar1);
    puStack_78 = &UNK_00c42360;
    puStack_68 = &UNK_00c42360;
    puStack_60 = &UNK_0100fbe8;
    uStack_50 = func_0x0040ab80(auVar5._0_8_,auVar5._8_8_);
    puStack_58 = &UNK_00c42c20;
    func_0x004cc9c0(&UNK_00d0d601,0x2f,&puStack_78,3,3);
    return 0;
  }
  if (bVar2 < 0x18) {
    uStack_40 = func_0x0040ab00(param_2);
    puStack_48 = &UNK_00c42360;
    uStack_30 = func_0x0040ab00(bVar1);
    puStack_38 = &UNK_00c42360;
    uStack_20 = func_0x0040ab00(bVar2);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab00(uVar3);
    puStack_18 = &UNK_00c42360;
    func_0x004cc9c0(&UNK_00d24967,0x4a,&puStack_48,4,4);
    return bVar1;
  }
  auVar5 = func_0x009b8180(iStack0000000000000008,param_2,param_3);
  uStack_70 = func_0x0040ab00(bVar2);
  puStack_78 = &UNK_00c42360;
  puStack_68 = &UNK_00c42360;
  puStack_60 = &UNK_0100fca0;
  uStack_50 = func_0x0040ab80(auVar5._0_8_,auVar5._8_8_);
  puStack_58 = &UNK_00c42c20;
  func_0x004cc9c0(&UNK_00d0c546,0x2e,&puStack_78,3,3);
  return 0;
}

