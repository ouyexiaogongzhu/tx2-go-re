
void func_810a40(uint param_1,undefined8 param_2,undefined4 param_3,undefined2 param_4,
                undefined8 param_5,undefined8 param_6)

{
  undefined2 *extraout_RAX;
  uint uVar1;
  uint extraout_RCX;
  int iVar2;
  int extraout_RBX;
  uint uVar3;
  uint uVar4;
  undefined2 *puVar5;
  uint uVar6;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined2 uStack_38;
  undefined6 uStack_36;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while( true ) {
    if (*(undefined8 **)(unaff_R14 + 0x10) < &uStack_18) break;
    func_0x00462c60();
    param_1 = param_1 & 0xff;
  }
  _uStack_38 = CONCAT62((int6)((uint)in_XMM15_Qa >> 0x10),param_4);
  uVar3 = 0x20;
  puVar5 = &uStack_38;
  uVar1 = param_1;
  uVar4 = 2;
  uStack_18 = param_5;
  uStack_10 = param_6;
  for (iVar2 = 0; iVar2 < 0x1e; iVar2 = iVar2 + 1) {
    uVar6 = uVar4 + 1;
    if (uVar3 < uVar6) {
      func_0x0044b020(&UNK_00c42ea0,puVar5,uVar4,uVar3,uVar6);
      uVar6 = extraout_RBX + 1;
      uVar1 = param_1 & 0xff;
      param_5 = uStack_18;
      uVar3 = extraout_RCX;
      param_6 = uStack_10;
      puVar5 = extraout_RAX;
    }
    *(undefined1 *)((int)puVar5 + uVar4) = 0;
    uVar4 = uVar6;
  }
  func_803bc0(uVar1,param_3,param_2,puVar5,uVar4,uVar3,param_5,param_6);
  return;
}

