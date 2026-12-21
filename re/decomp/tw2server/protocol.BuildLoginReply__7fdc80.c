
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_7fdc80(undefined4 param_1)

{
  uint uVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  sdword sVar4;
  int iVar5;
  undefined8 uVar6;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined1 *unaff_RBP;
  dword dVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined4 uVar11;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar12 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x80)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined4 *)((int)register0x00000020 + 0x50) = param_1;
      iVar5 = 1;
      if (-1 < *(int *)((int)register0x00000020 + 0x10)) {
        iVar5 = *(int *)((int)register0x00000020 + 0x10);
      }
      *(int *)((int)register0x00000020 + -0xa8) = iVar5;
      iVar9 = 0xa4;
      if (-1 < *(int *)((int)register0x00000020 + 8)) {
        iVar9 = *(int *)((int)register0x00000020 + 8);
      }
      *(int *)((int)register0x00000020 + -0x88) = iVar9;
      if (iVar5 == 1) {
        *(undefined8 *)((int)register0x00000020 + -0x5c) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x54) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x100) =
             *(undefined8 *)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0xf8) =
             *(undefined8 *)((int)register0x00000020 + 0x10);
        *(undefined8 *)((int)register0x00000020 + -0xf0) =
             *(undefined8 *)((int)register0x00000020 + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0xe8) =
             *(undefined8 *)((int)register0x00000020 + 0x20);
        *(undefined8 *)((int)register0x00000020 + -0xe0) =
             *(undefined8 *)((int)register0x00000020 + 0x28);
        *(undefined8 *)((int)register0x00000020 + -0xd8) =
             *(undefined8 *)((int)register0x00000020 + 0x30);
        *(undefined8 *)((int)register0x00000020 + -0xd0) =
             *(undefined8 *)((int)register0x00000020 + 0x38);
        *(undefined4 *)((int)register0x00000020 + -200) =
             *(undefined4 *)((int)register0x00000020 + 0x40);
        *(undefined4 *)((int)register0x00000020 + -0xc4) =
             *(undefined4 *)((int)register0x00000020 + 0x44);
        *(undefined4 *)((int)register0x00000020 + -0xc0) =
             *(undefined4 *)((int)register0x00000020 + 0x48);
        *(undefined4 *)((int)register0x00000020 + -0xbc) =
             *(undefined4 *)((int)register0x00000020 + 0x4c);
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdd45;
        auVar12 = func_0x007fdb80();
        iVar5 = 4;
        if (auVar12._8_8_ < 4) {
          iVar5 = auVar12._8_8_;
        }
        if (auVar12._0_8_ != (undefined1 *)((int)register0x00000020 + -0x5c)) {
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdd6a;
          func_0x00465cc0((undefined1 *)((int)register0x00000020 + -0x5c),auVar12._0_8_,iVar5);
        }
        *(ushort *)((int)register0x00000020 + -0x58) =
             (ushort)_tx2_internal_config_BaseAppPort << 8 |
             (ushort)_tx2_internal_config_BaseAppPort >> 8;
        *(undefined2 *)((int)register0x00000020 + -0x56) = 0;
        sVar4 = *(sdword *)((int)register0x00000020 + 0x18);
        if (sVar4 == 0) {
          sVar4 = 0x51e55101;
        }
        *(sdword *)((int)register0x00000020 + -0x54) = sVar4;
        *(undefined4 *)((int)register0x00000020 + -0x50) = 0xd3d3d3d3;
        *(undefined4 *)((int)register0x00000020 + -0x4c) = 0xd4d4d4d4;
        iVar5 = 0x14;
        puVar3 = (undefined1 *)((int)register0x00000020 + -0x5c);
