
undefined1  [40] func_8125e0(char *param_1,uint param_2,uint param_3,int param_4)

{
  byte bVar1;
  ushort uVar2;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined *extraout_RAX_01;
  undefined1 *extraout_RAX_02;
  undefined *extraout_RAX_03;
  undefined1 *extraout_RAX_04;
  undefined *extraout_RAX_05;
  undefined1 *extraout_RAX_06;
  undefined1 *puVar3;
  undefined1 *extraout_RAX_07;
  undefined8 uVar4;
  char *extraout_RAX_08;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  sdword *psVar18;
  sdword *extraout_RCX_08;
  uint extraout_RCX_09;
  sdword *psVar19;
  sdword *extraout_RBX_08;
  sdword *psVar21;
  sdword *extraout_RBX_09;
  sdword *extraout_RBX_10;
  sdword *extraout_RBX_11;
  sdword *extraout_RBX_12;
  sdword *extraout_RBX_13;
  sdword *extraout_RBX_14;
  uint extraout_RBX_15;
  undefined1 auVar5 [40];
  sdword *extraout_RCX;
  sdword *extraout_RCX_00;
  uint extraout_RCX_01;
  sdword *extraout_RCX_02;
  uint extraout_RCX_03;
  sdword *extraout_RCX_04;
  uint extraout_RCX_05;
  sdword *extraout_RCX_06;
  sdword *extraout_RCX_07;
  uint uVar20;
  undefined1 auVar6 [40];
  undefined1 auVar7 [40];
  undefined1 auVar8 [40];
  undefined1 auVar9 [40];
  undefined1 auVar10 [40];
  undefined1 auVar11 [40];
  undefined1 auVar12 [40];
  undefined1 auVar13 [40];
  undefined1 auVar14 [40];
  undefined1 auVar15 [40];
  undefined1 auVar16 [40];
  undefined1 auVar17 [40];
  undefined1 *puVar22;
  undefined1 *unaff_RBP;
  sdword *extraout_RSI;
  sdword *psVar23;
  int extraout_RDI;
  int extraout_RDI_00;
  undefined1 *extraout_R8;
  uint uVar24;
  uint extraout_R9;
  uint extraout_R10;
  uint uVar25;
  undefined *puVar26;
  undefined *extraout_R11;
  sdword *psVar27;
  sdword *psVar28;
  sdword *in_R13;
  int iVar29;
  uint uVar30;
  int unaff_R14;
  sdword *in_R15;
  bool bVar31;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar32 [16];
  
  do {
    auVar32._8_8_ = param_2;
    auVar32._0_8_ = param_1;
    psVar19 = (sdword *)((int)register0x00000020 + -0x80);
    puVar22 = (undefined1 *)register0x00000020;
    if (*(sdword **)(unaff_R14 + 0x10) < psVar19) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(char **)((int)register0x00000020 + 8) = param_1;
      bVar31 = (int)(param_2 - 2) < 0;
      if ((int)param_2 < 2) {
LAB_00812661:
        uVar20 = 2;
        if (SBORROW8(param_2,2) != bVar31) {
          uVar20 = param_2;
        }
        if (uVar20 <= param_3) {
          *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812685;
          uVar4 = func_0x0040ac20(param_1,uVar20);
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c40180;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x8126bd;
          auVar32 = func_0x004c9b40(&UNK_00d0963d,0x2b,
                                    (undefined1 *)((int)register0x00000020 + -0x38),1,1);
          auVar5._0_24_ = ZEXT824(0);
          auVar5._24_8_ = auVar32._0_8_;
          auVar5._32_8_ = auVar32._8_8_;
          return auVar5;
        }
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x8126e5;
        auVar32 = func_0x004653c0(param_1,param_2,uVar20);
        psVar23 = extraout_RSI;
        param_4 = extraout_RDI;
        puVar3 = extraout_R8;
        uVar24 = extraout_R9;
        uVar20 = extraout_R10;
        puVar26 = extraout_R11;
        psVar18 = in_R13;
        goto LAB_008126e5;
      }
      if (*param_1 != -0x80) {
        bVar31 = (int)(param_2 - 2) < 0;
        goto LAB_00812661;
      }
      if (param_1[1] != '\x02') {
        bVar31 = (int)(param_2 - 2) < 0;
        goto LAB_00812661;
      }
      *(int *)((int)register0x00000020 + 0x20) = param_4;
      *(uint *)((int)register0x00000020 + 0x10) = param_2;
      *(char **)((int)register0x00000020 + 8) = param_1;
      psVar18 = (sdword *)0x2;
      psVar19 = (sdword *)0x0;
      psVar23 = (sdword *)0x0;
      puVar3 = (undefined1 *)((int)register0x00000020 + -0xc0);
      uVar24 = 0;
      uVar20 = 0;
      puVar26 = &runtime_zerobase;
LAB_008126eb:
      psVar21 = auVar32._8_8_;
      iVar29 = auVar32._0_8_;
      puVar22 = (undefined1 *)((int)register0x00000020 + -0x100);
      if ((int)psVar21 <= (int)psVar18) {
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x8130c8;
        auVar32 = func_0x004c9b40(&UNK_00cf4bff,0x1b,0,0,0);
        auVar17._0_24_ = ZEXT824(0);
        auVar17._24_8_ = auVar32._0_8_;
        auVar17._32_8_ = auVar32._8_8_;
        return auVar17;
      }
      if (psVar21 <= psVar18) goto LAB_00813132;
      *(sdword **)((int)register0x00000020 + -0xb8) = psVar19;
      *(uint *)((int)register0x00000020 + -0xa0) = uVar24;
      *(uint *)((int)register0x00000020 + -0xa8) = uVar20;
      *(undefined **)((int)register0x00000020 + -0x50) = puVar26;
      bVar1 = *(byte *)(iVar29 + (int)psVar18);
      in_R13 = (sdword *)((int)psVar18 + 1);
      *(sdword **)((int)register0x00000020 + -0x98) = in_R13;
      if (0x69 < bVar1) {
        if (bVar1 < 0x75) {
          psVar28 = psVar19;
          if (bVar1 == 0x70) {
            in_R13 = (sdword *)((int)psVar18 + 5);
            if ((int)psVar21 < (int)in_R13) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812eda;
              auVar32 = func_0x004c9b40(&UNK_00ce1f40,0x12,0,0,0);
              auVar10._0_24_ = ZEXT824(0);
              auVar10._24_8_ = auVar32._0_8_;
              auVar10._32_8_ = auVar32._8_8_;
              return auVar10;
            }
          }
          else if (bVar1 == 0x71) {
            in_R13 = (sdword *)((int)psVar18 + 2);
            if ((int)psVar21 < (int)in_R13) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812f0f;
              auVar32 = func_0x004c9b40(&UNK_00cd9ddb,0xd,0,0,0);
              auVar11._0_24_ = ZEXT824(0);
              auVar11._24_8_ = auVar32._0_8_;
              auVar11._32_8_ = auVar32._8_8_;
              return auVar11;
            }
          }
          else {
            if (bVar1 != 0x74) goto LAB_0081301f;
            if (psVar19 == (sdword *)0x0) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812f45;
              auVar32 = func_0x004c9b40(&UNK_00cdc9f3,0xf,0,0,0);
              auVar12._0_24_ = ZEXT824(0);
              auVar12._24_8_ = auVar32._0_8_;
              auVar12._32_8_ = auVar32._8_8_;
              return auVar12;
            }
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812c95;
            puVar3 = (undefined1 *)func_0x0040d440(&UNK_00c44c40);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            in_R13 = *(sdword **)((int)register0x00000020 + -0x98);
            psVar28 = (sdword *)0x1;
            psVar23 = (sdword *)0x1;
            uVar20 = *(uint *)((int)register0x00000020 + -0xa8);
            uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
            puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
          }
        }
        else if (bVar1 < 0x87) {
          if (bVar1 == 0x85) {
            if (psVar19 == (sdword *)0x0) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812f7a;
              auVar32 = func_0x004c9b40(&UNK_00ce4166,0x13,0,0,0);
              auVar13._0_24_ = ZEXT824(0);
              auVar13._24_8_ = auVar32._0_8_;
              auVar13._32_8_ = auVar32._8_8_;
              return auVar13;
            }
            psVar28 = (sdword *)((int)psVar19 - 1);
            in_R15 = psVar28;
          }
          else {
            if (bVar1 != 0x86) goto LAB_0081301f;
            if ((int)psVar19 < 2) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812faf;
              auVar32 = func_0x004c9b40(&UNK_00ce4179,0x13,0,0,0);
              auVar14._0_24_ = ZEXT824(0);
              auVar14._24_8_ = auVar32._0_8_;
              auVar14._32_8_ = auVar32._8_8_;
              return auVar14;
            }
            psVar28 = (sdword *)((int)psVar19 - 2);
            in_R15 = psVar28;
          }
        }
        else if (bVar1 == 0x87) {
          if ((int)psVar19 < 3) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812fe5;
            auVar32 = func_0x004c9b40(&UNK_00ce418c,0x13,0,0,0);
            auVar15._0_24_ = ZEXT824(0);
            auVar15._24_8_ = auVar32._0_8_;
            auVar15._32_8_ = auVar32._8_8_;
            return auVar15;
          }
          psVar28 = (sdword *)((int)psVar19 - 3);
          in_R15 = psVar28;
        }
        else {
          if (0x89 < bVar1) goto LAB_0081301f;
          psVar28 = (sdword *)((int)psVar19 + 1);
          if (psVar23 < psVar28) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812d6b;
            func_0x0044b020(&UNK_00c42360,puVar3,psVar19,psVar23,psVar28);
            psVar28 = (sdword *)(extraout_RBX_07 + 1);
            psVar19 = *(sdword **)((int)register0x00000020 + -0xb8);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
            uVar20 = *(uint *)((int)register0x00000020 + -0xa8);
            puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
            in_R13 = *(sdword **)((int)register0x00000020 + -0x98);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
            psVar23 = extraout_RCX_07;
            puVar3 = extraout_RAX_07;
          }
          *(undefined8 *)(puVar3 + (int)psVar19 * 8) = 0;
        }
