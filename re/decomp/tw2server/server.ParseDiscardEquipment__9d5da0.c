
undefined1  [32] func_9d5da0(int param_1,int param_2)

{
  uint uVar4;
  undefined1 auVar1 [32];
  undefined1 auVar2 [32];
  undefined1 auVar3 [32];
  int unaff_R14;
  undefined1 auVar5 [16];
  int iStack0000000000000008;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined *puStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  iStack0000000000000008 = param_1;
  while (&puStack_18 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 == 0) {
    auVar3._0_16_ = ZEXT816(0xffffffffffffffff);
    auVar3._16_8_ = &UNK_00d0b6e2;
    auVar3._24_8_ = 0x2d;
    return auVar3;
  }
  uVar4 = CONCAT71(0,*(byte *)(param_2 + -1 + iStack0000000000000008));
  if (uVar4 < 10) {
    uStack_50 = func_0x0040ab00(param_2);
    puStack_58 = &UNK_00c42360;
    uStack_40 = func_0x0040ab00(uVar4);
    puStack_48 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00cebf74,0x16,&puStack_58,2,2);
    auVar2._24_8_ = auVar5._8_8_;
    auVar2._8_8_ = 1;
    auVar2._0_8_ = uVar4;
    auVar2._16_8_ = auVar5._0_8_;
    return auVar2;
  }
  auVar5 = func_0x009b8180();
  uStack_30 = func_0x0040ab00(uVar4);
  puStack_38 = &UNK_00c42360;
  puStack_28 = &UNK_00c42360;
  puStack_20 = &UNK_0100fee0;
  uStack_10 = func_0x0040ab80(auVar5._0_8_,auVar5._8_8_);
  puStack_18 = &UNK_00c42c20;
  auVar5 = func_0x004cc9c0(&UNK_00d12bf8,0x34,&puStack_38,3,3);
  auVar1._24_8_ = auVar5._8_8_;
  auVar1._0_16_ = ZEXT816(0xffffffffffffffff);
  auVar1._16_8_ = auVar5._0_8_;
  return auVar1;
}

