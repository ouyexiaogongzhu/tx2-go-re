
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [24] func_804660(int param_1,uint param_2,uint param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  int iVar5;
  undefined *extraout_RAX;
  undefined *extraout_RAX_00;
  int extraout_RAX_01;
  int extraout_RAX_02;
  int extraout_RAX_03;
  uint extraout_RCX;
  uint extraout_RCX_00;
  int iVar7;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined1 auVar6 [24];
  int extraout_RBX;
  int extraout_RBX_00;
  int iVar11;
  int extraout_RBX_01;
  uint extraout_RBX_02;
  uint extraout_RBX_03;
  uint extraout_RBX_04;
  undefined1 *puVar12;
  undefined1 *unaff_RBP;
  uint uVar13;
  uint uVar14;
  int iVar15;
  undefined *puVar16;
  int iVar17;
  uint uVar18;
  uint extraout_R10;
  undefined1 uVar19;
  undefined1 uVar20;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar21 [16];
  
code_r0x00804660:
  puVar12 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0xd8)) {
    puVar12 = (undefined1 *)((int)register0x00000020 + -0x158);
    *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
    unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
    *(uint *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 8) = param_1;
    *(uint *)((int)register0x00000020 + 0x18) = param_3;
    uVar8 = 0;
    uVar13 = 0;
    uVar10 = 0;
    puVar16 = &runtime_zerobase;
    do {
      if ((int)param_2 <= (int)uVar8) {
LAB_00804a51:
        auVar6._8_8_ = uVar10;
        auVar6._0_8_ = puVar16;
        auVar6._16_8_ = uVar13;
        return auVar6;
      }
      if (param_2 <= uVar8) goto LAB_00804b47;
      *(uint *)((int)register0x00000020 + -0xf8) = uVar10;
      uVar18 = (uint)*(byte *)(param_1 + uVar8);
      uVar14 = uVar18 + uVar8 + 1;
      if ((int)param_2 < (int)uVar14) {
        *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
        *(uint *)((int)register0x00000020 + -0x40) = uVar18;
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00cd5b43;
        *(undefined8 *)((int)register0x00000020 + -0x10) = 9;
        uVar8 = uVar10 + 1;
        uVar14 = uVar10;
        if (uVar13 < uVar8) {
          *(undefined8 *)((int)register0x00000020 + -0x160) = 0x8049a7;
          func_0x0044b020(&UNK_00c986a0,puVar16,uVar10,uVar13,uVar8);
          uVar14 = *(uint *)((int)register0x00000020 + -0xf8);
          uVar8 = extraout_RBX_00 + 1;
          uVar13 = extraout_RCX_00;
          puVar16 = extraout_RAX_00;
        }
        uVar10 = uVar8;
        iVar11 = uVar14 * 0x38;
        if (_runtime_writeBarrier == 0) {
          *(undefined8 *)(puVar16 + iVar11) = *(undefined8 *)((int)register0x00000020 + -0x40);
          uVar4 = *(undefined8 *)((int)register0x00000020 + -0x30);
          *(undefined8 *)(puVar16 + iVar11 + 8) = *(undefined8 *)((int)register0x00000020 + -0x38);
          *(undefined8 *)(puVar16 + iVar11 + 0x10) = uVar4;
          uVar4 = *(undefined8 *)((int)register0x00000020 + -0x20);
          *(undefined8 *)(puVar16 + iVar11 + 0x18) =
               *(undefined8 *)((int)register0x00000020 + -0x28);
          *(undefined8 *)(puVar16 + iVar11 + 0x20) = uVar4;
          uVar4 = *(undefined8 *)((int)register0x00000020 + -0x10);
          *(undefined8 *)(puVar16 + iVar11 + 0x28) =
               *(undefined8 *)((int)register0x00000020 + -0x18);
          *(undefined8 *)(puVar16 + iVar11 + 0x30) = uVar4;
        }
        else {
          *(undefined **)((int)register0x00000020 + -0x80) = puVar16;
          *(uint *)((int)register0x00000020 + -200) = uVar10;
          *(uint *)((int)register0x00000020 + -0xd0) = uVar13;
          *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804a34;
          func_0x004137a0(&UNK_00c986a0,puVar16 + iVar11,
                          (undefined1 *)((int)register0x00000020 + -0x40));
          uVar10 = *(uint *)((int)register0x00000020 + -200);
          uVar13 = *(uint *)((int)register0x00000020 + -0xd0);
          puVar16 = *(undefined **)((int)register0x00000020 + -0x80);
        }
        goto LAB_00804a51;
      }
      if (param_3 < uVar14) goto LAB_00804b3c;
      uVar10 = uVar8 + 1;
      if (uVar14 < uVar10) goto LAB_00804b31;
      *(uint *)((int)register0x00000020 + -0xa8) = uVar18;
      *(uint *)((int)register0x00000020 + -0xe8) = uVar8;
      *(uint *)((int)register0x00000020 + -0xb0) = uVar10;
      *(uint *)((int)register0x00000020 + -0xf0) = uVar13;
      *(uint *)((int)register0x00000020 + -0xb8) = uVar14;
      *(undefined **)((int)register0x00000020 + -0x90) = puVar16;
      *(uint *)((int)register0x00000020 + -0xc0) = uVar18 << 1;
      *(undefined8 *)((int)register0x00000020 + -0x160) = 0x80476f;
      iVar5 = func_0x0044af40(&UNK_00c42ea0,0);
      iVar15 = *(int *)((int)register0x00000020 + 0x18);
      iVar9 = (iVar15 - *(int *)((int)register0x00000020 + -0xe8)) + -1;
      *(int *)((int)register0x00000020 + -0x108) = iVar9;
      iVar17 = (*(uint *)((int)register0x00000020 + -0xb0) & -iVar9 >> 0x3f) +
               *(int *)((int)register0x00000020 + 8);
      *(int *)((int)register0x00000020 + -0x98) = iVar17;
      iVar7 = *(int *)((int)register0x00000020 + -0xa8);
      uVar10 = *(uint *)((int)register0x00000020 + -0xc0);
      uVar8 = 0;
      for (iVar11 = 0; iVar11 < iVar7; iVar11 = iVar11 + 1) {
        uVar13 = uVar8 + 2;
        uVar19 = (&UNK_00cde343)[*(byte *)(iVar11 + iVar17) >> 4];
        uVar20 = (&UNK_00cde343)[*(byte *)(iVar11 + iVar17) & 0xf];
        if (uVar10 < uVar13) {
          *(int *)((int)register0x00000020 + -0xb0) = iVar11;
          *(undefined1 *)((int)register0x00000020 + -0x111) = uVar19;
          *(uint *)((int)register0x00000020 + -0x100) = uVar8;
          *(undefined1 *)((int)register0x00000020 + -0x112) = uVar20;
          *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804ae7;
          func_0x0044b020(&UNK_00c42ea0,iVar5,uVar8,uVar10,uVar13);
          uVar13 = extraout_RBX_01 + 2;
          iVar11 = *(int *)((int)register0x00000020 + -0xb0);
          iVar9 = *(int *)((int)register0x00000020 + -0x108);
          iVar15 = *(int *)((int)register0x00000020 + 0x18);
          iVar17 = *(int *)((int)register0x00000020 + -0x98);
          uVar8 = *(uint *)((int)register0x00000020 + -0x100);
          uVar19 = *(undefined1 *)((int)register0x00000020 + -0x111);
          uVar20 = *(undefined1 *)((int)register0x00000020 + -0x112);
          iVar7 = *(int *)((int)register0x00000020 + -0xa8);
          iVar5 = extraout_RAX_01;
          uVar10 = extraout_RCX_01;
        }
        *(undefined1 *)(iVar5 + uVar8) = uVar19;
        *(undefined1 *)(iVar5 + 1 + uVar8) = uVar20;
        uVar8 = uVar13;
      }
      *(undefined8 *)((int)register0x00000020 + -0x160) = 0x8047d9;
      auVar21 = func_0x0044ee40(0,iVar5,uVar8,iVar15,iVar9);
      *(int *)((int)register0x00000020 + -0xa0) = auVar21._0_8_;
      *(int *)((int)register0x00000020 + -0x110) = auVar21._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804805;
      auVar21 = func_7663c0(*(undefined8 *)((int)register0x00000020 + -0x98),
                            *(undefined8 *)((int)register0x00000020 + -0xa8),
                            *(undefined8 *)((int)register0x00000020 + -0x108));
      *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x78) =
           *(undefined8 *)((int)register0x00000020 + -0xa8);
      *(undefined8 *)((int)register0x00000020 + -0x70) =
           *(undefined8 *)((int)register0x00000020 + -0xa0);
      *(undefined8 *)((int)register0x00000020 + -0x68) =
           *(undefined8 *)((int)register0x00000020 + -0x110);
      *(undefined1 (*) [16])((int)register0x00000020 + -0x60) = auVar21;
      iVar11 = *(int *)((int)register0x00000020 + -0xf8);
      uVar10 = iVar11 + 1;
      uVar13 = *(uint *)((int)register0x00000020 + -0xf0);
      if (uVar13 < uVar10) {
        *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804897;
        func_0x0044b020(&UNK_00c986a0,*(undefined8 *)((int)register0x00000020 + -0x90));
        uVar10 = extraout_RBX + 1;
        iVar11 = *(int *)((int)register0x00000020 + -0xf8);
        puVar16 = extraout_RAX;
        uVar13 = extraout_RCX;
      }
      else {
        puVar16 = *(undefined **)((int)register0x00000020 + -0x90);
      }
      iVar11 = iVar11 * 0x38;
      if (_runtime_writeBarrier == 0) {
        *(undefined8 *)(puVar16 + iVar11) = *(undefined8 *)((int)register0x00000020 + -0x78);
        uVar4 = *(undefined8 *)((int)register0x00000020 + -0x68);
        *(undefined8 *)(puVar16 + iVar11 + 8) = *(undefined8 *)((int)register0x00000020 + -0x70);
        *(undefined8 *)(puVar16 + iVar11 + 0x10) = uVar4;
        uVar4 = *(undefined8 *)((int)register0x00000020 + -0x58);
        *(undefined8 *)(puVar16 + iVar11 + 0x18) = *(undefined8 *)((int)register0x00000020 + -0x60);
        *(undefined8 *)(puVar16 + iVar11 + 0x20) = uVar4;
        uVar1 = *(undefined4 *)((int)register0x00000020 + -0x4c);
        uVar2 = *(undefined4 *)((int)register0x00000020 + -0x48);
        uVar3 = *(undefined4 *)((int)register0x00000020 + -0x44);
        *(undefined4 *)(puVar16 + iVar11 + 0x28) = *(undefined4 *)((int)register0x00000020 + -0x50);
        *(undefined4 *)(puVar16 + iVar11 + 0x2c) = uVar1;
        *(undefined4 *)(puVar16 + iVar11 + 0x30) = uVar2;
        *(undefined4 *)(puVar16 + iVar11 + 0x34) = uVar3;
      }
      else {
        *(undefined **)((int)register0x00000020 + -0x88) = puVar16;
        *(uint *)((int)register0x00000020 + -0xd8) = uVar10;
        *(uint *)((int)register0x00000020 + -0xe0) = uVar13;
        *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804925;
        func_0x004137a0(&UNK_00c986a0,puVar16 + iVar11,
                        (undefined1 *)((int)register0x00000020 + -0x78));
        puVar16 = *(undefined **)((int)register0x00000020 + -0x88);
        uVar10 = *(uint *)((int)register0x00000020 + -0xd8);
        uVar13 = *(uint *)((int)register0x00000020 + -0xe0);
      }
      param_1 = *(int *)((int)register0x00000020 + 8);
      param_3 = *(uint *)((int)register0x00000020 + 0x18);
      param_2 = *(uint *)((int)register0x00000020 + 0x10);
      uVar8 = *(uint *)((int)register0x00000020 + -0xb8);
    } while( true );
  }
  goto LAB_00804b53;
