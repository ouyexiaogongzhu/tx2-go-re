
void func_804320(undefined1 param_1,int param_2,undefined4 param_3,undefined8 param_4,int param_5,
                undefined8 param_6,undefined8 param_7,int param_8,undefined8 param_9)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined4 extraout_ECX;
  uint extraout_RCX;
  int iVar3;
  int iVar4;
  int iVar5;
  int extraout_RBX;
  undefined1 *unaff_RBP;
  int extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 uVar6;
  uint uVar7;
  undefined8 extraout_RDI_01;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int extraout_R10;
  undefined8 extraout_R11;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x10)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
      *(undefined1 *)((int)register0x00000020 + -0x5d) = param_1;
      *(undefined4 *)((int)register0x00000020 + -0x5c) = param_3;
      if (param_2 == 1) {
        if (0xff < param_8) {
          param_8 = 0xff;
        }
        *(int *)((int)register0x00000020 + -0x48) = param_8;
        *(int *)((int)register0x00000020 + -0x30) = param_8 + 1;
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x804396;
        puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,param_8 + 1);
        iVar3 = *(int *)((int)register0x00000020 + -0x30);
        if (iVar3 != 0) {
          iVar4 = *(int *)((int)register0x00000020 + -0x48);
          *puVar2 = (char)iVar4;
          if (*(undefined1 **)((int)register0x00000020 + 0x48) !=
              puVar2 + ((dword)(-iVar4 >> 0x3f) & 1)) {
            *(undefined1 **)((int)register0x00000020 + -0x10) = puVar2;
            *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8043e5;
            func_0x00465cc0(puVar2 + ((dword)(-iVar4 >> 0x3f) & 1),
                            *(undefined1 **)((int)register0x00000020 + 0x48),iVar4);
            puVar2 = *(undefined1 **)((int)register0x00000020 + -0x10);
            iVar3 = *(int *)((int)register0x00000020 + -0x30);
          }
          iVar4 = iVar3;
LAB_008045a0:
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8045c7;
          func_803a60(*(undefined1 *)((int)register0x00000020 + -0x5d),
                      *(undefined4 *)((int)register0x00000020 + -0x5c),puVar2,iVar4,iVar3,
                      *(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10));
          return;
        }
      }
      else {
        *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
        *(int *)((int)register0x00000020 + 0x50) = param_8;
        if (0xff < param_5) {
          param_5 = 0xff;
        }
        *(int *)((int)register0x00000020 + -0x50) = param_5;
        *(int *)((int)register0x00000020 + -0x38) = param_5 + 1;
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x804435;
        puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,param_5 + 1);
        if (*(int *)((int)register0x00000020 + -0x38) != 0) {
          *(undefined1 **)((int)register0x00000020 + -0x10) = puVar2;
          iVar3 = *(int *)((int)register0x00000020 + -0x50);
          *puVar2 = (char)iVar3;
          uVar6 = extraout_RDI;
          if (*(undefined1 **)((int)register0x00000020 + 0x30) !=
              puVar2 + ((dword)(-iVar3 >> 0x3f) & 1)) {
            *(undefined8 *)((int)register0x00000020 + -0x98) = 0x804485;
            func_0x00465cc0(puVar2 + ((dword)(-iVar3 >> 0x3f) & 1),
                            *(undefined1 **)((int)register0x00000020 + 0x30),iVar3);
            iVar3 = *(int *)((int)register0x00000020 + -0x50);
            uVar6 = extraout_RDI_00;
          }
          iVar4 = *(int *)((int)register0x00000020 + 0x50);
          if (0xff < iVar4) {
            iVar4 = 0xff;
          }
          *(int *)((int)register0x00000020 + -0x58) = iVar4;
          iVar4 = iVar4 + 1;
          *(int *)((int)register0x00000020 + -0x40) = iVar4;
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8044cb;
          puVar2 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar4,iVar4,uVar6,iVar3);
          iVar3 = *(int *)((int)register0x00000020 + -0x40);
          if (iVar3 != 0) {
            *(undefined1 **)((int)register0x00000020 + -0x18) = puVar2;
            iVar4 = *(int *)((int)register0x00000020 + -0x58);
            *puVar2 = (char)iVar4;
            if (*(undefined1 **)((int)register0x00000020 + 0x48) !=
                puVar2 + ((dword)(-iVar4 >> 0x3f) & 1)) {
              *(undefined8 *)((int)register0x00000020 + -0x98) = 0x804510;
              func_0x00465cc0(puVar2 + ((dword)(-iVar4 >> 0x3f) & 1),
                              *(undefined1 **)((int)register0x00000020 + 0x48),iVar4);
              puVar2 = *(undefined1 **)((int)register0x00000020 + -0x18);
              iVar3 = *(int *)((int)register0x00000020 + -0x40);
              iVar4 = *(int *)((int)register0x00000020 + -0x58);
            }
            iVar5 = *(int *)((int)register0x00000020 + -0x50);
            uVar1 = iVar4 + iVar5 + 2;
            *(uint *)((int)register0x00000020 + -0x30) = uVar1;
            uVar7 = *(uint *)((int)register0x00000020 + -0x38);
            if (uVar7 < uVar1) {
              *(undefined8 *)((int)register0x00000020 + -0x98) = 0x80455c;
              iVar4 = func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x10)
                                      ,uVar7);
              iVar5 = *(int *)((int)register0x00000020 + -0x50);
              puVar2 = *(undefined1 **)((int)register0x00000020 + -0x18);
              iVar3 = *(int *)((int)register0x00000020 + -0x40);
              uVar7 = extraout_RCX;
            }
            else {
              iVar4 = *(int *)((int)register0x00000020 + -0x10);
            }
            *(uint *)((int)register0x00000020 + -0x28) = uVar7;
            *(int *)((int)register0x00000020 + -0x20) = iVar4;
            *(undefined8 *)((int)register0x00000020 + -0x98) = 0x804591;
            func_0x00465cc0(iVar5 + iVar4 + 1,puVar2,iVar3);
            iVar3 = *(int *)((int)register0x00000020 + -0x28);
            iVar4 = *(int *)((int)register0x00000020 + -0x30);
            puVar2 = *(undefined1 **)((int)register0x00000020 + -0x20);
            goto LAB_008045a0;
          }
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8045de;
          func_0x00465340(0);
        }
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8045e5;
        func_0x00465340(0);
      }
      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8045ec;
      param_1 = func_0x00465340(0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x90);
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI_01;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
      param_8 = extraout_R10;
      param_9 = extraout_R11;
      param_3 = extraout_ECX;
    }
    *(undefined1 *)((int)register0x00000020 + 0x18) = param_1;
    *(int *)((int)register0x00000020 + 0x20) = param_2;
    *(undefined4 *)((int)register0x00000020 + 0x28) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
    *(int *)((int)register0x00000020 + 0x38) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
    *(int *)((int)register0x00000020 + 0x50) = param_8;
    *(undefined8 *)((int)register0x00000020 + 0x58) = param_9;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x80461d;
    func_0x00462c60();
    param_1 = *(undefined1 *)((int)register0x00000020 + 0x18);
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

