
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [48]
func_9e03a0(byte *param_1,int param_2,undefined8 param_3,int param_4,int param_5,undefined8 param_6,
           int param_7,int param_8,undefined8 param_9)

{
  byte *pbVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 *extraout_RAX;
  undefined *extraout_RAX_00;
  undefined *extraout_RAX_01;
  undefined *extraout_RAX_02;
  undefined8 uVar5;
  byte *extraout_RAX_03;
  undefined8 *extraout_RAX_04;
  byte *extraout_RAX_05;
  byte *pbVar10;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  int iVar7;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  undefined8 extraout_RCX_06;
  uint extraout_RCX_07;
  uint uVar8;
  undefined8 extraout_RCX_08;
  uint uVar9;
  int extraout_RBX;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  undefined1 *puVar11;
  undefined1 *unaff_RBP;
  undefined1 auVar6 [48];
  uint extraout_RSI;
  uint extraout_RSI_00;
  uint extraout_RSI_01;
  int extraout_RSI_02;
  int extraout_RSI_03;
  int extraout_RDI;
  int extraout_RDI_00;
  undefined1 uVar12;
  undefined8 uVar13;
  int extraout_R8;
  undefined8 extraout_R8_00;
  undefined8 uVar14;
  int extraout_R9;
  int extraout_R9_00;
  int extraout_R10;
  int extraout_R10_00;
  int iVar15;
  undefined8 extraout_R11;
  uint uVar16;
  undefined8 *puVar17;
  int unaff_R14;
  undefined *puVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  
code_r0x009e03a0:
  puVar11 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x268)) {
    puVar11 = (undefined1 *)((int)register0x00000020 + -0x2e8);
    *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
    unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(byte **)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x38) = param_7;
    *(int *)((int)register0x00000020 + 0x20) = param_4;
    *(int *)((int)register0x00000020 + 0x40) = param_8;
    *(int *)((int)register0x00000020 + 0x28) = param_5;
    if (param_2 < 7) goto LAB_009e0413;
    pbVar10 = (byte *)(param_2 + -3);
    iVar7 = 0;
    do {
      if (iVar7 < (int)pbVar10) {
        if (param_1[iVar7] != 0) {
LAB_009e0413:
          uVar9 = 0;
          uVar8 = 0;
          puVar17 = (undefined8 *)0x0;
          goto LAB_009e0420;
        }
      }
      else {
        *(byte **)((int)register0x00000020 + -0x248) = pbVar10;
        *(undefined8 *)((int)register0x00000020 + -0x1a8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x198) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -400) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e12a7;
        uVar5 = func_0x0040ab00(param_2);
        *(undefined **)((int)register0x00000020 + -0x1a8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e12cb;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x248));
        *(undefined **)((int)register0x00000020 + -0x198) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -400) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e1305;
        auVar25 = func_0x004cc9c0(&UNK_00d0654c,0x28,
                                  (undefined1 *)((int)register0x00000020 + -0x1a8),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x110) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
        uVar8 = *(uint *)((int)register0x00000020 + 0x10);
        uVar9 = *(uint *)((int)register0x00000020 + -0x248);
        if (uVar8 <= uVar9) goto LAB_009e146d;
        uVar9 = *(uint *)((int)register0x00000020 + 8);
        *(uint *)((int)register0x00000020 + -0x110) = (uint)*(byte *)((uVar8 - 3) + uVar9);
        if (uVar8 <= uVar8 - 2) goto LAB_009e1465;
        *(uint *)((int)register0x00000020 + -0x108) = (uint)*(byte *)((uVar8 - 2) + uVar9);
        *(uint *)((int)register0x00000020 + -0x100) = (uint)*(byte *)((uVar8 - 1) + uVar9);
        *(undefined1 (*) [16])((int)register0x00000020 + -0xf8) = auVar25;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e13a5;
        func_0x0044b020(&UNK_00c991e0,0,0,0,1);
        if (_runtime_writeBarrier == 0) {
          *extraout_RAX_04 = *(undefined8 *)((int)register0x00000020 + -0x110);
          uVar5 = *(undefined8 *)((int)register0x00000020 + -0x100);
          extraout_RAX_04[1] = *(undefined8 *)((int)register0x00000020 + -0x108);
          extraout_RAX_04[2] = uVar5;
          uVar2 = *(undefined4 *)((int)register0x00000020 + -0xf4);
          uVar3 = *(undefined4 *)((int)register0x00000020 + -0xf0);
          uVar4 = *(undefined4 *)((int)register0x00000020 + -0xec);
          *(undefined4 *)(extraout_RAX_04 + 3) = *(undefined4 *)((int)register0x00000020 + -0xf8);
          *(undefined4 *)((int)extraout_RAX_04 + 0x1c) = uVar2;
          *(undefined4 *)(extraout_RAX_04 + 4) = uVar3;
          *(undefined4 *)((int)extraout_RAX_04 + 0x24) = uVar4;
          puVar17 = extraout_RAX_04;
          uVar8 = extraout_RCX_07;
          iVar7 = extraout_RBX_04;
        }
        else {
          *(undefined8 **)((int)register0x00000020 + -0x1e8) = extraout_RAX_04;
          *(int *)((int)register0x00000020 + -0x230) = extraout_RBX_04;
          *(uint *)((int)register0x00000020 + -0x238) = extraout_RCX_07;
          *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e1405;
          func_0x004137a0(&UNK_00c991e0,extraout_RAX_04,
                          (undefined1 *)((int)register0x00000020 + -0x110));
          puVar17 = *(undefined8 **)((int)register0x00000020 + -0x1e8);
          uVar8 = *(uint *)((int)register0x00000020 + -0x238);
          iVar7 = *(int *)((int)register0x00000020 + -0x230);
        }
        uVar9 = iVar7 + 1;
        param_2 = *(int *)((int)register0x00000020 + 0x10);
        param_5 = *(int *)((int)register0x00000020 + 0x28);
        param_4 = *(int *)((int)register0x00000020 + 0x20);
        param_7 = *(int *)((int)register0x00000020 + 0x38);
        param_8 = *(int *)((int)register0x00000020 + 0x40);
        param_1 = *(byte **)((int)register0x00000020 + 8);
        param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