LAB_00804b31:
  *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804b3c;
  func_0x00465400(uVar10,param_2,uVar14);
  param_1 = extraout_RAX_02;
  param_3 = extraout_RCX_02;
  param_2 = extraout_RBX_02;
  uVar14 = extraout_R10;
LAB_00804b3c:
  *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804b47;
  func_0x004653c0(param_1,param_2,uVar14);
  uVar8 = param_3;
  param_2 = extraout_RBX_03;
LAB_00804b47:
  *(undefined8 *)((int)register0x00000020 + -0x160) = 0x804b52;
  func_0x00465340(uVar8,param_2,param_2);
  param_1 = extraout_RAX_03;
  param_3 = extraout_RCX_03;
  param_2 = extraout_RBX_04;
LAB_00804b53:
  *(int *)(puVar12 + 8) = param_1;
  *(uint *)(puVar12 + 0x10) = param_2;
  *(uint *)(puVar12 + 0x18) = param_3;
  *(undefined8 *)(puVar12 + -8) = 0x804b67;
  func_0x00462c60();
  param_1 = *(int *)(puVar12 + 8);
  param_2 = *(uint *)(puVar12 + 0x10);
  param_3 = *(uint *)(puVar12 + 0x18);
  register0x00000020 = (BADSPACEBASE *)puVar12;
  goto code_r0x00804660;
}

