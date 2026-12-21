
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
func_8196e0(undefined4 param_1,undefined8 param_2,int param_3,undefined8 param_4,undefined8 param_5)

{
  int iVar1;
  int extraout_RAX;
  undefined8 uVar2;
  uint uVar3;
  uint extraout_RCX;
  int extraout_RCX_00;
  int iVar4;
  int iVar5;
  uint uVar6;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined1 *puVar7;
  undefined1 *unaff_RBP;
  int iVar8;
  uint uVar9;
  undefined8 extraout_RSI;
  uint uVar10;
  undefined8 extraout_RDI;
  uint uVar11;
  int unaff_R14;
  
  do {
    puVar7 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined4 *)((int)register0x00000020 + -0x3c) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_4;
      if ((param_3 != 2) && (param_3 != 4)) {
        return 0;
      }
      *(int *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x819745;
      iVar1 = func_0x0044af40(&UNK_00c42ea0,0);
      puVar7 = (undefined1 *)((int)register0x00000020 + -0x80);
      iVar4 = *(int *)((int)register0x00000020 + 0x10);
      if (iVar4 < 0) {
        iVar4 = 0;
      }
      *(int *)((int)register0x00000020 + -0x20) = iVar4;
      uVar3 = *(uint *)((int)register0x00000020 + 0x18);
      iVar8 = 0;
      uVar6 = uVar3;
      uVar10 = 0;
      while( true ) {
        if ((int)uVar6 <= iVar8) {
          if (_tx2_internal_config_AvatarItemCoolDownSubIdx < 0) {
            *(undefined8 *)((int)register0x00000020 + -0x88) = 0x81983b;
            uVar2 = func_803a60(tx2_internal_config_AvatarItemCoolDownMsgID,
                                *(undefined4 *)((int)register0x00000020 + -0x3c),iVar1,uVar10,uVar3,
                                *(undefined8 *)((int)register0x00000020 + -0x18),
                                *(undefined8 *)((int)register0x00000020 + -0x10));
            return uVar2;
          }
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x81986f;
          uVar2 = func_803bc0(tx2_internal_config_AvatarItemCoolDownMsgID,
                              *(undefined4 *)((int)register0x00000020 + -0x3c),
                              _tx2_internal_config_AvatarItemCoolDownSubIdx,iVar1,uVar10,uVar3,
                              *(undefined8 *)((int)register0x00000020 + -0x18),
                              *(undefined8 *)((int)register0x00000020 + -0x10));
          return uVar2;
        }
        uVar9 = iVar8 << 3;
        if ((int)uVar9 < 0) break;
        uVar11 = uVar10 + 1;
        iVar5 = iVar4 >> (((byte)uVar9 | ~-(uVar9 < 0x40)) & 0x3f);
        if (uVar3 < uVar11) {
          *(int *)((int)register0x00000020 + -0x28) = iVar8;
          *(int *)((int)register0x00000020 + -0x30) = iVar5;
          *(uint *)((int)register0x00000020 + -0x38) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x8197e5;
          func_0x0044b020(&UNK_00c42ea0,iVar1,uVar10,uVar3,uVar11);
          uVar11 = extraout_RBX + 1;
          iVar5 = *(int *)((int)register0x00000020 + -0x30);
          uVar6 = *(uint *)((int)register0x00000020 + 0x18);
          uVar10 = *(uint *)((int)register0x00000020 + -0x38);
          iVar8 = *(int *)((int)register0x00000020 + -0x28);
          iVar4 = *(int *)((int)register0x00000020 + -0x20);
          iVar1 = extraout_RAX;
          uVar3 = extraout_RCX;
        }
        *(char *)(iVar1 + uVar10) = (char)iVar5;
        iVar8 = iVar8 + 1;
        uVar10 = uVar11;
      }
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x81987e;
      param_1 = func_0x00435de0();
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX_00;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
    }
    *(undefined4 *)(puVar7 + 8) = param_1;
    *(undefined8 *)(puVar7 + 0x10) = param_2;
    *(int *)(puVar7 + 0x18) = param_3;
    *(undefined8 *)(puVar7 + 0x20) = param_4;
    *(undefined8 *)(puVar7 + 0x28) = param_5;
    *(undefined8 *)(puVar7 + -8) = 0x81989c;
    func_0x00462c60();
    param_1 = *(undefined4 *)(puVar7 + 8);
    param_2 = *(undefined8 *)(puVar7 + 0x10);
    param_3 = *(int *)(puVar7 + 0x18);
    param_4 = *(undefined8 *)(puVar7 + 0x20);
    param_5 = *(undefined8 *)(puVar7 + 0x28);
    register0x00000020 = (BADSPACEBASE *)puVar7;
  } while( true );
}