LAB_007fde96:
        *(undefined1 **)((int)register0x00000020 + -0x18) = puVar3;
        *(int *)((int)register0x00000020 + -0x80) = iVar5;
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdeba;
        puVar3 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0xb,0xb);
        *puVar3 = (char)*(undefined8 *)((int)register0x00000020 + -0x88);
        puVar3[1] = 0xff;
        iVar5 = *(int *)((int)register0x00000020 + -0x80);
        dVar7 = (sdword)iVar5 + 5;
        *(dword *)(puVar3 + 2) =
             dVar7 >> 0x18 | (dVar7 & 0xff0000) >> 8 | (dVar7 & 0xff00) << 8 | dVar7 * 0x1000000;
        *(undefined4 *)(puVar3 + 6) = *(undefined4 *)((int)register0x00000020 + 0x50);
        puVar3[10] = (char)*(undefined8 *)((int)register0x00000020 + -0xa8);
        *(uint *)((int)register0x00000020 + -0xa0) = iVar5 + 0xbU;
        if (iVar5 + 0xbU < 0xc) {
          uVar6 = 0xb;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdf19;
          puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,0xb,0xb);
          iVar5 = *(int *)((int)register0x00000020 + -0x80);
          uVar6 = extraout_RCX;
        }
        *(undefined8 *)((int)register0x00000020 + -0x98) = uVar6;
        *(undefined1 **)((int)register0x00000020 + -0x28) = puVar3;
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdf45;
        func_0x00465cc0(puVar3 + 0xb,*(undefined8 *)((int)register0x00000020 + -0x18),iVar5);
        dVar7 = (dword)*(undefined8 *)((int)register0x00000020 + -0x88);
        if ((dVar7 >> 7 & 1) == 0) {
          uVar8 = *(uint *)((int)register0x00000020 + -0xa0);
          uVar10 = *(uint *)((int)register0x00000020 + -0x98);
          iVar5 = *(int *)((int)register0x00000020 + -0x28);
        }
        else {
          *(undefined4 *)((int)register0x00000020 + -0xb1) = 0;
          uVar11 = 1;
          if (*(char *)((int)register0x00000020 + 0x34) != '\0') {
            uVar11 = *(undefined4 *)((int)register0x00000020 + 0x30);
          }
          *(undefined4 *)((int)register0x00000020 + -0xb1) = uVar11;
          iVar9 = *(int *)((int)register0x00000020 + -0x80);
          uVar8 = iVar9 + 0xf;
          uVar10 = *(uint *)((int)register0x00000020 + -0x98);
          if (uVar10 < uVar8) {
            *(uint *)((int)register0x00000020 + -0x68) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdfc5;
            iVar5 = func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x28),
                                    *(undefined8 *)((int)register0x00000020 + -0xa0));
            dVar7 = (dword)*(undefined8 *)((int)register0x00000020 + -0x88);
            uVar8 = *(uint *)((int)register0x00000020 + -0x68);
            iVar9 = *(int *)((int)register0x00000020 + -0x80);
            uVar10 = extraout_RCX_00;
          }
          else {
            iVar5 = *(int *)((int)register0x00000020 + -0x28);
          }
          *(undefined4 *)(iVar9 + 0xb + iVar5) = *(undefined4 *)((int)register0x00000020 + -0xb1);
        }
        if ((dVar7 >> 2 & 1) != 0) {
          *(undefined4 *)((int)register0x00000020 + -0xad) = 0;
          *(undefined1 *)((int)register0x00000020 + -0xa9) = 0;
          uVar11 = 0;
          if (*(char *)((int)register0x00000020 + 0x3c) != '\0') {
            uVar11 = *(undefined4 *)((int)register0x00000020 + 0x38);
          }
          *(undefined4 *)((int)register0x00000020 + -0xad) = uVar11;
          *(undefined1 *)((int)register0x00000020 + -0xa9) = 1;
          uVar1 = uVar8 + 5;
          if (uVar10 < uVar1) {
            *(uint *)((int)register0x00000020 + -0x70) = uVar8;
            *(uint *)((int)register0x00000020 + -0x78) = uVar1;
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fe06a;
            iVar5 = func_0x0044b020(&UNK_00c42ea0,iVar5,uVar8,uVar10,uVar1);
            uVar8 = *(uint *)((int)register0x00000020 + -0x70);
          }
          uVar2 = *(undefined1 *)((int)register0x00000020 + -0xa9);
          *(undefined4 *)(iVar5 + uVar8) = *(undefined4 *)((int)register0x00000020 + -0xad);
          *(undefined1 *)(iVar5 + 4 + uVar8) = uVar2;
        }
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fdde7;
      auVar12 = func_0x0044efe0((undefined1 *)((int)register0x00000020 + -0x48),
                                *(undefined8 *)((int)register0x00000020 + 0x20),
                                *(undefined8 *)((int)register0x00000020 + 0x28));
      *(int *)((int)register0x00000020 + -0x20) = auVar12._0_8_;
      *(int *)((int)register0x00000020 + -0x90) = auVar12._8_8_;
      iVar5 = auVar12._8_8_ + 1;
      *(int *)((int)register0x00000020 + -0x80) = iVar5;
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fde0f;
      auVar12 = func_0x0044af40(&UNK_00c42ea0,iVar5);
      uVar6 = auVar12._8_8_;
      puVar3 = auVar12._0_8_;
      iVar9 = *(int *)((int)register0x00000020 + -0x90);
      if (iVar9 < 0xff) {
        iVar5 = *(int *)((int)register0x00000020 + -0x80);
        if (iVar5 != 0) {
          *puVar3 = (char)iVar9;
          goto LAB_007fde4b;
        }
LAB_007fe0b9:
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fe0c5;
        func_0x00465340(0,uVar6,0);
        uVar6 = extraout_RBX_00;
      }
      else {
        iVar5 = *(int *)((int)register0x00000020 + -0x80);
        if (iVar5 != 0) {
          *puVar3 = 0xff;
LAB_007fde4b:
          if (iVar5 == 0) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fe0b9;
            func_0x00465400(1,uVar6,0);
            uVar6 = extraout_RBX;
            goto LAB_007fe0b9;
          }
          if (*(undefined1 **)((int)register0x00000020 + -0x20) !=
              puVar3 + ((dword)(-iVar9 >> 0x3f) & 1)) {
            *(undefined1 **)((int)register0x00000020 + -0x10) = puVar3;
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fde86;
            func_0x00465cc0(puVar3 + ((dword)(-iVar9 >> 0x3f) & 1),
                            *(undefined1 **)((int)register0x00000020 + -0x20),iVar9);
            puVar3 = *(undefined1 **)((int)register0x00000020 + -0x10);
            iVar5 = *(int *)((int)register0x00000020 + -0x80);
          }
          goto LAB_007fde96;
        }
      }
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x7fe0cf;
      param_1 = func_0x00465340(0,uVar6,0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x100);
    }
    *(undefined4 *)((int)register0x00000020 + 0x50) = param_1;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x7fe0d9;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 0x50);
  } while( true );
}

