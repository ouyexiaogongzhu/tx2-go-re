
void func_b4bfa0(undefined8 param_1,int param_2,int param_3,byte *param_4,int param_5,int param_6)

{
  byte bVar1;
  undefined8 uVar2;
  bool bVar3;
  int iVar4;
  int extraout_RAX;
  int extraout_RAX_00;
  undefined8 uVar5;
  undefined8 extraout_RAX_01;
  int iVar6;
  int extraout_RCX;
  int extraout_RCX_00;
  int extraout_RCX_01;
  int iVar7;
  undefined *puVar8;
  uint uVar9;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int iVar10;
  int extraout_RBX_03;
  int extraout_RBX_04;
  undefined1 *unaff_RBP;
  int extraout_RSI;
  int extraout_RSI_00;
  int extraout_RSI_01;
  uint extraout_RDI;
  uint extraout_RDI_00;
  uint extraout_RDI_01;
  uint extraout_RDI_02;
  uint uVar11;
  uint extraout_RDI_03;
  byte *extraout_RDI_04;
  int extraout_R8;
  undefined1 extraout_R9B;
  undefined1 uVar12;
  uint extraout_R9;
  uint uVar13;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar14 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0xc0)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 0x28) = param_5;
      *(byte **)((int)register0x00000020 + 0x20) = param_4;
      *(int *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      if (param_2 == 0) {
        iVar4 = 0;
        iVar6 = 0;
      }
      else {
        *(int *)((int)register0x00000020 + 0x10) = param_2;
        *(int *)((int)register0x00000020 + 0x30) = param_6;
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c00b;
        auVar14 = func_0x00af80a0();
        iVar6 = *(int *)((int)register0x00000020 + 0x10);
        for (iVar7 = 0; iVar7 < auVar14._8_8_; iVar7 = iVar7 + 1) {
          iVar4 = *(int *)(auVar14._0_8_ + iVar7 * 8);
          if (*(int *)(iVar4 + 0x10) == iVar6) {
            param_1 = *(undefined8 *)((int)register0x00000020 + 8);
            param_5 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(byte **)((int)register0x00000020 + 0x20);
            param_6 = *(int *)((int)register0x00000020 + 0x30);
            param_3 = *(int *)((int)register0x00000020 + 0x18);
            goto LAB_00b4c084;
          }
        }
        param_1 = *(undefined8 *)((int)register0x00000020 + 8);
        param_5 = *(int *)((int)register0x00000020 + 0x28);
        param_4 = *(byte **)((int)register0x00000020 + 0x20);
        param_6 = *(int *)((int)register0x00000020 + 0x30);
        iVar4 = 0;
        param_3 = *(int *)((int)register0x00000020 + 0x18);
      }
LAB_00b4c084:
      if (iVar4 == 0) {
        if (iVar6 == 0) {
          uVar5 = 5;
          puVar8 = &UNK_00cd1a13;
        }
        else {
          puVar8 = *(undefined **)(iVar6 + 0xc0);
          uVar5 = *(undefined8 *)(iVar6 + 200);
        }
        *(undefined8 *)((int)register0x00000020 + -0xe8) = uVar5;
        *(undefined **)((int)register0x00000020 + -0xa8) = puVar8;
        *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c7e8;
        uVar5 = func_0x0040ab00(param_3);
        *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x90) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c811;
        uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xa8),
                                *(undefined8 *)((int)register0x00000020 + -0xe8));
        *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x80) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c849;
        auVar14 = func_0x004cc9c0(&UNK_00d143b8,0x36,(undefined1 *)((int)register0x00000020 + -0x98)
                                  ,2,2);
        uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c868;
        func_0x00530e00(uVar5,auVar14._0_8_,auVar14._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0xa0) = iVar4;
      if (0x11 < param_3) {
        if (param_3 < 0x14) {
          if (param_3 != 0x12) {
            if (param_5 == 0) {
              *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
              uVar5 = *(undefined8 *)(iVar4 + 0x50);
              uVar2 = *(undefined8 *)(iVar4 + 0x58);
              *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c445;
              uVar5 = func_0x0040ab80(uVar5,uVar2);
              *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x90) = uVar5;
              *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c469;
              uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x28));
              *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x80) = uVar5;
              *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c4a5;
              auVar14 = func_0x004cc9c0(&UNK_00d1a1f9,0x3d,
                                        (undefined1 *)((int)register0x00000020 + -0x98),2,2);
              uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c4c5;
              func_0x00530e00(uVar5,auVar14._0_8_,auVar14._8_8_);
              return;
            }
            bVar1 = param_4[param_5 + -1];
            *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c4df;
            func_0x00b4cfe0(param_1,0xb,iVar4,0,0,bVar1);
            return;
          }
          if (param_5 == 0) {
            bVar3 = false;
            auVar14 = ZEXT816(0);
            iVar6 = 0;
          }
          else if ((param_5 < 5) || ((uint)param_4[4] != param_5 - 5U)) {
            if ((uint)*param_4 == param_5 - 1U) {
              *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c33e;
              auVar14 = func_0x0044ee40(0,param_4 + ((dword)(-(param_6 + -1) >> 0x3f) & 1));
              iVar6 = *(int *)((int)register0x00000020 + 0x28);
              param_4 = *(byte **)((int)register0x00000020 + 0x20);
              iVar4 = *(int *)((int)register0x00000020 + -0xa0);
              bVar3 = true;
              param_1 = *(undefined8 *)((int)register0x00000020 + 8);
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c375;
              auVar14 = func_0x0044ee40(0,param_4,param_5);
              iVar6 = *(int *)((int)register0x00000020 + 0x28);
              param_4 = *(byte **)((int)register0x00000020 + 0x20);
              iVar4 = *(int *)((int)register0x00000020 + -0xa0);
              bVar3 = true;
              param_1 = *(undefined8 *)((int)register0x00000020 + 8);
            }
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c2ec;
            auVar14 = func_0x0044ee40(0,param_4 + ((dword)(-(param_6 + -5) >> 0x3f) & 5));
            iVar6 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(byte **)((int)register0x00000020 + 0x20);
            iVar4 = *(int *)((int)register0x00000020 + -0xa0);
            bVar3 = true;
            param_1 = *(undefined8 *)((int)register0x00000020 + 8);
          }
          if (!bVar3) {
            if (0x18 < iVar6) {
              iVar6 = 0x18;
            }
            *(int *)((int)register0x00000020 + -0xd8) = iVar6;
            iVar6 = iVar6 << 1;
            *(int *)((int)register0x00000020 + -200) = iVar6;
            *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c3d3;
            iVar4 = func_0x0044af40(&UNK_00c42ea0,iVar6,iVar6,param_4);
            iVar6 = *(int *)((int)register0x00000020 + -0xd8);
            uVar9 = *(uint *)((int)register0x00000020 + -200);
            iVar7 = *(int *)((int)register0x00000020 + 0x20);
            iVar10 = 0;
            uVar11 = 0;
            goto LAB_00b4c9f1;
          }
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c405;
          func_0x00b4cfe0(param_1,10,iVar4,auVar14._0_8_,auVar14._8_8_,0);
          return;
        }
        if (param_3 == 0x14) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c799;
          func_0x00b4cfe0(param_1,6,iVar4,0,0,0);
          return;
        }
        if (param_3 == 0x15) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c77e;
          func_0x00b4cfe0(param_1,7,iVar4,0,0,0);
          return;
        }
        if (param_3 != 0x16) {
LAB_00b4c66a:
          *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
          uVar5 = *(undefined8 *)(iVar4 + 0x50);
          uVar2 = *(undefined8 *)(iVar4 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c69b;
          uVar5 = func_0x0040ab80(uVar5,uVar2);
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c6bf;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x18));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c6e7;
          uVar5 = func_0x0040ab00(*(int *)((int)register0x00000020 + 0x18) + 0x3d);
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c70b;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x28));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c745;
          auVar14 = func_0x004cc9c0(&UNK_00d51008,0x93,
                                    (undefined1 *)((int)register0x00000020 + -0x48),4,4);
          uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c765;
          func_0x00530e00(uVar5,auVar14._0_8_,auVar14._8_8_);
          return;
        }
        if (param_5 == 0) {
          bVar3 = false;
          auVar14 = ZEXT816(0);
          iVar6 = 0;
        }
        else if ((param_5 < 5) || ((uint)param_4[4] != param_5 - 5U)) {
          if ((uint)*param_4 == param_5 - 1U) {
            *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c59e;
            auVar14 = func_0x0044ee40(0,param_4 + ((dword)(-(param_6 + -1) >> 0x3f) & 1));
            iVar6 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(byte **)((int)register0x00000020 + 0x20);
            iVar4 = *(int *)((int)register0x00000020 + -0xa0);
            bVar3 = true;
            param_1 = *(undefined8 *)((int)register0x00000020 + 8);
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c5d5;
            auVar14 = func_0x0044ee40(0,param_4,param_5);
            iVar6 = *(int *)((int)register0x00000020 + 0x28);
            param_4 = *(byte **)((int)register0x00000020 + 0x20);
            iVar4 = *(int *)((int)register0x00000020 + -0xa0);
            bVar3 = true;
            param_1 = *(undefined8 *)((int)register0x00000020 + 8);
          }
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c54c;
          auVar14 = func_0x0044ee40(0,param_4 + ((dword)(-(param_6 + -5) >> 0x3f) & 5));
          iVar6 = *(int *)((int)register0x00000020 + 0x28);
          param_4 = *(byte **)((int)register0x00000020 + 0x20);
          iVar4 = *(int *)((int)register0x00000020 + -0xa0);
          bVar3 = true;
          param_1 = *(undefined8 *)((int)register0x00000020 + 8);
        }
        if (bVar3) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c665;
          func_0x00b4cfe0(param_1,9,iVar4,auVar14._0_8_,auVar14._8_8_,0);
          return;
        }
        if (0x18 < iVar6) {
          iVar6 = 0x18;
        }
        *(int *)((int)register0x00000020 + -0xe0) = iVar6;
        iVar6 = iVar6 << 1;
        *(int *)((int)register0x00000020 + -200) = iVar6;
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c633;
        iVar10 = func_0x0044af40(&UNK_00c42ea0,iVar6,iVar6,param_4);
        iVar6 = *(int *)((int)register0x00000020 + -0xe0);
        uVar9 = *(uint *)((int)register0x00000020 + -200);
        iVar7 = *(int *)((int)register0x00000020 + 0x20);
        iVar4 = 0;
        uVar11 = 0;
        break;
      }
      if (param_3 < 2) {
        if (param_3 == 0) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c28d;
          func_0x00b4cd00(param_1,iVar4,3);
          return;
        }
        if (param_3 == 1) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c26e;
          func_0x00b4cd00(param_1,iVar4,4);
          return;
        }
        goto LAB_00b4c66a;
      }
      if (param_3 == 2) {
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c23f;
        func_0x00b4cd00(param_1,iVar4,5);
        return;
      }
      if (param_3 != 0x11) goto LAB_00b4c66a;
      if (param_5 == 0) {
        bVar3 = false;
        auVar14 = ZEXT816(0);
        iVar6 = 0;
      }
      else if ((param_5 < 5) || ((uint)param_4[4] != param_5 - 5U)) {
        if ((uint)*param_4 == param_5 - 1U) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c150;
          auVar14 = func_0x0044ee40(0,param_4 + ((dword)(-(param_6 + -1) >> 0x3f) & 1));
          iVar6 = *(int *)((int)register0x00000020 + 0x28);
          param_4 = *(byte **)((int)register0x00000020 + 0x20);
          iVar4 = *(int *)((int)register0x00000020 + -0xa0);
          bVar3 = true;
          param_1 = *(undefined8 *)((int)register0x00000020 + 8);
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c187;
          auVar14 = func_0x0044ee40(0,param_4,param_5);
          iVar6 = *(int *)((int)register0x00000020 + 0x28);
          param_4 = *(byte **)((int)register0x00000020 + 0x20);
          iVar4 = *(int *)((int)register0x00000020 + -0xa0);
          bVar3 = true;
          param_1 = *(undefined8 *)((int)register0x00000020 + 8);
        }
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c0fe;
        auVar14 = func_0x0044ee40(0,param_4 + ((dword)(-(param_6 + -5) >> 0x3f) & 5));
        iVar6 = *(int *)((int)register0x00000020 + 0x28);
        param_4 = *(byte **)((int)register0x00000020 + 0x20);
        iVar4 = *(int *)((int)register0x00000020 + -0xa0);
        bVar3 = true;
        param_1 = *(undefined8 *)((int)register0x00000020 + 8);
      }
      if (bVar3) {
        *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c21b;
        func_0x00b4cfe0(param_1,8,iVar4,auVar14._0_8_,auVar14._8_8_,0);
        return;
      }
      if (0x18 < iVar6) {
        iVar6 = 0x18;
      }
      *(int *)((int)register0x00000020 + -0xd0) = iVar6;
      iVar6 = iVar6 << 1;
      *(int *)((int)register0x00000020 + -200) = iVar6;
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c1e5;
      iVar4 = func_0x0044af40(&UNK_00c42ea0,iVar6,iVar6,param_4);
      iVar6 = *(int *)((int)register0x00000020 + -0xd0);
      uVar9 = *(uint *)((int)register0x00000020 + -200);
      iVar7 = *(int *)((int)register0x00000020 + 0x20);
      iVar10 = 0;
      uVar11 = 0;
      while( true ) {
        if (iVar6 <= iVar10) {
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cba5;
          auVar14 = func_0x0044ee40(0,iVar4,uVar9);
          *(int *)((int)register0x00000020 + -0xb0) = auVar14._0_8_;
          *(int *)((int)register0x00000020 + -0xf0) = auVar14._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xa0) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xa0) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cbe8;
          uVar5 = func_0x0040ab80(uVar5,uVar2);
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x70) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cc0c;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x28));
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cc35;
          uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xb0),
                                  *(undefined8 *)((int)register0x00000020 + -0xf0));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cc6d;
          auVar14 = func_0x004cc9c0(&UNK_00d2867b,0x4e,
                                    (undefined1 *)((int)register0x00000020 + -0x78),3,3);
          uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cc86;
          func_0x00530e00(uVar5,auVar14._0_8_,auVar14._8_8_);
          return;
        }
        bVar1 = *(byte *)(iVar7 + iVar10);
        if (uVar9 <= uVar11) goto LAB_00b4cc96;
        *(undefined *)(iVar4 + uVar11) = (&UNK_00cde343)[bVar1 >> 4];
        uVar12 = (&UNK_00cde343)[bVar1 & 0xf];
        if (uVar9 <= uVar11 + 1) break;
