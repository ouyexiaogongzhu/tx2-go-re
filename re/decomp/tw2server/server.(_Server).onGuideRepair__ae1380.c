
void func_ae1380(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,char param_8,
                undefined1 param_9)

{
  byte bVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  char cVar8;
  undefined8 uVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  undefined8 extraout_RAX;
  int extraout_RAX_00;
  int extraout_RAX_01;
  undefined8 extraout_RAX_02;
  int extraout_RAX_03;
  undefined8 extraout_RAX_04;
  int extraout_RAX_05;
  int extraout_RAX_06;
  int extraout_RAX_07;
  int extraout_RAX_08;
  undefined1 *extraout_RAX_09;
  undefined8 extraout_RAX_10;
  uint uVar13;
  int iVar14;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  int extraout_RCX_01;
  int iVar15;
  undefined8 extraout_RCX_02;
  int extraout_RCX_03;
  undefined8 extraout_RCX_04;
  uint extraout_RCX_05;
  int extraout_RCX_06;
  int extraout_RCX_07;
  uint extraout_RCX_08;
  uint uVar16;
  uint extraout_RCX_09;
  undefined8 extraout_RCX_10;
  undefined *puVar17;
  uint uVar18;
  char extraout_BL;
  undefined1 *puVar19;
  int iVar20;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  int extraout_RBX_08;
  int extraout_RBX_09;
  int extraout_RBX_10;
  undefined8 extraout_RBX_11;
  int extraout_RBX_12;
  int extraout_RBX_13;
  int extraout_RBX_14;
  uint extraout_RBX_15;
  int extraout_RBX_16;
  undefined8 extraout_RBX_17;
  undefined1 *puVar21;
  undefined8 unaff_RBP;
  undefined8 extraout_RSI;
  int iVar22;
  uint extraout_RSI_00;
  uint extraout_RSI_01;
  uint uVar23;
  undefined8 extraout_RSI_02;
  int extraout_RSI_03;
  uint extraout_RSI_04;
  undefined8 extraout_RSI_05;
  undefined1 uVar24;
  undefined4 extraout_EDI;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  uint extraout_RDI_01;
  undefined1 *extraout_RDI_02;
  undefined1 extraout_R8B;
  undefined1 extraout_R8B_00;
  int extraout_R8;
  int extraout_R8_00;
  undefined *extraout_R8_01;
  uint extraout_R8_02;
  int extraout_R8_03;
  int extraout_R8_04;
  int extraout_R8_05;
  undefined8 extraout_R8_06;
  int extraout_R9;
  int extraout_R9_00;
  uint extraout_R9_01;
  undefined8 extraout_R9_02;
  char extraout_R10B;
  undefined *extraout_R10;
  uint extraout_R10_00;
  int extraout_R10_01;
  int iVar25;
  undefined8 extraout_R10_02;
  undefined1 extraout_R11B;
  undefined *extraout_R11;
  uint extraout_R11_00;
  uint extraout_R11_01;
  undefined4 *puVar26;
  int extraout_R11_02;
  int iVar27;
  undefined *puVar28;
  undefined *in_R13;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar29 [16];
  
  do {
    puVar21 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -2000)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined1 *)((int)register0x00000020 + 0x41) = param_9;
      *(char *)((int)register0x00000020 + 0x40) = param_8;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x6e0) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined4 *)((int)register0x00000020 + -0x7cc) = param_4;
      *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
      puVar17 = &UNK_00cd988f;
      puVar28 = &UNK_00cd989b;
      if (param_8 != '\0') {
        puVar17 = &UNK_00cd989b;
      }
      *(undefined **)((int)register0x00000020 + -0x4e8) = puVar17;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1430;
      uVar9 = func_0x0040ab80(puVar17,0xc);
      *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
      puVar17 = &UNK_00cd2f09;
      if (*(char *)((int)register0x00000020 + 0x41) != '\0') {
        puVar17 = &UNK_00cd2e7f;
      }
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1471;
      uVar9 = func_0x0040ab80(puVar17,6);
      *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae14a9;
      auVar29 = func_0x004cc9c0(&UNK_00cf44d3,0x1b,(undefined1 *)((int)register0x00000020 + -0x480),
                                2,2);
      *(int *)((int)register0x00000020 + -0x4f0) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x788) = auVar29._8_8_;
      *(undefined1 **)((int)register0x00000020 + -0x860) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae14d4;
      func_0x0046562b();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae14dd;
      uVar9 = func_0x0040ab80();
      *(undefined **)((int)register0x00000020 + -0x2c8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1505;
      uVar9 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x7cc));
      *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c423e0;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1529;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x6e0));
      *(undefined **)((int)register0x00000020 + -0x2a8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2a0) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae154d;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x30));
      *(undefined **)((int)register0x00000020 + -0x298) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x290) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1585;
      uVar9 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + 0x28),
                              *(undefined8 *)((int)register0x00000020 + 0x30),
                              *(undefined8 *)((int)register0x00000020 + 0x38));
      *(undefined **)((int)register0x00000020 + -0x288) = &UNK_00c40180;
      *(undefined8 *)((int)register0x00000020 + -0x280) = uVar9;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae15b7;
      uVar9 = func_0x0040ab80(uVar12,uVar9);
      *(undefined **)((int)register0x00000020 + -0x278) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x270) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae15ef;
      auVar29 = func_0x004cc9c0(&UNK_00d1a608,0x3e,(undefined1 *)((int)register0x00000020 + -0x2c8),
                                6,6);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae160e;
      func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1634;
      iVar10 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar9,uVar12);
      if ((extraout_BL == '\0') || (iVar10 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae19e6;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788));
        *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1a18;
        uVar9 = func_0x0040ab80(uVar9,uVar12);
        *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1a50;
        auVar29 = func_0x004cc9c0(&UNK_00d05764,0x28,
                                  (undefined1 *)((int)register0x00000020 + -0x480),2,2);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1a6f;
        func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x4c0) = iVar10;
      if (*(char *)((int)register0x00000020 + 0x41) == '\0') {
        if (*(int *)((int)register0x00000020 + 0x30) < 6) {
          *(undefined8 *)((int)register0x00000020 + -0x460) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x458) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x450) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x448) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x440) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x438) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x430) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x428) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae18ce;
          uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                  *(undefined8 *)((int)register0x00000020 + -0x788));
          *(undefined **)((int)register0x00000020 + -0x460) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x458) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae18f2;
          uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x30));
          *(undefined **)((int)register0x00000020 + -0x450) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x448) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1926;
          uVar9 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + 0x28),
                                  *(undefined8 *)((int)register0x00000020 + 0x30),
                                  *(undefined8 *)((int)register0x00000020 + 0x38));
          *(undefined **)((int)register0x00000020 + -0x440) = &UNK_00c40180;
          *(undefined8 *)((int)register0x00000020 + -0x438) = uVar9;
          uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1958;
          uVar9 = func_0x0040ab80(uVar9,uVar12);
          *(undefined **)((int)register0x00000020 + -0x430) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x428) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1990;
          auVar29 = func_0x004cc9c0(&UNK_00d0ddec,0x30,
                                    (undefined1 *)((int)register0x00000020 + -0x460),4,4);
          uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae19af;
          func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
          return;
        }
        uVar13 = (uint)*(byte *)(*(int *)((int)register0x00000020 + 0x28) + 4);
        uVar16 = (uint)*(byte *)(*(int *)((int)register0x00000020 + 0x28) + 5);
        if (uVar13 == 100) {
          *(undefined8 *)((int)register0x00000020 + -0x6d8) = 0;
          *(uint *)((int)register0x00000020 + -0x6d8) = uVar16;
          uVar13 = 1;
          puVar19 = (undefined1 *)((int)register0x00000020 + -0x6d8);
          iVar10 = 0;
          puVar26 = (undefined4 *)0x0;
          goto LAB_00ae1a7f;
        }
        if (3 < uVar13) {
          *(uint *)((int)register0x00000020 + -0x6e0) = uVar13;
          *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1758;
          func_0x0046562b();
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1771;
          uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                  *(undefined8 *)((int)register0x00000020 + -0x788));
          *(undefined **)((int)register0x00000020 + -0x2c8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x2c0) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1795;
          uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x6e0));
          *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = uVar9;
          *(undefined **)((int)register0x00000020 + -0x2a8) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x2a0) = &UNK_0100fd08;
          *(undefined **)((int)register0x00000020 + -0x298) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x290) = &UNK_0100fbe8;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae17f7;
          uVar9 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + 0x28),
                                  *(undefined8 *)((int)register0x00000020 + 0x30),
                                  *(undefined8 *)((int)register0x00000020 + 0x38));
          *(undefined **)((int)register0x00000020 + -0x288) = &UNK_00c40180;
          *(undefined8 *)((int)register0x00000020 + -0x280) = uVar9;
          uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1829;
          uVar9 = func_0x0040ab80(uVar12,uVar9);
          *(undefined **)((int)register0x00000020 + -0x278) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x270) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1865;
          auVar29 = func_0x004cc9c0(&UNK_00d2f6b9,0x56,
                                    (undefined1 *)((int)register0x00000020 + -0x2c8),6,6);
          uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1885;
          func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x6c0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x6b8) = in_XMM15_Qb;
        *(uint *)((int)register0x00000020 + -0x6c0) = uVar13;
        *(uint *)((int)register0x00000020 + -0x6b8) = uVar16;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1707;
        auVar29 = func_0x0044b020(&UNK_00c45de0,0,0,0,1);
        puVar26 = auVar29._0_8_;
        uVar5 = *(undefined4 *)((int)register0x00000020 + -0x6bc);
        uVar6 = *(undefined4 *)((int)register0x00000020 + -0x6b8);
        uVar7 = *(undefined4 *)((int)register0x00000020 + -0x6b4);
        *puVar26 = *(undefined4 *)((int)register0x00000020 + -0x6c0);
        puVar26[1] = uVar5;
        puVar26[2] = uVar6;
        puVar26[3] = uVar7;
        iVar10 = auVar29._8_8_ + 1;
        uVar13 = 0;
        puVar19 = (undefined1 *)0x0;
        goto LAB_00ae1a7f;
      }
      iVar15 = *(int *)(iVar10 + 0x308);
      *(int *)((int)register0x00000020 + -0x6e8) = iVar15;
      uVar16 = 0;
      uVar18 = 0;
      puVar19 = (undefined1 *)0x0;
      uVar13 = 0;