LAB_00812db1:
        psVar19 = psVar28;
        psVar18 = in_R13;
        if (param_4 < (int)uVar20) {
          return ZEXT2440(CONCAT816(uVar24,CONCAT88(uVar20,puVar26)));
        }
LAB_008126e5:
        in_R13 = psVar18;
        goto LAB_008126eb;
      }
      if (bVar1 < 0x4b) {
        if (bVar1 == 0x28) {
          psVar28 = (sdword *)((int)psVar19 + 1);
          if (psVar23 < psVar28) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x81275d;
            func_0x0044b020(&UNK_00c42360,puVar3,psVar19,psVar23,psVar28);
            psVar28 = (sdword *)(extraout_RBX + 1);
            psVar19 = *(sdword **)((int)register0x00000020 + -0xb8);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
            uVar20 = *(uint *)((int)register0x00000020 + -0xa8);
            puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
            in_R13 = *(sdword **)((int)register0x00000020 + -0x98);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
            psVar23 = extraout_RCX;
            puVar3 = extraout_RAX;
          }
          *(undefined8 *)(puVar3 + (int)psVar19 * 8) = 0xffffffffffffffff;
        }
        else {
          if (bVar1 == 0x2e) {
            return ZEXT2440(CONCAT816(uVar24,CONCAT88(uVar20,puVar26)));
          }
          if (bVar1 != 0x4a) goto LAB_0081301f;
          psVar27 = (sdword *)((int)psVar18 + 5);
          if ((int)psVar21 < (int)psVar27) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812dd7;
            auVar32 = func_0x004c9b40(&UNK_00cd9dce,0xd,0,0,0);
            auVar6._0_24_ = ZEXT824(0);
            auVar6._24_8_ = auVar32._0_8_;
            auVar6._32_8_ = auVar32._8_8_;
            return auVar6;
          }
          if (psVar21 <= in_R13) goto LAB_00813127;
          in_R13 = (sdword *)((int)psVar18 + iVar29 + 1);
          in_R15 = (sdword *)((int)psVar18 + 2);
          if (psVar21 <= in_R15) goto LAB_0081311c;
          in_R15 = (sdword *)((int)psVar18 + 3);
          if (psVar21 <= in_R15) goto LAB_00813111;
          in_R15 = psVar18 + 1;
          if (psVar21 <= in_R15) goto LAB_00813106;
          *(sdword **)((int)register0x00000020 + -0x60) = psVar27;
          iVar29 = (int)*in_R13;
          *(int *)((int)register0x00000020 + -0x68) = iVar29;
          psVar28 = (sdword *)((int)psVar19 + 1);
          uVar25 = uVar20;
          if (psVar23 < psVar28) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x81283e;
            func_0x0044b020(&UNK_00c42360,puVar3,psVar19,psVar23,psVar28);
            psVar28 = (sdword *)(extraout_RBX_00 + 1);
            psVar19 = *(sdword **)((int)register0x00000020 + -0xb8);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
            uVar25 = *(uint *)((int)register0x00000020 + -0xa8);
            puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
            psVar27 = *(sdword **)((int)register0x00000020 + -0x60);
            iVar29 = *(int *)((int)register0x00000020 + -0x68);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
            psVar23 = extraout_RCX_00;
            puVar3 = extraout_RAX_00;
          }
          *(int *)(puVar3 + (int)psVar19 * 8) = iVar29;
          uVar20 = uVar25 + 1;
          if (uVar24 < uVar20) {
            *(undefined1 **)((int)register0x00000020 + -0x58) = puVar3;
            *(sdword **)((int)register0x00000020 + -0x70) = psVar28;
            *(sdword **)((int)register0x00000020 + -0xb0) = psVar23;
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x8128c5;
            func_0x0044b020(&UNK_00c42360,puVar26,uVar25,uVar24,uVar20);
            uVar20 = extraout_RBX_01 + 1;
            psVar23 = *(sdword **)((int)register0x00000020 + -0xb0);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            puVar3 = *(undefined1 **)((int)register0x00000020 + -0x58);
            uVar25 = *(uint *)((int)register0x00000020 + -0xa8);
            psVar27 = *(sdword **)((int)register0x00000020 + -0x60);
            iVar29 = *(int *)((int)register0x00000020 + -0x68);
            psVar28 = *(sdword **)((int)register0x00000020 + -0x70);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
            uVar24 = extraout_RCX_01;
            puVar26 = extraout_RAX_01;
          }
          *(int *)(puVar26 + uVar25 * 8) = iVar29;
          in_R13 = psVar27;
          in_R15 = psVar28;
        }
        goto LAB_00812db1;
      }
      if (0x4d < bVar1) {
        if (bVar1 != 0x4e) {
          if (bVar1 == 0x69) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812ea5;
            auVar32 = func_0x004c9b40(&UNK_00d4b0e7,0x82,0,0,0);
            auVar9._0_24_ = ZEXT824(0);
            auVar9._24_8_ = auVar32._0_8_;
            auVar9._32_8_ = auVar32._8_8_;
            return auVar9;
          }
LAB_0081301f:
          *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42ea0;
          *(undefined **)((int)register0x00000020 + -0x20) =
               &runtime_staticuint64s + (uint)bVar1 * 8;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x81305b;
          uVar4 = func_0x0040ab00(psVar18);
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x813093;
          auVar32 = func_0x004c9b40(&UNK_00d074c3,0x29,
                                    (undefined1 *)((int)register0x00000020 + -0x28),2,2);
          auVar16._0_24_ = ZEXT824(0);
          auVar16._24_8_ = auVar32._0_8_;
          auVar16._32_8_ = auVar32._8_8_;
          return auVar16;
        }
        psVar28 = (sdword *)((int)psVar19 + 1);
        if (psVar23 < psVar28) {
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812bd6;
          func_0x0044b020(&UNK_00c42360,puVar3,psVar19,psVar23,psVar28);
          psVar28 = (sdword *)(extraout_RBX_06 + 1);
          psVar19 = *(sdword **)((int)register0x00000020 + -0xb8);
          param_4 = *(int *)((int)register0x00000020 + 0x20);
          uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
          uVar20 = *(uint *)((int)register0x00000020 + -0xa8);
          puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
          in_R13 = *(sdword **)((int)register0x00000020 + -0x98);
          auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
          psVar23 = extraout_RCX_06;
          puVar3 = extraout_RAX_06;
        }
        *(undefined8 *)(puVar3 + (int)psVar19 * 8) = 0;
        goto LAB_00812db1;
      }
      if (bVar1 == 0x4b) {
        psVar27 = (sdword *)((int)psVar18 + 2);
        if ((int)psVar21 < (int)psVar27) {
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812e29;
          auVar32 = func_0x004c9b40(&UNK_00cdb048,0xe,0,0,0);
          auVar7._0_24_ = ZEXT824(0);
          auVar7._24_8_ = auVar32._0_8_;
          auVar7._32_8_ = auVar32._8_8_;
          return auVar7;
        }
        if (in_R13 < psVar21) {
          *(sdword **)((int)register0x00000020 + -0x60) = psVar27;
          uVar30 = (uint)*(byte *)((int)psVar18 + iVar29 + 1);
          *(uint *)((int)register0x00000020 + -0x68) = uVar30;
          psVar28 = (sdword *)((int)psVar19 + 1);
          uVar25 = uVar20;
          if (psVar23 < psVar28) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812989;
            func_0x0044b020(&UNK_00c42360,puVar3,psVar19,psVar23,psVar28);
            psVar28 = (sdword *)(extraout_RBX_02 + 1);
            psVar19 = *(sdword **)((int)register0x00000020 + -0xb8);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
            uVar25 = *(uint *)((int)register0x00000020 + -0xa8);
            puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
            psVar27 = *(sdword **)((int)register0x00000020 + -0x60);
            uVar30 = *(uint *)((int)register0x00000020 + -0x68);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
            psVar23 = extraout_RCX_02;
            puVar3 = extraout_RAX_02;
          }
          *(uint *)(puVar3 + (int)psVar19 * 8) = uVar30;
          uVar20 = uVar25 + 1;
          if (uVar24 < uVar20) {
            *(undefined1 **)((int)register0x00000020 + -0x40) = puVar3;
            *(sdword **)((int)register0x00000020 + -0x78) = psVar28;
            *(sdword **)((int)register0x00000020 + -0x80) = psVar23;
            *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812a0f;
            func_0x0044b020(&UNK_00c42360,puVar26,uVar25,uVar24,uVar20);
            uVar20 = extraout_RBX_03 + 1;
            psVar23 = *(sdword **)((int)register0x00000020 + -0x80);
            param_4 = *(int *)((int)register0x00000020 + 0x20);
            puVar3 = *(undefined1 **)((int)register0x00000020 + -0x40);
            uVar25 = *(uint *)((int)register0x00000020 + -0xa8);
            psVar27 = *(sdword **)((int)register0x00000020 + -0x60);
            uVar30 = *(uint *)((int)register0x00000020 + -0x68);
            psVar28 = *(sdword **)((int)register0x00000020 + -0x78);
            auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
            uVar24 = extraout_RCX_03;
            puVar26 = extraout_RAX_03;
          }
          *(uint *)(puVar26 + uVar25 * 8) = uVar30;
          in_R13 = psVar27;
          in_R15 = psVar28;
          goto LAB_00812db1;
        }
      }
      else {
        if (bVar1 != 0x4d) goto LAB_0081301f;
        psVar27 = (sdword *)((int)psVar18 + 3);
        if ((int)psVar21 < (int)psVar27) {
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812e5e;
          auVar32 = func_0x004c9b40(&UNK_00cdb056,0xe,0,0,0);
          auVar8._0_24_ = ZEXT824(0);
          auVar8._24_8_ = auVar32._0_8_;
          auVar8._32_8_ = auVar32._8_8_;
          return auVar8;
        }
        if (in_R13 < psVar21) {
          in_R13 = (sdword *)((int)psVar18 + 2);
          if (in_R13 < psVar21) {
            *(sdword **)((int)register0x00000020 + -0x60) = psVar27;
            uVar2 = *(ushort *)((int)psVar18 + iVar29 + 1);
            *(ushort *)((int)register0x00000020 + -0xba) = uVar2;
            psVar28 = (sdword *)((int)psVar19 + 1);
            uVar25 = uVar20;
            if (psVar23 < psVar28) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812ad4;
              func_0x0044b020(&UNK_00c42360,puVar3,psVar19,psVar23,psVar28);
              psVar28 = (sdword *)(extraout_RBX_04 + 1);
              psVar19 = *(sdword **)((int)register0x00000020 + -0xb8);
              param_4 = *(int *)((int)register0x00000020 + 0x20);
              uVar24 = *(uint *)((int)register0x00000020 + -0xa0);
              uVar25 = *(uint *)((int)register0x00000020 + -0xa8);
              puVar26 = *(undefined **)((int)register0x00000020 + -0x50);
              psVar27 = *(sdword **)((int)register0x00000020 + -0x60);
              uVar2 = *(ushort *)((int)register0x00000020 + -0xba);
              auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
              psVar23 = extraout_RCX_04;
              puVar3 = extraout_RAX_04;
            }
            uVar30 = (uint)uVar2;
            *(uint *)(puVar3 + (int)psVar19 * 8) = uVar30;
            uVar20 = uVar25 + 1;
            if (uVar24 < uVar20) {
              *(undefined1 **)((int)register0x00000020 + -0x48) = puVar3;
              *(sdword **)((int)register0x00000020 + -0x88) = psVar28;
              *(sdword **)((int)register0x00000020 + -0x90) = psVar23;
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x812b52;
              func_0x0044b020(&UNK_00c42360,puVar26,uVar25,uVar24,uVar20);
              uVar20 = extraout_RBX_05 + 1;
              psVar23 = *(sdword **)((int)register0x00000020 + -0x90);
              param_4 = *(int *)((int)register0x00000020 + 0x20);
              puVar3 = *(undefined1 **)((int)register0x00000020 + -0x48);
              uVar25 = *(uint *)((int)register0x00000020 + -0xa8);
              psVar27 = *(sdword **)((int)register0x00000020 + -0x60);
              uVar30 = (uint)*(ushort *)((int)register0x00000020 + -0xba);
              psVar28 = *(sdword **)((int)register0x00000020 + -0x88);
              auVar32 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
              uVar24 = extraout_RCX_05;
              puVar26 = extraout_RAX_05;
            }
            *(uint *)(puVar26 + uVar25 * 8) = uVar30;
            in_R13 = psVar27;
            in_R15 = psVar28;
            goto LAB_00812db1;
          }
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x8130f0;
          func_0x00465340(in_R13,psVar21,psVar21);
          psVar21 = extraout_RBX_08;
        }
        *(undefined8 *)((int)register0x00000020 + -0x108) = 0x8130fb;
        func_0x00465340(in_R13,psVar21,psVar21);
        psVar21 = extraout_RBX_09;
      }
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x813106;
      func_0x00465340(in_R13,psVar21,psVar21);
      psVar21 = extraout_RBX_10;
