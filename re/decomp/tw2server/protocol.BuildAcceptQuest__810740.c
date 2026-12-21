
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_810740(undefined4 param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined2 *extraout_RAX;
  uint extraout_RCX;
  int iVar1;
  uint uVar2;
  int extraout_RBX;
  uint uVar3;
  undefined2 *puVar4;
  uint uVar5;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined2 uStack_38;
  undefined6 uStack_36;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while (&uStack_10 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  _uStack_38 = CONCAT62((int6)((uint)in_XMM15_Qa >> 0x10),param_2);
  uVar2 = 0x20;
  puVar4 = &uStack_38;
  uVar3 = 2;
  uStack_18 = param_4;
  uStack_10 = param_3;
  for (iVar1 = 0; iVar1 < 0x1e; iVar1 = iVar1 + 1) {
    uVar5 = uVar3 + 1;
    if (uVar2 < uVar5) {
      func_0x0044b020(&UNK_00c42ea0,puVar4,uVar3,uVar2,uVar5);
      uVar5 = extraout_RBX + 1;
      param_3 = uStack_10;
      uVar2 = extraout_RCX;
      param_4 = uStack_18;
      puVar4 = extraout_RAX;
    }
    *(undefined1 *)((int)puVar4 + uVar3) = 0;
    uVar3 = uVar5;
  }
  func_803bc0(tx2_internal_config_AvatarAcceptQuestMsgID,param_1,
              _tx2_internal_config_AvatarAcceptQuestSubIdx,puVar4,uVar3,uVar2,param_3,param_4);
  return;
}