LAB_00ae43c3:
      puVar21 = (undefined1 *)((int)register0x00000020 + -0x850);
      if (iVar15 <= (int)uVar16) {
        iVar10 = 0;
        puVar26 = (undefined4 *)0x0;
LAB_00ae1a7f:
        *(int *)((int)register0x00000020 + -0x710) = iVar10;
        *(undefined1 **)((int)register0x00000020 + -0x4c8) = puVar19;
        *(undefined4 **)((int)register0x00000020 + -0x4b8) = puVar26;
        *(uint *)((int)register0x00000020 + -0x728) = uVar13;
        *(uint *)((int)register0x00000020 + -0x750) = iVar10 + uVar13;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1abc;
        iVar11 = func_0x0044af40(&UNK_00ca9800,0,iVar10 + uVar13);
        uVar16 = *(uint *)((int)register0x00000020 + -0x4c0);
        iVar15 = *(int *)((int)register0x00000020 + -0x4c8);
        uVar13 = *(uint *)((int)register0x00000020 + -0x728);
        iVar22 = *(int *)((int)register0x00000020 + -0x750);
        iVar14 = 0;
        iVar20 = 0;
        iVar10 = 0;
        do {
          if ((int)uVar13 <= iVar14) {
            if (*(int *)((int)register0x00000020 + -0x710) == 0) goto LAB_00ae24f4;
            puVar26 = *(undefined4 **)((int)register0x00000020 + -0x4b8);
            uVar18 = uVar16;
            uVar23 = 0;
            iVar15 = iVar22;
            iVar22 = *(int *)((int)register0x00000020 + -0x710);
            goto LAB_00ae383d;
          }
          iVar25 = *(int *)(iVar15 + iVar14 * 8);
          iVar27 = *(int *)(uVar16 + 0x300);
          puVar28 = *(undefined **)(uVar16 + 0x308);
          for (in_R13 = (undefined *)0x0; (int)in_R13 < (int)puVar28; in_R13 = in_R13 + 1) {
            if (*(int *)((int)in_R13 * 0x58 + iVar27) == iVar25) goto LAB_00ae1b12;
LAB_00ae4390:
          }
          in_R13 = (undefined *)0xffffffffffffffff;
LAB_00ae1b12:
          if (-1 < (int)in_R13) {
            if (puVar28 <= in_R13) goto LAB_00ae43ae;
            *(int *)((int)register0x00000020 + -0x6e8) = iVar14;
            *(int *)((int)register0x00000020 + -0x778) = iVar25;
            *(undefined **)((int)register0x00000020 + -0x7b0) = in_R13;
            *(int *)((int)register0x00000020 + -0x6f0) = iVar22;
            *(int *)((int)register0x00000020 + -0x758) = iVar20;
            *(int *)((int)register0x00000020 + -0x4e0) = iVar11;
            *(int *)((int)register0x00000020 + -0x790) = iVar10;
            *(undefined8 *)((int)register0x00000020 + -0x378) =
                 *(undefined8 *)((int)in_R13 * 0x58 + iVar27);
            *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1b90;
            func_0x0046599a();
            uVar9 = *(undefined8 *)((int)register0x00000020 + -0x860);
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1bb9;
            auVar29 = func_0x009d1ac0(*(undefined8 *)((int)register0x00000020 + -0x370),
                                      *(undefined8 *)((int)register0x00000020 + -0x360),
                                      *(undefined8 *)((int)register0x00000020 + -0x338),
                                      *(undefined1 *)((int)register0x00000020 + -0x330));
            iVar10 = auVar29._8_8_;
            uVar12 = auVar29._0_8_;
            *(undefined8 *)((int)register0x00000020 + -0x718) = uVar12;
            *(int *)((int)register0x00000020 + -0x760) = iVar10;
            if (iVar10 < 1) {
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1bf0;
              auVar29 = func_0x00ae4500(*(undefined8 *)((int)register0x00000020 + -0x370),uVar12,
                                        iVar10,*(undefined1 *)((int)register0x00000020 + 0x40));
              *(int *)((int)register0x00000020 + -0x4f8) = auVar29._0_8_;
              *(int *)((int)register0x00000020 + -0x798) = auVar29._8_8_;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1c10;
              auVar29 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x370));
              *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
              *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
              *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1c37;
              func_0x00465622();
              unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1c50;
              uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                      *(undefined8 *)((int)register0x00000020 + -0x788));
              *(undefined **)((int)register0x00000020 + -0x268) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x260) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1c74;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x778));
              *(undefined **)((int)register0x00000020 + -600) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x250) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1c98;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x370));
              *(undefined **)((int)register0x00000020 + -0x248) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x240) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1cc5;
              uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                                      *(undefined8 *)((int)register0x00000020 + -0x6f8));
              *(undefined **)((int)register0x00000020 + -0x238) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x230) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1ce9;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x718));
              *(undefined **)((int)register0x00000020 + -0x228) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x220) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1d0d;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x760));
              *(undefined **)((int)register0x00000020 + -0x218) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x210) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1d39;
              uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f8),
                                      *(undefined8 *)((int)register0x00000020 + -0x798));
              *(undefined **)((int)register0x00000020 + -0x208) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x200) = uVar9;
              uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
              uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1d6b;
              uVar9 = func_0x0040ab80(uVar12,uVar9);
              *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1da5;
              auVar29 = func_0x004cc9c0(&UNK_00d23cf9,0x4a,
                                        (undefined1 *)((int)register0x00000020 + -0x268),8,8);
              uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1dbe;
              func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
              if (*(char *)((int)register0x00000020 + 0x41) == '\0') {
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1ddb;
                func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x370));
                *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1df2;
                uVar9 = func_0x0040ab80();
                *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1e1e;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f8),
                                        *(undefined8 *)((int)register0x00000020 + -0x798));
                *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1e56;
                auVar29 = func_0x004cc9c0(&UNK_00cde273,0x10,
                                          (undefined1 *)((int)register0x00000020 + -0x480),2,2);
                *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
                *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1e89;
                auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                          *(undefined8 *)((int)register0x00000020 + -0x788),
                                          &UNK_00cd9be0,0xd);
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1ebc;
                func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + 0x10),
                                *(undefined8 *)((int)register0x00000020 + -0x4c0),
                                *(undefined8 *)((int)register0x00000020 + -0x498),
                                *(undefined8 *)((int)register0x00000020 + -0x6f8),auVar29._0_8_,
                                auVar29._8_8_);
              }
              iVar14 = *(int *)((int)register0x00000020 + -0x6e8);
              uVar16 = *(uint *)((int)register0x00000020 + -0x4c0);
              iVar15 = *(int *)((int)register0x00000020 + -0x4c8);
              uVar13 = *(uint *)((int)register0x00000020 + -0x728);
              iVar22 = *(int *)((int)register0x00000020 + -0x6f0);
              iVar20 = *(int *)((int)register0x00000020 + -0x758);
              iVar11 = *(int *)((int)register0x00000020 + -0x4e0);
              iVar10 = *(int *)((int)register0x00000020 + -0x790);
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1f1f;
              cVar8 = func_0x0082a9a0(*(undefined8 *)((int)register0x00000020 + -0x370),uVar12,
                                      iVar10);
              uVar24 = 0;
              if (*(char *)((int)register0x00000020 + 0x40) != '\0') {
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1f49;
                cVar8 = func_0x0082aa60(*(undefined8 *)((int)register0x00000020 + -0x370),
                                        *(undefined8 *)((int)register0x00000020 + -0x718),
                                        *(undefined8 *)((int)register0x00000020 + -0x760));
                uVar24 = *(undefined1 *)((int)register0x00000020 + 0x40);
              }
              if (cVar8 == '\0') {
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae214c;
                auVar29 = func_0x00ae4500(*(undefined8 *)((int)register0x00000020 + -0x370),
                                          *(undefined8 *)((int)register0x00000020 + -0x718),
                                          *(undefined8 *)((int)register0x00000020 + -0x760),uVar24);
                *(int *)((int)register0x00000020 + -0x500) = auVar29._0_8_;
                *(int *)((int)register0x00000020 + -0x7a0) = auVar29._8_8_;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae216c;
                auVar29 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x370));
                *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
                *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2194;
                auVar29 = func_0x0082a8a0(*(undefined8 *)((int)register0x00000020 + -0x370),
                                          *(undefined8 *)((int)register0x00000020 + -0x760));
                *(int *)((int)register0x00000020 + -0x4a0) = auVar29._0_8_;
                *(int *)((int)register0x00000020 + -0x700) = auVar29._8_8_;
                *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae21cf;
                func_0x00465619();
                unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae21e8;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                        *(undefined8 *)((int)register0x00000020 + -0x788));
                *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae220c;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x778));
                *(undefined **)((int)register0x00000020 + -0x1d8) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x1d0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2230;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x370));
                *(undefined **)((int)register0x00000020 + -0x1c8) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae225c;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                                        *(undefined8 *)((int)register0x00000020 + -0x6f8));
                *(undefined **)((int)register0x00000020 + -0x1b8) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x1b0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2285;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x718));
                *(undefined **)((int)register0x00000020 + -0x1a8) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae22a9;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x760));
                *(undefined **)((int)register0x00000020 + -0x198) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -400) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae22d5;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4a0),
                                        *(undefined8 *)((int)register0x00000020 + -0x700));
                *(undefined **)((int)register0x00000020 + -0x188) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x180) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2305;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x500),
                                        *(undefined8 *)((int)register0x00000020 + -0x7a0));
                *(undefined **)((int)register0x00000020 + -0x178) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x170) = uVar9;
                uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
                uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2337;
                uVar9 = func_0x0040ab80(uVar12,uVar9);
                *(undefined **)((int)register0x00000020 + -0x168) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x160) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae236f;
                auVar29 = func_0x004cc9c0(&UNK_00d27c1f,0x4e,
                                          (undefined1 *)((int)register0x00000020 + -0x1e8),9,9);
                uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2388;
                func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
                if (*(char *)((int)register0x00000020 + 0x41) == '\0') {
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae23a5;
                  func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x370));
                  *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
                  *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae23bc;
                  uVar9 = func_0x0040ab80();
                  *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae23e8;
                  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x500),
                                          *(undefined8 *)((int)register0x00000020 + -0x7a0));
                  *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2425;
                  auVar29 = func_0x004cc9c0(&UNK_00cde273,0x10,
                                            (undefined1 *)((int)register0x00000020 + -0x480),2,2);
                  *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
                  *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2458;
                  auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                            *(undefined8 *)((int)register0x00000020 + -0x788),
                                            &UNK_00cd627a,10);
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae248b;
                  func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                                  *(undefined8 *)((int)register0x00000020 + 0x10),
                                  *(undefined8 *)((int)register0x00000020 + -0x4c0),
                                  *(undefined8 *)((int)register0x00000020 + -0x498),
                                  *(undefined8 *)((int)register0x00000020 + -0x6f8),auVar29._0_8_,
                                  auVar29._8_8_);
                }
                iVar14 = *(int *)((int)register0x00000020 + -0x6e8);
                uVar16 = *(uint *)((int)register0x00000020 + -0x4c0);
                iVar15 = *(int *)((int)register0x00000020 + -0x4c8);
                uVar13 = *(uint *)((int)register0x00000020 + -0x728);
                iVar22 = *(int *)((int)register0x00000020 + -0x6f0);
                iVar20 = *(int *)((int)register0x00000020 + -0x758);
                iVar11 = *(int *)((int)register0x00000020 + -0x4e0);
                iVar10 = *(int *)((int)register0x00000020 + -0x790);
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1f76;
                func_0x0082af00(*(undefined8 *)((int)register0x00000020 + -0x370),
                                *(undefined8 *)((int)register0x00000020 + -0x718),
                                *(undefined8 *)((int)register0x00000020 + -0x760));
                *(undefined8 *)((int)register0x00000020 + -0x5f8) = extraout_RAX;
                *(undefined8 *)((int)register0x00000020 + -0x5f0) = extraout_RBX;
                *(undefined8 *)((int)register0x00000020 + -0x5e8) = extraout_RCX;
                *(undefined8 *)((int)register0x00000020 + -0x5e0) = extraout_RDI;
                *(undefined8 *)((int)register0x00000020 + -0x5d8) = extraout_RSI;
                *(undefined1 *)((int)register0x00000020 + -0x5d0) = extraout_R8B;
                *(undefined8 *)((int)register0x00000020 + -0x658) =
                     *(undefined8 *)((int)register0x00000020 + -0x5f8);
                *(undefined8 *)((int)register0x00000020 + -0x650) =
                     *(undefined8 *)((int)register0x00000020 + -0x5f0);
                *(undefined8 *)((int)register0x00000020 + -0x648) =
                     *(undefined8 *)((int)register0x00000020 + -0x5e8);
                *(undefined8 *)((int)register0x00000020 + -0x640) =
                     *(undefined8 *)((int)register0x00000020 + -0x5e0);
                *(undefined4 *)((int)register0x00000020 + -0x638) =
                     *(undefined4 *)((int)register0x00000020 + -0x5d8);
                *(undefined4 *)((int)register0x00000020 + -0x634) =
                     *(undefined4 *)((int)register0x00000020 + -0x5d4);
                *(undefined4 *)((int)register0x00000020 + -0x630) =
                     *(undefined4 *)((int)register0x00000020 + -0x5d0);
                *(undefined4 *)((int)register0x00000020 + -0x62c) =
                     *(undefined4 *)((int)register0x00000020 + -0x5cc);
                *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae1ff4;
                func_0x0046598c();
                uVar9 = *(undefined8 *)((int)register0x00000020 + -0x860);
                *(undefined8 *)((int)register0x00000020 + -0x568) =
                     *(undefined8 *)((int)register0x00000020 + -0x7b0);
                *(undefined8 *)((int)register0x00000020 + -0x560) =
                     *(undefined8 *)((int)register0x00000020 + -0x778);
                *(undefined8 *)((int)register0x00000020 + -0x550) =
                     *(undefined8 *)((int)register0x00000020 + -0x370);
                *(undefined8 *)((int)register0x00000020 + -0x548) =
                     *(undefined8 *)((int)register0x00000020 + -0x718);
                *(undefined8 *)((int)register0x00000020 + -0x540) =
                     *(undefined8 *)((int)register0x00000020 + -0x760);
                *(undefined8 *)((int)register0x00000020 + -0x538) =
                     *(undefined8 *)((int)register0x00000020 + -0x658);
                *(undefined8 *)((int)register0x00000020 + -0x530) =
                     *(undefined8 *)((int)register0x00000020 + -0x650);
                *(undefined8 *)((int)register0x00000020 + -0x528) =
                     *(undefined8 *)((int)register0x00000020 + -0x648);
                *(undefined8 *)((int)register0x00000020 + -0x520) =
                     *(undefined8 *)((int)register0x00000020 + -0x640);
                *(undefined4 *)((int)register0x00000020 + -0x518) =
                     *(undefined4 *)((int)register0x00000020 + -0x638);
                *(undefined4 *)((int)register0x00000020 + -0x514) =
                     *(undefined4 *)((int)register0x00000020 + -0x634);
                *(undefined4 *)((int)register0x00000020 + -0x510) =
                     *(undefined4 *)((int)register0x00000020 + -0x630);
                *(undefined4 *)((int)register0x00000020 + -0x50c) =
                     *(undefined4 *)((int)register0x00000020 + -0x62c);
                iVar10 = *(int *)((int)register0x00000020 + -0x758);
                uVar13 = iVar10 + 1;
                uVar16 = *(uint *)((int)register0x00000020 + -0x6f0);
                if (uVar16 < uVar13) {
                  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae20af;
                  func_0x0044b020(&UNK_00ca9800,*(undefined8 *)((int)register0x00000020 + -0x4e0));
                  uVar13 = extraout_RBX_00 + 1;
                  iVar10 = *(int *)((int)register0x00000020 + -0x758);
                  iVar15 = extraout_RAX_00;
                  uVar16 = extraout_RCX_00;
                }
                else {
                  iVar15 = *(int *)((int)register0x00000020 + -0x4e0);
                }
                *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae20ef;
                func_0x0046598c(iVar15,uVar13,uVar16,iVar10 * 0x60 + iVar15,
                                (undefined1 *)((int)register0x00000020 + -0x568));
                unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
                iVar10 = *(int *)((int)register0x00000020 + -0x638) +
                         *(int *)((int)register0x00000020 + -0x790);
                uVar16 = *(uint *)((int)register0x00000020 + -0x4c0);
                iVar15 = *(int *)((int)register0x00000020 + -0x4c8);
                uVar13 = *(uint *)((int)register0x00000020 + -0x728);
                iVar14 = *(int *)((int)register0x00000020 + -0x6e8);
                iVar11 = extraout_RAX_01;
                iVar20 = extraout_RBX_01;
                iVar22 = extraout_RCX_01;
              }
            }
          }
          iVar14 = iVar14 + 1;
        } while( true );
      }
      uVar23 = *(uint *)(iVar10 + 0x308);
      if (uVar16 < uVar23) {
        uVar23 = uVar13 + 1;
        uVar9 = *(undefined8 *)(uVar16 * 0x58 + *(int *)(iVar10 + 0x300));
        if (uVar18 < uVar23) {
          *(uint *)((int)register0x00000020 + -0x740) = uVar16;
          *(undefined8 *)((int)register0x00000020 + -0x6f8) = uVar9;
          *(uint *)((int)register0x00000020 + -0x728) = uVar13;
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae442a;
          func_0x0044b020(&UNK_00c42360,puVar19,uVar13,uVar18,uVar23);
          uVar23 = extraout_RBX_16 + 1;
          uVar13 = *(uint *)((int)register0x00000020 + -0x728);
          iVar15 = *(int *)((int)register0x00000020 + -0x6e8);
          uVar9 = *(undefined8 *)((int)register0x00000020 + -0x6f8);
          iVar10 = *(int *)((int)register0x00000020 + -0x4c0);
          uVar16 = *(uint *)((int)register0x00000020 + -0x740);
          uVar18 = extraout_RCX_09;
          puVar19 = extraout_RAX_09;
        }
        goto LAB_00ae43b9;
      }
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4485;
      func_0x00465340(uVar16,uVar13,uVar23);
      param_1 = extraout_RAX_10;
      param_3 = extraout_RCX_10;
      param_2 = extraout_RBX_17;
      param_5 = extraout_RSI_05;
      param_6 = extraout_R8_06;
      param_7 = extraout_R9_02;
      param_4 = extraout_EDI;
      param_8 = extraout_R10B;
      param_9 = extraout_R11B;
    }
    *(undefined8 *)(puVar21 + 8) = param_1;
    *(undefined8 *)(puVar21 + 0x10) = param_2;
    *(undefined8 *)(puVar21 + 0x18) = param_3;
    *(undefined4 *)(puVar21 + 0x20) = param_4;
    *(undefined8 *)(puVar21 + 0x28) = param_5;
    *(undefined8 *)(puVar21 + 0x30) = param_6;
    *(undefined8 *)(puVar21 + 0x38) = param_7;
    puVar21[0x40] = param_8;
    puVar21[0x41] = param_9;
    *(undefined8 *)(puVar21 + -8) = 0xae44b7;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar21 + 8);
    param_2 = *(undefined8 *)(puVar21 + 0x10);
    param_3 = *(undefined8 *)(puVar21 + 0x18);
    param_4 = *(undefined4 *)(puVar21 + 0x20);
    param_5 = *(undefined8 *)(puVar21 + 0x28);
    param_6 = *(undefined8 *)(puVar21 + 0x30);
    param_7 = *(undefined8 *)(puVar21 + 0x38);
    param_8 = puVar21[0x40];
    param_9 = puVar21[0x41];
    register0x00000020 = (BADSPACEBASE *)puVar21;
  } while( true );
