
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_96c7a0(undefined8 param_1,undefined8 param_2,int param_3)

{
  dword *pdVar1;
  sdword sVar2;
  sdword *psVar3;
  undefined8 uVar4;
  char cVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined8 uVar9;
  uint uVar10;
  int extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined *puVar11;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RAX_04;
  undefined8 extraout_RAX_05;
  undefined8 extraout_RAX_06;
  undefined8 extraout_RAX_07;
  undefined8 extraout_RAX_08;
  int iVar12;
  uint extraout_RCX;
  uint extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 extraout_RCX_05;
  undefined8 extraout_RCX_06;
  undefined8 extraout_RCX_07;
  undefined8 extraout_RCX_08;
  undefined8 extraout_RCX_09;
  int extraout_RCX_10;
  char extraout_BL;
  int extraout_RBX;
  int iVar13;
  int extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  undefined8 extraout_RBX_06;
  undefined8 extraout_RBX_07;
  int extraout_RBX_08;
  int extraout_RBX_09;
  undefined8 extraout_RBX_10;
  undefined1 *puVar14;
  undefined1 *unaff_RBP;
  undefined8 uVar15;
  int extraout_RSI;
  uint extraout_RSI_00;
  uint extraout_RSI_01;
  uint uVar16;
  uint uVar17;
  dword dVar18;
  dword extraout_R9D;
  uint uVar19;
  uint extraout_R10;
  uint extraout_R11;
  int unaff_R14;
  bool bVar20;
  bool bVar21;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  
  do {
    puVar14 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x2e8)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      psVar3 = *(sdword **)(param_3 + 0x10);
      iVar6 = *(int *)(param_3 + 0x18);
      if (iVar6 < 7) {
        *(undefined8 *)((int)register0x00000020 + -0x208) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x200) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ca34;
        uVar9 = func_0x0040ab00(iVar6);
        *(undefined **)((int)register0x00000020 + -0x208) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x200) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ca6c;
        auVar22 = func_0x004cc9c0(&UNK_00d17dcc,0x3a,
                                  (undefined1 *)((int)register0x00000020 + -0x208),1,1);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ca8b;
        func_0x00530e00(uVar9,auVar22._0_8_,auVar22._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      sVar2 = *psVar3;
      *(sdword *)((int)register0x00000020 + -0x31c) = sVar2;
      *(uint *)((int)register0x00000020 + -0x278) = (uint)*(ushort *)(psVar3 + 1);
      *(uint *)((int)register0x00000020 + -0x280) = (uint)(sVar2 - 0x100000U & 0xffffff);
      *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c825;
      iVar6 = func_0x007ee040();
      if (iVar6 == 0) {
        uVar9 = 1;
        puVar11 = &UNK_00cd071f;
      }
      else {
        puVar11 = *(undefined **)(iVar6 + 0x10);
        uVar9 = *(undefined8 *)(iVar6 + 0x18);
      }
      *(undefined8 *)((int)register0x00000020 + -0x308) = uVar9;
      *(undefined **)((int)register0x00000020 + -0x248) = puVar11;
      *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c85a;
      auVar22 = func_0x0081b060(*(undefined8 *)((int)register0x00000020 + -0x278));
      *(int *)((int)register0x00000020 + -0x238) = auVar22._0_8_;
      *(int *)((int)register0x00000020 + -0x2e8) = auVar22._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c898;
      func_0x00a58620(*(undefined8 *)((int)register0x00000020 + 8),&UNK_00cd5c99,9,
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(dword *)((int)register0x00000020 + -0x31c) & 0xffffff,
                      *(dword *)((int)register0x00000020 + -0x31c));
      uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c8be;
      iVar6 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar9,uVar4);
      if ((extraout_BL == '\0') || (iVar6 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x1e0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c990;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
        *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c9bc;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                *(undefined8 *)((int)register0x00000020 + -0x2e8));
        *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c9f4;
        auVar22 = func_0x004cc9c0(&UNK_00d1e19d,0x42,
                                  (undefined1 *)((int)register0x00000020 + -0x1f8),2,2);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ca13;
        func_0x00530e00(uVar9,auVar22._0_8_,auVar22._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x218) = iVar6;
      *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c8e6;
      iVar6 = func_0x007ee040(*(undefined8 *)((int)register0x00000020 + -0x280));
      if (iVar6 != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c905;
        func_0x00465cc0((undefined1 *)((int)register0x00000020 + -0x270),iVar6 + 0x30,0x18);
        *(undefined8 *)((int)register0x00000020 + -0x368) =
             *(undefined8 *)((int)register0x00000020 + -0x270);
        *(undefined4 *)((int)register0x00000020 + -0x360) =
             *(undefined4 *)((int)register0x00000020 + -0x268);
        *(undefined4 *)((int)register0x00000020 + -0x35c) =
             *(undefined4 *)((int)register0x00000020 + -0x264);
        *(undefined4 *)((int)register0x00000020 + -0x358) =
             *(undefined4 *)((int)register0x00000020 + -0x260);
        *(undefined4 *)((int)register0x00000020 + -0x354) =
             *(undefined4 *)((int)register0x00000020 + -0x25c);
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96c945;
        func_0x00a540a0(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined4 *)((int)register0x00000020 + -0x31c),&UNK_00cf2fa8,0x1a);
      }
      iVar6 = *(int *)((int)register0x00000020 + -0x218);
      uVar17 = *(uint *)(iVar6 + 0xf0);
      uVar16 = *(uint *)(iVar6 + 0xe8);
      iVar8 = *(int *)(iVar6 + 0xe0);
      for (uVar7 = 0; (int)uVar7 < (int)uVar16; uVar7 = uVar7 + 1) {
        if (*(int *)(iVar8 + uVar7 * 8) == *(int *)((int)register0x00000020 + -0x278))
        goto LAB_0096cac0;
      }
      uVar7 = 0xffffffffffffffff;
