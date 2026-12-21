
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80e080(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  uint uVar1;
  int extraout_RAX;
  int iVar2;
  int extraout_RAX_00;
  uint extraout_RCX;
  uint uVar3;
  uint extraout_RCX_00;
  int iVar4;
  uint extraout_RBX;
  uint uVar5;
  uint uVar6;
  int extraout_RBX_00;
  undefined8 extraout_R10;
  undefined8 uVar7;
  undefined8 extraout_R10_00;
  undefined8 extraout_R11;
  undefined8 uVar8;
  undefined8 extraout_R11_00;
  int unaff_R14;
  undefined8 in_stack_00000008;
  undefined1 auStack_58 [44];
  undefined4 uStack_2c;
  int iStack_28;
  uint uStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while (auStack_58 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_2c = param_1;
  uStack_18 = param_4;
  uStack_10 = param_5;
  func_0x00465962();
  func_80d2e0(0);
  iVar2 = extraout_RAX;
  uVar3 = extraout_RCX;
  uVar6 = extraout_RBX;
  uVar7 = extraout_R10;
  uVar8 = extraout_R11;
  for (iVar4 = 0; iVar4 < _tx2_internal_config_AvatarResInsertPad; iVar4 = iVar4 + 1) {
    uVar5 = uVar6;
    uVar1 = uVar6 + 1;
    if (uVar3 < uVar6 + 1) {
      iStack_28 = iVar4;
      uStack_20 = uVar6;
      func_0x0044b020(&UNK_00c42ea0,iVar2,uVar6,uVar3);
      iVar2 = extraout_RAX_00;
      uVar3 = extraout_RCX_00;
      iVar4 = iStack_28;
      uVar5 = uStack_20;
      uVar1 = extraout_RBX_00 + 1;
      uVar7 = extraout_R10_00;
      uVar8 = extraout_R11_00;
    }
    uVar6 = uVar1;
    *(undefined1 *)(iVar2 + uVar5) = 0;
  }
  func_803a60(0xffffffbb,uStack_2c,iVar2,uVar6,uVar3,uStack_18,uStack_10,uVar7,uVar8,
              in_stack_00000008);
  return;
}