LAB_00ae383d:
  *(int *)((int)register0x00000020 + -0x790) = iVar10;
  uVar5 = puVar26[1];
  uVar6 = puVar26[2];
  uVar7 = puVar26[3];
  *(undefined4 *)((int)register0x00000020 + -0x6d0) = *puVar26;
  *(undefined4 *)((int)register0x00000020 + -0x6cc) = uVar5;
  *(undefined4 *)((int)register0x00000020 + -0x6c8) = uVar6;
  *(undefined4 *)((int)register0x00000020 + -0x6c4) = uVar7;
  puVar28 = *(undefined **)((int)register0x00000020 + -0x6c8);
  in_R13 = *(undefined **)(uVar18 + 0x2e0);
  uVar18 = *(uint *)(uVar18 + 0x2e8);
  *(int *)((int)register0x00000020 + -0x708) = iVar11;
  *(undefined8 *)((int)register0x00000020 + -0x7b8) = 0;
  while (uVar16 = *(uint *)((int)register0x00000020 + -0x7b8), (int)uVar16 < (int)uVar18) {
    if ((*(int *)(in_R13 + uVar16 * 0x58) == *(int *)((int)register0x00000020 + -0x6d0)) &&
       (*(undefined **)(in_R13 + uVar16 * 0x58 + 8) == puVar28)) {
      iVar10 = *(int *)((int)register0x00000020 + -0x790);
      iVar22 = *(int *)((int)register0x00000020 + -0x710);
      goto LAB_00ae38a6;
    }
    iVar10 = *(int *)((int)register0x00000020 + -0x790);
    iVar22 = *(int *)((int)register0x00000020 + -0x710);
    *(uint *)((int)register0x00000020 + -0x7b8) = uVar16 + 1;
  }
  uVar16 = 0xffffffffffffffff;
