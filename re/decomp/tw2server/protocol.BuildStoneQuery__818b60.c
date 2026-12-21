
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_818b60(double param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9,undefined8 param_10)

{
  uint uVar1;
  double dVar2;
  undefined1 *puVar3;
  undefined1 *extraout_RAX;
  int iVar4;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  int iVar5;
  int iVar6;
  int extraout_RBX;
  uint uVar7;
  uint uVar8;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000020;
  double dStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined8 uStack0000000000000040;
  double adStack_40 [4];
  undefined1 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000010 = param_5;
  uStack0000000000000020 = param_7;
  dStack0000000000000030 = param_1;
  uStack0000000000000038 = param_2;
  uStack0000000000000040 = param_3;
  while (adStack_40 + 2 <= *(double **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_18 = param_10;
  uStack_10 = param_9;
  auVar9 = func_0x00805240(uStack0000000000000010,param_6,uStack0000000000000020,param_8);
  iVar6 = auVar9._8_8_;
  adStack_40[3] = auVar9._0_8_;
  uVar8 = iVar6 + 0xd;
  puVar3 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
  if (uVar8 == 0) {
    func_0x0044b020(&UNK_00c42ea0,puVar3,0,0,1);
    iVar5 = extraout_RBX + 1;
    puVar3 = extraout_RAX;
    uVar8 = extraout_RCX;
  }
  else {
    iVar5 = 1;
  }
  *puVar3 = auVar9[8];
  if (uVar8 < (uint)(iVar5 + iVar6)) {
    puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,iVar5);
    uVar8 = extraout_RCX_00;
  }
  puStack_20 = puVar3;
  func_0x00465cc0(puVar3 + iVar5,adStack_40[3],iVar6);
  adStack_40[0] = dStack0000000000000030;
  adStack_40[1] = (double)uStack0000000000000038;
  adStack_40[2] = (double)uStack0000000000000040;
  puVar3 = puStack_20;
  uVar7 = iVar5 + iVar6;
  for (iVar4 = 0; iVar4 < 3; iVar4 = iVar4 + 1) {
    dVar2 = adStack_40[iVar4];
    uVar1 = uVar7 + 4;
    if (uVar8 < uVar1) {
      puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,uVar7,uVar8,uVar1);
      uVar8 = extraout_RCX_01;
    }
    *(float *)(puVar3 + uVar7) = (float)dVar2;
    uVar7 = uVar1;
  }
  if (_tx2_internal_config_StoneCMQuerySubIdx < 0) {
    func_803a60(tx2_internal_config_StoneCMQueryMsgID,param_4,puVar3,uVar7,uVar8,uStack_10,uStack_18
               );
    return;
  }
  func_803bc0(tx2_internal_config_StoneCMQueryMsgID,param_4,_tx2_internal_config_StoneCMQuerySubIdx,
              puVar3,uVar7,uVar8,uStack_10,uStack_18);
  return;
}