LAB_0096cac0:
      auVar22._8_8_ = iVar8;
      auVar22._0_8_ = uVar7;
      if ((int)uVar7 < 0) {
        *(undefined8 *)((int)register0x00000020 + -0x1a8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x198) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -400) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x188) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x180) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x178) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x170) = in_XMM15_Qb;
        uVar9 = *(undefined8 *)(iVar6 + 0x50);
        uVar4 = *(undefined8 *)(iVar6 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cde8;
        uVar9 = func_0x0040ab80(uVar9,uVar4);
        *(undefined **)((int)register0x00000020 + -0x1a8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ce0c;
        uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
        *(undefined **)((int)register0x00000020 + -0x198) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -400) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ce38;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                *(undefined8 *)((int)register0x00000020 + -0x2e8));
        *(undefined **)((int)register0x00000020 + -0x188) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x180) = uVar9;
        iVar6 = *(int *)((int)register0x00000020 + -0x218);
        uVar9 = *(undefined8 *)(iVar6 + 0xe8);
        uVar4 = *(undefined8 *)(iVar6 + 0xf0);
        uVar15 = *(undefined8 *)(iVar6 + 0xe0);
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ce74;
        uVar9 = func_0x0040ac20(uVar15,uVar9,uVar4);
        *(undefined **)((int)register0x00000020 + -0x178) = &UNK_00c3d4c0;
        *(undefined8 *)((int)register0x00000020 + -0x170) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96ceac;
        auVar22 = func_0x004cc9c0(&UNK_00d26681,0x4c,
                                  (undefined1 *)((int)register0x00000020 + -0x1a8),4,4);
        uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cecb;
        func_0x00530e00(uVar9,auVar22._0_8_,auVar22._8_8_);
        return;
      }
      if (uVar7 <= uVar17) {
        uVar10 = uVar7 + 1;
        if (uVar10 <= uVar16) {
          *(uint *)((int)register0x00000020 + -0x280) = uVar16 - 1;
          iVar12 = uVar16 - uVar7;
          iVar6 = ((int)-((uVar17 - uVar7) + -1) >> 0x3f & uVar10 * 8) + iVar8;
          if (uVar17 < uVar16 - 1) {
            *(uint *)((int)register0x00000020 + -0x2a8) = uVar7;
            *(int *)((int)register0x00000020 + -0x210) = iVar6;
            *(int *)((int)register0x00000020 + -0x288) = iVar12;
            *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cb34;
            iVar8 = func_0x0044b020(&UNK_00c42360,iVar8,uVar7);
            iVar6 = *(int *)((int)register0x00000020 + -0x210);
            uVar7 = *(uint *)((int)register0x00000020 + -0x2a8);
            iVar12 = *(int *)((int)register0x00000020 + -0x288);
            uVar17 = extraout_RCX;
          }
          *(uint *)((int)register0x00000020 + -0x288) = uVar17;
          *(int *)((int)register0x00000020 + -0x210) = iVar8;
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cb75;
          auVar22 = func_0x00465cc0(iVar8 + uVar7 * 8,iVar6,(iVar12 + -1) * 8);
          iVar6 = *(int *)((int)register0x00000020 + -0x218);
          *(undefined8 *)(iVar6 + 0xe8) = *(undefined8 *)((int)register0x00000020 + -0x280);
          *(undefined8 *)(iVar6 + 0xf0) = *(undefined8 *)((int)register0x00000020 + -0x288);
          if (_runtime_writeBarrier == 0) {
            *(undefined8 *)(iVar6 + 0xe0) = *(undefined8 *)((int)register0x00000020 + -0x210);
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cbc9;
            func_0x00464fa0(auVar22._0_8_,auVar22._8_8_,
                            *(undefined8 *)((int)register0x00000020 + -0x210),iVar6 + 0xe0);
            iVar6 = extraout_RSI;
          }
          *(undefined8 *)((int)register0x00000020 + -0x1a8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x1a0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x198) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -400) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x188) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x180) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x178) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x170) = in_XMM15_Qb;
          uVar9 = *(undefined8 *)(iVar6 + 0x50);
          uVar4 = *(undefined8 *)(iVar6 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cbfa;
          uVar9 = func_0x0040ab80(uVar9,uVar4);
          *(undefined **)((int)register0x00000020 + -0x1a8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x1a0) = uVar9;
          iVar6 = *(int *)((int)register0x00000020 + -0x218);
          uVar9 = *(undefined8 *)(iVar6 + 0xe8);
          uVar4 = *(undefined8 *)(iVar6 + 0xf0);
          uVar15 = *(undefined8 *)(iVar6 + 0xe0);
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cc36;
          uVar9 = func_0x0040ac20(uVar15,uVar9,uVar4);
          *(undefined **)((int)register0x00000020 + -0x198) = &UNK_00c3d4c0;
          *(undefined8 *)((int)register0x00000020 + -400) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cc5a;
          uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
          *(undefined **)((int)register0x00000020 + -0x188) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x180) = uVar9;
          *(undefined **)((int)register0x00000020 + -0x178) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x170) = &UNK_0100ff20;
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cca9;
          auVar22 = func_0x004cc9c0(&UNK_00d28765,0x4e,
                                    (undefined1 *)((int)register0x00000020 + -0x1a8),4,4);
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cccc;
          func_0x00a75540(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x218),auVar22._0_8_,
                          auVar22._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x1e0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cceb;
          uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
          *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cd17;
          uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                  *(undefined8 *)((int)register0x00000020 + -0x2e8));
          *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cd4f;
          auVar22 = func_0x004cc9c0(&UNK_00cdfc43,0x10,
                                    (undefined1 *)((int)register0x00000020 + -0x1f8),2,2);
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cd72;
          func_0x00a1e680(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + -0x218),
                          *(undefined8 *)((int)register0x00000020 + -0x278),auVar22._0_8_,
                          auVar22._8_8_);
          iVar12 = *(int *)((int)register0x00000020 + -0x218);
          iVar8 = *(int *)(iVar12 + 0xf8);
          uVar16 = *(uint *)(iVar12 + 0x100);
          uVar17 = *(uint *)(iVar12 + 0x108);
          uVar7 = *(uint *)((int)register0x00000020 + -0x278);
          uVar10 = uVar7 >> 5;
          *(uint *)((int)register0x00000020 + -0x280) = uVar10;
          iVar6 = uVar10 + 1;
          *(int *)((int)register0x00000020 + -0x2b0) = iVar6;
          iVar13 = extraout_RBX;
          while( true ) {
            auVar24._8_8_ = iVar13;
            auVar24._0_8_ = uVar10;
            auVar23._8_8_ = iVar12;
            auVar23._0_8_ = uVar10;
            if (iVar6 <= (int)uVar16) break;
            uVar19 = uVar16 + 1;
            if (uVar17 < uVar19) {
              *(uint *)((int)register0x00000020 + -0x2a0) = uVar16;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cf10;
              func_0x0044b020(&UNK_00c42e20,iVar8,uVar16,uVar17,uVar19);
              uVar19 = extraout_RBX_00 + 1;
              uVar16 = *(uint *)((int)register0x00000020 + -0x2a0);
              uVar7 = *(uint *)((int)register0x00000020 + -0x278);
              iVar6 = *(int *)((int)register0x00000020 + -0x2b0);
              uVar10 = *(uint *)((int)register0x00000020 + -0x280);
              iVar12 = *(int *)((int)register0x00000020 + -0x218);
              iVar8 = extraout_RAX;
              iVar13 = extraout_RBX_00;
              uVar17 = extraout_RCX_00;
            }
            *(undefined4 *)(iVar8 + uVar16 * 4) = 0;
            uVar16 = uVar19;
          }
          if (uVar10 < uVar16) {
            dVar18 = 1 << ((byte)uVar7 & 0x1f);
            pdVar1 = (dword *)(iVar8 + uVar10 * 4);
            *pdVar1 = *pdVar1 | dVar18;
            *(uint *)(iVar12 + 0x100) = uVar16;
            *(uint *)(iVar12 + 0x108) = uVar17;
            if (_runtime_writeBarrier == 0) {
              *(int *)(iVar12 + 0xf8) = iVar8;
              bVar20 = uVar16 < uVar10;
              bVar21 = uVar16 == uVar10;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cf95;
              auVar23 = func_0x00464fc0();
              bVar20 = extraout_RSI_00 < auVar23._0_8_;
              bVar21 = extraout_RSI_00 == auVar23._0_8_;
              uVar16 = extraout_RSI_00;
              uVar17 = extraout_R11;
              dVar18 = extraout_R9D;
            }
            if (!bVar20 && !bVar21) {
              *(dword *)((int)register0x00000020 + -800) = dVar18;
              *(undefined4 *)((int)register0x00000020 + -0x324) =
                   *(undefined4 *)(iVar8 + auVar23._0_8_ * 4);
              uVar9 = *(undefined8 *)(auVar23._8_8_ + 0x18);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cfc8;
              func_0x008110c0(uVar9,iVar8,uVar16,uVar17,0,0);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96cfe6;
              func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_00,
                              extraout_RBX_01,extraout_RCX_01,
                              *(undefined8 *)((int)register0x00000020 + 0x10));
              *(undefined8 *)((int)register0x00000020 + -0x228) = extraout_RAX_01;
              *(undefined8 *)((int)register0x00000020 + -0x2d0) = extraout_RBX_02;
              *(undefined8 *)((int)register0x00000020 + -0x2c8) = extraout_RCX_02;
              iVar6 = *(int *)((int)register0x00000020 + -0x218);
              *(undefined8 *)((int)register0x00000020 + -0x280) = *(undefined8 *)(iVar6 + 0x100);
              *(undefined1 **)((int)register0x00000020 + -0x378) = unaff_RBP;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d030;
              func_0x0046562b();
              uVar15 = *(undefined8 *)((int)register0x00000020 + -0x378);
              uVar9 = *(undefined8 *)(iVar6 + 0x50);
              uVar4 = *(undefined8 *)(iVar6 + 0x58);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d047;
              uVar9 = func_0x0040ab80(uVar9,uVar4);
              *(undefined **)((int)register0x00000020 + -0x168) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x160) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d06b;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
              *(undefined **)((int)register0x00000020 + -0x158) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x150) = uVar9;
              puVar11 = &UNK_0100fd88;
              if ((*(dword *)((int)register0x00000020 + -0x324) &
                  *(dword *)((int)register0x00000020 + -800)) != 0) {
                puVar11 = &UNK_010100f8;
              }
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d0ab;
              uVar9 = func_0x0040ab80(puVar11,1);
              *(undefined **)((int)register0x00000020 + -0x148) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x140) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d0cf;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x280));
              *(undefined **)((int)register0x00000020 + -0x138) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x130) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d0f3;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
              *(undefined **)((int)register0x00000020 + -0x128) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x120) = uVar9;
              *(undefined **)((int)register0x00000020 + -0x118) = &UNK_00c42360;
              *(undefined **)((int)register0x00000020 + -0x110) = &UNK_0100ff28;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d145;
              auVar22 = func_0x004cc9c0(&UNK_00d3e92b,0x69,
                                        (undefined1 *)((int)register0x00000020 + -0x168),6,6);
              uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x28);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d17f;
              func_0x0096a500(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + -0x228),
                              *(undefined8 *)((int)register0x00000020 + -0x2d0),
                              *(undefined8 *)((int)register0x00000020 + -0x2c8),uVar9,auVar22._0_8_,
                              auVar22._8_8_,0);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d18c;
              iVar6 = func_0x0081b340(*(undefined8 *)((int)register0x00000020 + -0x278));
              if (0 < iVar6) {
                *(int *)((int)register0x00000020 + -0x290) = iVar6;
                iVar8 = *(int *)((int)register0x00000020 + -0x218);
                iVar6 = *(int *)(iVar8 + 0x148) + iVar6;
                *(int *)(iVar8 + 0x148) = iVar6;
                uVar9 = *(undefined8 *)(iVar8 + 0x18);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d1c8;
                func_0x00811320(uVar9,iVar6,0,0);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d1e6;
                func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_02,
                                extraout_RBX_03,extraout_RCX_03,
                                *(undefined8 *)((int)register0x00000020 + 0x10));
                *(undefined8 *)((int)register0x00000020 + -0x220) = extraout_RAX_03;
                *(undefined8 *)((int)register0x00000020 + -0x2c0) = extraout_RBX_04;
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = extraout_RCX_04;
                *(undefined8 *)((int)register0x00000020 + -0x378) = uVar15;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d219;
                func_0x0046562b();
                uVar15 = *(undefined8 *)((int)register0x00000020 + -0x378);
                uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x50);
                uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x58);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d238;
                uVar9 = func_0x0040ab80(uVar9,uVar4);
                *(undefined **)((int)register0x00000020 + -0x168) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x160) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d25c;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
                *(undefined **)((int)register0x00000020 + -0x158) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x150) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d288;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                        *(undefined8 *)((int)register0x00000020 + -0x2e8));
                *(undefined **)((int)register0x00000020 + -0x148) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x140) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d2ac;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x290));
                *(undefined **)((int)register0x00000020 + -0x138) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x130) = uVar9;
                uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x148);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d2d7;
                uVar9 = func_0x0040ab00(uVar9);
                *(undefined **)((int)register0x00000020 + -0x128) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x120) = uVar9;
                *(undefined **)((int)register0x00000020 + -0x118) = &UNK_00c42360;
                *(undefined **)((int)register0x00000020 + -0x110) = &UNK_01010100;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d326;
                auVar22 = func_0x004cc9c0(&UNK_00d298a1,0x4f,
                                          (undefined1 *)((int)register0x00000020 + -0x168),6,6);
                uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x28);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d365;
                func_0x0096a500(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + -0x220),
                                *(undefined8 *)((int)register0x00000020 + -0x2c0),
                                *(undefined8 *)((int)register0x00000020 + -0x2b8),uVar9,
                                auVar22._0_8_,auVar22._8_8_,0);
              }
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d372;
              iVar6 = func_0x0081b5c0(*(undefined8 *)((int)register0x00000020 + -0x278));
              if (0 < iVar6) {
                *(int *)((int)register0x00000020 + -0x298) = iVar6;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d398;
                cVar5 = func_0x00aeca00(*(undefined8 *)((int)register0x00000020 + 8),
                                        *(undefined8 *)((int)register0x00000020 + -0x218));
                if (cVar5 == '\0') {
                  *(undefined8 *)((int)register0x00000020 + -0x240) = extraout_RBX_05;
                  *(undefined8 *)((int)register0x00000020 + -0x2f0) = extraout_RCX_05;
                  *(undefined8 *)((int)register0x00000020 + -0x378) = uVar15;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d4cf;
                  func_0x00465626();
                  uVar15 = *(undefined8 *)((int)register0x00000020 + -0x378);
                  uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x50);
                  uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x58);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d4e8;
                  uVar9 = func_0x0040ab80(uVar9,uVar4);
                  *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0x100) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d50c;
                  uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
                  *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42360;
                  *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d538;
                  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                          *(undefined8 *)((int)register0x00000020 + -0x2e8));
                  *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d565;
                  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x240),
                                          *(undefined8 *)((int)register0x00000020 + -0x2f0));
                  *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d589;
                  uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x298));
                  *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
                  *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar9;
                  uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x2d0);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d5b4;
                  uVar9 = func_0x0040ab00(uVar9);
                  *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42360;
                  *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar9;
                  uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x2c8);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d5df;
                  uVar9 = func_0x0040ab00(uVar9);
                  *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
                  *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d617;
                  auVar22 = func_0x004cc9c0(&UNK_00d35ec4,0x5d,
                                            (undefined1 *)((int)register0x00000020 + -0x108),7,7);
                  uVar9 = **(undefined8 **)((int)register0x00000020 + 8);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d636;
                  func_0x00530e00(uVar9,auVar22._0_8_,auVar22._8_8_);
                  *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qb;
                  *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x1e0) = in_XMM15_Qb;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d65a;
                  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x240),
                                          *(undefined8 *)((int)register0x00000020 + -0x2f0));
                  *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d67e;
                  uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x298));
                  *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42360;
                  *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d6b6;
                  auVar22 = func_0x004cc9c0(&UNK_00d02005,0x25,
                                            (undefined1 *)((int)register0x00000020 + -0x1f8),2,2);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d6e6;
                  func_0x00ae7be0(*(undefined8 *)((int)register0x00000020 + 8),
                                  *(undefined8 *)((int)register0x00000020 + 0x10),
                                  *(undefined8 *)((int)register0x00000020 + -0x218),auVar22._0_8_,
                                  auVar22._8_8_,&UNK_00d0d97e,0x2f);
                }
                else {
                  *(undefined8 *)((int)register0x00000020 + -0x1d8) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x1d0) = in_XMM15_Qb;
                  *(undefined8 *)((int)register0x00000020 + -0x1c8) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x1c0) = in_XMM15_Qb;
                  *(undefined8 *)((int)register0x00000020 + -0x1b8) = in_XMM15_Qa;
                  *(undefined8 *)((int)register0x00000020 + -0x1b0) = in_XMM15_Qb;
                  uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x50);
                  uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x58);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d3d8;
                  uVar9 = func_0x0040ab80(uVar9,uVar4);
                  *(undefined **)((int)register0x00000020 + -0x1d8) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0x1d0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d3fc;
                  uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
                  *(undefined **)((int)register0x00000020 + -0x1c8) = &UNK_00c42360;
                  *(undefined8 *)((int)register0x00000020 + -0x1c0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d428;
                  uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                          *(undefined8 *)((int)register0x00000020 + -0x2e8));
                  *(undefined **)((int)register0x00000020 + -0x1b8) = &UNK_00c42c20;
                  *(undefined8 *)((int)register0x00000020 + -0x1b0) = uVar9;
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d465;
                  auVar22 = func_0x004cc9c0(&UNK_00cede75,0x17,
                                            (undefined1 *)((int)register0x00000020 + -0x1d8),3,3);
                  *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d49d;
                  func_0x00a26660(*(undefined8 *)((int)register0x00000020 + 8),
                                  *(undefined8 *)((int)register0x00000020 + 0x10),
                                  *(undefined8 *)((int)register0x00000020 + -0x218),
                                  *(undefined8 *)((int)register0x00000020 + -0x298),&UNK_00ce34b2,
                                  0x12,auVar22._0_8_,auVar22._8_8_);
                }
              }
              uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x18);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d705;
              func_0x00810880(uVar9,*(undefined8 *)((int)register0x00000020 + -0x278),0,0);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d725;
              func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_04,
                              extraout_RBX_06,extraout_RCX_06,
                              *(undefined8 *)((int)register0x00000020 + 0x10));
              *(undefined8 *)((int)register0x00000020 + -0x230) = extraout_RAX_05;
              *(undefined8 *)((int)register0x00000020 + -0x2e0) = extraout_RBX_07;
              *(undefined8 *)((int)register0x00000020 + -0x2d8) = extraout_RCX_07;
              *(undefined8 *)((int)register0x00000020 + -0x378) = uVar15;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d758;
              func_0x00465619();
              uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x50);
              uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x218) + 0x58);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d777;
              uVar9 = func_0x0040ab80(uVar9,uVar4);
              *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x90) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d79b;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
              *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x80) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d7c7;
              uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                      *(undefined8 *)((int)register0x00000020 + -0x2e8));
              *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x70) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d7e7;
              uVar9 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x31c));
              *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c423e0;
              *(undefined8 *)((int)register0x00000020 + -0x60) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d810;
              uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x248),
                                      *(undefined8 *)((int)register0x00000020 + -0x308));
              *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x50) = uVar9;
              *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42ea0;
              *(undefined **)((int)register0x00000020 + -0x40) =
                   &runtime_staticuint64s + (uint)tx2_internal_config_AvatarFinishQuestMsgID * 8;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d85c;
              uVar9 = func_0x0040ab00(_tx2_internal_config_AvatarFinishQuestSubIdx);
              *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x30) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d885;
              uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
              *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x20) = uVar9;
              *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
              *(undefined **)((int)register0x00000020 + -0x10) = &UNK_0100fd18;
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d8d4;
              auVar22 = func_0x004cc9c0(&UNK_00d4c800,0x85,
                                        (undefined1 *)((int)register0x00000020 + -0x98),9,9);
              uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x28);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d90e;
              func_0x0096a500(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + -0x230),
                              *(undefined8 *)((int)register0x00000020 + -0x2e0),
                              *(undefined8 *)((int)register0x00000020 + -0x2d8),uVar9,auVar22._0_8_,
                              auVar22._8_8_,0);
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d925;
              func_0x0081baa0(*(undefined8 *)((int)register0x00000020 + -0x278),2);
              if (extraout_RBX_08 != 0) {
                *(undefined8 *)((int)register0x00000020 + -600) = extraout_RAX_06;
                *(undefined8 *)((int)register0x00000020 + -0x2f8) = extraout_RCX_08;
                *(int *)((int)register0x00000020 + -0x310) = extraout_RBX_08;
                *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x1e0) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d95f;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
                *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d98b;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                        *(undefined8 *)((int)register0x00000020 + -0x2e8));
                *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d9c5;
                auVar22 = func_0x004cc9c0(&UNK_00ce588e,0x13,
                                          (undefined1 *)((int)register0x00000020 + -0x1f8),2,2);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96d9fa;
                func_0x00a23520(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + 0x10),
                                *(undefined8 *)((int)register0x00000020 + -0x218),
                                *(undefined8 *)((int)register0x00000020 + -600),
                                *(undefined8 *)((int)register0x00000020 + -0x310),
                                *(undefined8 *)((int)register0x00000020 + -0x2f8),auVar22._0_8_,
                                auVar22._8_8_);
              }
              *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96da0c;
              func_0x0081baa0(*(undefined8 *)((int)register0x00000020 + -0x278),1);
              if (extraout_RBX_09 != 0) {
                *(undefined8 *)((int)register0x00000020 + -0x300) = extraout_RCX_09;
                *(undefined8 *)((int)register0x00000020 + -0x250) = extraout_RAX_07;
                *(int *)((int)register0x00000020 + -0x318) = extraout_RBX_09;
                *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x1e0) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96da46;
                uVar9 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x278));
                *(undefined **)((int)register0x00000020 + -0x1f8) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96da72;
                uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x238),
                                        *(undefined8 *)((int)register0x00000020 + -0x2e8));
                *(undefined **)((int)register0x00000020 + -0x1e8) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar9;
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96daaa;
                auVar22 = func_0x004cc9c0(&UNK_00cf2ed8,0x1a,
                                          (undefined1 *)((int)register0x00000020 + -0x1f8),2,2);
                *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96dadf;
                func_0x00a230e0(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + 0x10),
                                *(undefined8 *)((int)register0x00000020 + -0x218),
                                *(undefined8 *)((int)register0x00000020 + -0x250),
                                *(undefined8 *)((int)register0x00000020 + -0x318),
                                *(undefined8 *)((int)register0x00000020 + -0x300),auVar22._0_8_,
                                auVar22._8_8_);
              }
              return;
            }
            *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96daf7;
            auVar24 = func_0x00465340(auVar23._0_8_,auVar23._8_8_,uVar16,uVar17);
            uVar16 = extraout_RSI_01;
          }
          *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96daff;
          func_0x00465340(auVar24._0_8_,auVar24._8_8_,uVar16);
          uVar10 = extraout_R10;
        }
        *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96db07;
        auVar22 = func_0x00465400(uVar10);
      }
      puVar14 = (undefined1 *)((int)register0x00000020 + -0x368);
      *(undefined8 *)((int)register0x00000020 + -0x370) = 0x96db0f;
      func_0x004653c0(auVar22._0_8_,auVar22._8_8_,auVar22._0_8_);
      param_1 = extraout_RAX_08;
      param_3 = extraout_RCX_10;
      param_2 = extraout_RBX_10;
    }
    *(undefined8 *)(puVar14 + 8) = param_1;
    *(undefined8 *)(puVar14 + 0x10) = param_2;
    *(int *)(puVar14 + 0x18) = param_3;
    *(undefined8 *)(puVar14 + -8) = 0x96db25;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar14 + 8);
    param_2 = *(undefined8 *)(puVar14 + 0x10);
    param_3 = *(int *)(puVar14 + 0x18);
    register0x00000020 = (BADSPACEBASE *)puVar14;
  } while( true );
}

