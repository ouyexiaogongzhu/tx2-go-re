
undefined1  [24] func_7efd80(void)

{
  uint uVar1;
  undefined4 *puVar2;
  uint extraout_RCX;
  undefined1 auVar3 [24];
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined8 uVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined1 auStack_98 [64];
  uint uStack_58;
  uint uStack_50;
  int iStack_48;
  int iStack_40;
  uint uStack_38;
  int iStack_30;
  undefined4 *puStack_28;
  undefined8 *puStack_20;
  undefined8 uStack_18;
  undefined8 *puStack_10;
  
  while (auStack_98 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x00465938();
  auVar8 = func_0x007efc20();
  iStack_48 = auVar8._8_8_;
  puStack_20 = auVar8._0_8_;
  puVar2 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,4);
  *puVar2 = (sdword)iStack_48;
  if (iStack_48 == 0) {
    uStack_50 = 4;
    uStack_58 = 4;
  }
  else {
    iStack_30 = 0;
    uStack_58 = 4;
    puStack_10 = puStack_20;
    uVar4 = 4;
    while( true ) {
      iVar6 = puStack_10[1];
      uVar1 = uStack_58 + iVar6;
      uVar5 = uStack_58;
      uVar7 = *puStack_10;
      if (uVar4 < uVar1) {
        uStack_38 = uStack_58;
        uStack_58 = uVar1;
        iStack_40 = iVar6;
        uStack_18 = *puStack_10;
        puVar2 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uStack_38,uVar4,uVar1);
        uVar4 = extraout_RCX;
        uVar5 = uStack_38;
        iVar6 = iStack_40;
        uVar7 = uStack_18;
        uVar1 = uStack_58;
      }
      uStack_58 = uVar1;
      uStack_50 = uVar4;
      puStack_28 = puVar2;
      func_0x00465cc0((int)puVar2 + uVar5,uVar7,iVar6);
      iStack_30 = iStack_30 + 1;
      puVar2 = puStack_28;
      if (iStack_48 <= iStack_30) break;
      puStack_10 = puStack_10 + 3;
      uVar4 = uStack_50;
    }
  }
  auVar3._8_8_ = uStack_58;
  auVar3._0_8_ = puVar2;
  auVar3._16_8_ = uStack_50;
  return auVar3;
}