LAB_00b4cb45:
        *(undefined1 *)(uVar11 + 1 + iVar4) = uVar12;
        iVar10 = iVar10 + 1;
        uVar11 = uVar11 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cc96;
      func_0x00465340(uVar11 + 1,iVar10,uVar9);
      iVar10 = extraout_RBX_03;
      uVar11 = extraout_RDI_03;
LAB_00b4cc96:
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cca5;
      func_0x00465340(uVar11,iVar10,uVar9);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x140);
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_04;
      param_5 = extraout_RSI_01;
      param_4 = extraout_RDI_04;
      param_6 = extraout_R8;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(int *)((int)register0x00000020 + 0x18) = param_3;
    *(byte **)((int)register0x00000020 + 0x20) = param_4;
    *(int *)((int)register0x00000020 + 0x28) = param_5;
    *(int *)((int)register0x00000020 + 0x30) = param_6;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xb4ccc9;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(int *)((int)register0x00000020 + 0x18);
    param_4 = *(byte **)((int)register0x00000020 + 0x20);
    param_5 = *(int *)((int)register0x00000020 + 0x28);
    param_6 = *(int *)((int)register0x00000020 + 0x30);
  } while( true );
LAB_00b4c894:
  if (iVar6 <= iVar4) {
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c8e6;
    auVar14 = func_0x0044ee40(0,iVar10,uVar9);
    *(int *)((int)register0x00000020 + -0xc0) = auVar14._0_8_;
    *(int *)((int)register0x00000020 + -0x100) = auVar14._8_8_;
    *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
    *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
    uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xa0) + 0x50);
    uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xa0) + 0x58);
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c929;
    uVar5 = func_0x0040ab80(uVar5,uVar2);
    *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x70) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c94d;
    uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x28));
    *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
    *(undefined8 *)((int)register0x00000020 + -0x60) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c976;
    uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xc0),
                            *(undefined8 *)((int)register0x00000020 + -0x100));
    *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
    *(undefined8 *)((int)register0x00000020 + -0x50) = uVar5;
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c9ae;
    auVar14 = func_0x004cc9c0(&UNK_00d2659d,0x4c,(undefined1 *)((int)register0x00000020 + -0x78),3,3
                             );
    uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c9c7;
    func_0x00530e00(uVar5,auVar14._0_8_,auVar14._8_8_);
    return;
  }
  bVar1 = *(byte *)(iVar7 + iVar4);
  if (uVar9 <= uVar11) {
LAB_00b4c9d7:
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c9e5;
    func_0x00465340(uVar11,iVar4,uVar9);
    iVar4 = extraout_RAX;
    iVar6 = extraout_RCX;
    iVar10 = extraout_RBX_00;
    iVar7 = extraout_RSI;
    uVar11 = extraout_RDI_00;
    uVar13 = extraout_R9;
    goto LAB_00b4c9e5;
  }
  *(undefined *)(iVar10 + uVar11) = (&UNK_00cde343)[bVar1 >> 4];
  if (uVar9 <= uVar11 + 1) {
    *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4c9d7;
    func_0x00465340(uVar11 + 1,iVar4,uVar9);
    iVar4 = extraout_RBX;
    uVar11 = extraout_RDI;
    goto LAB_00b4c9d7;
  }
  *(undefined *)(uVar11 + 1 + iVar10) = (&UNK_00cde343)[bVar1 & 0xf];
  iVar4 = iVar4 + 1;
  uVar11 = uVar11 + 2;
  goto LAB_00b4c894;
  while( true ) {
    *(undefined *)(iVar4 + uVar11) = (&UNK_00cde343)[bVar1 >> 4];
    uVar13 = (uint)(byte)(&UNK_00cde343)[bVar1 & 0xf];
    if (uVar9 <= uVar11 + 1) break;
LAB_00b4c9e5:
    *(char *)(uVar11 + 1 + iVar4) = (char)uVar13;
    iVar10 = iVar10 + 1;
    uVar11 = uVar11 + 2;
LAB_00b4c9f1:
    if (iVar6 <= iVar10) {
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4ca45;
      auVar14 = func_0x0044ee40(0,iVar4,uVar9);
      *(int *)((int)register0x00000020 + -0xb8) = auVar14._0_8_;
      *(int *)((int)register0x00000020 + -0xf8) = auVar14._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
      uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xa0) + 0x50);
      uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0xa0) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4ca88;
      uVar5 = func_0x0040ab80(uVar5,uVar2);
      *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x70) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4caac;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + 0x28));
      *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x60) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cad5;
      uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xb8),
                              *(undefined8 *)((int)register0x00000020 + -0xf8));
      *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x50) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cb0d;
      auVar14 = func_0x004cc9c0(&UNK_00d29716,0x4f,(undefined1 *)((int)register0x00000020 + -0x78),3
                                ,3);
      uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cb26;
      func_0x00530e00(uVar5,auVar14._0_8_,auVar14._8_8_);
      return;
    }
    bVar1 = *(byte *)(iVar7 + iVar10);
    if (uVar9 <= uVar11) goto LAB_00b4cb36;
  }
  *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cb36;
  func_0x00465340(uVar11 + 1,iVar10,uVar9);
  iVar10 = extraout_RBX_01;
  uVar11 = extraout_RDI_01;
LAB_00b4cb36:
  *(undefined8 *)((int)register0x00000020 + -0x148) = 0xb4cb45;
  func_0x00465340(uVar11,iVar10,uVar9);
  iVar4 = extraout_RAX_00;
  iVar6 = extraout_RCX_00;
  iVar10 = extraout_RBX_02;
  iVar7 = extraout_RSI_00;
  uVar11 = extraout_RDI_02;
  uVar12 = extraout_R9B;
  goto LAB_00b4cb45;
}

