
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80b4e0(undefined4 param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int extraout_RAX;
  int iVar3;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 uVar4;
  undefined4 extraout_EBX;
  int iVar5;
  int extraout_RBX;
  undefined1 *unaff_RBP;
  uint uVar6;
  undefined8 extraout_RSI;
  int extraout_RDI;
  uint uVar7;
  undefined8 extraout_RDI_00;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  undefined8 extraout_R10;
  undefined8 extraout_R11;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar8 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x38)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined4 *)((int)register0x00000020 + -0x74) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_9;
      *(undefined8 *)((int)register0x00000020 + 0x40) = param_8;
      *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
      *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qb;
      *(undefined4 *)((int)register0x00000020 + -0x40) = param_2;
      *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b54f;
      auVar8 = func_766620(param_3,param_4);
      iVar5 = auVar8._8_8_;
      *(int *)((int)register0x00000020 + -0x28) = auVar8._0_8_;
      if (0xff < iVar5) {
        iVar5 = 0xff;
      }
      *(int *)((int)register0x00000020 + -0x68) = iVar5;
      *(int *)((int)register0x00000020 + -0x60) = iVar5 + 1;
      *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b58b;
      puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar5 + 1);
      iVar5 = *(int *)((int)register0x00000020 + -0x60);
      if (iVar5 != 0) {
        *(undefined1 **)((int)register0x00000020 + -0x18) = puVar1;
        iVar3 = *(int *)((int)register0x00000020 + -0x68);
        *puVar1 = (char)iVar3;
        if (*(undefined1 **)((int)register0x00000020 + -0x28) !=
            puVar1 + ((dword)(-iVar3 >> 0x3f) & 1)) {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b5d0;
          func_0x00465cc0(puVar1 + ((dword)(-iVar3 >> 0x3f) & 1),
                          *(undefined1 **)((int)register0x00000020 + -0x28),iVar3);
          puVar1 = *(undefined1 **)((int)register0x00000020 + -0x18);
          iVar5 = *(int *)((int)register0x00000020 + -0x60);
          iVar3 = *(int *)((int)register0x00000020 + -0x68);
        }
        *(uint *)((int)register0x00000020 + -0x58) = iVar3 + 5U;
        if (iVar3 + 5U < 0x11) {
          uVar4 = 0x10;
          puVar2 = (undefined1 *)((int)register0x00000020 + -0x40);
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b618;
          puVar2 = (undefined1 *)
                   func_0x0044b020(&UNK_00c42ea0,(undefined1 *)((int)register0x00000020 + -0x40),4,
                                   0x10);
          puVar1 = *(undefined1 **)((int)register0x00000020 + -0x18);
          iVar5 = *(int *)((int)register0x00000020 + -0x60);
          uVar4 = extraout_RCX;
        }
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar4;
        *(undefined1 **)((int)register0x00000020 + -0x20) = puVar2;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b64a;
        func_0x00465cc0(puVar2 + 4,puVar1,iVar5);
        iVar5 = *(int *)((int)register0x00000020 + -0x68);
        uVar6 = iVar5 + 6;
        uVar7 = *(uint *)((int)register0x00000020 + -0x50);
        if (uVar7 < uVar6) {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b685;
          func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x20),
                          *(undefined8 *)((int)register0x00000020 + -0x58));
          uVar6 = extraout_RBX + 1;
          iVar5 = *(int *)((int)register0x00000020 + -0x68);
          iVar3 = extraout_RAX;
          uVar7 = extraout_RCX_00;
        }
        else {
          iVar3 = *(int *)((int)register0x00000020 + -0x20);
        }
        *(int *)((int)register0x00000020 + -0x20) = iVar3;
        *(uint *)((int)register0x00000020 + -0x58) = uVar6;
        *(uint *)((int)register0x00000020 + -0x50) = uVar7;
        *(char *)(iVar5 + 5 + iVar3) = (char)*(undefined8 *)((int)register0x00000020 + 0x28);
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b6cd;
        func_0x0080b000(*(undefined8 *)((int)register0x00000020 + 0x30),
                        *(undefined8 *)((int)register0x00000020 + 0x38),
                        *(undefined8 *)((int)register0x00000020 + 0x40));
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b6d2;
        auVar8 = func_0x007eeda0();
        if (extraout_RDI != 0) {
          *(undefined1 *)((int)register0x00000020 + -0x75) = 0;
          *(undefined1 *)((int)register0x00000020 + -0x75) = 0;
          auVar8._8_8_ = 1;
          auVar8._0_8_ = (undefined1 *)((int)register0x00000020 + -0x75);
        }
        iVar5 = *(int *)((int)register0x00000020 + -0x58);
        uVar6 = iVar5 + auVar8._8_8_;
        *(uint *)((int)register0x00000020 + -0x48) = uVar6;
        uVar7 = *(uint *)((int)register0x00000020 + -0x50);
        if (uVar7 < uVar6) {
          *(int *)((int)register0x00000020 + -0x70) = auVar8._8_8_;
          *(int *)((int)register0x00000020 + -0x30) = auVar8._0_8_;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b730;
          iVar3 = func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x20));
          auVar8._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x70);
          auVar8._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x30);
          iVar5 = *(int *)((int)register0x00000020 + -0x58);
          uVar7 = extraout_RCX_01;
        }
        else {
          iVar3 = *(int *)((int)register0x00000020 + -0x20);
        }
        *(int *)((int)register0x00000020 + -0x20) = iVar3;
        *(uint *)((int)register0x00000020 + -0x50) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b767;
        func_0x00465cc0(iVar3 + iVar5,auVar8._0_8_,auVar8._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b7a5;
        func_0x0080d040(tx2_internal_config_AvatarCMNpcDialogMsgID,
                        _tx2_internal_config_AvatarCMNpcDialogSubIdx,
                        *(undefined4 *)((int)register0x00000020 + -0x74),
                        *(undefined8 *)((int)register0x00000020 + -0x20),
                        *(undefined8 *)((int)register0x00000020 + -0x48),
                        *(undefined8 *)((int)register0x00000020 + -0x50),
                        *(undefined8 *)((int)register0x00000020 + -0x10),
                        *(undefined8 *)((int)register0x00000020 + 8));
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80b7bc;
      param_1 = func_0x00465340(0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xb8);
      param_3 = extraout_RCX_02;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI_00;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
      param_8 = extraout_R10;
      param_9 = extraout_R11;
      param_2 = extraout_EBX;
    }
    *(undefined4 *)((int)register0x00000020 + 0x10) = param_1;
    *(undefined4 *)((int)register0x00000020 + 0x14) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_8;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_9;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x80b7ed;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 0x10);
    param_2 = *(undefined4 *)((int)register0x00000020 + 0x14);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
    param_8 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_9 = *(undefined8 *)((int)register0x00000020 + 0x48);
  } while( true );
}

