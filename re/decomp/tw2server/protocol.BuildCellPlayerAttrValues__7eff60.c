
undefined1  [40] func_7eff60(void)

{
  uint uVar1;
  int iVar2;
  uint uVar4;
  uint extraout_RCX;
  undefined1 auVar3 [40];
  undefined8 extraout_RSI;
  uint uVar5;
  int extraout_RDI;
  int iVar6;
  undefined8 uVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined1 auStack_2a8 [600];
  int iStack_50;
  uint uStack_48;
  uint uStack_40;
  int iStack_38;
  uint uStack_30;
  int iStack_28;
  int iStack_20;
  undefined8 uStack_18;
  undefined8 *puStack_10;
  
  while (auStack_2a8 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x0046576a();
  auVar8 = func_0x007f0120();
  if (extraout_RDI != 0) {
    auVar3._0_24_ = ZEXT824(0);
    auVar3._24_8_ = extraout_RDI;
    auVar3._32_8_ = extraout_RSI;
    return auVar3;
  }
  if (auVar8._8_8_ == 0) {
    uStack_40 = 0;
    uStack_48 = 0;
    iStack_20 = 0;
  }
  else {
    iStack_28 = 0;
    uStack_48 = 0;
    uVar4 = 0;
    iVar2 = 0;
    while( true ) {
      iStack_50 = auVar8._8_8_;
      puStack_10 = auVar8._0_8_;
      iVar6 = puStack_10[1];
      uVar1 = uStack_48 + iVar6;
      uVar5 = uStack_48;
      uVar7 = *puStack_10;
      if (uVar4 < uVar1) {
        uStack_30 = uStack_48;
        uStack_48 = uVar1;
        iStack_38 = iVar6;
        uStack_18 = *puStack_10;
        iVar2 = func_0x0044b020(&UNK_00c42ea0,iVar2,uStack_30,uVar4,uVar1);
        auVar8._8_8_ = iStack_50;
        auVar8._0_8_ = puStack_10;
        uVar4 = extraout_RCX;
        uVar5 = uStack_30;
        iVar6 = iStack_38;
        uVar7 = uStack_18;
        uVar1 = uStack_48;
      }
      uStack_48 = uVar1;
      iStack_50 = auVar8._8_8_;
      puStack_10 = auVar8._0_8_;
      uStack_40 = uVar4;
      iStack_20 = iVar2;
      func_0x00465cc0(iVar2 + uVar5,uVar7,iVar6);
      iStack_28 = iStack_28 + 1;
      if (iStack_50 <= iStack_28) break;
      auVar8._8_8_ = iStack_50;
      auVar8._0_8_ = (int)puStack_10 + 0x18;
      uVar4 = uStack_40;
      iVar2 = iStack_20;
    }
  }
  return ZEXT2440(CONCAT816(uStack_40,CONCAT88(uStack_48,iStack_20)));
}

