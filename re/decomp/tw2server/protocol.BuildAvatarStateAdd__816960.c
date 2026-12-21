
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
func_816960(undefined4 param_1,int param_2,undefined8 param_3,undefined8 param_4,int param_5,
           undefined8 param_6,undefined8 param_7)

{
  undefined1 *puVar1;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  undefined8 uVar2;
  int iVar3;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint uVar4;
  uint extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined1 uVar5;
  int iVar6;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  undefined1 *puVar7;
  undefined1 *unaff_RBP;
  int iVar8;
  int iVar9;
  int extraout_RSI;
  uint uVar10;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  uint uVar11;
  int unaff_R14;
  uint uVar12;
  
  do {
    puVar7 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -8)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      if ((param_5 != 2) && (param_5 != 4)) {
        return 0;
      }
      if (param_2 < 1) {
        return 0;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(int *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_6;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_7;
      *(undefined4 *)((int)register0x00000020 + -0x44) = param_1;
      *(int *)((int)register0x00000020 + -0x38) = param_5 + 3;
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8169f7;
      puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
      iVar6 = *(int *)((int)register0x00000020 + 0x18);
      if (iVar6 < 0) {
        iVar6 = 0;
      }
      *(int *)((int)register0x00000020 + -0x20) = iVar6;
      iVar8 = *(int *)((int)register0x00000020 + 0x20);
      if (iVar8 < 0) {
        iVar8 = 0;
      }
      *(int *)((int)register0x00000020 + -0x28) = iVar8;
      uVar10 = *(uint *)((int)register0x00000020 + -0x38);
      if (uVar10 < 2) {
        *(undefined8 *)((int)register0x00000020 + -0x90) = 0x816a4a;
        func_0x0044b020(&UNK_00c42ea0,puVar1,0,uVar10,2);
        iVar3 = extraout_RBX + 2;
        iVar8 = *(int *)((int)register0x00000020 + -0x28);
        iVar6 = *(int *)((int)register0x00000020 + -0x20);
        puVar1 = extraout_RAX;
        uVar10 = extraout_RCX;
      }
      else {
        iVar3 = 2;
      }
      uVar5 = (undefined1)iVar6;
      uVar2 = *(undefined8 *)((int)register0x00000020 + 0x10);
      *puVar1 = (char)uVar2;
      puVar1[1] = (char)((uint)uVar2 >> 8);
      uVar11 = iVar3 + 1;
      if (uVar10 < uVar11) {
        *(int *)((int)register0x00000020 + -0x40) = iVar3;
        *(undefined8 *)((int)register0x00000020 + -0x90) = 0x816a91;
        func_0x0044b020(&UNK_00c42ea0,puVar1,iVar3,uVar10,uVar11);
        uVar11 = extraout_RBX_00 + 1;
        uVar5 = (undefined1)*(undefined8 *)((int)register0x00000020 + -0x20);
        iVar8 = *(int *)((int)register0x00000020 + -0x28);
        iVar3 = *(int *)((int)register0x00000020 + -0x40);
        puVar1 = extraout_RAX_00;
        uVar10 = extraout_RCX_00;
      }
      puVar7 = (undefined1 *)((int)register0x00000020 + -0x88);
      puVar1[iVar3] = uVar5;
      iVar3 = *(int *)((int)register0x00000020 + 0x28);
      iVar6 = 0;
      while( true ) {
        if (iVar3 <= iVar6) {
          if (_tx2_internal_config_AvatarStateAddSubIdx < 0) {
            *(undefined8 *)((int)register0x00000020 + -0x90) = 0x816b8e;
            uVar2 = func_803a60(tx2_internal_config_AvatarStateAddMsgID,
                                *(undefined4 *)((int)register0x00000020 + -0x44),puVar1,uVar11,
                                uVar10,*(undefined8 *)((int)register0x00000020 + -0x10),
                                *(undefined8 *)((int)register0x00000020 + -0x18));
            return uVar2;
          }
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x816bc5;
          uVar2 = func_803bc0(tx2_internal_config_AvatarStateAddMsgID,
                              *(undefined4 *)((int)register0x00000020 + -0x44),
                              _tx2_internal_config_AvatarStateAddSubIdx,puVar1,uVar11,uVar10,
                              *(undefined8 *)((int)register0x00000020 + -0x10),
                              *(undefined8 *)((int)register0x00000020 + -0x18));
          return uVar2;
        }
        uVar4 = iVar6 << 3;
        if ((int)uVar4 < 0) break;
        uVar12 = uVar11 + 1;
        iVar9 = iVar8 >> (((byte)uVar4 | ~-(uVar4 < 0x40)) & 0x3f);
        if (uVar10 < uVar12) {
          *(int *)((int)register0x00000020 + -0x20) = iVar6;
          *(int *)((int)register0x00000020 + -0x30) = iVar9;
          *(uint *)((int)register0x00000020 + -0x40) = uVar11;
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x816b35;
          func_0x0044b020(&UNK_00c42ea0,puVar1,uVar11,uVar10,uVar12);
          uVar12 = extraout_RBX_01 + 1;
          iVar3 = *(int *)((int)register0x00000020 + 0x28);
          iVar9 = *(int *)((int)register0x00000020 + -0x30);
          uVar11 = *(uint *)((int)register0x00000020 + -0x40);
          iVar6 = *(int *)((int)register0x00000020 + -0x20);
          iVar8 = *(int *)((int)register0x00000020 + -0x28);
          puVar1 = extraout_RAX_01;
          uVar10 = extraout_RCX_01;
        }
        puVar1[uVar11] = (char)iVar9;
        iVar6 = iVar6 + 1;
        uVar11 = uVar12;
      }
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x816bda;
      param_1 = func_0x00435de0();
      param_3 = extraout_RCX_02;
      param_2 = extraout_RBX_02;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
    }
    *(undefined4 *)(puVar7 + 8) = param_1;
    *(int *)(puVar7 + 0x10) = param_2;
    *(undefined8 *)(puVar7 + 0x18) = param_3;
    *(undefined8 *)(puVar7 + 0x20) = param_4;
    *(int *)(puVar7 + 0x28) = param_5;
    *(undefined8 *)(puVar7 + 0x30) = param_6;
    *(undefined8 *)(puVar7 + 0x38) = param_7;
    *(undefined8 *)(puVar7 + -8) = 0x816c05;
    func_0x00462c60();
    param_1 = *(undefined4 *)(puVar7 + 8);
    param_2 = *(int *)(puVar7 + 0x10);
    param_3 = *(undefined8 *)(puVar7 + 0x18);
    param_4 = *(undefined8 *)(puVar7 + 0x20);
    param_5 = *(int *)(puVar7 + 0x28);
    param_6 = *(undefined8 *)(puVar7 + 0x30);
    param_7 = *(undefined8 *)(puVar7 + 0x38);
    register0x00000020 = (BADSPACEBASE *)puVar7;
  } while( true );
}