LAB_009e0420:
        bVar21 = SBORROW8(param_2,3);
        bVar20 = param_2 + -3 < 0;
        bVar19 = param_2 == 3;
        if (bVar19) {
          *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x120) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x118) = in_XMM15_Qb;
          *(uint *)((int)register0x00000020 + -0x138) = (uint)*param_1;
          *(uint *)((int)register0x00000020 + -0x130) = (uint)param_1[1];
          *(uint *)((int)register0x00000020 + -0x128) = (uint)param_1[2];
          *(undefined **)((int)register0x00000020 + -0x120) = &UNK_00cd839b;
          *(undefined8 *)((int)register0x00000020 + -0x118) = 0xc;
          uVar16 = uVar9 + 1;
          if (uVar8 < uVar16) {
            *(uint *)((int)register0x00000020 + -0x280) = uVar9;
            *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e04ac;
            func_0x0044b020(&UNK_00c991e0,puVar17,uVar9,uVar8,uVar16);
            uVar16 = extraout_RBX + 1;
            uVar9 = *(uint *)((int)register0x00000020 + -0x280);
            param_2 = *(int *)((int)register0x00000020 + 0x10);
            param_5 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            param_7 = *(int *)((int)register0x00000020 + 0x38);
            param_8 = *(int *)((int)register0x00000020 + 0x40);
            param_1 = *(byte **)((int)register0x00000020 + 8);
            param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
            uVar8 = extraout_RCX;
            puVar17 = extraout_RAX;
          }
          if (_runtime_writeBarrier == 0) {
            puVar17[uVar9 * 5] = *(undefined8 *)((int)register0x00000020 + -0x138);
            uVar5 = *(undefined8 *)((int)register0x00000020 + -0x128);
            puVar17[uVar9 * 5 + 1] = *(undefined8 *)((int)register0x00000020 + -0x130);
            puVar17[uVar9 * 5 + 2] = uVar5;
            uVar2 = *(undefined4 *)((int)register0x00000020 + -0x11c);
            uVar3 = *(undefined4 *)((int)register0x00000020 + -0x118);
            uVar4 = *(undefined4 *)((int)register0x00000020 + -0x114);
            *(undefined4 *)(puVar17 + uVar9 * 5 + 3) =
                 *(undefined4 *)((int)register0x00000020 + -0x120);
            *(undefined4 *)((int)puVar17 + uVar9 * 0x28 + 0x1c) = uVar2;
            *(undefined4 *)(puVar17 + uVar9 * 5 + 4) = uVar3;
            *(undefined4 *)((int)puVar17 + uVar9 * 0x28 + 0x24) = uVar4;
            bVar21 = SBORROW8(param_2,3);
            bVar20 = param_2 + -3 < 0;
            bVar19 = param_2 == 3;
            uVar9 = uVar16;
          }
          else {
            *(undefined8 **)((int)register0x00000020 + -0x1f8) = puVar17;
            *(uint *)((int)register0x00000020 + -0x208) = uVar16;
            *(uint *)((int)register0x00000020 + -0x278) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0565;
            func_0x004137a0(&UNK_00c991e0,puVar17 + uVar9 * 5,
                            (undefined1 *)((int)register0x00000020 + -0x138));
            param_2 = *(int *)((int)register0x00000020 + 0x10);
            bVar21 = SBORROW8(param_2,3);
            bVar20 = param_2 + -3 < 0;
            bVar19 = param_2 == 3;
            param_1 = *(byte **)((int)register0x00000020 + 8);
            param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
            param_5 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            uVar8 = *(uint *)((int)register0x00000020 + -0x278);
            param_7 = *(int *)((int)register0x00000020 + 0x38);
            param_8 = *(int *)((int)register0x00000020 + 0x40);
            puVar17 = *(undefined8 **)((int)register0x00000020 + -0x1f8);
            uVar9 = *(uint *)((int)register0x00000020 + -0x208);
          }
        }
        if (bVar19 || bVar21 != bVar20) {
LAB_009e05c9:
          if (uVar9 != 0) {
            *(uint *)((int)register0x00000020 + -0x280) = uVar9;
            uVar8 = 0;
            uVar9 = 0;
            puVar18 = &runtime_zerobase;
            *(undefined1 *)((int)register0x00000020 + -0x2a1) = 0;
            *(undefined8 *)((int)register0x00000020 + -0x270) = 0;
            *(undefined8 *)((int)register0x00000020 + -0x1f0) = 0;
            *(undefined8 *)((int)register0x00000020 + -0x260) = 0;
            *(undefined8 *)((int)register0x00000020 + -0x268) = 0;
            *(undefined8 *)((int)register0x00000020 + -600) = 0;
            iVar7 = 0;
            goto LAB_009e080c;
          }
          uVar9 = 0;
          uVar8 = 0;
          puVar18 = &runtime_zerobase;
          uVar12 = 0;
          auVar23 = ZEXT816(0);
          uVar5 = 0;
          uVar13 = 0;
          uVar14 = 0;
          goto LAB_009e063b;
        }
        iVar7 = 0;
        while( true ) {
          if (param_2 + -3 <= iVar7) goto LAB_009e05c9;
          if (param_1[iVar7] != 0) break;
          iVar7 = iVar7 + 1;
        }
        *(int *)((int)register0x00000020 + -0x250) = param_2 + -3;
        *(uint *)((int)register0x00000020 + -0x278) = uVar8;
        *(uint *)((int)register0x00000020 + -0x210) = uVar9;
        *(undefined8 **)((int)register0x00000020 + -0x1d8) = puVar17;
        *(undefined8 *)((int)register0x00000020 + -0x1b8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x1b0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e1089;
        uVar5 = func_0x0040ab00(param_2,param_2,param_3);
        *(undefined **)((int)register0x00000020 + -0x1b8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1b0) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e10c5;
        auVar25 = func_0x004cc9c0(&UNK_00d0fe9f,0x31,
                                  (undefined1 *)((int)register0x00000020 + -0x1b8),1,1);
        *(undefined8 *)((int)register0x00000020 + -0x160) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qb;
        pbVar1 = *(byte **)((int)register0x00000020 + 0x10);
        pbVar10 = *(byte **)((int)register0x00000020 + -0x250);
        if (*(byte **)((int)register0x00000020 + -0x250) < pbVar1) {
          param_1 = *(byte **)((int)register0x00000020 + 8);
          *(uint *)((int)register0x00000020 + -0x160) = (uint)(pbVar1 + -3)[(int)param_1];
          if (pbVar1 + -2 < pbVar1) {
            *(uint *)((int)register0x00000020 + -0x158) = (uint)(pbVar1 + -2)[(int)param_1];
            *(uint *)((int)register0x00000020 + -0x150) = (uint)(pbVar1 + -1)[(int)param_1];
            *(undefined1 (*) [16])((int)register0x00000020 + -0x148) = auVar25;
            iVar7 = *(int *)((int)register0x00000020 + -0x210);
            uVar9 = iVar7 + 1;
            if (*(uint *)((int)register0x00000020 + -0x278) < uVar9) {
              *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e117f;
              auVar25 = func_0x0044b020(&UNK_00c991e0,
                                        *(undefined8 *)((int)register0x00000020 + -0x1d8),iVar7);
              puVar17 = auVar25._0_8_;
              uVar9 = auVar25._8_8_ + 1;
              param_1 = *(byte **)((int)register0x00000020 + 8);
              iVar7 = *(int *)((int)register0x00000020 + -0x210);
            }
            else {
              puVar17 = *(undefined8 **)((int)register0x00000020 + -0x1d8);
            }
            if (_runtime_writeBarrier == 0) {
              puVar17[iVar7 * 5] = *(undefined8 *)((int)register0x00000020 + -0x160);
              uVar5 = *(undefined8 *)((int)register0x00000020 + -0x150);
              puVar17[iVar7 * 5 + 1] = *(undefined8 *)((int)register0x00000020 + -0x158);
              puVar17[iVar7 * 5 + 2] = uVar5;
              uVar2 = *(undefined4 *)((int)register0x00000020 + -0x144);
              uVar3 = *(undefined4 *)((int)register0x00000020 + -0x140);
              uVar4 = *(undefined4 *)((int)register0x00000020 + -0x13c);
              *(undefined4 *)(puVar17 + iVar7 * 5 + 3) =
                   *(undefined4 *)((int)register0x00000020 + -0x148);
              *(undefined4 *)((int)puVar17 + iVar7 * 0x28 + 0x1c) = uVar2;
              *(undefined4 *)(puVar17 + iVar7 * 5 + 4) = uVar3;
              *(undefined4 *)((int)puVar17 + iVar7 * 0x28 + 0x24) = uVar4;
            }
            else {
              *(undefined8 **)((int)register0x00000020 + -0x1e0) = puVar17;
              *(uint *)((int)register0x00000020 + -0x228) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e11ff;
              func_0x004137a0(&UNK_00c991e0,puVar17 + iVar7 * 5,
                              (undefined1 *)((int)register0x00000020 + -0x160));
              puVar17 = *(undefined8 **)((int)register0x00000020 + -0x1e0);
              param_1 = *(byte **)((int)register0x00000020 + 8);
              uVar9 = *(uint *)((int)register0x00000020 + -0x228);
            }
            param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
            param_2 = *(int *)((int)register0x00000020 + 0x10);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            param_7 = *(int *)((int)register0x00000020 + 0x38);
            param_8 = *(int *)((int)register0x00000020 + 0x40);
            param_5 = *(int *)((int)register0x00000020 + 0x28);
            goto LAB_009e05c9;
          }
          *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e1265;
          func_0x00465340(pbVar1 + -2);
          pbVar10 = param_1;
        }
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e126d;
        func_0x00465340(pbVar10);
        param_1 = extraout_RAX_03;
        param_3 = extraout_RCX_06;
        param_2 = extraout_RBX_03;
        param_5 = extraout_RSI_02;
        param_4 = extraout_RDI;
        iVar7 = extraout_R8;
        param_7 = extraout_R9;
        param_8 = extraout_R10;
      }
      iVar7 = iVar7 + 1;
    } while( true );
  }
  goto LAB_009e1476;
