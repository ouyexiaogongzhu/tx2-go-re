
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
func_8193e0(undefined4 param_1,undefined8 param_2,undefined8 param_3,int param_4,undefined8 param_5,
           undefined8 param_6)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined8 uVar3;
  uint uVar4;
  uint extraout_RCX;
  uint extraout_RCX_00;
  undefined8 extraout_RCX_01;
  int iVar5;
  int iVar6;
  int extraout_RBX;
  int iVar7;
  uint uVar8;
  int extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined1 *puVar9;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  uint uVar10;
  int extraout_RDI;
  undefined8 extraout_R8;
  int iVar11;
  int unaff_R14;
  
  do {
    puVar9 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -8)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined4 *)((int)register0x00000020 + -0x44) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_6;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_5;
      if ((param_4 != 2) && (param_4 != 4)) {
        return 0;
      }
      *(int *)((int)register0x00000020 + 0x20) = param_4;
      *(int *)((int)register0x00000020 + -0x40) = param_4 + 1;
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x819466;
      puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
      iVar5 = *(int *)((int)register0x00000020 + 0x18);
      if (iVar5 < 0) {
        iVar5 = 0;
      }
      *(int *)((int)register0x00000020 + -0x20) = iVar5;
      uVar10 = *(uint *)((int)register0x00000020 + -0x40);
      if (uVar10 == 0) {
        *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8194a5;
        func_0x0044b020(&UNK_00c42ea0,puVar2,0,0,1);
        uVar4 = extraout_RBX + 1;
        iVar5 = *(int *)((int)register0x00000020 + -0x20);
        puVar2 = extraout_RAX;
        uVar10 = extraout_RCX;
      }
      else {
        uVar4 = 1;
      }
      puVar9 = (undefined1 *)((int)register0x00000020 + -0x88);
      *puVar2 = (char)*(undefined8 *)((int)register0x00000020 + 0x10);
      iVar11 = *(int *)((int)register0x00000020 + 0x20);
      iVar7 = 0;
      while( true ) {
        if (iVar11 <= iVar7) {
          if (_tx2_internal_config_AvatarOrderCoolDownSubIdx < 0) {
            *(undefined8 *)((int)register0x00000020 + -0x90) = 0x81958b;
            uVar3 = func_803a60(tx2_internal_config_AvatarOrderCoolDownMsgID,
                                *(undefined4 *)((int)register0x00000020 + -0x44),puVar2,uVar4,uVar10
                                ,*(undefined8 *)((int)register0x00000020 + -0x18),
                                *(undefined8 *)((int)register0x00000020 + -0x10));
            return uVar3;
          }
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8195c5;
          uVar3 = func_803bc0(tx2_internal_config_AvatarOrderCoolDownMsgID,
                              *(undefined4 *)((int)register0x00000020 + -0x44),
                              _tx2_internal_config_AvatarOrderCoolDownSubIdx,puVar2,uVar4,uVar10,
                              *(undefined8 *)((int)register0x00000020 + -0x18),
                              *(undefined8 *)((int)register0x00000020 + -0x10));
          return uVar3;
        }
        uVar8 = iVar7 << 3;
        if ((int)uVar8 < 0) break;
        iVar6 = iVar5 >> (((byte)uVar8 | ~-(uVar8 < 0x40)) & 0x3f);
        uVar1 = uVar4 + 1;
        uVar8 = uVar4;
        if (uVar10 < uVar4 + 1) {
          *(int *)((int)register0x00000020 + -0x28) = iVar7;
          *(int *)((int)register0x00000020 + -0x30) = iVar6;
          *(uint *)((int)register0x00000020 + -0x38) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x819532;
          func_0x0044b020(&UNK_00c42ea0,puVar2,uVar4);
          iVar6 = *(int *)((int)register0x00000020 + -0x30);
          uVar8 = *(uint *)((int)register0x00000020 + -0x38);
          iVar11 = *(int *)((int)register0x00000020 + 0x20);
          iVar7 = *(int *)((int)register0x00000020 + -0x28);
          iVar5 = *(int *)((int)register0x00000020 + -0x20);
          puVar2 = extraout_RAX_00;
          uVar1 = extraout_RBX_00 + 1;
          uVar10 = extraout_RCX_00;
        }
        uVar4 = uVar1;
        puVar2[uVar8] = (char)iVar6;
        iVar7 = iVar7 + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8195da;
      param_1 = func_0x00435de0();
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_01;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
    }
    *(undefined4 *)(puVar9 + 8) = param_1;
    *(undefined8 *)(puVar9 + 0x10) = param_2;
    *(undefined8 *)(puVar9 + 0x18) = param_3;
    *(int *)(puVar9 + 0x20) = param_4;
    *(undefined8 *)(puVar9 + 0x28) = param_5;
    *(undefined8 *)(puVar9 + 0x30) = param_6;
    *(undefined8 *)(puVar9 + -8) = 0x8195fd;
    func_0x00462c60();
    param_1 = *(undefined4 *)(puVar9 + 8);
    param_2 = *(undefined8 *)(puVar9 + 0x10);
    param_3 = *(undefined8 *)(puVar9 + 0x18);
    param_4 = *(int *)(puVar9 + 0x20);
    param_5 = *(undefined8 *)(puVar9 + 0x28);
    param_6 = *(undefined8 *)(puVar9 + 0x30);
    register0x00000020 = (BADSPACEBASE *)puVar9;
  } while( true );
}

