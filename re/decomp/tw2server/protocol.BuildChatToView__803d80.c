
void func_803d80(sdword *param_1,int param_2,undefined4 param_3,undefined8 param_4,int param_5,
                undefined8 param_6,undefined8 param_7,int param_8,undefined8 param_9)

{
  uint uVar1;
  int iVar2;
  undefined8 uVar3;
  int extraout_RAX;
  int iVar4;
  undefined1 *puVar5;
  sdword *extraout_RAX_00;
  undefined4 extraout_ECX;
  uint extraout_RCX;
  uint uVar6;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  undefined1 uVar7;
  int iVar8;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined1 *unaff_RBP;
  int extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  uint uVar9;
  undefined8 extraout_RDI_01;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int extraout_R10;
  undefined8 extraout_R11;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x50)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(sdword **)((int)register0x00000020 + 0x18) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
      if (param_2 == 2) {
        if ((short)*param_1 != 0x6d67) goto LAB_00803e7f;
        uVar7 = tx2_internal_config_CIDAvatarChatToGm;
      }
      else if (param_2 == 5) {
        if ((*param_1 == 0x63617073) && ((char)param_1[1] == 'e')) {
          uVar7 = tx2_internal_config_CIDAvatarChatToSpace;
        }
        else {
          if ((*param_1 != 0x6c726f77) || ((char)param_1[1] != 'd')) goto LAB_00803e7f;
          uVar7 = tx2_internal_config_CIDAvatarChatToWorld;
        }
      }
      else if (param_2 == 6) {
        if ((*param_1 == 0x6f686373) && ((short)param_1[1] == 0x6c6f)) {
          uVar7 = tx2_internal_config_CIDAvatarChatToSchool;
        }
        else {
          if ((*param_1 != 0x74737973) || ((short)param_1[1] != 0x6d65)) goto LAB_00803e7f;
          uVar7 = tx2_internal_config_CIDAvatarChatToSystem;
        }
      }
      else {
LAB_00803e7f:
        uVar7 = tx2_internal_config_CIDAvatarChatToView;
      }
      if (param_2 == 2) {
        if ((short)*param_1 == 0x6d67) goto LAB_00803ea7;
LAB_00803eae:
        iVar2 = 2;
      }
      else {
        if (((param_2 != 6) || (*param_1 != 0x74737973)) || ((short)param_1[1] != 0x6d65))
        goto LAB_00803eae;
LAB_00803ea7:
        iVar2 = 1;
      }
      *(undefined1 *)((int)register0x00000020 + -0x8d) = uVar7;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
      *(int *)((int)register0x00000020 + 0x50) = param_8;
      *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
      *(undefined4 *)((int)register0x00000020 + -0x8c) = param_3;
      if (iVar2 == 1) {
        if (param_5 != 0) {
          *(int *)((int)register0x00000020 + 0x38) = param_5;
          *(int *)((int)register0x00000020 + -0x50) = param_8 + param_5 + 2;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x803f0f;
          uVar3 = func_0x0044af40(&UNK_00c42ea0,0);
          uVar6 = *(uint *)((int)register0x00000020 + 0x38);
          uVar9 = *(uint *)((int)register0x00000020 + -0x50);
          if (uVar9 < uVar6) {
            *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x803f39;
            uVar3 = func_0x0044b020(&UNK_00c42ea0,uVar3,0,uVar9,uVar6);
            uVar6 = *(uint *)((int)register0x00000020 + 0x38);
            uVar9 = extraout_RCX;
          }
          *(uint *)((int)register0x00000020 + -0x38) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x803f65;
          func_0x00465cc0(uVar3,*(undefined8 *)((int)register0x00000020 + 0x30),uVar6);
          iVar2 = *(int *)((int)register0x00000020 + 0x38);
          uVar6 = iVar2 + 2;
          uVar9 = *(uint *)((int)register0x00000020 + -0x38);
          if (uVar9 < uVar6) {
            *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x803f9c;
            func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x10));
            uVar6 = extraout_RBX + 2;
            iVar2 = *(int *)((int)register0x00000020 + 0x38);
            iVar4 = extraout_RAX;
            uVar9 = extraout_RCX_00;
          }
          else {
            iVar4 = *(int *)((int)register0x00000020 + -0x10);
          }
          *(undefined1 *)(iVar4 + iVar2) = 0x3a;
          *(undefined1 *)(iVar4 + 1 + iVar2) = 0x20;
          iVar2 = *(int *)((int)register0x00000020 + 0x50);
          uVar1 = uVar6 + iVar2;
          *(uint *)((int)register0x00000020 + -0x88) = uVar1;
          if (uVar9 < uVar1) {
            *(uint *)((int)register0x00000020 + -0x58) = uVar6;
            *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x803fe5;
            iVar4 = func_0x0044b020(&UNK_00c42ea0,iVar4,uVar6,uVar9,uVar1);
            iVar2 = *(int *)((int)register0x00000020 + 0x50);
            uVar6 = *(uint *)((int)register0x00000020 + -0x58);
          }
          *(int *)((int)register0x00000020 + -0x30) = iVar4;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x80400e;
          func_0x00465cc0(iVar4 + uVar6,*(undefined8 *)((int)register0x00000020 + 0x48),iVar2);
          param_8 = *(int *)((int)register0x00000020 + -0x88);
          param_7 = *(undefined8 *)((int)register0x00000020 + -0x30);
        }
        *(undefined8 *)((int)register0x00000020 + -0x30) = param_7;
        if (0xff < param_8) {
          param_8 = 0xff;
        }
        *(int *)((int)register0x00000020 + -0x70) = param_8;
        *(int *)((int)register0x00000020 + -0x48) = param_8 + 1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x80405b;
        puVar5 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,param_8 + 1);
        iVar2 = *(int *)((int)register0x00000020 + -0x48);
        if (iVar2 != 0) {
          iVar4 = *(int *)((int)register0x00000020 + -0x70);
          *puVar5 = (char)iVar4;
          if (*(undefined1 **)((int)register0x00000020 + -0x30) !=
              puVar5 + ((dword)(-iVar4 >> 0x3f) & 1)) {
            *(undefined1 **)((int)register0x00000020 + -0x18) = puVar5;
            *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x8040a5;
            func_0x00465cc0(puVar5 + ((dword)(-iVar4 >> 0x3f) & 1),
                            *(undefined1 **)((int)register0x00000020 + -0x30),iVar4);
            puVar5 = *(undefined1 **)((int)register0x00000020 + -0x18);
            iVar2 = *(int *)((int)register0x00000020 + -0x48);
          }
          iVar4 = iVar2;
LAB_0080426f:
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x804296;
          func_803a60(*(undefined1 *)((int)register0x00000020 + -0x8d),
                      *(undefined4 *)((int)register0x00000020 + -0x8c),puVar5,iVar4,iVar2,
                      *(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10));
          return;
        }
      }
      else {
        if (0xff < param_5) {
          param_5 = 0xff;
        }
        *(int *)((int)register0x00000020 + -0x78) = param_5;
        *(int *)((int)register0x00000020 + -0x60) = param_5 + 1;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x8040eb;
        puVar5 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,param_5 + 1);
        if (*(int *)((int)register0x00000020 + -0x60) != 0) {
          *(undefined1 **)((int)register0x00000020 + -0x18) = puVar5;
          iVar2 = *(int *)((int)register0x00000020 + -0x78);
          *puVar5 = (char)iVar2;
          uVar3 = extraout_RDI;
          if (*(undefined1 **)((int)register0x00000020 + 0x30) !=
              puVar5 + ((dword)(-iVar2 >> 0x3f) & 1)) {
            *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x804130;
            func_0x00465cc0(puVar5 + ((dword)(-iVar2 >> 0x3f) & 1),
                            *(undefined1 **)((int)register0x00000020 + 0x30),iVar2);
            iVar2 = *(int *)((int)register0x00000020 + -0x78);
            uVar3 = extraout_RDI_00;
          }
          iVar4 = *(int *)((int)register0x00000020 + 0x50);
          if (0xff < iVar4) {
            iVar4 = 0xff;
          }
          *(int *)((int)register0x00000020 + -0x80) = iVar4;
          iVar4 = iVar4 + 1;
          *(int *)((int)register0x00000020 + -0x68) = iVar4;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x804175;
          puVar5 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar4,iVar4,uVar3,iVar2);
          iVar2 = *(int *)((int)register0x00000020 + -0x68);
          if (iVar2 != 0) {
            *(undefined1 **)((int)register0x00000020 + -0x20) = puVar5;
            iVar4 = *(int *)((int)register0x00000020 + -0x80);
            *puVar5 = (char)iVar4;
            if (*(undefined1 **)((int)register0x00000020 + 0x48) !=
                puVar5 + ((dword)(-iVar4 >> 0x3f) & 1)) {
              *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x8041c5;
              func_0x00465cc0(puVar5 + ((dword)(-iVar4 >> 0x3f) & 1),
                              *(undefined1 **)((int)register0x00000020 + 0x48),iVar4);
              puVar5 = *(undefined1 **)((int)register0x00000020 + -0x20);
              iVar2 = *(int *)((int)register0x00000020 + -0x68);
              iVar4 = *(int *)((int)register0x00000020 + -0x80);
            }
            iVar8 = *(int *)((int)register0x00000020 + -0x78);
            uVar6 = iVar8 + iVar4 + 2;
            *(uint *)((int)register0x00000020 + -0x48) = uVar6;
            uVar9 = *(uint *)((int)register0x00000020 + -0x60);
            if (uVar9 < uVar6) {
              *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x804219;
              iVar4 = func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x18)
                                      ,uVar9);
              iVar8 = *(int *)((int)register0x00000020 + -0x78);
              puVar5 = *(undefined1 **)((int)register0x00000020 + -0x20);
              iVar2 = *(int *)((int)register0x00000020 + -0x68);
              uVar9 = extraout_RCX_01;
            }
            else {
              iVar4 = *(int *)((int)register0x00000020 + -0x18);
            }
            *(uint *)((int)register0x00000020 + -0x40) = uVar9;
            *(int *)((int)register0x00000020 + -0x28) = iVar4;
            *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x804257;
            func_0x00465cc0(iVar8 + iVar4 + 1,puVar5,iVar2);
            iVar2 = *(int *)((int)register0x00000020 + -0x40);
            iVar4 = *(int *)((int)register0x00000020 + -0x48);
            puVar5 = *(undefined1 **)((int)register0x00000020 + -0x28);
            goto LAB_0080426f;
          }
          *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x8042ad;
          func_0x00465340(0);
        }
        *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x8042b4;
        func_0x00465340(0);
      }
      *(undefined8 *)((int)register0x00000020 + -0xd8) = 0x8042bb;
      func_0x00465340(0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xd0);
      param_1 = extraout_RAX_00;
      param_2 = extraout_RBX_00;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI_01;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
      param_8 = extraout_R10;
      param_9 = extraout_R11;
      param_3 = extraout_ECX;
    }
    *(sdword **)((int)register0x00000020 + 0x18) = param_1;
    *(int *)((int)register0x00000020 + 0x20) = param_2;
    *(undefined4 *)((int)register0x00000020 + 0x28) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
    *(int *)((int)register0x00000020 + 0x38) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
    *(int *)((int)register0x00000020 + 0x50) = param_8;
    *(undefined8 *)((int)register0x00000020 + 0x58) = param_9;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x8042ed;
    func_0x00462c60();
    param_1 = *(sdword **)((int)register0x00000020 + 0x18);
    param_2 = *(int *)((int)register0x00000020 + 0x20);
    param_3 = *(undefined4 *)((int)register0x00000020 + 0x28);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_5 = *(int *)((int)register0x00000020 + 0x38);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x48);
    param_8 = *(int *)((int)register0x00000020 + 0x50);
    param_9 = *(undefined8 *)((int)register0x00000020 + 0x58);
  } while( true );
}

