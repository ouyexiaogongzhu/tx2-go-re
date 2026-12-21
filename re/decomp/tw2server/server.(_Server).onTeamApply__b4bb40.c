
void func_b4bb40(undefined8 *param_1,int param_2,int param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  undefined8 uVar5;
  int unaff_R14;
  undefined1 auVar6 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  int iStack0000000000000020;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&uStack_10 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    iVar4 = 0;
  }
  else {
    auVar6 = func_0x00af80a0();
    for (iVar2 = 0; iVar2 < auVar6._8_8_; iVar2 = iVar2 + 1) {
      iVar4 = *(int *)(auVar6._0_8_ + iVar2 * 8);
      if (*(int *)(iVar4 + 0x10) == iStack0000000000000010) goto LAB_00b4bbb6;
    }
    iVar4 = 0;
  }
LAB_00b4bbb6:
  if (iVar4 == 0) {
    if (iStack0000000000000010 == 0) {
      uVar5 = 5;
      puVar3 = &UNK_00cd1a13;
    }
    else {
      puVar3 = *(undefined **)(iStack0000000000000010 + 0xc0);
      uVar5 = *(undefined8 *)(iStack0000000000000010 + 200);
    }
    uStack_30 = func_0x0040ab80(puVar3,uVar5);
    puStack_38 = &UNK_00c42c20;
    auVar6 = func_0x004cc9c0(&UNK_00d17d1e,0x3a,&puStack_38,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  if (iStack0000000000000020 < 4) {
    uStack_20 = func_0x0040ab80(*(undefined8 *)(iVar4 + 0x50),*(undefined8 *)(iVar4 + 0x58));
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040ab00(iStack0000000000000020);
    puStack_18 = &UNK_00c42360;
    auVar6 = func_0x004cc9c0(&UNK_00d2b98a,0x51,&puStack_28,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  uVar1 = *(undefined4 *)
           (iStack0000000000000018 +
           (iStack0000000000000020 - 4U & -((param_5 - iStack0000000000000020) + 4) >> 0x3f));
  iVar2 = func_0x00b4e280(puStack0000000000000008,uVar1);
  if (iVar2 == 0) {
    uStack_20 = func_0x0040ab80(*(undefined8 *)(iVar4 + 0x50),*(undefined8 *)(iVar4 + 0x58));
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040aa80(uVar1);
    puStack_18 = &UNK_00c423e0;
    auVar6 = func_0x004cc9c0(&UNK_00d4d49b,0x88,&puStack_28,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    func_0x00987160(puStack0000000000000008,iStack0000000000000010,iVar4,0,0,&UNK_00cd2f81,6,
                    &UNK_00d11bc2,0x33);
    return;
  }
  if (iVar2 == iVar4) {
    uStack_20 = func_0x0040ab80(*(undefined8 *)(iVar4 + 0x50),*(undefined8 *)(iVar4 + 0x58));
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040aa80(uVar1);
    puStack_18 = &UNK_00c423e0;
    auVar6 = func_0x004cc9c0(&UNK_00d15383,0x37,&puStack_28,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  func_0x00b4cfe0(puStack0000000000000008,2,iVar4,*(undefined8 *)(iVar2 + 0x50),
                  *(undefined8 *)(iVar2 + 0x58),0);
  return;
}