LAB_00ae38a6:
  *(uint *)((int)register0x00000020 + -0x6e8) = uVar23;
  *(undefined4 **)((int)register0x00000020 + -0x4b0) = puVar26;
  *(int *)((int)register0x00000020 + -0x770) = *(int *)((int)register0x00000020 + -0x6d0);
  *(undefined **)((int)register0x00000020 + -0x780) = puVar28;
  *(int *)((int)register0x00000020 + -0x750) = iVar15;
  *(int *)((int)register0x00000020 + -0x758) = iVar20;
  *(undefined8 *)((int)register0x00000020 + -0x4e0) =
       *(undefined8 *)((int)register0x00000020 + -0x708);
  if ((int)uVar16 < 0) {
    *(undefined8 *)((int)register0x00000020 + -0x460) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x458) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x450) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x448) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x440) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x438) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x430) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x428) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae41b6;
    uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                            *(undefined8 *)((int)register0x00000020 + -0x788),puVar26,uVar13,uVar23,
                            iVar15,iVar10,iVar22);
    *(undefined **)((int)register0x00000020 + -0x460) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x458) = uVar9;
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae41da;
    uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x770));
    *(undefined **)((int)register0x00000020 + -0x450) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x448) = uVar9;
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae41fe;
    uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x780));
    *(undefined **)((int)register0x00000020 + -0x440) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x438) = uVar9;
    uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
    uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4230;
    uVar9 = func_0x0040ab80(uVar9,uVar12);
    *(undefined **)((int)register0x00000020 + -0x430) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x428) = uVar9;
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4268;
    auVar29 = func_0x004cc9c0(&UNK_00d06897,0x29,(undefined1 *)((int)register0x00000020 + -0x460),4,
                              4);
    uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4287;
    func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae42aa;
    auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                              *(undefined8 *)((int)register0x00000020 + -0x788),&UNK_00cd3703,7);
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae42d9;
    func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                    *(undefined8 *)((int)register0x00000020 + 0x10),
                    *(undefined8 *)((int)register0x00000020 + -0x4c0),&UNK_00cefccc,0x18,
                    auVar29._0_8_,auVar29._8_8_);
    iVar20 = *(int *)((int)register0x00000020 + -0x758);
    iVar11 = *(int *)((int)register0x00000020 + -0x4e0);
    iVar15 = *(int *)((int)register0x00000020 + -0x750);
    iVar10 = *(int *)((int)register0x00000020 + -0x790);
  }
  else {
    if (uVar18 <= uVar16) {
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4390;
      func_0x00465340(uVar16,iVar20,uVar18);
      iVar11 = extraout_RAX_07;
      iVar14 = extraout_RCX_07;
      iVar20 = extraout_RBX_14;
      iVar15 = extraout_RSI_03;
      uVar13 = extraout_RDI_01;
      iVar22 = extraout_R8_04;
      iVar10 = extraout_R9_00;
      iVar25 = extraout_R10_01;
      iVar27 = extraout_R11_02;
      goto LAB_00ae4390;
    }
    *(uint *)((int)register0x00000020 + -0x7b8) = uVar16;
    *(undefined8 *)((int)register0x00000020 + -0x3d0) = *(undefined8 *)(in_R13 + uVar16 * 0x58);
    *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae392f;
    func_0x0046599a();
    uVar9 = *(undefined8 *)((int)register0x00000020 + -0x860);
    *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3958;
    auVar29 = func_0x009d1ac0(*(undefined8 *)((int)register0x00000020 + -0x3c0),
                              *(undefined8 *)((int)register0x00000020 + -0x390),
                              *(undefined8 *)((int)register0x00000020 + -0x388),
                              *(undefined1 *)((int)register0x00000020 + -0x380));
    iVar10 = auVar29._8_8_;
    if (iVar10 < 1) {
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3976;
      auVar29 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3c0));
      *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x6f0) = auVar29._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae39af;
      func_0x0046562b();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae39c8;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                              *(undefined8 *)((int)register0x00000020 + -0x788));
      *(undefined **)((int)register0x00000020 + -0x2c8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae39ec;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x770));
      *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3a10;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x780));
      *(undefined **)((int)register0x00000020 + -0x2a8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2a0) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3a34;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3c0));
      *(undefined **)((int)register0x00000020 + -0x298) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x290) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3a65;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                              *(undefined8 *)((int)register0x00000020 + -0x6f0));
      *(undefined **)((int)register0x00000020 + -0x288) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x280) = uVar9;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3a97;
      uVar9 = func_0x0040ab80(uVar12,uVar9);
      *(undefined **)((int)register0x00000020 + -0x278) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x270) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3acf;
      auVar29 = func_0x004cc9c0(&UNK_00d28bab,0x4f,(undefined1 *)((int)register0x00000020 + -0x2c8),
                                6,6);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3aee;
      func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3afb;
      func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3c0));
      *(undefined8 *)((int)register0x00000020 + -0x490) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x488) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3b09;
      uVar9 = func_0x0040ab80();
      *(undefined **)((int)register0x00000020 + -0x490) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x488) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3b45;
      auVar29 = func_0x004cc9c0(&UNK_00ce5af5,0x14,(undefined1 *)((int)register0x00000020 + -0x490),
                                1,1);
      *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x6f0) = auVar29._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3b78;
      auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788),&UNK_00cd6284,10);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3bab;
      func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + -0x4c0),
                      *(undefined8 *)((int)register0x00000020 + -0x498),
                      *(undefined8 *)((int)register0x00000020 + -0x6f0),auVar29._0_8_,auVar29._8_8_)
      ;
      iVar20 = *(int *)((int)register0x00000020 + -0x758);
      iVar11 = *(int *)((int)register0x00000020 + -0x4e0);
      iVar15 = *(int *)((int)register0x00000020 + -0x750);
      iVar10 = *(int *)((int)register0x00000020 + -0x790);
    }
    else {
      *(int *)((int)register0x00000020 + -0x720) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x768) = iVar10;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3bf6;
      cVar8 = func_0x0082a9a0(*(undefined8 *)((int)register0x00000020 + -0x3c0),auVar29._0_8_,iVar10
                             );
      uVar24 = 0;
      if (*(char *)((int)register0x00000020 + 0x40) != '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3c25;
        cVar8 = func_0x0082aa60(*(undefined8 *)((int)register0x00000020 + -0x3c0),
                                *(undefined8 *)((int)register0x00000020 + -0x720),
                                *(undefined8 *)((int)register0x00000020 + -0x768));
        uVar24 = *(undefined1 *)((int)register0x00000020 + 0x40);
      }
      if (cVar8 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3e0e;
        auVar29 = func_0x00ae4500(*(undefined8 *)((int)register0x00000020 + -0x3c0),
                                  *(undefined8 *)((int)register0x00000020 + -0x720),
                                  *(undefined8 *)((int)register0x00000020 + -0x768),uVar24);
        *(int *)((int)register0x00000020 + -0x508) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x7a8) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3e2e;
        auVar29 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3c0));
        *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f0) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3e56;
        auVar29 = func_0x0082a8a0(*(undefined8 *)((int)register0x00000020 + -0x3c0),
                                  *(undefined8 *)((int)register0x00000020 + -0x768));
        *(int *)((int)register0x00000020 + -0x4a0) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3e8f;
        func_0x00465614();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3ea8;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788));
        *(undefined **)((int)register0x00000020 + -0x158) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x150) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3ecc;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x770));
        *(undefined **)((int)register0x00000020 + -0x148) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x140) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3ef0;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x780));
        *(undefined **)((int)register0x00000020 + -0x138) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x130) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3f14;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3c0));
        *(undefined **)((int)register0x00000020 + -0x128) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x120) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3f45;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                                *(undefined8 *)((int)register0x00000020 + -0x6f0));
        *(undefined **)((int)register0x00000020 + -0x118) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x110) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3f69;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x720));
        *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x100) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3f8d;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x768));
        *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3fb9;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4a0),
                                *(undefined8 *)((int)register0x00000020 + -0x6f8));
        *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3fe5;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x508),
                                *(undefined8 *)((int)register0x00000020 + -0x7a8));
        *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar9;
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4017;
        uVar9 = func_0x0040ab80(uVar12,uVar9);
        *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae404f;
        auVar29 = func_0x004cc9c0(&UNK_00d307de,0x57,
                                  (undefined1 *)((int)register0x00000020 + -0x158),10,10);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4068;
        func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4075;
        func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3c0));
        *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae408c;
        uVar9 = func_0x0040ab80();
        *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae40b8;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x508),
                                *(undefined8 *)((int)register0x00000020 + -0x7a8));
        *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae40f0;
        auVar29 = func_0x004cc9c0(&UNK_00cde273,0x10,
                                  (undefined1 *)((int)register0x00000020 + -0x480),2,2);
        *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f0) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4125;
        auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                  *(undefined8 *)((int)register0x00000020 + -0x788),&UNK_00cd627a,10
                                 );
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae4158;
        func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x4c0),
                        *(undefined8 *)((int)register0x00000020 + -0x498),
                        *(undefined8 *)((int)register0x00000020 + -0x6f0),auVar29._0_8_,
                        auVar29._8_8_);
        iVar20 = *(int *)((int)register0x00000020 + -0x758);
        iVar11 = *(int *)((int)register0x00000020 + -0x4e0);
        iVar15 = *(int *)((int)register0x00000020 + -0x750);
        iVar10 = *(int *)((int)register0x00000020 + -0x790);
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3c52;
        func_0x0082af00(*(undefined8 *)((int)register0x00000020 + -0x3c0),
                        *(undefined8 *)((int)register0x00000020 + -0x720),
                        *(undefined8 *)((int)register0x00000020 + -0x768));
        *(undefined8 *)((int)register0x00000020 + -0x628) = extraout_RAX_04;
        *(undefined8 *)((int)register0x00000020 + -0x620) = extraout_RBX_11;
        *(undefined8 *)((int)register0x00000020 + -0x618) = extraout_RCX_04;
        *(undefined8 *)((int)register0x00000020 + -0x610) = extraout_RDI_00;
        *(undefined8 *)((int)register0x00000020 + -0x608) = extraout_RSI_02;
        *(undefined1 *)((int)register0x00000020 + -0x600) = extraout_R8B_00;
        *(undefined8 *)((int)register0x00000020 + -0x688) =
             *(undefined8 *)((int)register0x00000020 + -0x628);
        *(undefined8 *)((int)register0x00000020 + -0x680) =
             *(undefined8 *)((int)register0x00000020 + -0x620);
        *(undefined8 *)((int)register0x00000020 + -0x678) =
             *(undefined8 *)((int)register0x00000020 + -0x618);
        *(undefined8 *)((int)register0x00000020 + -0x670) =
             *(undefined8 *)((int)register0x00000020 + -0x610);
        *(undefined4 *)((int)register0x00000020 + -0x668) =
             *(undefined4 *)((int)register0x00000020 + -0x608);
        *(undefined4 *)((int)register0x00000020 + -0x664) =
             *(undefined4 *)((int)register0x00000020 + -0x604);
        *(undefined4 *)((int)register0x00000020 + -0x660) =
             *(undefined4 *)((int)register0x00000020 + -0x600);
        *(undefined4 *)((int)register0x00000020 + -0x65c) =
             *(undefined4 *)((int)register0x00000020 + -0x5fc);
        *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3ccf;
        func_0x0046562b();
        uVar9 = *(undefined8 *)((int)register0x00000020 + -0x860);
        *(undefined8 *)((int)register0x00000020 + -0x5c8) =
             *(undefined8 *)((int)register0x00000020 + -0x7b8);
        *(undefined8 *)((int)register0x00000020 + -0x5c0) =
             *(undefined8 *)((int)register0x00000020 + -0x780);
        *(undefined8 *)((int)register0x00000020 + -0x5b8) =
             *(undefined8 *)((int)register0x00000020 + -0x770);
        *(undefined8 *)((int)register0x00000020 + -0x5b0) =
             *(undefined8 *)((int)register0x00000020 + -0x3c0);
        *(undefined8 *)((int)register0x00000020 + -0x5a8) =
             *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x5a0) =
             *(undefined8 *)((int)register0x00000020 + -0x768);
        *(undefined8 *)((int)register0x00000020 + -0x598) =
             *(undefined8 *)((int)register0x00000020 + -0x688);
        *(undefined8 *)((int)register0x00000020 + -0x590) =
             *(undefined8 *)((int)register0x00000020 + -0x680);
        *(undefined8 *)((int)register0x00000020 + -0x588) =
             *(undefined8 *)((int)register0x00000020 + -0x678);
        *(undefined8 *)((int)register0x00000020 + -0x580) =
             *(undefined8 *)((int)register0x00000020 + -0x670);
        *(undefined4 *)((int)register0x00000020 + -0x578) =
             *(undefined4 *)((int)register0x00000020 + -0x668);
        *(undefined4 *)((int)register0x00000020 + -0x574) =
             *(undefined4 *)((int)register0x00000020 + -0x664);
        *(undefined4 *)((int)register0x00000020 + -0x570) =
             *(undefined4 *)((int)register0x00000020 + -0x660);
        *(undefined4 *)((int)register0x00000020 + -0x56c) =
             *(undefined4 *)((int)register0x00000020 + -0x65c);
        iVar10 = *(int *)((int)register0x00000020 + -0x758);
        uVar13 = iVar10 + 1;
        uVar16 = *(uint *)((int)register0x00000020 + -0x750);
        if (uVar16 < uVar13) {
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3d9a;
          func_0x0044b020(&UNK_00ca9800,*(undefined8 *)((int)register0x00000020 + -0x4e0));
          uVar13 = extraout_RBX_12 + 1;
          iVar10 = *(int *)((int)register0x00000020 + -0x758);
          iVar15 = extraout_RAX_05;
          uVar16 = extraout_RCX_05;
        }
        else {
          iVar15 = *(int *)((int)register0x00000020 + -0x4e0);
        }
        *(undefined8 *)((int)register0x00000020 + -0x860) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3dd4;
        func_0x0046598c(iVar15,uVar13,uVar16,iVar10 * 0x60 + iVar15,
                        (undefined1 *)((int)register0x00000020 + -0x5c8));
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
        iVar10 = *(int *)((int)register0x00000020 + -0x668) +
                 *(int *)((int)register0x00000020 + -0x790);
        iVar11 = extraout_RAX_06;
        iVar15 = extraout_RCX_06;
        iVar20 = extraout_RBX_13;
      }
    }
  }
  uVar16 = *(int *)((int)register0x00000020 + -0x6e8) + 1;
  iVar22 = *(int *)((int)register0x00000020 + -0x710);
  if (iVar22 <= (int)uVar16) {
    uVar16 = *(uint *)((int)register0x00000020 + -0x4c0);
    uVar13 = *(uint *)((int)register0x00000020 + -0x728);
LAB_00ae24f4:
    if (iVar20 == 0) {
      *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae27cf;
      func_0x00465630();
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae27e8;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                              *(undefined8 *)((int)register0x00000020 + -0x788));
      *(undefined **)((int)register0x00000020 + -0x420) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x418) = uVar9;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x50);
      uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2814;
      uVar9 = func_0x0040ab80(uVar9,uVar12);
      *(undefined **)((int)register0x00000020 + -0x410) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x408) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2837;
      uVar9 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x7cc));
      *(undefined **)((int)register0x00000020 + -0x400) = &UNK_00c423e0;
      *(undefined8 *)((int)register0x00000020 + -0x3f8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae285b;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x728));
      *(undefined **)((int)register0x00000020 + -0x3f0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -1000) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae287f;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x710));
      *(undefined **)((int)register0x00000020 + -0x3e0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x3d8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae28b7;
      auVar29 = func_0x004cc9c0(&UNK_00d2daa8,0x54,(undefined1 *)((int)register0x00000020 + -0x420),
                                5,5);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae28d6;
      func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae28f9;
      auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788),&UNK_00cd10e2,4);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2928;
      func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + -0x4c0),&UNK_00cf9469,0x1e,
                      auVar29._0_8_,auVar29._8_8_);
      return;
    }
    *(int *)((int)register0x00000020 + -0x758) = iVar20;
    *(int *)((int)register0x00000020 + -0x790) = iVar10;
    if (*(int *)(uVar16 + 0x148) <= iVar10) {
      *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae254f;
      func_0x00465630();
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2568;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                              *(undefined8 *)((int)register0x00000020 + -0x788));
      *(undefined **)((int)register0x00000020 + -0x420) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x418) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae258c;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x790));
      *(undefined **)((int)register0x00000020 + -0x410) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x408) = uVar9;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x148);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae25b7;
      uVar9 = func_0x0040ab00(uVar9);
      *(undefined **)((int)register0x00000020 + -0x400) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x3f8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae25db;
      uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x758));
      *(undefined **)((int)register0x00000020 + -0x3f0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -1000) = uVar9;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae260d;
      uVar9 = func_0x0040ab80(uVar12,uVar9);
      *(undefined **)((int)register0x00000020 + -0x3e0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x3d8) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2645;
      auVar29 = func_0x004cc9c0(&UNK_00d28bfa,0x4f,(undefined1 *)((int)register0x00000020 + -0x420),
                                5,5);
      uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2665;
      func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2672;
      auVar29 = func_0x00afe520(*(undefined8 *)((int)register0x00000020 + -0x790));
      *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x6e0) = auVar29._8_8_;
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x148);
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2699;
      auVar29 = func_0x00afe520(uVar9);
      *(int *)((int)register0x00000020 + -0x4a0) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x6e8) = auVar29._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae26d0;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                              *(undefined8 *)((int)register0x00000020 + -0x6e0));
      *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae26fc;
      uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4a0),
                              *(undefined8 *)((int)register0x00000020 + -0x6e8));
      *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2734;
      auVar29 = func_0x004cc9c0(&UNK_00d0bdbd,0x2d,(undefined1 *)((int)register0x00000020 + -0x480),
                                2,2);
      *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
      *(int *)((int)register0x00000020 + -0x6e0) = auVar29._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2767;
      auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788),&UNK_00cd9c14,0xd)
      ;
      *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae279a;
      func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + -0x4c0),
                      *(undefined8 *)((int)register0x00000020 + -0x498),
                      *(undefined8 *)((int)register0x00000020 + -0x6e0),auVar29._0_8_,auVar29._8_8_)
      ;
      return;
    }
    *(int *)(uVar16 + 0x148) = *(int *)(uVar16 + 0x148) - iVar10;
    uVar24 = 0;
    for (iVar15 = 0; iVar15 < iVar20; iVar15 = iVar15 + 1) {
      iVar14 = iVar15 * 0x60;
      if (*(int *)(iVar11 + 0x10 + iVar14) < 0) {
        uVar13 = *(uint *)(uVar16 + 0x308);
        uVar18 = *(uint *)(iVar14 + iVar11);
        puVar28 = *(undefined **)(iVar14 + 0x38 + iVar11);
        if (uVar13 <= uVar18) goto LAB_00ae37e9;
        *(undefined **)(*(int *)(uVar16 + 0x300) + 0x18 + uVar18 * 0x58) = puVar28;
        iVar22 = *(int *)(iVar11 + 0x40 + iVar14);
        if (iVar22 < 1) {
          iVar22 = -1;
        }
        puVar17 = *(undefined **)(uVar16 + 0x308);
        puVar28 = *(undefined **)(uVar16 + 0x300);
        in_R13 = *(undefined **)(iVar11 + iVar14);
        if (puVar17 <= in_R13) goto LAB_00ae37de;
        *(int *)(puVar28 + (int)in_R13 * 0x58 + 0x40) = iVar22;
        puVar17 = *(undefined **)(uVar16 + 0x308);
        puVar28 = *(undefined **)(iVar11 + iVar14);
        bVar1 = *(byte *)(iVar11 + 0x58 + iVar14);
        if (puVar17 <= puVar28) goto LAB_00ae37d3;
        *(byte *)(*(int *)(uVar16 + 0x300) + 0x48 + (int)puVar28 * 0x58) = bVar1;
      }
      else {
        uVar13 = *(uint *)(uVar16 + 0x2e8);
        uVar18 = *(uint *)(iVar14 + iVar11);
        if (uVar13 <= uVar18) goto LAB_00ae380a;
        *(undefined8 *)(*(int *)(uVar16 + 0x2e0) + 0x40 + uVar18 * 0x58) =
             *(undefined8 *)(iVar14 + 0x38 + iVar11);
        iVar22 = *(int *)(iVar11 + 0x40 + iVar14);
        if (iVar22 < 1) {
          iVar22 = -1;
        }
        puVar17 = *(undefined **)(uVar16 + 0x2e8);
        puVar28 = *(undefined **)(iVar11 + iVar14);
        if (puVar17 <= puVar28) goto LAB_00ae37ff;
        *(int *)(*(int *)(uVar16 + 0x2e0) + 0x48 + (int)puVar28 * 0x58) = iVar22;
        uVar13 = *(uint *)(uVar16 + 0x2e8);
        uVar18 = *(uint *)(iVar11 + iVar14);
        bVar1 = *(byte *)(iVar11 + 0x58 + iVar14);
        if (uVar13 <= uVar18) goto LAB_00ae37f4;
        *(byte *)(*(int *)(uVar16 + 0x2e0) + 0x50 + uVar18 * 0x58) = bVar1;
        uVar24 = 1;
      }
      uVar13 = (uint)bVar1;
      iVar22 = -1;
    }
    *(int *)((int)register0x00000020 + -0x4e0) = iVar11;
    *(undefined1 *)((int)register0x00000020 + -0x7cd) = uVar24;
    iVar15 = 0;
    do {
      if (iVar20 <= iVar15) {
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3208;
        func_0x00afe280(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),uVar16,uVar13,uVar24,iVar22,
                        iVar10);
        iVar10 = *(int *)(*(int *)((int)register0x00000020 + 0x10) + 0xd0);
        if ((0 < iVar10) &&
           (iVar15 = *(int *)(*(int *)((int)register0x00000020 + 8) + 8), iVar15 != 0)) {
          iVar14 = *(int *)((int)register0x00000020 + -0x4c0);
          uVar9 = *(undefined8 *)(iVar14 + 0x300);
          uVar12 = *(undefined8 *)(iVar14 + 0x308);
          uVar2 = *(undefined8 *)(iVar14 + 0x310);
          *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3265;
          auVar29 = func_0x007881c0(iVar15,iVar10,uVar9,uVar12,uVar2);
          if (auVar29._0_8_ != 0) {
            *(int *)((int)register0x00000020 + -0x4d0) = auVar29._8_8_;
            *(int *)((int)register0x00000020 + -0x730) = auVar29._0_8_;
            *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae32a5;
            uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                    *(undefined8 *)((int)register0x00000020 + -0x788));
            *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
            uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x50);
            uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x58);
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae32d1;
            uVar9 = func_0x0040ab80(uVar9,uVar12);
            *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3309;
            auVar29 = func_0x004cc9c0(&UNK_00d2e81d,0x55,
                                      (undefined1 *)((int)register0x00000020 + -0x480),2,2);
            uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3338;
            func_0x00530f60(uVar9,auVar29._0_8_,auVar29._8_8_,
                            *(undefined8 *)((int)register0x00000020 + -0x730),
                            *(undefined8 *)((int)register0x00000020 + -0x4d0));
          }
          if (*(char *)((int)register0x00000020 + -0x7cd) != '\0') {
            uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 8) + 8);
            uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xd0);
            iVar10 = *(int *)((int)register0x00000020 + -0x4c0);
            uVar2 = *(undefined8 *)(iVar10 + 0x2e0);
            uVar3 = *(undefined8 *)(iVar10 + 0x2e8);
            uVar4 = *(undefined8 *)(iVar10 + 0x2f0);
            *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3385;
            auVar29 = func_0x007880c0(uVar9,uVar12,uVar2,uVar3,uVar4);
            if (auVar29._0_8_ != 0) {
              *(int *)((int)register0x00000020 + -0x4d8) = auVar29._8_8_;
              *(int *)((int)register0x00000020 + -0x738) = auVar29._0_8_;
              *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae33c5;
              uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                      *(undefined8 *)((int)register0x00000020 + -0x788));
              *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
              uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x50);
              uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x58);
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae33f1;
              uVar9 = func_0x0040ab80(uVar9,uVar12);
              *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3429;
              auVar29 = func_0x004cc9c0(&UNK_00d24d2a,0x4b,
                                        (undefined1 *)((int)register0x00000020 + -0x480),2,2);
              uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3458;
              func_0x00530f60(uVar9,auVar29._0_8_,auVar29._8_8_,
                              *(undefined8 *)((int)register0x00000020 + -0x738),
                              *(undefined8 *)((int)register0x00000020 + -0x4d8));
            }
          }
        }
        iVar10 = 0;
        for (iVar15 = 0; iVar15 < *(int *)((int)register0x00000020 + -0x758); iVar15 = iVar15 + 1) {
          if (-1 < *(int *)(*(int *)((int)register0x00000020 + -0x4e0) + 0x10 + iVar15 * 0x60)) {
            iVar10 = iVar10 + 1;
          }
        }
        iVar15 = 0;
        for (iVar14 = 0; iVar14 < *(int *)((int)register0x00000020 + -0x758); iVar14 = iVar14 + 1) {
          if (-1 < *(int *)(*(int *)((int)register0x00000020 + -0x4e0) + 0x10 + iVar14 * 0x60)) {
            iVar15 = iVar15 + 1;
          }
        }
        *(int *)((int)register0x00000020 + -0x7c8) = iVar15;
        *(int *)((int)register0x00000020 + -0x7c0) = iVar10;
        *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae34f9;
        func_0x00465619();
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3512;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788));
        *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x50);
        uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae353e;
        uVar9 = func_0x0040ab80(uVar9,uVar12);
        *(undefined **)((int)register0x00000020 + -0x1d8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x1d0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3565;
        uVar9 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x7cc));
        *(undefined **)((int)register0x00000020 + -0x1c8) = &UNK_00c423e0;
        *(undefined8 *)((int)register0x00000020 + -0x1c0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3589;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x758));
        *(undefined **)((int)register0x00000020 + -0x1b8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1b0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae35b8;
        uVar9 = func_0x0040ab00(*(int *)((int)register0x00000020 + -0x758) -
                                *(int *)((int)register0x00000020 + -0x7c0));
        *(undefined **)((int)register0x00000020 + -0x1a8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae35dc;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x7c8));
        *(undefined **)((int)register0x00000020 + -0x198) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -400) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3605;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x790));
        *(undefined **)((int)register0x00000020 + -0x188) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x180) = uVar9;
        uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x148);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3630;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x178) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x170) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3654;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x6e0));
        *(undefined **)((int)register0x00000020 + -0x168) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x160) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae368c;
        auVar29 = func_0x004cc9c0(&UNK_00d391b4,0x62,
                                  (undefined1 *)((int)register0x00000020 + -0x1e8),9,9);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae36ab;
        func_0x00530e00(uVar9,auVar29._0_8_,auVar29._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae36b8;
        auVar29 = func_0x00afe520(*(undefined8 *)((int)register0x00000020 + -0x790));
        *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6e0) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae36ec;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4e8),0xc);
        *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x478) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3718;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                                *(undefined8 *)((int)register0x00000020 + -0x6e0));
        *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x468) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3750;
        auVar29 = func_0x004cc9c0(&UNK_00cec1cc,0x17,
                                  (undefined1 *)((int)register0x00000020 + -0x480),2,2);
        *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6e0) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3785;
        auVar29 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                  *(undefined8 *)((int)register0x00000020 + -0x788),&UNK_00cd370a,7)
        ;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae37b8;
        func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x4c0),
                        *(undefined8 *)((int)register0x00000020 + -0x498),
                        *(undefined8 *)((int)register0x00000020 + -0x6e0),auVar29._0_8_,
                        auVar29._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x748) = iVar15;
      iVar15 = iVar15 * 0x60;
      *(int *)((int)register0x00000020 + -0x6e8) = iVar15;
      if (*(int *)(iVar11 + 0x10 + iVar15) < 0) {
        *(undefined8 *)((int)register0x00000020 + -0x6b0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x6a8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x6a8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x6a0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x698) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x690) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x6b0) = *(undefined8 *)(iVar11 + 8 + iVar15);
        *(undefined8 *)((int)register0x00000020 + -0x690) = *(undefined8 *)(iVar11 + 0x18 + iVar15);
        *(undefined8 *)((int)register0x00000020 + -0x6a8) = *(undefined8 *)(iVar11 + 0x38 + iVar15);
        *(undefined8 *)((int)register0x00000020 + -0x6a0) = *(undefined8 *)(iVar11 + 0x40 + iVar15);
        *(undefined8 *)((int)register0x00000020 + -0x698) = *(undefined8 *)(iVar11 + 0x48 + iVar15);
        uVar9 = *(undefined8 *)(iVar11 + 0x18 + iVar15);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2ec8;
        auVar29 = func_0x007e6680(uVar9);
        *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f0) = auVar29._8_8_;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x18 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        uVar12 = *(undefined8 *)
                  (*(int *)((int)register0x00000020 + -0x4e0) + 0x28 +
                  *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2efd;
        auVar29 = func_0x0082a8a0(uVar9,uVar12);
        *(int *)((int)register0x00000020 + -0x4a0) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x18 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        uVar12 = *(undefined8 *)
                  (*(int *)((int)register0x00000020 + -0x4e0) + 0x40 +
                  *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2f32;
        auVar29 = func_0x0082a8a0(uVar9,uVar12);
        *(int *)((int)register0x00000020 + -0x4a8) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x700) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2f6f;
        func_0x0046560f();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2f88;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788));
        *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 8 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2fb9;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x18 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2fea;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3016;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                                *(undefined8 *)((int)register0x00000020 + -0x6f0));
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x20 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3047;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x28 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3078;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x38 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae30a9;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x40 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae30da;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3106;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4a0),
                                *(undefined8 *)((int)register0x00000020 + -0x6f8));
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x30) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3132;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4a8),
                                *(undefined8 *)((int)register0x00000020 + -0x700));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x50 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3165;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae319d;
        auVar29 = func_0x004cc9c0(&UNK_00d1da65,0x42,(undefined1 *)((int)register0x00000020 + -0xb8)
                                  ,0xb,0xb);
        *(undefined1 (*) [16])((int)register0x00000020 + -0x850) = auVar29;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae31eb;
        func_0x009d3560(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x4c0),
                        *(undefined8 *)((int)register0x00000020 + -0x6b0),
                        *(undefined8 *)((int)register0x00000020 + -0x6a8),
                        *(undefined8 *)((int)register0x00000020 + -0x6a0),
                        *(undefined8 *)((int)register0x00000020 + -0x698),
                        *(undefined8 *)((int)register0x00000020 + -0x690));
        iVar22 = extraout_R8_00;
      }
      else {
        uVar9 = *(undefined8 *)(iVar11 + 0x18 + iVar15);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2b0b;
        auVar29 = func_0x007e6680(uVar9);
        *(int *)((int)register0x00000020 + -0x498) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f0) = auVar29._8_8_;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x18 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        uVar12 = *(undefined8 *)
                  (*(int *)((int)register0x00000020 + -0x4e0) + 0x40 +
                  *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2b45;
        auVar29 = func_0x0082a8a0(uVar9,uVar12);
        *(int *)((int)register0x00000020 + -0x4a0) = auVar29._0_8_;
        *(int *)((int)register0x00000020 + -0x6f8) = auVar29._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2b70;
        func_0x0046560f();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2b89;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4f0),
                                *(undefined8 *)((int)register0x00000020 + -0x788));
        *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x10 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2bba;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 8 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2beb;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x18 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2c1c;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2c48;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x498),
                                *(undefined8 *)((int)register0x00000020 + -0x6f0));
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x20 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2c79;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x28 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2caa;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x38 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2cdb;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x40 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2d0c;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x30) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2d38;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x4a0),
                                *(undefined8 *)((int)register0x00000020 + -0x6f8));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar9;
        uVar9 = *(undefined8 *)
                 (*(int *)((int)register0x00000020 + -0x4e0) + 0x50 +
                 *(int *)((int)register0x00000020 + -0x6e8));
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2d69;
        uVar9 = func_0x0040ab00(uVar9);
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2da5;
        func_0x004cc9c0(&UNK_00d23148,0x49,(undefined1 *)((int)register0x00000020 + -0xb8),0xb,0xb);
        uVar16 = *(uint *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x2e0);
        uVar13 = *(uint *)(*(int *)((int)register0x00000020 + -0x4c0) + 0x2e8);
        uVar18 = *(uint *)(*(int *)((int)register0x00000020 + -0x4e0) +
                          *(int *)((int)register0x00000020 + -0x6e8));
        if (uVar13 <= uVar18) goto LAB_00ae37c8;
        *(undefined8 *)((int)register0x00000020 + -800) = *(undefined8 *)(uVar16 + uVar18 * 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x860) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2e0f;
        func_0x0046599a();
        *(undefined8 *)((int)register0x00000020 + -0x850) =
             *(undefined8 *)((int)register0x00000020 + -800);
        *(undefined8 *)((int)register0x00000020 + -0x860) =
             *(undefined8 *)((int)register0x00000020 + -0x860);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2e3b;
        func_0x0046599a();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x860);
        *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae2e5a;
        func_0x00a22860(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),extraout_RCX_02,
                        extraout_RAX_02,extraout_RBX_03);
        iVar22 = extraout_R8;
      }
      uVar13 = *(uint *)((int)register0x00000020 + -0x748);
      iVar15 = uVar13 + 1;
      iVar11 = *(int *)((int)register0x00000020 + -0x4e0);
      uVar16 = *(uint *)((int)register0x00000020 + -0x4c0);
      iVar20 = *(int *)((int)register0x00000020 + -0x758);
      uVar24 = *(undefined1 *)((int)register0x00000020 + -0x7cd);
      iVar10 = *(int *)((int)register0x00000020 + -0x790);
    } while( true );
  }
  goto LAB_00ae3815;
