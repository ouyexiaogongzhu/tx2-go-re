
void func_96a820(undefined8 param_1,int param_2,int param_3,undefined8 param_4,undefined8 param_5,
                undefined8 param_6,undefined8 param_7)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  int iVar7;
  undefined8 extraout_RAX;
  int extraout_RCX;
  char extraout_BL;
  int extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int iVar8;
  uint extraout_R10;
  uint uVar9;
  undefined *puVar10;
  undefined4 uVar11;
  int unaff_R14;
  uint uVar12;
  bool bVar13;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar14 [16];
  
  do {
    auVar14._8_8_ = param_2;
    auVar14._0_8_ = param_1;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x140)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
      iVar8 = *(int *)(param_2 + 0x50);
      bVar13 = iVar8 == 0;
      if (bVar13) {
        iVar8 = 1;
      }
      *(int *)((int)register0x00000020 + -0x160) = iVar8;
      puVar10 = *(undefined **)(param_2 + 0x48);
      if (bVar13) {
        puVar10 = &UNK_00cd071f;
      }
      *(undefined **)((int)register0x00000020 + -0x128) = puVar10;
      puVar2 = *(undefined4 **)(param_3 + 0x10);
      iVar8 = *(int *)(param_3 + 0x18);
      if (iVar8 < 5) {
        uVar12 = 0;
        uVar11 = 0;
        *(undefined8 *)((int)register0x00000020 + -0x150) = 0;
        *(undefined8 *)((int)register0x00000020 + -0x118) = 0;
        bVar13 = false;
        goto LAB_0096a949;
      }
      uVar12 = (uint)*(byte *)(puVar2 + 1);
      if (iVar8 + -5 < (int)uVar12) {
        uVar12 = 0;
        uVar11 = 0;
        *(undefined8 *)((int)register0x00000020 + -0x150) = 0;
        *(undefined8 *)((int)register0x00000020 + -0x118) = 0;
        bVar13 = false;
LAB_0096a949:
        *(int *)((int)register0x00000020 + 0x10) = param_2;
        *(int *)((int)register0x00000020 + 0x18) = param_3;
        *(undefined8 *)((int)register0x00000020 + 8) = param_1;
        *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
        *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
        *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
        *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
        if (bVar13) {
          *(uint *)((int)register0x00000020 + -0x158) = uVar12;
          *(undefined4 *)((int)register0x00000020 + -0x184) = uVar11;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96a9a8;
          auVar14 = func_0x007663c0(*(undefined8 *)((int)register0x00000020 + -0x118),uVar12,
                                    *(undefined8 *)((int)register0x00000020 + -0x150));
          *(int *)((int)register0x00000020 + -0x138) = auVar14._0_8_;
          *(int *)((int)register0x00000020 + -0x180) = auVar14._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x140) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x18) + 0x18);
          *(undefined1 **)((int)register0x00000020 + -0x1d0) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96a9ef;
          func_0x00465619();
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aa08;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + 0x20),
                                  *(undefined8 *)((int)register0x00000020 + 0x28));
          *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aa34;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + 0x30),
                                  *(undefined8 *)((int)register0x00000020 + 0x38));
          *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x80) = uVar6;
          bVar1 = **(byte **)((int)register0x00000020 + 0x18);
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42ea0;
          *(undefined **)((int)register0x00000020 + -0x70) =
               &runtime_staticuint64s + (uint)bVar1 * 8;
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xb8);
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aa8c;
          uVar6 = func_0x0040ab00(uVar6);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aab5;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x128),
                                  *(undefined8 *)((int)register0x00000020 + -0x160));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aad5;
          uVar6 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x184));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42e20;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aaf6;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x158));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ab1f;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x138),
                                  *(undefined8 *)((int)register0x00000020 + -0x180));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ab45;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x140));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ab7d;
          auVar14 = func_0x004cc9c0(&UNK_00d2d385,0x53,
                                    (undefined1 *)((int)register0x00000020 + -0x98),9,9);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ab96;
          func_0x00530e00(uVar6,auVar14._0_8_,auVar14._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96abc6;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + 0x20),
                                  *(undefined8 *)((int)register0x00000020 + 0x28));
          *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x100) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96abef;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x128),
                                  *(undefined8 *)((int)register0x00000020 + -0x160));
          *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ac18;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x138),
                                  *(undefined8 *)((int)register0x00000020 + -0x180));
          *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ac58;
          func_0x00af6e20(*(undefined8 *)((int)register0x00000020 + 8),&UNK_00ce38c6,0x12,
                          (undefined1 *)((int)register0x00000020 + -0x108),3,3);
        }
        else {
          *(int *)((int)register0x00000020 + -0x168) = iVar8;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ac91;
          uVar6 = func_0x0040ab80(param_4,param_5);
          *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96acbd;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + 0x30),
                                  *(undefined8 *)((int)register0x00000020 + 0x38));
          *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar6;
          bVar1 = **(byte **)((int)register0x00000020 + 0x18);
          *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42ea0;
          *(undefined **)((int)register0x00000020 + -0xb0) =
               &runtime_staticuint64s + (uint)bVar1 * 8;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ad0b;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x168));
          *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ad45;
          auVar14 = func_0x004cc9c0(&UNK_00d525b3,0x99,
                                    (undefined1 *)((int)register0x00000020 + -0xd8),4,4);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ad65;
          func_0x00530e00(uVar6,auVar14._0_8_,auVar14._8_8_);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          iVar8 = *(int *)((int)register0x00000020 + 0x18);
          uVar5 = *(undefined8 *)(iVar8 + 0x10);
          uVar3 = *(undefined8 *)(iVar8 + 0x18);
          uVar4 = *(undefined8 *)(iVar8 + 0x20);
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ad95;
          func_0x00531180(uVar6,&UNK_00cd61b2,10,uVar5,uVar3,uVar4);
          iVar8 = *(int *)((int)register0x00000020 + 0x18);
          iVar7 = *(int *)(iVar8 + 0x18);
          *(int *)((int)register0x00000020 + -0x178) = iVar7;
          *(undefined8 *)((int)register0x00000020 + -0x130) = *(undefined8 *)(iVar8 + 0x10);
          *(undefined8 *)((int)register0x00000020 + -0x170) = *(undefined8 *)(iVar8 + 0x20);
          if (0x10 < iVar7) {
            iVar7 = 0x10;
          }
          *(int *)((int)register0x00000020 + -0x140) = iVar7;
          *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ae11;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + 0x20),
                                  *(undefined8 *)((int)register0x00000020 + 0x28));
          *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ae3a;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x128),
                                  *(undefined8 *)((int)register0x00000020 + -0x160));
          *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ae5b;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
          *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96ae8c;
          uVar6 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + -0x130),
                                  *(undefined8 *)((int)register0x00000020 + -0x140),
                                  *(undefined8 *)((int)register0x00000020 + -0x170));
          *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c40180;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aecc;
          func_0x00af6e20(*(undefined8 *)((int)register0x00000020 + 8),&UNK_00d0cbec,0x2e,
                          (undefined1 *)((int)register0x00000020 + -0xd8),4,4);
        }
        if (DAT_01974629 != '\0') {
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96aefc;
          uVar6 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar6,uVar5);
          if (extraout_BL != '\0') {
            *(undefined8 *)((int)register0x00000020 + -0x120) = uVar6;
            iVar8 = *(int *)((int)register0x00000020 + 0x18);
            *(undefined8 *)((int)register0x00000020 + -0x110) = *(undefined8 *)(iVar8 + 0x10);
            *(undefined8 *)((int)register0x00000020 + -0x140) = *(undefined8 *)(iVar8 + 0x18);
            *(undefined8 *)((int)register0x00000020 + -0x148) = *(undefined8 *)(iVar8 + 0x20);
            *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96af5c;
            auVar14 = func_0x0044eaa0(0,*(undefined8 *)((int)register0x00000020 + 0x20),
                                      *(undefined8 *)((int)register0x00000020 + 0x28),&UNK_00cd35f3,
                                      6);
            *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96af8c;
            func_0x0096b020(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + -0x120),
                            *(undefined8 *)((int)register0x00000020 + -0x110),
                            *(undefined8 *)((int)register0x00000020 + -0x140),
                            *(undefined8 *)((int)register0x00000020 + -0x148),auVar14._0_8_,
                            auVar14._8_8_);
          }
        }
        return;
      }
      uVar9 = uVar12 + 5;
      uVar11 = *puVar2;
      if (uVar9 <= *(uint *)(param_3 + 0x20)) {
        if (4 < uVar9) {
          iVar7 = *(uint *)(param_3 + 0x20) - 5;
          *(int *)((int)register0x00000020 + -0x150) = iVar7;
          *(uint *)((int)register0x00000020 + -0x118) =
               (uint)((dword)(-iVar7 >> 0x3f) & 5) + (int)puVar2;
          bVar13 = true;
          goto LAB_0096a949;
        }
        *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96afa9;
        auVar14 = func_0x00465400(5,param_2,uVar9);
        uVar9 = extraout_R10;
      }
      *(undefined8 *)((int)register0x00000020 + -0x1c8) = 0x96afb1;
      func_0x004653c0(auVar14._0_8_,auVar14._8_8_,uVar9);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x1c0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x96afda;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x38);
  } while( true );
}

