
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80e200(undefined8 param_1,undefined4 param_2,undefined8 param_3,dword param_4,
                undefined8 param_5,undefined8 param_6)

{
  uint uVar1;
  undefined8 uVar2;
  int extraout_RAX;
  int iVar3;
  int extraout_RAX_00;
  undefined4 extraout_ECX;
  uint extraout_RCX;
  uint uVar4;
  uint extraout_RCX_00;
  int iVar5;
  uint extraout_RBX;
  uint uVar6;
  uint uVar7;
  int extraout_RBX_00;
  undefined8 extraout_R10;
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
    param_4 = param_4 & 0xff;
  }
  uStack_2c = param_2;
  uStack_18 = param_6;
  uStack_10 = param_5;
  uVar2 = func_0x00465962();
  func_80d2e0(uVar2,extraout_ECX,param_4);
  iVar3 = extraout_RAX;
  uVar4 = extraout_RCX;
  uVar7 = extraout_RBX;
  uVar2 = extraout_R10;
  uVar8 = extraout_R11;
  for (iVar5 = 0; iVar5 < _tx2_internal_config_AvatarResInsertPad; iVar5 = iVar5 + 1) {
    uVar6 = uVar7;
    uVar1 = uVar7 + 1;
    if (uVar4 < uVar7 + 1) {
      iStack_28 = iVar5;
      uStack_20 = uVar7;
      func_0x0044b020(&UNK_00c42ea0,iVar3,uVar7,uVar4);
      iVar3 = extraout_RAX_00;
      uVar4 = extraout_RCX_00;
      iVar5 = iStack_28;
      uVar6 = uStack_20;
      uVar1 = extraout_RBX_00 + 1;
      uVar2 = extraout_R10_00;
      uVar8 = extraout_R11_00;
    }
    uVar7 = uVar1;
    *(undefined1 *)(iVar3 + uVar6) = 0;
  }
  func_803a60(0xffffffbb,uStack_2c,iVar3,uVar7,uVar4,uStack_10,uStack_18,uVar2,uVar8,
              in_stack_00000008);
  return;
}