LAB_009e1465:
  *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e146d;
  func_0x00465340(uVar8 - 2);
LAB_009e146d:
  *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e1475;
  func_0x00465340(uVar9);
  param_1 = extraout_RAX_05;
  param_3 = extraout_RCX_08;
  param_2 = extraout_RBX_05;
  param_5 = extraout_RSI_03;
  param_4 = extraout_RDI_00;
  param_6 = extraout_R8_00;
  param_7 = extraout_R9_00;
  param_8 = extraout_R10_00;
  param_9 = extraout_R11;
LAB_009e1476:
  *(byte **)(puVar11 + 8) = param_1;
  *(int *)(puVar11 + 0x10) = param_2;
  *(undefined8 *)(puVar11 + 0x18) = param_3;
  *(int *)(puVar11 + 0x20) = param_4;
  *(int *)(puVar11 + 0x28) = param_5;
  *(undefined8 *)(puVar11 + 0x30) = param_6;
  *(int *)(puVar11 + 0x38) = param_7;
  *(int *)(puVar11 + 0x40) = param_8;
  *(undefined8 *)(puVar11 + 0x48) = param_9;
  *(undefined8 *)(puVar11 + -8) = 0x9e14a8;
  func_0x00462c60();
  param_1 = *(byte **)(puVar11 + 8);
  param_2 = *(int *)(puVar11 + 0x10);
  param_3 = *(undefined8 *)(puVar11 + 0x18);
  param_4 = *(int *)(puVar11 + 0x20);
  param_5 = *(int *)(puVar11 + 0x28);
  param_6 = *(undefined8 *)(puVar11 + 0x30);
  param_7 = *(int *)(puVar11 + 0x38);
  param_8 = *(int *)(puVar11 + 0x40);
  param_9 = *(undefined8 *)(puVar11 + 0x48);
  register0x00000020 = (BADSPACEBASE *)puVar11;
  goto code_r0x009e03a0;
