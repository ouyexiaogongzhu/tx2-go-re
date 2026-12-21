
undefined1  [24] func_80d540(void)

{
  undefined1 *puVar1;
  undefined1 *extraout_RAX;
  int extraout_RAX_00;
  int extraout_RAX_01;
  int extraout_RAX_02;
  int extraout_RAX_03;
  int extraout_RAX_04;
  int extraout_RAX_05;
  int extraout_RAX_06;
  int extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint uVar3;
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  uint extraout_RCX_06;
  uint extraout_RCX_07;
  uint extraout_RCX_08;
  uint extraout_RCX_09;
  uint extraout_RCX_10;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  int iVar7;
  undefined1 auVar2 [24];
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  undefined1 *unaff_RBP;
  uint uVar8;
  uint uVar9;
  int iVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x40)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + -0x50) =
           *(int *)((int)register0x00000020 + 0x90) + *(int *)((int)register0x00000020 + 0x10) + 2;
      *(undefined8 *)((int)register0x00000020 + -200) = 0x80d58d;
      puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0);
      iVar10 = *(int *)((int)register0x00000020 + -0x50);
      if (iVar10 == 0) {
        *(undefined8 *)((int)register0x00000020 + -200) = 0x80d5b5;
        func_0x0044b020(&UNK_00c42ea0,puVar1,0,0,1);
        iVar4 = extraout_RBX + 1;
        puVar1 = extraout_RAX;
        iVar10 = extraout_RCX;
      }
      else {
        iVar4 = 1;
      }
      *(undefined1 **)((int)register0x00000020 + -0x18) = puVar1;
      *(int *)((int)register0x00000020 + -0x58) = iVar4;
      *(int *)((int)register0x00000020 + -0x50) = iVar10;
      *puVar1 = 1;
      *(undefined8 *)((int)register0x00000020 + -0x20) =
           *(undefined8 *)((int)register0x00000020 + 8);
      iVar10 = *(int *)((int)register0x00000020 + 0x10);
      if (0xff < iVar10) {
        iVar10 = 0xff;
      }
      *(int *)((int)register0x00000020 + -0x70) = iVar10;
      *(int *)((int)register0x00000020 + -0x60) = iVar10 + 1;
      *(undefined8 *)((int)register0x00000020 + -200) = 0x80d615;
      puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar10 + 1);
      iVar10 = *(int *)((int)register0x00000020 + -0x60);
      if (iVar10 != 0) {
        *(undefined1 **)((int)register0x00000020 + -0x10) = puVar1;
        iVar4 = *(int *)((int)register0x00000020 + -0x70);
        *puVar1 = (char)iVar4;
        if (*(undefined1 **)((int)register0x00000020 + -0x20) !=
            puVar1 + ((dword)(-iVar4 >> 0x3f) & 1)) {
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d665;
          func_0x00465cc0(puVar1 + ((dword)(-iVar4 >> 0x3f) & 1),
                          *(undefined1 **)((int)register0x00000020 + -0x20),iVar4);
          puVar1 = *(undefined1 **)((int)register0x00000020 + -0x10);
          iVar10 = *(int *)((int)register0x00000020 + -0x60);
          iVar4 = *(int *)((int)register0x00000020 + -0x70);
        }
        iVar7 = *(int *)((int)register0x00000020 + -0x58);
        uVar3 = iVar4 + iVar7 + 1;
        *(uint *)((int)register0x00000020 + -0x30) = uVar3;
        *(int *)((int)register0x00000020 + -0x38) = iVar4 + iVar7;
        uVar9 = *(uint *)((int)register0x00000020 + -0x50);
        if (uVar9 < uVar3) {
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d6c6;
          iVar4 = func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x18),
                                  iVar7);
          iVar7 = *(int *)((int)register0x00000020 + -0x58);
          puVar1 = *(undefined1 **)((int)register0x00000020 + -0x10);
          iVar10 = *(int *)((int)register0x00000020 + -0x60);
          uVar9 = extraout_RCX_00;
        }
        else {
          iVar4 = *(int *)((int)register0x00000020 + -0x18);
        }
        *(uint *)((int)register0x00000020 + -0x50) = uVar9;
        *(int *)((int)register0x00000020 + -0x18) = iVar4;
        *(undefined8 *)((int)register0x00000020 + -200) = 0x80d6fd;
        func_0x00465cc0(iVar4 + iVar7,puVar1,iVar10);
        uVar3 = *(int *)((int)register0x00000020 + -0x70) +
                *(int *)((int)register0x00000020 + -0x58) + 3;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x20);
        uVar9 = *(uint *)((int)register0x00000020 + -0x50);
        if (uVar9 < uVar3) {
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d753;
          func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x18),
                          *(undefined8 *)((int)register0x00000020 + -0x30));
          uVar3 = extraout_RBX_00 + 2;
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x40);
          iVar10 = extraout_RAX_00;
          uVar9 = extraout_RCX_01;
        }
        else {
          iVar10 = *(int *)((int)register0x00000020 + -0x18);
        }
        iVar4 = *(int *)((int)register0x00000020 + -0x38);
        *(char *)(iVar4 + 1 + iVar10) = (char)uVar6;
        *(char *)(iVar4 + 2 + iVar10) = (char)((uint)uVar6 >> 8);
        uVar5 = uVar3 + 2;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x28);
        uVar11 = *(undefined8 *)((int)register0x00000020 + 0x30);
        if (uVar9 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x58) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x38) = uVar11;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d7bb;
          func_0x0044b020(&UNK_00c42ea0,iVar10,uVar3,uVar9,uVar5);
          uVar5 = extraout_RBX_01 + 2;
          uVar3 = *(uint *)((int)register0x00000020 + -0x58);
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x30);
          uVar11 = *(undefined8 *)((int)register0x00000020 + -0x38);
          iVar10 = extraout_RAX_01;
          uVar9 = extraout_RCX_02;
        }
        *(uint *)((int)register0x00000020 + -0x58) = uVar5;
        *(char *)(iVar10 + uVar3) = (char)uVar6;
        *(char *)(iVar10 + 1 + uVar3) = (char)uVar11;
        *(undefined4 *)((int)register0x00000020 + -0x7c) = 0;
        *(sdword *)((int)register0x00000020 + -0x7c) =
             (sdword)*(undefined8 *)((int)register0x00000020 + 0x38);
        uVar3 = uVar5 + 4;
        if (uVar9 < uVar3) {
          *(uint *)((int)register0x00000020 + -0x30) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d825;
          iVar10 = func_0x0044b020(&UNK_00c42ea0,iVar10,uVar5,uVar9,uVar3);
          uVar5 = *(uint *)((int)register0x00000020 + -0x58);
          uVar3 = *(uint *)((int)register0x00000020 + -0x30);
          uVar9 = extraout_RCX_03;
        }
        *(undefined4 *)(iVar10 + uVar5) = *(undefined4 *)((int)register0x00000020 + -0x7c);
        *(undefined4 *)((int)register0x00000020 + -0x80) = 0;
        *(sdword *)((int)register0x00000020 + -0x80) =
             (sdword)*(undefined8 *)((int)register0x00000020 + 0x40);
        uVar8 = uVar5 + 8;
        if (uVar9 < uVar8) {
          *(uint *)((int)register0x00000020 + -0x30) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d874;
          iVar10 = func_0x0044b020(&UNK_00c42ea0,iVar10,uVar3);
          uVar5 = *(uint *)((int)register0x00000020 + -0x58);
          uVar8 = *(uint *)((int)register0x00000020 + -0x30);
          uVar9 = extraout_RCX_04;
        }
        *(undefined4 *)(uVar5 + 4 + iVar10) = *(undefined4 *)((int)register0x00000020 + -0x80);
        uVar3 = uVar5 + 10;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x48);
        if (uVar9 < uVar3) {
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d8bc;
          func_0x0044b020(&UNK_00c42ea0,iVar10,uVar8,uVar9,uVar3);
          uVar3 = extraout_RBX_02 + 2;
          uVar5 = *(uint *)((int)register0x00000020 + -0x58);
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x30);
          iVar10 = extraout_RAX_02;
          uVar9 = extraout_RCX_05;
        }
        *(char *)(uVar5 + 8 + iVar10) = (char)uVar6;
        *(char *)(uVar5 + 9 + iVar10) = (char)((uint)uVar6 >> 8);
        uVar5 = uVar3 + 1;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x50);
        if (uVar9 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x58) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d90e;
          func_0x0044b020(&UNK_00c42ea0,iVar10,uVar3);
          uVar5 = extraout_RBX_03 + 1;
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x30);
          uVar3 = *(uint *)((int)register0x00000020 + -0x58);
          iVar10 = extraout_RAX_03;
          uVar9 = extraout_RCX_06;
        }
        *(char *)(iVar10 + uVar3) = (char)uVar6;
        uVar3 = uVar5 + 2;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x58);
        if (uVar9 < uVar3) {
          *(uint *)((int)register0x00000020 + -0x58) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d959;
          func_0x0044b020(&UNK_00c42ea0,iVar10,uVar5,uVar9,uVar3);
          uVar3 = extraout_RBX_04 + 2;
          uVar5 = *(uint *)((int)register0x00000020 + -0x58);
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x30);
          iVar10 = extraout_RAX_04;
          uVar9 = extraout_RCX_07;
        }
        *(char *)(iVar10 + uVar5) = (char)uVar6;
        *(char *)(iVar10 + 1 + uVar5) = (char)((uint)uVar6 >> 8);
        uVar5 = uVar3 + 2;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x60);
        if (uVar9 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x58) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80d9aa;
          func_0x0044b020(&UNK_00c42ea0,iVar10,uVar3);
          uVar5 = extraout_RBX_05 + 2;
          uVar3 = *(uint *)((int)register0x00000020 + -0x58);
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x30);
          iVar10 = extraout_RAX_05;
          uVar9 = extraout_RCX_08;
        }
        *(char *)(iVar10 + uVar3) = (char)uVar6;
        *(char *)(iVar10 + 1 + uVar3) = (char)((uint)uVar6 >> 8);
        uVar3 = uVar5 + 4;
        uVar6 = *(undefined8 *)((int)register0x00000020 + 0x68);
        uVar11 = *(undefined8 *)((int)register0x00000020 + 0x70);
        uVar12 = *(undefined8 *)((int)register0x00000020 + 0x78);
        uVar13 = *(undefined8 *)((int)register0x00000020 + 0x80);
        if (uVar9 < uVar3) {
          *(uint *)((int)register0x00000020 + -0x58) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x38) = uVar11;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar12;
          *(undefined8 *)((int)register0x00000020 + -0x48) = uVar13;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80da2b;
          func_0x0044b020(&UNK_00c42ea0,iVar10,uVar5,uVar9,uVar3);
          uVar3 = extraout_RBX_06 + 4;
          uVar5 = *(uint *)((int)register0x00000020 + -0x58);
          uVar6 = *(undefined8 *)((int)register0x00000020 + -0x30);
          uVar11 = *(undefined8 *)((int)register0x00000020 + -0x38);
          uVar12 = *(undefined8 *)((int)register0x00000020 + -0x40);
          uVar13 = *(undefined8 *)((int)register0x00000020 + -0x48);
          iVar10 = extraout_RAX_06;
          uVar9 = extraout_RCX_09;
        }
        *(int *)((int)register0x00000020 + -0x18) = iVar10;
        *(uint *)((int)register0x00000020 + -0x58) = uVar3;
        *(uint *)((int)register0x00000020 + -0x50) = uVar9;
        *(char *)(iVar10 + uVar5) = (char)uVar6;
        *(char *)(iVar10 + 1 + uVar5) = (char)uVar11;
        *(char *)(iVar10 + 2 + uVar5) = (char)uVar12;
        *(char *)(iVar10 + 3 + uVar5) = (char)uVar13;
        *(undefined8 *)((int)register0x00000020 + -0x28) =
             *(undefined8 *)((int)register0x00000020 + 0x88);
        iVar10 = *(int *)((int)register0x00000020 + 0x90);
        if (0xff < iVar10) {
          iVar10 = 0xff;
        }
        *(int *)((int)register0x00000020 + -0x78) = iVar10;
        *(int *)((int)register0x00000020 + -0x68) = iVar10 + 1;
        *(undefined8 *)((int)register0x00000020 + -200) = 0x80dabd;
        puVar1 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar10 + 1);
        iVar10 = *(int *)((int)register0x00000020 + -0x68);
        if (iVar10 != 0) {
          *(undefined1 **)((int)register0x00000020 + -0x10) = puVar1;
          iVar4 = *(int *)((int)register0x00000020 + -0x78);
          *puVar1 = (char)iVar4;
          if (*(undefined1 **)((int)register0x00000020 + -0x28) !=
              puVar1 + ((dword)(-iVar4 >> 0x3f) & 1)) {
            *(undefined8 *)((int)register0x00000020 + -200) = 0x80db05;
            func_0x00465cc0(puVar1 + ((dword)(-iVar4 >> 0x3f) & 1),
                            *(undefined1 **)((int)register0x00000020 + -0x28),iVar4);
            puVar1 = *(undefined1 **)((int)register0x00000020 + -0x10);
            iVar10 = *(int *)((int)register0x00000020 + -0x68);
            iVar4 = *(int *)((int)register0x00000020 + -0x78);
          }
          iVar7 = *(int *)((int)register0x00000020 + -0x58);
          uVar3 = iVar7 + iVar4 + 1;
          *(uint *)((int)register0x00000020 + -0x30) = uVar3;
          uVar9 = *(uint *)((int)register0x00000020 + -0x50);
          if (uVar9 < uVar3) {
            *(undefined8 *)((int)register0x00000020 + -200) = 0x80db59;
            iVar4 = func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x18),
                                    iVar7);
            iVar7 = *(int *)((int)register0x00000020 + -0x58);
            puVar1 = *(undefined1 **)((int)register0x00000020 + -0x10);
            iVar10 = *(int *)((int)register0x00000020 + -0x68);
            uVar9 = extraout_RCX_10;
          }
          else {
            iVar4 = *(int *)((int)register0x00000020 + -0x18);
          }
          *(uint *)((int)register0x00000020 + -0x50) = uVar9;
          *(int *)((int)register0x00000020 + -0x18) = iVar4;
          *(undefined8 *)((int)register0x00000020 + -200) = 0x80db8f;
          func_0x00465cc0(iVar7 + iVar4,puVar1,iVar10);
          auVar2._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x30);
          auVar2._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x18);
          auVar2._16_8_ = *(undefined8 *)((int)register0x00000020 + -0x50);
          return auVar2;
        }
        *(undefined8 *)((int)register0x00000020 + -200) = 0x80dbbb;
        func_0x00465340(0);
      }
      *(undefined8 *)((int)register0x00000020 + -200) = 0x80dbc5;
      func_0x00465340(0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xc0);
    }
    *(undefined8 *)((int)register0x00000020 + -8) = 0x80dbcb;
    func_0x00462c60();
  } while( true );
}

