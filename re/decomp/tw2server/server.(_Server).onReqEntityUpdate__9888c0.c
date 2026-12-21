
void func_9888c0(int param_1,int param_2,int param_3)

{
  byte bVar1;
  uint *puVar2;
  undefined8 uVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  undefined8 uVar7;
  int extraout_RAX;
  int extraout_RCX;
  int iVar8;
  int iVar9;
  uint extraout_RBX;
  int iVar10;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined1 *unaff_RBP;
  uint extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RDI;
  uint uVar11;
  uint extraout_RDI_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar12 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x80)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 8) = param_1;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(int *)((int)register0x00000020 + 0x18) = param_3;
      *(int *)(param_2 + 0x148) = *(int *)(param_2 + 0x148) + 1;
      *(int *)(param_1 + 0x3e0) = *(int *)(param_1 + 0x3e0) + 1;
      LOCK();
      *(int *)(param_1 + 0x450) = *(int *)(param_1 + 0x450) + 1;
      UNLOCK();
      iVar8 = *(int *)(param_1 + 0x3e0);
      if ((iVar8 != 1) &&
         (0x147ae147ae147ae <
          (iVar8 * -0x70a3d70a3d70a3d7 << 0x3d |
          iVar8 * -0x70a3d70a3d70a3d7 + 0x51eb851eb851eb8U >> 3))) goto LAB_009889be;
      iVar9 = *(int *)(param_3 + 0x18);
      uVar7 = *(undefined8 *)(param_3 + 0x10);
      if (iVar9 == 0) {
        auVar12._8_8_ = 1;
        auVar12._0_8_ = &UNK_00cd071f;
LAB_00988c74:
        do {
          *(int *)((int)register0x00000020 + -0xb8) = auVar12._8_8_;
          *(int *)((int)register0x00000020 + -0x88) = auVar12._0_8_;
          *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988ca5;
          uVar7 = func_0x0040ab00(iVar8);
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x70) = uVar7;
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988cd7;
          uVar7 = func_0x0040ab80(uVar7,uVar3);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988cfd;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x88),
                                  *(undefined8 *)((int)register0x00000020 + -0xb8));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988d35;
          auVar12 = func_0x004cc9c0(&UNK_00d4ef46,0x8f,
                                    (undefined1 *)((int)register0x00000020 + -0x78),3,3);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988d54;
          func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
          param_1 = *(int *)((int)register0x00000020 + 8);
          param_3 = *(int *)((int)register0x00000020 + 0x18);
          param_2 = *(int *)((int)register0x00000020 + 0x10);