LAB_00ae37c8:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae37d3;
  func_0x00465340(uVar18,extraout_RBX_02,uVar13);
  iVar20 = extraout_RBX_04;
  puVar17 = extraout_R8_01;
LAB_00ae37d3:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae37de;
  func_0x00465340(puVar28,iVar20,puVar17);
  iVar20 = extraout_RBX_05;
  puVar17 = extraout_R11;
LAB_00ae37de:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae37e9;
  func_0x00465340(in_R13,iVar20,puVar17);
  iVar20 = extraout_RBX_06;
  uVar13 = extraout_R8_02;
  uVar18 = extraout_R11_00;
LAB_00ae37e9:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae37f4;
  func_0x00465340(uVar18,iVar20,uVar13);
  iVar20 = extraout_RBX_07;
  uVar13 = extraout_RSI_00;
  uVar18 = extraout_R11_01;
LAB_00ae37f4:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae37ff;
  func_0x00465340(uVar18,iVar20,uVar13);
  iVar20 = extraout_RBX_08;
  puVar17 = extraout_R10;
LAB_00ae37ff:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae380a;
  func_0x00465340(puVar28,iVar20,puVar17);
  iVar20 = extraout_RBX_09;
  uVar13 = extraout_RSI_01;
  uVar18 = extraout_R10_00;
