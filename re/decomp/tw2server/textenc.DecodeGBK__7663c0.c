
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [16] func_7663c0(int param_1,int param_2,undefined8 param_3)

{
  undefined1 auVar1 [16];
  undefined8 uVar2;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar3;
  int extraout_RCX;
  int extraout_RCX_00;
  int extraout_RBX;
  int extraout_RBX_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 uStack0000000000000000;
  int iStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined1 auStack_28 [8];
  undefined8 uStack_20;
  undefined8 uStack_18;
  
  iStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return ZEXT816(0);
  }
  uVar2 = (**(code **)(_golang_org_x_text_encoding_simplifiedchinese_GB18030 + 0x18))(_DAT_01964c68)
  ;
  func_0x00766520(&
                  go_itab__golang_org_x_text_encoding_Decoder_golang_org_x_text_transform_Transformer
                  ,uVar2,iStack0000000000000008,iStack0000000000000010,uStack0000000000000018);
  if ((extraout_RCX == 0) && (extraout_RBX != 0)) {
    auVar5._8_8_ = extraout_RBX;
    auVar5._0_8_ = extraout_RAX;
    return auVar5;
  }
  uVar2 = (**(code **)(_golang_org_x_text_encoding_simplifiedchinese_GBK + 0x18))(_DAT_01964c78);
  func_0x00766520(&
                  go_itab__golang_org_x_text_encoding_Decoder_golang_org_x_text_transform_Transformer
                  ,uVar2,iStack0000000000000008,iStack0000000000000010,uStack0000000000000018);
  if ((extraout_RCX_00 == 0) && (extraout_RBX_00 != 0)) {
    auVar4._8_8_ = extraout_RBX_00;
    auVar4._0_8_ = extraout_RAX_00;
    return auVar4;
  }
  uStack_20 = in_XMM15_Qb;
  uStack_18 = in_XMM15_Qa;
  for (iVar3 = 0; iVar3 < iStack0000000000000010; iVar3 = iVar3 + 1) {
    func_0x004d9140(auStack_28,*(undefined1 *)(iStack0000000000000008 + iVar3));
  }
  auVar1._8_8_ = uStack_18;
  auVar1._0_8_ = uStack_20;
  return auVar1;
}