LAB_009889be:
          if ((*(int *)(param_1 + 0x440) == 0) || (*(int *)(param_3 + 0x18) < 4)) {
            return;
          }
          *(int *)((int)register0x00000020 + -0x98) = *(int *)(param_1 + 0x440);
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x9889db;
          func_0x004b31a0(param_1,param_2);
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x9889f1;
          cVar4 = func_0x004b1c80();
          if (cVar4 != '\0') {
            return;
          }
          iVar8 = *(int *)((int)register0x00000020 + 0x18);
          puVar2 = *(uint **)((int)register0x00000020 + -0x98);
          uVar6 = 0;
          while( true ) {
            uVar11 = *(uint *)(iVar8 + 0x18);
            if ((int)uVar11 < (int)(uVar6 + 4)) {
              return;
            }
            if (uVar11 < uVar6) goto LAB_00988c6f;
            if (uVar11 - uVar6 < 4) goto LAB_00988c65;
            if (*puVar2 ==
                (uint)*(dword *)(*(int *)(iVar8 + 0x10) +
                                (uVar6 & (int)(uVar6 - *(int *)(iVar8 + 0x20)) >> 0x3f))) break;
            uVar6 = uVar6 + 4;
          }
          puVar2[2] = puVar2[2] + 1;
          if (2 < (int)puVar2[6]) {
            return;
          }
          puVar2[6] = puVar2[6] + 1;
          iVar9 = *(int *)(iVar8 + 0x18);
          *(int *)((int)register0x00000020 + -200) = iVar9;
          *(undefined8 *)((int)register0x00000020 + -0x90) = *(undefined8 *)(iVar8 + 0x10);
          iVar9 = iVar9 << 1;
          *(int *)((int)register0x00000020 + -0xa8) = iVar9;
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988a9f;
          iVar10 = func_0x0044af40(&UNK_00c42ea0,iVar9,iVar9);
          iVar8 = *(int *)((int)register0x00000020 + -200);
          uVar6 = *(uint *)((int)register0x00000020 + -0xa8);
          iVar9 = *(int *)((int)register0x00000020 + -0x90);
          iVar5 = 0;
          uVar11 = 0;
          while( true ) {
            if (iVar8 <= iVar5) {
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988b37;
              auVar12 = func_0x0044ee40(0,iVar10,uVar6);
              *(int *)((int)register0x00000020 + -0xa0) = auVar12._0_8_;
              *(int *)((int)register0x00000020 + -0xd0) = auVar12._8_8_;
              *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
              uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x98) + 8);
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988b76;
              uVar7 = func_0x0040ab00(uVar7);
              *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x40) = uVar7;
              uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
              uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988ba8;
              uVar7 = func_0x0040ab80(uVar3,uVar7);
              *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x30) = uVar7;
              uVar7 = **(undefined8 **)((int)register0x00000020 + -0x98);
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988bcc;
              uVar7 = func_0x0040ab00(uVar7);
              *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x20) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988bf2;
              uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xa0),
                                      *(undefined8 *)((int)register0x00000020 + -0xd0));
              *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x10) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988c2a;
              auVar12 = func_0x004cc9c0(&UNK_00d40db0,0x6d,
                                        (undefined1 *)((int)register0x00000020 + -0x48),4,4);
              uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988c45;
              func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
              return;
            }
            bVar1 = *(byte *)(iVar5 + iVar9);
            if (uVar6 <= uVar11) goto LAB_00988c55;
            *(undefined *)(iVar10 + uVar11) = (&UNK_00cde343)[bVar1 >> 4];
            if (uVar6 <= uVar11 + 1) break;
            *(undefined *)(uVar11 + 1 + iVar10) = (&UNK_00cde343)[bVar1 & 0xf];
            iVar5 = iVar5 + 1;
            uVar11 = uVar11 + 2;
          }
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988c55;
          func_0x00465340(uVar11 + 1,uVar11,uVar6);
          uVar11 = extraout_RBX;
          uVar6 = extraout_RSI;
LAB_00988c55:
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988c65;
          func_0x00465340(uVar11,uVar11,uVar6);
LAB_00988c65:
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988c6f;
          func_0x00465340(3);
LAB_00988c6f:
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988c74;
          func_0x00465400();
          auVar12._8_8_ = extraout_RSI_00;
          auVar12._0_8_ = extraout_RDI;
        } while( true );
      }
      *(int *)((int)register0x00000020 + -0xc0) = iVar8;
      *(int *)((int)register0x00000020 + -0xa8) = iVar9;
      *(undefined8 *)((int)register0x00000020 + -0x80) = uVar7;
      *(int *)((int)register0x00000020 + -0xb0) = iVar9 << 1;
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988991;
      iVar5 = func_0x0044af40(&UNK_00c42ea0,iVar9 << 1);
      iVar8 = *(int *)((int)register0x00000020 + -0xa8);
      uVar6 = *(uint *)((int)register0x00000020 + -0xb0);
      iVar9 = *(int *)((int)register0x00000020 + -0x80);
      iVar10 = 0;
      uVar11 = 0;
      while( true ) {
        if (iVar8 <= iVar10) {
          *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988dcb;
          auVar12 = func_0x0044ee40(0,iVar5,uVar6);
          iVar8 = *(int *)((int)register0x00000020 + -0xc0);
          goto LAB_00988c74;
        }
        bVar1 = *(byte *)(iVar10 + iVar9);
        if (uVar6 <= uVar11) goto LAB_00988de6;
        *(undefined *)(iVar5 + uVar11) = (&UNK_00cde343)[bVar1 >> 4];
        if (uVar6 <= uVar11 + 1) break;
        *(undefined *)(uVar11 + 1 + iVar5) = (&UNK_00cde343)[bVar1 & 0xf];
        iVar10 = iVar10 + 1;
        uVar11 = uVar11 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988de6;
      func_0x00465340(uVar11 + 1,iVar10,uVar6);
      iVar10 = extraout_RBX_00;
      uVar11 = extraout_RDI_00;
LAB_00988de6:
      *(undefined8 *)((int)register0x00000020 + -0x108) = 0x988df1;
      func_0x00465340(uVar11,iVar10,uVar6);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x100);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_01;
    }
    *(int *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x988e06;
    func_0x00462c60();
    param_1 = *(int *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
  } while( true );
}