LAB_00ae380a:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae3815;
  func_0x00465340(uVar18,iVar20,uVar13);
  iVar11 = extraout_RAX_03;
  iVar15 = extraout_RCX_03;
  iVar20 = extraout_RBX_10;
  iVar22 = extraout_R8_03;
  iVar10 = extraout_R9;
LAB_00ae3815:
  puVar26 = (undefined4 *)(*(int *)((int)register0x00000020 + -0x4b0) + 0x10);
  uVar13 = *(uint *)((int)register0x00000020 + -0x728);
  uVar18 = *(uint *)((int)register0x00000020 + -0x4c0);
  uVar23 = uVar16;
  goto LAB_00ae383d;
LAB_00ae43ae:
  *(undefined8 *)((int)register0x00000020 + -0x858) = 0xae43b9;
  func_0x00465340(in_R13,iVar20,puVar28);
  iVar10 = extraout_RAX_08;
  uVar16 = extraout_RCX_08;
  uVar13 = extraout_RBX_15;
  uVar18 = extraout_RSI_04;
  puVar19 = extraout_RDI_02;
  iVar15 = extraout_R8_05;
  uVar23 = extraout_R9_01;
  uVar9 = extraout_R10_02;
LAB_00ae43b9:
  *(undefined8 *)(puVar19 + uVar13 * 8) = uVar9;
  uVar16 = uVar16 + 1;
  uVar13 = uVar23;
  goto LAB_00ae43c3;
}

