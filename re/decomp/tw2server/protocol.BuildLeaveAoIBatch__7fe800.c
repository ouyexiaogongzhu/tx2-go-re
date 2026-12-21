
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_7fe800(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  int iVar6;
  uint uVar7;
  undefined8 extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  uint uVar8;
  uint uVar9;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_4;
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe84c;
      uVar4 = func_0x007fefe0(&UNK_00cd4b06,8,_tx2_internal_protocol_CILeaveAoI);
      if (-1 < (int)*(uint *)((int)register0x00000020 + 0x30)) {
        uVar4 = *(uint *)((int)register0x00000020 + 0x30) & 0xff;
      }
      if (tx2_internal_config_LeaveAoIBatch == '\0') {
        *(undefined4 *)((int)register0x00000020 + -0x34) = 0;
        if (*(int *)((int)register0x00000020 + 0x10) != 0) {
          *(undefined4 *)((int)register0x00000020 + -0x34) =
               **(undefined4 **)((int)register0x00000020 + 8);
        }
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe8f8;
        func_7fe100(uVar4,(undefined1 *)((int)register0x00000020 + -0x34),4,4,
                    *(undefined8 *)((int)register0x00000020 + -0x18),
                    *(undefined8 *)((int)register0x00000020 + -0x10));
        return;
      }
      *(uint *)((int)register0x00000020 + -0x28) = uVar4;
      *(int *)((int)register0x00000020 + -0x20) = *(int *)((int)register0x00000020 + 0x10) * 4;
      iVar6 = *(int *)((int)register0x00000020 + 0x10) * 4 + 4;
      *(int *)((int)register0x00000020 + -0x30) = iVar6;
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe892;
      puVar5 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,iVar6);
      uVar4 = *(uint *)((int)register0x00000020 + -0x30);
      if (3 < uVar4) {
        iVar1 = *(int *)((int)register0x00000020 + 0x10);
        *puVar5 = (sdword)iVar1;
        iVar2 = *(int *)((int)register0x00000020 + -0x20);
        iVar3 = *(int *)((int)register0x00000020 + 8);
        iVar6 = 0;
        while( true ) {
          if (iVar1 <= iVar6) {
            *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe959;
            func_7fe100(*(undefined8 *)((int)register0x00000020 + -0x28),puVar5,uVar4,uVar4,
                        *(undefined8 *)((int)register0x00000020 + -0x18),
                        *(undefined8 *)((int)register0x00000020 + -0x10));
            return;
          }
          uVar9 = iVar6 * 4 + 4;
          if (uVar4 < uVar9) goto LAB_007fe970;
          uVar8 = iVar2 + iVar6 * -4;
          uVar7 = iVar6 * 4 - iVar2 >> 0x3f & uVar9;
          if (uVar8 < 4) break;
          *(undefined4 *)((int)puVar5 + uVar7) = *(undefined4 *)(iVar3 + iVar6 * 4);
          iVar6 = iVar6 + 1;
        }
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe970;
        func_0x00465340(3,uVar7,uVar8);
LAB_007fe970:
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe978;
        func_0x00465400(uVar9);
      }
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x7fe985;
      func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x68);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x7fe9a9;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
  } while( true );
}

