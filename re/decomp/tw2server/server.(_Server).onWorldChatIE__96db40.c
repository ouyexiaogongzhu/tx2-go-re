
void func_96db40(undefined8 param_1,undefined8 param_2,int param_3)

{
  undefined4 *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  char cVar5;
  undefined8 uVar6;
  undefined8 extraout_RAX;
  int extraout_RCX;
  int iVar7;
  int iVar8;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined1 *unaff_RBP;
  int iVar9;
  undefined *puVar10;
  uint uVar11;
  uint extraout_R9;
  uint uVar12;
  undefined4 uVar13;
  int unaff_R14;
  bool bVar14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar15 [16];
  
  do {
    auVar15._8_8_ = param_2;
    auVar15._0_8_ = param_1;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x98)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      puVar1 = *(undefined4 **)(param_3 + 0x10);
      iVar9 = *(int *)(param_3 + 0x18);
      if (iVar9 < 5) {
        uVar11 = 0;
        iVar7 = 0;
        iVar8 = 0;
        bVar14 = false;
        uVar13 = 0;
        goto LAB_0096dbe3;
      }
      uVar11 = (uint)*(byte *)(puVar1 + 1);
      if (iVar9 + -5 < (int)uVar11) {
        uVar11 = 0;
        iVar7 = 0;
        iVar8 = 0;
        bVar14 = false;
        uVar13 = 0;
LAB_0096dbe3:
        *(undefined8 *)((int)register0x00000020 + 8) = param_1;
        if (!bVar14) {
          *(int *)((int)register0x00000020 + 0x18) = param_3;
          *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e06e;
          uVar6 = func_0x0040ab00(iVar9);
          *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e0a6;
          auVar15 = func_0x004cc9c0(&UNK_00d2bb1f,0x51,
                                    (undefined1 *)((int)register0x00000020 + -0x98),1,1);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e0c5;
          func_0x00530e00(uVar6,auVar15._0_8_,auVar15._8_8_);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          iVar9 = *(int *)((int)register0x00000020 + 0x18);
          uVar2 = *(undefined8 *)(iVar9 + 0x10);
          uVar3 = *(undefined8 *)(iVar9 + 0x18);
          uVar4 = *(undefined8 *)(iVar9 + 0x20);
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e0f5;
          func_0x00531180(uVar6,&UNK_00cd61b2,10,uVar2,uVar3,uVar4);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
        *(uint *)((int)register0x00000020 + -200) = uVar11;
        *(int *)((int)register0x00000020 + -0xa0) = iVar8;
        *(int *)((int)register0x00000020 + -0xc0) = iVar7;
        *(undefined4 *)((int)register0x00000020 + -0xdc) = uVar13;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dc1e;
        auVar15 = func_0x007663c0(iVar8,uVar11,iVar7);
        *(int *)((int)register0x00000020 + -0xb8) = auVar15._0_8_;
        *(int *)((int)register0x00000020 + -0xd8) = auVar15._8_8_;
        iVar9 = *(int *)(*(int *)((int)register0x00000020 + 0x10) + 0x50);
        puVar10 = *(undefined **)(*(int *)((int)register0x00000020 + 0x10) + 0x48);
        *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
        bVar14 = iVar9 == 0;
        if (bVar14) {
          iVar9 = 1;
        }
        *(int *)((int)register0x00000020 + -0xd0) = iVar9;
        if (bVar14) {
          puVar10 = &UNK_00cd071f;
        }
        *(undefined **)((int)register0x00000020 + -0xa8) = puVar10;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dc77;
        uVar6 = func_0x0040ab80(puVar10,iVar9);
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dc9d;
        uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xb8),
                                *(undefined8 *)((int)register0x00000020 + -0xd8));
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dcdd;
        func_0x00af6e20(*(undefined8 *)((int)register0x00000020 + 8),&UNK_00cec092,0x16,
                        (undefined1 *)((int)register0x00000020 + -0x88),2,2);
        *(undefined1 **)((int)register0x00000020 + -0x128) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dcf8;
        func_0x0046562b();
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xb8);
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dd10;
        uVar6 = func_0x0040ab00(uVar6);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dd36;
        uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xa8),
                                *(undefined8 *)((int)register0x00000020 + -0xd0));
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dd56;
        uVar6 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0xdc));
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42e20;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dd77;
        uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -200));
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dd9d;
        uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xb8),
                                *(undefined8 *)((int)register0x00000020 + -0xd8));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96ddc8;
        uVar6 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + -0xa0),
                                *(undefined8 *)((int)register0x00000020 + -200),
                                *(undefined8 *)((int)register0x00000020 + -0xc0));
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c40180;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96de05;
        auVar15 = func_0x004cc9c0(&UNK_00d348cd,0x5b,(undefined1 *)((int)register0x00000020 + -0x68)
                                  ,6,6);
        uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96de1e;
        func_0x00530e00(uVar6,auVar15._0_8_,auVar15._8_8_);
        if (DAT_01974629 != '\0') {
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dff8;
          uVar6 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar6,uVar2);
          if (extraout_BL == '\0') {
            uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e045;
            func_0x00530e00(uVar6,&UNK_00d2779c,0x4d);
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e025;
            func_0x0096b020(*(undefined8 *)((int)register0x00000020 + 8),uVar6,
                            *(undefined8 *)((int)register0x00000020 + -0xa0),
                            *(undefined8 *)((int)register0x00000020 + -200),
                            *(undefined8 *)((int)register0x00000020 + -0xc0),
                            *(undefined8 *)((int)register0x00000020 + -0xb8),
                            *(undefined8 *)((int)register0x00000020 + -0xd8));
          }
          return;
        }
        if ((DAT_01974611 == 0) || (DAT_01974628 == 0)) {
          *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
          *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c40d60;
          *(undefined **)((int)register0x00000020 + -0x80) =
               &runtime_staticuint64s + (uint)DAT_01974611 * 8;
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c40d60;
          *(undefined **)((int)register0x00000020 + -0x70) =
               &runtime_staticuint64s + (uint)DAT_01974628 * 8;
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dfac;
          auVar15 = func_0x004cc9c0(&UNK_00d2e330,0x54,
                                    (undefined1 *)((int)register0x00000020 + -0x88),2,2);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96dfc5;
          func_0x00530e00(uVar6,auVar15._0_8_,auVar15._8_8_);
          return;
        }
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        if (*(int *)(*(int *)((int)register0x00000020 + 0x10) + 200) == 0) {
          iVar9 = 0;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96de76;
          auVar15 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar6);
          iVar9 = 0;
          if ((auVar15._8_8_ & 0xff) != 0) {
            iVar9 = auVar15._0_8_;
          }
        }
        if (iVar9 == 0) {
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96df25;
          func_0x00530e00(uVar6,&UNK_00d247ab,0x4a);
          return;
        }
        *(int *)((int)register0x00000020 + -0xb0) = iVar9;
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96deb8;
        cVar5 = func_0x0096e160(*(undefined8 *)((int)register0x00000020 + 8),iVar9,
                                *(undefined8 *)((int)register0x00000020 + -0xb8),
                                *(undefined8 *)((int)register0x00000020 + -0xd8),
                                *(undefined8 *)((int)register0x00000020 + -0xa0),
                                *(undefined8 *)((int)register0x00000020 + -200),
                                *(undefined8 *)((int)register0x00000020 + -0xc0));
        if (cVar5 == '\0') {
          *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96def7;
          func_0x0096e440(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + -0xb0),
                          *(undefined8 *)((int)register0x00000020 + -0xb8),
                          *(undefined8 *)((int)register0x00000020 + -0xd8),
                          *(undefined8 *)((int)register0x00000020 + -0xa0),
                          *(undefined8 *)((int)register0x00000020 + -200),
                          *(undefined8 *)((int)register0x00000020 + -0xc0));
          return;
        }
        return;
      }
      uVar12 = uVar11 + 5;
      uVar13 = *puVar1;
      if (uVar12 <= *(uint *)(param_3 + 0x20)) {
        if (4 < uVar12) {
          iVar7 = *(uint *)(param_3 + 0x20) - 5;
          iVar8 = (uint)((dword)(-iVar7 >> 0x3f) & 5) + (int)puVar1;
          bVar14 = true;
          goto LAB_0096dbe3;
        }
        *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e112;
        auVar15 = func_0x00465400(5,param_2,uVar12);
        uVar12 = extraout_R9;
      }
      *(undefined8 *)((int)register0x00000020 + -0x120) = 0x96e11a;
      func_0x004653c0(auVar15._0_8_,auVar15._8_8_,uVar12);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x118);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x96e12f;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
  } while( true );
}

