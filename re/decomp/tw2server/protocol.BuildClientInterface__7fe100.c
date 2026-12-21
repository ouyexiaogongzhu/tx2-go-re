
void func_7fe100(undefined1 param_1,undefined8 param_2,int param_3,undefined8 param_4,
                undefined4 *param_5,undefined4 *param_6)

{
  undefined2 *puVar1;
  undefined2 *extraout_RAX;
  undefined2 *extraout_RAX_00;
  undefined2 *extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  uint uVar5;
  uint uVar6;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 uStack0000000000000010;
  undefined1 uStack_40;
  undefined7 uStack_3f;
  undefined1 auStack_38 [8];
  undefined8 uStack_30;
  int iStack_28;
  undefined8 uStack_20;
  
  uStack0000000000000010 = param_2;
  while (auStack_38 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_5 == (undefined4 *)0x0) {
    _uStack_40 = CONCAT71((int7)((uint)in_XMM15_Qa >> 8),param_1);
    uStack_30 = uStack0000000000000010;
    iStack_28 = param_3;
    uStack_20 = param_4;
    func_7ee7c0(0,&uStack_40,1,1);
    return;
  }
  uVar6 = param_3 + 0xd;
  puVar1 = (undefined2 *)func_0x0044af40(&UNK_00c42ea0,0,uVar6);
  if (uVar6 < 2) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,0,uVar6,2);
    iVar3 = extraout_RBX + 2;
    puVar1 = extraout_RAX;
    uVar6 = extraout_RCX;
  }
  else {
    iVar3 = 2;
  }
  *puVar1 = 0x1b8;
  uVar2 = *param_5;
  uVar4 = iVar3 + 4;
  if (uVar6 < uVar4) {
    puVar1 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar1,iVar3,uVar6,uVar4);
    uVar6 = extraout_RCX_00;
  }
  *(undefined4 *)((int)puVar1 + iVar3) = uVar2;
  uVar5 = iVar3 + 5;
  if (uVar6 < uVar5) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,uVar4);
    uVar5 = extraout_RBX_00 + 1;
    puVar1 = extraout_RAX_00;
    uVar6 = extraout_RCX_01;
  }
  *(undefined1 *)(iVar3 + 4 + (int)puVar1) = param_1;
  uVar4 = uVar5 + 2;
  if (uVar6 < uVar4) {
    func_0x0044b020(&UNK_00c42ea0,puVar1,uVar5,uVar6,uVar4);
    uVar4 = extraout_RBX_01 + 2;
    puVar1 = extraout_RAX_01;
    uVar6 = extraout_RCX_02;
  }
  *(char *)((int)puVar1 + uVar5) = (char)((uint)param_3 >> 8);
  *(char *)((int)puVar1 + uVar5 + 1) = (char)param_3;
  uVar5 = uVar4 + param_3;
  if (uVar6 < uVar5) {
    puVar1 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar1,uVar4);
    uVar6 = extraout_RCX_03;
  }
  func_0x00465cc0((int)puVar1 + uVar4,uStack0000000000000010,param_3);
  if (param_6 == (undefined4 *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *param_6;
  }
  uVar4 = uVar4 + param_3 + 4;
  if (uVar6 < uVar4) {
    puVar1 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puVar1,uVar5,uVar6,uVar4);
  }
  *(undefined4 *)((int)puVar1 + uVar5) = uVar2;
  return;
}