LAB_00813106:
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x813111;
      func_0x00465340(in_R15,psVar21,psVar21);
      psVar21 = extraout_RBX_11;
LAB_00813111:
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x81311c;
      func_0x00465340(in_R15,psVar21,psVar21);
      psVar21 = extraout_RBX_12;
LAB_0081311c:
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x813127;
      func_0x00465340(in_R15,psVar21,psVar21);
      psVar21 = extraout_RBX_13;
LAB_00813127:
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x813132;
      func_0x00465340(in_R13,psVar21,psVar21);
      psVar18 = extraout_RCX_08;
      psVar21 = extraout_RBX_14;
LAB_00813132:
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x81313d;
      func_0x00465340(psVar18,psVar21,psVar21);
      param_1 = extraout_RAX_08;
      param_3 = extraout_RCX_09;
      param_2 = extraout_RBX_15;
      param_4 = extraout_RDI_00;
    }
    *(char **)(puVar22 + 8) = param_1;
    *(uint *)(puVar22 + 0x10) = param_2;
    *(uint *)(puVar22 + 0x18) = param_3;
    *(int *)(puVar22 + 0x20) = param_4;
    *(undefined8 *)(puVar22 + -8) = 0x813157;
    func_0x00462c60();
    param_1 = *(char **)(puVar22 + 8);
    param_2 = *(uint *)(puVar22 + 0x10);
    param_3 = *(uint *)(puVar22 + 0x18);
    param_4 = *(int *)(puVar22 + 0x20);
    register0x00000020 = (BADSPACEBASE *)puVar22;
  } while( true );
}