LAB_009e080c:
  *(uint *)((int)register0x00000020 + -0x290) = uVar8;
  *(undefined **)((int)register0x00000020 + -0x200) = puVar18;
  *(int *)((int)register0x00000020 + -0x208) = iVar7;
  *(undefined8 **)((int)register0x00000020 + -0x1c0) = puVar17;
  *(uint *)((int)register0x00000020 + -0x288) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0x188) = *puVar17;
  uVar5 = puVar17[2];
  *(undefined8 *)((int)register0x00000020 + -0x180) = puVar17[1];
  *(undefined8 *)((int)register0x00000020 + -0x178) = uVar5;
  uVar2 = *(undefined4 *)((int)puVar17 + 0x1c);
  uVar3 = *(undefined4 *)(puVar17 + 4);
  uVar4 = *(undefined4 *)((int)puVar17 + 0x24);
  *(undefined4 *)((int)register0x00000020 + -0x170) = *(undefined4 *)(puVar17 + 3);
  *(undefined4 *)((int)register0x00000020 + -0x16c) = uVar2;
  *(undefined4 *)((int)register0x00000020 + -0x168) = uVar3;
  *(undefined4 *)((int)register0x00000020 + -0x164) = uVar4;
  uVar8 = *(uint *)((int)register0x00000020 + -0x178);
  if (uVar8 < 10) {
    *(byte **)((int)register0x00000020 + -0x240) = param_1;
    *(undefined8 *)((int)register0x00000020 + -0x298) = 0;
    while (iVar7 = *(int *)((int)register0x00000020 + -0x298), iVar7 < param_5) {
      if ((*(int *)(iVar7 * 0x58 + param_4) == *(int *)((int)register0x00000020 + -0x188)) &&
         (*(int *)(param_4 + 8 + iVar7 * 0x58) == *(int *)((int)register0x00000020 + -0x180)))
      goto LAB_009e0acb;
      *(int *)((int)register0x00000020 + -0x298) = iVar7 + 1;
    }
    iVar7 = -1;
LAB_009e0acb:
    for (iVar15 = 0; iVar15 < param_8; iVar15 = iVar15 + 1) {
      if (*(uint *)(iVar15 * 0x58 + param_7) == uVar8) goto LAB_009e0aee;
    }
    iVar15 = -1;
LAB_009e0aee:
    *(int *)((int)register0x00000020 + -0x298) = iVar7;
    *(int *)((int)register0x00000020 + -0x2a0) = iVar15;
    if ((iVar7 < 0) && (iVar15 < 0)) {
      *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0ee7;
      uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x170),
                              *(undefined8 *)((int)register0x00000020 + -0x168));
      *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0f0b;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
      *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0f2f;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x180));
      *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x90) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0f53;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
      *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x80) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0f8b;
      auVar24 = func_0x004cc9c0(&UNK_00d10218,0x32,(undefined1 *)((int)register0x00000020 + -0xb8),4
                                ,4);
      iVar7 = *(int *)((int)register0x00000020 + -0x290);
      uVar8 = iVar7 + 1;
      uVar9 = *(uint *)((int)register0x00000020 + -0x288);
      if (uVar9 < uVar8) {
        *(int *)((int)register0x00000020 + -0x210) = auVar24._8_8_;
        *(int *)((int)register0x00000020 + -0x1c8) = auVar24._0_8_;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0fcc;
        func_0x0044b020(&UNK_00c42c20,*(undefined8 *)((int)register0x00000020 + -0x200));
        uVar8 = extraout_RBX_02 + 1;
        auVar24._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x210);
        auVar24._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x1c8);
        iVar7 = *(int *)((int)register0x00000020 + -0x290);
        puVar18 = extraout_RAX_02;
        uVar9 = extraout_RCX_04;
      }
      else {
        puVar18 = *(undefined **)((int)register0x00000020 + -0x200);
      }
      iVar7 = iVar7 * 0x10;
      *(int *)(puVar18 + iVar7 + 8) = auVar24._8_8_;
      if (_runtime_writeBarrier == 0) {
        *(int *)(puVar18 + iVar7) = auVar24._0_8_;
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e1013;
        func_0x00464ea0(auVar24._0_8_,auVar24._8_8_,uVar9,puVar18 + iVar7);
        uVar8 = extraout_RSI_01;
        uVar9 = extraout_RCX_05;
      }
      uVar12 = *(undefined1 *)((int)register0x00000020 + -0x2a1);
      auVar23._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x270);
      auVar23._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x1f0);
      uVar5 = *(undefined8 *)((int)register0x00000020 + -0x260);
      uVar13 = *(undefined8 *)((int)register0x00000020 + -0x268);
      uVar14 = *(undefined8 *)((int)register0x00000020 + -600);
    }
    else {
      *(undefined1 **)((int)register0x00000020 + -0x2f8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0b2f;
      func_0x00465626(*(undefined8 *)((int)register0x00000020 + -0x240),param_2,uVar8,
                      (undefined1 *)((int)register0x00000020 + -0x88));
      unaff_RBP = *(undefined1 **)((int)register0x00000020 + -0x2f8);
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0b48;
      uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x170),
                              *(undefined8 *)((int)register0x00000020 + -0x168));
      *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x70) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0b6c;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
      *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x60) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0b90;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x180));
      *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x50) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0bb4;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
      *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x40) = uVar5;
      puVar18 = &UNK_00cd0f1c;
      if (-1 < *(int *)((int)register0x00000020 + -0x298)) {
        puVar18 = &UNK_00cd1087;
      }
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0bef;
      uVar5 = func_0x0040ab80(puVar18,3);
      *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x30) = uVar5;
      *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0x20) =
           &runtime_staticuint64s + (uint)(-1 < *(int *)((int)register0x00000020 + -0x298)) * 8;
      *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0x10) =
           &runtime_staticuint64s + (uint)(-1 < *(int *)((int)register0x00000020 + -0x2a0)) * 8;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0c7d;
      auVar22 = func_0x004cc9c0(&UNK_00d101e6,0x32,(undefined1 *)((int)register0x00000020 + -0x78),7
                                ,7);
      iVar7 = *(int *)((int)register0x00000020 + -0x290);
      uVar8 = iVar7 + 1;
      uVar9 = *(uint *)((int)register0x00000020 + -0x288);
      if (uVar9 < uVar8) {
        *(int *)((int)register0x00000020 + -0x210) = auVar22._8_8_;
        *(int *)((int)register0x00000020 + -0x1c8) = auVar22._0_8_;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0cbe;
        func_0x0044b020(&UNK_00c42c20,*(undefined8 *)((int)register0x00000020 + -0x200));
        uVar8 = extraout_RBX_01 + 1;
        auVar22._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x210);
        auVar22._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x1c8);
        iVar7 = *(int *)((int)register0x00000020 + -0x290);
        puVar18 = extraout_RAX_01;
        uVar9 = extraout_RCX_02;
      }
      else {
        puVar18 = *(undefined **)((int)register0x00000020 + -0x200);
      }
      iVar7 = iVar7 * 0x10;
      *(int *)(puVar18 + iVar7 + 8) = auVar22._8_8_;
      if (_runtime_writeBarrier == 0) {
        *(int *)(puVar18 + iVar7) = auVar22._0_8_;
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0d05;
        func_0x00464ea0(auVar22._0_8_,auVar22._8_8_,uVar9,puVar18 + iVar7);
        uVar8 = extraout_RSI_00;
        uVar9 = extraout_RCX_03;
      }
      if (*(char *)((int)register0x00000020 + -0x2a1) == '\0') {
        *(undefined **)((int)register0x00000020 + -0x1d0) = puVar18;
        *(uint *)((int)register0x00000020 + -0x218) = uVar8;
        *(uint *)((int)register0x00000020 + -0x220) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -600) =
             *(undefined8 *)((int)register0x00000020 + -0x188);
        *(undefined8 *)((int)register0x00000020 + -0x268) =
             *(undefined8 *)((int)register0x00000020 + -0x180);
        *(undefined8 *)((int)register0x00000020 + -0x260) =
             *(undefined8 *)((int)register0x00000020 + -0x178);
        *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0dbe;
        uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x170),
                                *(undefined8 *)((int)register0x00000020 + -0x168));
        *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0de5;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0e09;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x180));
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0e2d;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0e65;
        auVar23 = func_0x004cc9c0(&UNK_00d04063,0x26,(undefined1 *)((int)register0x00000020 + -0xb8)
                                  ,4,4);
        puVar18 = *(undefined **)((int)register0x00000020 + -0x1d0);
        uVar8 = *(uint *)((int)register0x00000020 + -0x218);
        uVar9 = *(uint *)((int)register0x00000020 + -0x220);
        uVar5 = *(undefined8 *)((int)register0x00000020 + -0x260);
        uVar13 = *(undefined8 *)((int)register0x00000020 + -0x268);
        uVar14 = *(undefined8 *)((int)register0x00000020 + -600);
      }
      else {
        auVar23._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x270);
        auVar23._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x1f0);
        uVar5 = *(undefined8 *)((int)register0x00000020 + -0x260);
        uVar13 = *(undefined8 *)((int)register0x00000020 + -0x268);
        uVar14 = *(undefined8 *)((int)register0x00000020 + -600);
      }
      uVar12 = 1;
    }
  }
  else {
    *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e08cb;
    uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x170),
                            *(undefined8 *)((int)register0x00000020 + -0x168));
    *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e08ef;
    uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x188));
    *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0913;
    uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x180));
    *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x90) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0937;
    uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
    *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x80) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e096f;
    auVar25 = func_0x004cc9c0(&UNK_00cfe1f0,0x22,(undefined1 *)((int)register0x00000020 + -0xb8),4,4
                             );
    iVar7 = *(int *)((int)register0x00000020 + -0x290);
    uVar8 = iVar7 + 1;
    uVar9 = *(uint *)((int)register0x00000020 + -0x288);
    if (uVar9 < uVar8) {
      *(int *)((int)register0x00000020 + -0x1c8) = auVar25._0_8_;
      *(int *)((int)register0x00000020 + -0x210) = auVar25._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e09b3;
      func_0x0044b020(&UNK_00c42c20,*(undefined8 *)((int)register0x00000020 + -0x200));
      uVar8 = extraout_RBX_00 + 1;
      auVar25._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x210);
      auVar25._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x1c8);
      iVar7 = *(int *)((int)register0x00000020 + -0x290);
      puVar18 = extraout_RAX_00;
      uVar9 = extraout_RCX_00;
    }
    else {
      puVar18 = *(undefined **)((int)register0x00000020 + -0x200);
    }
    iVar7 = iVar7 * 0x10;
    *(int *)(puVar18 + iVar7 + 8) = auVar25._8_8_;
    if (_runtime_writeBarrier == 0) {
      *(int *)(puVar18 + iVar7) = auVar25._0_8_;
    }
    else {
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e09f9;
      func_0x00464ea0(auVar25._0_8_,auVar25._8_8_,uVar9,puVar18 + iVar7);
      uVar8 = extraout_RSI;
      uVar9 = extraout_RCX_01;
    }
    uVar12 = *(undefined1 *)((int)register0x00000020 + -0x2a1);
    auVar23._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x270);
    auVar23._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x1f0);
    uVar5 = *(undefined8 *)((int)register0x00000020 + -0x260);
    uVar13 = *(undefined8 *)((int)register0x00000020 + -0x268);
    uVar14 = *(undefined8 *)((int)register0x00000020 + -600);
  }
  iVar7 = *(int *)((int)register0x00000020 + -0x208) + 1;
  if (*(int *)((int)register0x00000020 + -0x280) <= iVar7) {
    param_1 = *(byte **)((int)register0x00000020 + 8);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
LAB_009e063b:
    *(uint *)((int)register0x00000020 + -0x288) = uVar9;
    *(uint *)((int)register0x00000020 + -0x290) = uVar8;
    *(undefined **)((int)register0x00000020 + -0x200) = puVar18;
    *(int *)((int)register0x00000020 + -0x1f0) = auVar23._0_8_;
    *(int *)((int)register0x00000020 + -0x270) = auVar23._8_8_;
    *(undefined8 *)((int)register0x00000020 + -0x260) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x268) = uVar13;
    *(undefined8 *)((int)register0x00000020 + -600) = uVar14;
    *(undefined1 *)((int)register0x00000020 + -0x2a1) = uVar12;
    *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0697;
    uVar5 = func_0x0040ac20(param_1,param_2,param_3);
    *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c40180;
    *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e06bb;
    uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x10));
    *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e06e9;
    uVar5 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + -0x200),
                            *(undefined8 *)((int)register0x00000020 + -0x290),
                            *(undefined8 *)((int)register0x00000020 + -0x288));
    *(undefined **)((int)register0x00000020 + -200) = &UNK_00c3e500;
    *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0725;
    auVar25 = func_0x004cc9c0(&UNK_00cf45c6,0x1b,(undefined1 *)((int)register0x00000020 + -0xe8),3,3
                             );
    uVar12 = 0;
    if (*(char *)((int)register0x00000020 + -0x2a1) != '\0') {
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = 0x9e0755;
      auVar25 = func_0x0044eb40(0,*(undefined8 *)((int)register0x00000020 + -0x1f0),
                                *(undefined8 *)((int)register0x00000020 + -0x270),&UNK_00cd1099,3,
                                auVar25._0_8_,auVar25._8_8_);
      uVar12 = *(undefined1 *)((int)register0x00000020 + -0x2a1);
    }
    auVar6._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x268);
    auVar6._0_8_ = *(undefined8 *)((int)register0x00000020 + -600);
    auVar6._16_8_ = *(undefined8 *)((int)register0x00000020 + -0x260);
    auVar6[0x18] = uVar12;
    auVar6._25_7_ = 0;
    auVar6._32_8_ = auVar25._0_8_;
    auVar6._40_8_ = auVar25._8_8_;
    return auVar6;
  }
  puVar17 = (undefined8 *)(*(int *)((int)register0x00000020 + -0x1c0) + 0x28);
  *(undefined1 *)((int)register0x00000020 + -0x2a1) = uVar12;
  *(int *)((int)register0x00000020 + -0x270) = auVar23._8_8_;
  *(int *)((int)register0x00000020 + -0x1f0) = auVar23._0_8_;
  *(undefined8 *)((int)register0x00000020 + -0x260) = uVar5;
  *(undefined8 *)((int)register0x00000020 + -0x268) = uVar13;
  *(undefined8 *)((int)register0x00000020 + -600) = uVar14;
  param_1 = *(byte **)((int)register0x00000020 + 8);
  param_2 = *(int *)((int)register0x00000020 + 0x10);
  param_7 = *(int *)((int)register0x00000020 + 0x38);
  param_8 = *(int *)((int)register0x00000020 + 0x40);
  param_5 = *(int *)((int)register0x00000020 + 0x28);
  param_4 = *(int *)((int)register0x00000020 + 0x20);
  goto LAB_009e080c;
}

