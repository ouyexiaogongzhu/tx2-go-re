
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_956000(undefined8 param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  undefined8 uVar4;
  undefined *puVar5;
  undefined1 *puVar6;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RAX_04;
  undefined8 extraout_RAX_05;
  undefined8 extraout_RAX_06;
  undefined8 *puVar7;
  undefined8 extraout_RAX_07;
  int extraout_RCX;
  uint uVar8;
  undefined8 extraout_RCX_00;
  int extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 extraout_RCX_05;
  undefined8 extraout_RCX_06;
  undefined8 extraout_RCX_07;
  undefined8 extraout_RCX_08;
  int extraout_RCX_09;
  char cVar9;
  int iVar10;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  undefined8 extraout_RBX_06;
  undefined8 extraout_RBX_07;
  int extraout_RBX_08;
  int extraout_RBX_09;
  undefined1 *unaff_RBP;
  undefined8 uVar11;
  undefined8 uVar12;
  int iVar13;
  undefined8 *extraout_RDI;
  int iVar14;
  undefined8 uVar15;
  undefined4 uVar16;
  sdword *psVar17;
  uint extraout_R9;
  uint uVar18;
  uint extraout_R9_00;
  undefined1 uVar19;
  uint extraout_R11;
  int unaff_R14;
  bool bVar20;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  
  do {
    auVar21._8_8_ = param_2;
    auVar21._0_8_ = param_1;
    puVar6 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x230)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      iVar14 = *(int *)(param_3 + 0x18);
      if (iVar14 < 5) {
        bVar20 = false;
        iVar13 = 0;
        uVar8 = 0;
        iVar10 = 0;
LAB_00956092:
        *(int *)((int)register0x00000020 + 0x18) = param_3;
        *(int *)((int)register0x00000020 + 0x10) = param_2;
        *(undefined8 *)((int)register0x00000020 + 8) = param_1;
        if (bVar20) {
          *(undefined8 *)((int)register0x00000020 + -0x1e0) = *(undefined8 *)(param_2 + 0x50);
          *(undefined8 *)((int)register0x00000020 + -0x110) = *(undefined8 *)(param_2 + 0x48);
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9560d9;
          auVar21 = func_0x007663c0(iVar10,uVar8,iVar13);
          *(int *)((int)register0x00000020 + -0x118) = auVar21._0_8_;
          *(int *)((int)register0x00000020 + -0x1e8) = auVar21._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
          iVar14 = *(int *)((int)register0x00000020 + -0x1e0);
          iVar13 = 1;
          if (iVar14 != 0) {
            iVar13 = iVar14;
          }
          puVar5 = &UNK_00cd071f;
          if (iVar14 != 0) {
            puVar5 = *(undefined **)((int)register0x00000020 + -0x110);
          }
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95612d;
          uVar4 = func_0x0040ab80(puVar5,iVar13);
          *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956159;
          uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x118),
                                  *(undefined8 *)((int)register0x00000020 + -0x1e8));
          *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956199;
          func_0x00af6e20(*(undefined8 *)((int)register0x00000020 + 8),&UNK_00ce7b89,0x14,
                          (undefined1 *)((int)register0x00000020 + -0xf8),2,2);
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9561ac;
          uVar4 = func_0x0040ab00(iVar14);
          *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x100) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9561ec;
          func_0x00af6e20(*(undefined8 *)((int)register0x00000020 + 8),&UNK_00d0bbfb,0x2d,
                          (undefined1 *)((int)register0x00000020 + -0x108),1,1);
        }
        if ((DAT_019745f8 == '\0') && (DAT_01974611 == '\0')) {
          return;
        }
        iVar14 = *(int *)((int)register0x00000020 + 0x18);
        puVar1 = *(undefined4 **)(iVar14 + 0x10);
        if (*(int *)(iVar14 + 0x18) < 5) {
          uVar8 = 0;
          iVar14 = 0;
          iVar13 = 0;
          bVar20 = false;
          uVar16 = 0;
LAB_0095628c:
          if (!bVar20) {
            *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9568ff;
            uVar4 = func_0x0040ab00();
            *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x100) = uVar4;
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956937;
            auVar21 = func_0x004cc9c0(&UNK_00d256d5,0x4b,
                                      (undefined1 *)((int)register0x00000020 + -0x108),1,1);
            uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956956;
            func_0x00530e00(uVar4,auVar21._0_8_,auVar21._8_8_);
            uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
            iVar14 = *(int *)((int)register0x00000020 + 0x18);
            uVar11 = *(undefined8 *)(iVar14 + 0x10);
            uVar12 = *(undefined8 *)(iVar14 + 0x18);
            uVar15 = *(undefined8 *)(iVar14 + 0x20);
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956986;
            func_0x00531180(uVar4,&UNK_00cd61b2,10,uVar11,uVar12,uVar15);
            return;
          }
          *(int *)((int)register0x00000020 + -0x208) = iVar14;
          *(uint *)((int)register0x00000020 + -0x210) = uVar8;
          *(int *)((int)register0x00000020 + -0x158) = iVar13;
          *(undefined4 *)((int)register0x00000020 + -0x26c) = uVar16;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9562bf;
          auVar21 = func_0x007663c0(iVar13,uVar8,iVar14);
          *(int *)((int)register0x00000020 + -0x198) = auVar21._0_8_;
          *(int *)((int)register0x00000020 + -0x268) = auVar21._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9562e7;
          cVar3 = func_0x00986860(*(undefined8 *)((int)register0x00000020 + 8),
                                  *(undefined8 *)((int)register0x00000020 + 0x10),auVar21._0_8_,
                                  auVar21._8_8_);
          if (cVar3 != '\0') {
            return;
          }
          *(undefined8 *)((int)register0x00000020 + -0x1e0) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x50);
          *(undefined8 *)((int)register0x00000020 + -0x110) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x48);
          *(undefined1 **)((int)register0x00000020 + -0x2c0) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95632f;
          func_0x0046562b();
          unaff_RBP = *(undefined1 **)((int)register0x00000020 + -0x2c0);
          uVar4 = *(undefined8 *)(extraout_RCX + 0xb8);
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95633f;
          uVar4 = func_0x0040ab00(uVar4);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar4;
          iVar14 = *(int *)((int)register0x00000020 + -0x1e0);
          iVar13 = 1;
          if (iVar14 != 0) {
            iVar13 = iVar14;
          }
          puVar5 = &UNK_00cd071f;
          if (iVar14 != 0) {
            puVar5 = *(undefined **)((int)register0x00000020 + -0x110);
          }
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956385;
          uVar4 = func_0x0040ab80(puVar5,iVar13);
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9563a5;
          uVar4 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x26c));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42e20;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9563c9;
          uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x210));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9563f2;
          uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x198),
                                  *(undefined8 *)((int)register0x00000020 + -0x268));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956426;
          uVar4 = func_0x0040ac20(*(undefined8 *)((int)register0x00000020 + -0x158),
                                  *(undefined8 *)((int)register0x00000020 + -0x210),
                                  *(undefined8 *)((int)register0x00000020 + -0x208));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c40180;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar4;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95645e;
          auVar21 = func_0x004cc9c0(&UNK_00d279b7,0x4d,
                                    (undefined1 *)((int)register0x00000020 + -0x68),6,6);
          uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95647d;
          func_0x00530e00(uVar4,auVar21._0_8_,auVar21._8_8_);
          iVar13 = *(int *)((int)register0x00000020 + 0x10);
          iVar14 = *(int *)(iVar13 + 200);
          *(int *)((int)register0x00000020 + -0x260) = iVar14;
          uVar4 = *(undefined8 *)(iVar13 + 0xc0);
          *(undefined8 *)((int)register0x00000020 + -400) = uVar4;
          if (iVar14 == 0) {
            iVar14 = 0;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9564b9;
            iVar14 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar4,iVar14);
            if (extraout_BL == '\0') {
              iVar14 = 0;
            }
            iVar13 = *(int *)((int)register0x00000020 + 0x10);
            uVar4 = *(undefined8 *)((int)register0x00000020 + -400);
          }
          if (iVar14 == 0) {
            uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9568d1;
            func_0x00530e00(uVar4,&UNK_00d1f65f,0x44);
            return;
          }
          if (DAT_01974629 != '\0') {
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9568a5;
            func_0x0096b020(*(undefined8 *)((int)register0x00000020 + 8),iVar14,
                            *(undefined8 *)((int)register0x00000020 + -0x158),
                            *(undefined8 *)((int)register0x00000020 + -0x210),
                            *(undefined8 *)((int)register0x00000020 + -0x208),
                            *(undefined8 *)((int)register0x00000020 + -0x198),
                            *(undefined8 *)((int)register0x00000020 + -0x268));
            return;
          }
          *(int *)((int)register0x00000020 + -0x188) = iVar14;
          if (DAT_01974611 != '\0') {
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956530;
            func_0x00955340(*(undefined8 *)((int)register0x00000020 + 8),iVar14,
                            *(undefined8 *)((int)register0x00000020 + -0x198),
                            *(undefined8 *)((int)register0x00000020 + -0x268),
                            *(undefined8 *)((int)register0x00000020 + -0x158),
                            *(undefined8 *)((int)register0x00000020 + -0x210),
                            *(undefined8 *)((int)register0x00000020 + -0x208));
            iVar14 = *(int *)((int)register0x00000020 + -0x188);
            iVar13 = *(int *)((int)register0x00000020 + 0x10);
            uVar4 = *(undefined8 *)((int)register0x00000020 + -400);
          }
          if (DAT_01974611 != '\0') {
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956573;
            func_0x0099b400(*(undefined8 *)((int)register0x00000020 + 8),iVar14,
                            *(undefined8 *)((int)register0x00000020 + -0x198),
                            *(undefined8 *)((int)register0x00000020 + -0x268));
            iVar14 = *(int *)((int)register0x00000020 + -0x188);
            iVar13 = *(int *)((int)register0x00000020 + 0x10);
            uVar4 = *(undefined8 *)((int)register0x00000020 + -400);
          }
          if (DAT_019745f8 == '\0') {
            return;
          }
          if (((_DAT_01974608 == 6) && (*_DAT_01974600 == 0x61647075)) &&
             ((short)_DAT_01974600[1] == 0x6574)) {
            bVar20 = true;
          }
          else if (_DAT_01974608 == 4) {
            bVar20 = *_DAT_01974600 == 0x68746f62;
          }
          else {
            bVar20 = false;
          }
          if (((_DAT_01974608 == 6) && (*_DAT_01974600 == 0x65726964)) &&
             ((short)_DAT_01974600[1] == 0x7463)) {
            cVar3 = true;
          }
          else if (_DAT_01974608 == 4) {
            cVar3 = *_DAT_01974600 == 0x68746f62;
          }
          else {
            cVar3 = false;
          }
          *(bool *)((int)register0x00000020 + -0x26e) = bVar20;
          *(char *)((int)register0x00000020 + -0x26d) = cVar3;
          *(int *)((int)register0x00000020 + -0x218) = _DAT_01974608;
          *(sdword **)((int)register0x00000020 + -0x160) = _DAT_01974600;
          if (bVar20 == false) {
            uVar11 = 0;
            uVar12 = 0;
            uVar15 = 0;
            uVar19 = 0;
            psVar17 = _DAT_01974600;
            iVar10 = _DAT_01974608;
LAB_0095679c:
            *(undefined8 *)((int)register0x00000020 + -0x250) = uVar11;
            *(undefined8 *)((int)register0x00000020 + -600) = uVar12;
            *(undefined8 *)((int)register0x00000020 + -0x180) = uVar15;
            if (cVar3 == '\0') {
              uVar11 = 0;
              *(undefined8 *)((int)register0x00000020 + -0x178) = 0;
              iVar14 = 0;
            }
            else {
              uVar4 = *(undefined8 *)(iVar14 + 0x18);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9567f2;
              func_0x00803920(uVar4,*(undefined8 *)((int)register0x00000020 + -0x158),
                              *(undefined8 *)((int)register0x00000020 + -0x210),
                              *(undefined8 *)((int)register0x00000020 + -0x208),0,0,psVar17,iVar10,
                              uVar19);
              *(undefined8 *)((int)register0x00000020 + -0x178) = extraout_RAX_00;
              iVar13 = extraout_RCX_01;
              uVar4 = extraout_RBX_00;
              iVar14 = extraout_RCX_01;
              uVar11 = extraout_RBX_00;
            }
            *(int *)((int)register0x00000020 + -0x240) = iVar14;
            *(undefined8 *)((int)register0x00000020 + -0x248) = uVar11;
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956817;
            uVar4 = func_0x00af7620(*(undefined8 *)((int)register0x00000020 + 8),uVar4,iVar13);
            *(undefined8 *)((int)register0x00000020 + -0x1e0) = uVar4;
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956839;
            auVar22 = func_0x00af83c0(*(undefined8 *)((int)register0x00000020 + 8),
                                      *(undefined8 *)((int)register0x00000020 + -400),
                                      *(undefined8 *)((int)register0x00000020 + -0x260));
            *(int *)((int)register0x00000020 + -0x128) = auVar22._0_8_;
            *(int *)((int)register0x00000020 + -0x1e8) = auVar22._8_8_;
            cVar3 = *(char *)((int)register0x00000020 + -0x26d);
            cVar9 = *(char *)((int)register0x00000020 + -0x26e);
            iVar13 = 0;
            for (iVar14 = 0; iVar14 < auVar22._8_8_; iVar14 = iVar14 + 1) {
              iVar10 = *(int *)(auVar22._0_8_ + iVar14 * 8);
              iVar2 = *(int *)(iVar10 + 0x10);
              if ((iVar2 != 0) && (*(int *)(iVar2 + 0x28) != 0)) {
                *(int *)((int)register0x00000020 + -0x1f0) = iVar14;
                *(int *)((int)register0x00000020 + -0x168) = iVar10;
                *(int *)((int)register0x00000020 + -0x228) = iVar13;
                if (cVar9 != '\0') {
                  if (*(int *)((int)register0x00000020 + -0x1e0) < 0x11) {
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956a75;
                    func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),
                                    *(undefined8 *)((int)register0x00000020 + -0x180),
                                    *(undefined8 *)((int)register0x00000020 + -600),
                                    *(undefined8 *)((int)register0x00000020 + -0x250),iVar2);
                    *(undefined8 *)((int)register0x00000020 + -0x130) = extraout_RAX_02;
                    *(undefined8 *)((int)register0x00000020 + -0x1f8) = extraout_RBX_02;
                    *(undefined8 *)((int)register0x00000020 + -0x200) = extraout_RCX_03;
                    *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
                    *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
                    *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
                    *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
                    uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x18);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956ac5;
                    uVar4 = func_0x0040ab00(uVar4);
                    *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
                    *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar4;
                    uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x50);
                    uVar11 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x58);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956af1;
                    uVar4 = func_0x0040ab80(uVar4,uVar11);
                    *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x90) = uVar4;
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956b1a;
                    uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x198),
                                            *(undefined8 *)((int)register0x00000020 + -0x268));
                    *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x80) = uVar4;
                    uVar4 = *(undefined8 *)
                             (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x48);
                    uVar11 = *(undefined8 *)
                              (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x50);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956b4a;
                    uVar4 = func_0x0040ab80(uVar4,uVar11);
                    *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x70) = uVar4;
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956b85;
                    auVar21 = func_0x004cc9c0(&UNK_00d10a7e,0x32,
                                              (undefined1 *)((int)register0x00000020 + -0xa8),4,4);
                    uVar4 = *(undefined8 *)
                             (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x28);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956bc5;
                    func_0x0096fee0(*(undefined8 *)((int)register0x00000020 + 8),
                                    *(undefined8 *)((int)register0x00000020 + -0x130),
                                    *(undefined8 *)((int)register0x00000020 + -0x1f8),
                                    *(undefined8 *)((int)register0x00000020 + -0x200),uVar4,
                                    auVar21._0_8_,auVar21._8_8_);
                    cVar3 = *(char *)((int)register0x00000020 + -0x26d);
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956a1b;
                    func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),
                                    *(undefined8 *)((int)register0x00000020 + -0x180),
                                    *(undefined8 *)((int)register0x00000020 + -600),
                                    *(undefined8 *)((int)register0x00000020 + -0x250),iVar2);
                    uVar4 = *(undefined8 *)
                             (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x28);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956a47;
                    func_0x0096fee0(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_01,
                                    extraout_RBX_01,extraout_RCX_02,uVar4,0,0);
                    cVar3 = *(char *)((int)register0x00000020 + -0x26d);
                  }
                  cVar9 = *(char *)((int)register0x00000020 + -0x26e);
                  auVar22._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x1e8);
                  auVar22._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x128);
                  iVar14 = *(int *)((int)register0x00000020 + -0x1f0);
                  iVar13 = *(int *)((int)register0x00000020 + -0x228);
                  iVar10 = *(int *)((int)register0x00000020 + -0x168);
                }
                if (cVar3 != '\0') {
                  if (*(int *)((int)register0x00000020 + -0x1e0) < 0x11) {
                    uVar4 = *(undefined8 *)(iVar10 + 0x10);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956c8d;
                    func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),
                                    *(undefined8 *)((int)register0x00000020 + -0x178),
                                    *(undefined8 *)((int)register0x00000020 + -0x248),
                                    *(undefined8 *)((int)register0x00000020 + -0x240),uVar4);
                    *(undefined8 *)((int)register0x00000020 + -0x130) = extraout_RAX_04;
                    *(undefined8 *)((int)register0x00000020 + -0x1f8) = extraout_RBX_04;
                    *(undefined8 *)((int)register0x00000020 + -0x200) = extraout_RCX_05;
                    *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
                    *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
                    *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
                    *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
                    *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
                    uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x18);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956cdd;
                    uVar4 = func_0x0040ab00(uVar4);
                    *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
                    *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar4;
                    uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x50);
                    uVar11 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x58);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956d09;
                    uVar4 = func_0x0040ab80(uVar4,uVar11);
                    *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x90) = uVar4;
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956d32;
                    uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x198),
                                            *(undefined8 *)((int)register0x00000020 + -0x268));
                    *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x80) = uVar4;
                    uVar4 = *(undefined8 *)
                             (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x48);
                    uVar11 = *(undefined8 *)
                              (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x50);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956d65;
                    uVar4 = func_0x0040ab80(uVar4,uVar11);
                    *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x70) = uVar4;
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956d9d;
                    auVar21 = func_0x004cc9c0(&UNK_00d10a4c,0x32,
                                              (undefined1 *)((int)register0x00000020 + -0xa8),4,4);
                    uVar4 = *(undefined8 *)
                             (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x28);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956dd8;
                    func_0x0096fee0(*(undefined8 *)((int)register0x00000020 + 8),
                                    *(undefined8 *)((int)register0x00000020 + -0x130),
                                    *(undefined8 *)((int)register0x00000020 + -0x1f8),
                                    *(undefined8 *)((int)register0x00000020 + -0x200),uVar4,
                                    auVar21._0_8_,auVar21._8_8_);
                  }
                  else {
                    uVar4 = *(undefined8 *)(iVar10 + 0x10);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956c37;
                    func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),
                                    *(undefined8 *)((int)register0x00000020 + -0x178),
                                    *(undefined8 *)((int)register0x00000020 + -0x248),
                                    *(undefined8 *)((int)register0x00000020 + -0x240),uVar4);
                    uVar4 = *(undefined8 *)
                             (*(int *)(*(int *)((int)register0x00000020 + -0x168) + 0x10) + 0x28);
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956c65;
                    func_0x0096fee0(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_03,
                                    extraout_RBX_03,extraout_RCX_04,uVar4,0,0);
                  }
                  cVar3 = *(char *)((int)register0x00000020 + -0x26d);
                  cVar9 = *(char *)((int)register0x00000020 + -0x26e);
                  auVar22._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x1e8);
                  auVar22._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x128);
                  iVar14 = *(int *)((int)register0x00000020 + -0x1f0);
                  iVar13 = *(int *)((int)register0x00000020 + -0x228);
                }
                iVar13 = iVar13 + 1;
              }
            }
            if (iVar13 == 0) {
              uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956e2b;
              func_0x00530e00(uVar4,&UNK_00d118c5,0x33);
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956e53;
              uVar4 = func_0x0040ab00(iVar13);
              *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956e7f;
              uVar4 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x160),
                                      *(undefined8 *)((int)register0x00000020 + -0x218));
              *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar4;
              uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x18);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956ea7;
              uVar4 = func_0x0040ab00(uVar4);
              *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956edf;
              auVar21 = func_0x004cc9c0(&UNK_00d27a04,0x4d,
                                        (undefined1 *)((int)register0x00000020 + -0xd8),3,3);
              uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956efe;
              func_0x00530e00(uVar4,auVar21._0_8_,auVar21._8_8_);
            }
            if (DAT_01974610 == '\0') {
              iVar14 = *(int *)((int)register0x00000020 + 0x10);
            }
            else {
              iVar14 = *(int *)((int)register0x00000020 + 0x10);
              if (*(int *)(iVar14 + 0x28) != 0) {
                iVar14 = *(int *)((int)register0x00000020 + 0x18);
                uVar4 = *(undefined8 *)(iVar14 + 0x10);
                uVar11 = *(undefined8 *)(iVar14 + 0x18);
                uVar12 = *(undefined8 *)(iVar14 + 0x20);
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956f45;
                func_0x007fe100(0xffffff8c,uVar4,uVar11,uVar12,0,0);
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956f65;
                func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_05,
                                extraout_RBX_05,extraout_RCX_06,
                                *(undefined8 *)((int)register0x00000020 + 0x10));
                *(undefined8 *)((int)register0x00000020 + -0x130) = extraout_RAX_06;
                *(undefined8 *)((int)register0x00000020 + -0x1e0) = extraout_RBX_06;
                *(undefined8 *)((int)register0x00000020 + -0x1e8) = extraout_RCX_07;
                *(undefined8 *)((int)register0x00000020 + -0x108) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0x100) = in_XMM15_Qb;
                uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x48);
                uVar11 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x50);
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956fa5;
                uVar4 = func_0x0040ab80(uVar4,uVar11);
                *(undefined **)((int)register0x00000020 + -0x108) = &UNK_00c42c20;
                *(undefined8 *)((int)register0x00000020 + -0x100) = uVar4;
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956fdd;
                auVar21 = func_0x004cc9c0(&UNK_00d4502e,0x75,
                                          (undefined1 *)((int)register0x00000020 + -0x108),1,1);
                uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x28);
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957014;
                func_0x0096fee0(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + -0x130),
                                *(undefined8 *)((int)register0x00000020 + -0x1e0),
                                *(undefined8 *)((int)register0x00000020 + -0x1e8),uVar4,
                                auVar21._0_8_,auVar21._8_8_);
                iVar14 = *(int *)((int)register0x00000020 + 0x10);
              }
            }
            if (((DAT_01974639 != '\0') && (*(int *)(iVar14 + 0x28) != 0)) && (_DAT_01974648 != 0))
            {
              *(int *)((int)register0x00000020 + -0x1e0) = _DAT_01974648;
              *(undefined8 *)((int)register0x00000020 + -0x130) = _DAT_01974640;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957078;
              uVar4 = func_0x0044b020(&UNK_00c42ea0,0,0,0);
              *(undefined8 *)((int)register0x00000020 + -0x138) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x1e8) = extraout_RCX_08;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95709d;
              func_0x00465cc0(uVar4,*(undefined8 *)((int)register0x00000020 + -0x130),
                              *(undefined8 *)((int)register0x00000020 + -0x1e0));
              *(undefined8 *)((int)register0x00000020 + -0x1f0) = _DAT_01974658;
              *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
              uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x48);
              uVar11 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x50);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9570dc;
              uVar4 = func_0x0040ab80(uVar4,uVar11);
              *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957105;
              uVar4 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1e0));
              *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957128;
              uVar4 = func_0x0040ab00(_DAT_01974658);
              *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957165;
              auVar21 = func_0x004cc9c0(&UNK_00d3ffad,0x6c,
                                        (undefined1 *)((int)register0x00000020 + -0xd8),3,3);
              uVar4 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95717e;
              func_0x00530e00(uVar4,auVar21._0_8_,auVar21._8_8_);
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95718a;
              puVar7 = (undefined8 *)func_0x0040d440(&UNK_00c77e80);
              *(undefined8 **)((int)register0x00000020 + -0x150) = puVar7;
              puVar7[1] = 0;
              *(undefined8 **)((int)register0x00000020 + -0x140) = puVar7 + 1;
              iVar14 = 0;
              while (iVar13 = *(int *)((int)register0x00000020 + -0x1e0), iVar14 < iVar13) {
                *(int *)((int)register0x00000020 + -0x220) = iVar14;
                *(uint *)((int)register0x00000020 + -0x1f8) =
                     (uint)*(byte *)(*(int *)((int)register0x00000020 + -0x138) + iVar14);
                *(undefined8 *)((int)register0x00000020 + -0xf8) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0xf0) = in_XMM15_Qb;
                *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
                *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
                *(int *)((int)register0x00000020 + -0x200) = iVar14 + 1;
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957218;
                uVar4 = func_0x0040ab00();
                *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42360;
                *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar4;
                *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42ea0;
                *(undefined **)((int)register0x00000020 + -0xe0) =
                     &runtime_staticuint64s + *(int *)((int)register0x00000020 + -0x1f8) * 8;
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95728a;
                func_0x004cc8a0(&go_itab__strings_Builder_io_Writer,
                                *(undefined8 *)((int)register0x00000020 + -0x150),&UNK_00cd8227,0xc,
                                (undefined1 *)((int)register0x00000020 + -0xf8),2,2);
                iVar14 = *(int *)((int)register0x00000020 + -0x200);
                if (((*(int *)((int)register0x00000020 + -0x220) +
                      SUB168(SEXT816(-0x3333333333333333) * SEXT816(iVar14),8) + 1 >> 3) -
                    (iVar14 >> 0x3f)) * 10 == iVar14) {
                  *(undefined8 *)((int)register0x00000020 + -0x148) =
                       **(undefined8 **)((int)register0x00000020 + 8);
                  uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x150) + 8);
                  uVar11 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x150) + 0x10);
                  *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957325;
                  auVar21 = func_0x0044eaa0((undefined1 *)((int)register0x00000020 + -0x1b8),
                                            &UNK_00ce39fa,0x13,uVar4,uVar11);
                  *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957338;
                  func_0x00530e00(*(undefined8 *)((int)register0x00000020 + -0x148),auVar21._0_8_,
                                  auVar21._8_8_);
                  if (_runtime_writeBarrier == 0) {
                    puVar7 = *(undefined8 **)((int)register0x00000020 + -0x150);
                    *puVar7 = 0;
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957365;
                    func_0x00464fc0();
                    puVar7 = extraout_RDI;
                  }
                  puVar7[2] = in_XMM15_Qa;
                  puVar7[3] = in_XMM15_Qb;
                  if (_runtime_writeBarrier == 0) {
                    puVar7[1] = 0;
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95739e;
                    func_0x00465020();
                  }
                }
                else {
                  puVar7 = *(undefined8 **)((int)register0x00000020 + -0x150);
                }
                iVar14 = *(int *)((int)register0x00000020 + -0x200);
              }
              if (puVar7[2] != 0) {
                *(undefined8 *)((int)register0x00000020 + -0x148) =
                     **(undefined8 **)((int)register0x00000020 + 8);
                uVar4 = puVar7[1];
                uVar11 = puVar7[2];
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9573e5;
                auVar21 = func_0x0044eaa0((undefined1 *)((int)register0x00000020 + -0x1d8),
                                          &UNK_00ce39fa,0x13,uVar4,uVar11);
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9573f8;
                func_0x00530e00(*(undefined8 *)((int)register0x00000020 + -0x148),auVar21._0_8_,
                                auVar21._8_8_);
                iVar13 = *(int *)((int)register0x00000020 + -0x1e0);
              }
              uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x18);
              puVar7 = *(undefined8 **)((int)register0x00000020 + 8);
              LOCK();
              bVar20 = *(sdword *)(puVar7 + 0xac) == 0;
              if (bVar20) {
                *(sdword *)(puVar7 + 0xac) = 1;
              }
              UNLOCK();
              if (!bVar20) {
                uVar4 = *puVar7;
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95751e;
                func_0x00530e00(uVar4,&UNK_00d25720,0x4b,bVar20,puVar7,iVar13);
                return;
              }
              *(undefined8 *)((int)register0x00000020 + -0x1f8) = uVar4;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957445;
              auVar21 = func_0x0040d440(&UNK_00ca2ee0);
              puVar7 = auVar21._0_8_;
              *puVar7 = &tx2_internal_server___Server__onChatIE_func1;
              if (_runtime_writeBarrier == 0) {
                puVar7[1] = *(undefined8 *)((int)register0x00000020 + 8);
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957477;
                auVar21 = func_0x00464fa0(puVar7,auVar21._8_8_,
                                          *(undefined8 *)((int)register0x00000020 + 8),puVar7 + 1);
              }
              iVar14 = auVar21._0_8_;
              *(undefined8 *)(iVar14 + 0x18) = *(undefined8 *)((int)register0x00000020 + -0x1e0);
              *(undefined8 *)(iVar14 + 0x20) = *(undefined8 *)((int)register0x00000020 + -0x1e8);
              if (_runtime_writeBarrier == 0) {
                *(undefined8 *)(iVar14 + 0x10) = *(undefined8 *)((int)register0x00000020 + -0x138);
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9574b7;
                auVar21 = func_0x00464fa0(iVar14,auVar21._8_8_,
                                          *(undefined8 *)((int)register0x00000020 + -0x138),
                                          iVar14 + 0x10);
              }
              iVar14 = auVar21._0_8_;
              *(sdword *)(iVar14 + 0x28) = (sdword)*(undefined8 *)((int)register0x00000020 + -0x1f8)
              ;
              if (_runtime_writeBarrier == 0) {
                *(undefined8 *)(iVar14 + 0x30) = *(undefined8 *)((int)register0x00000020 + 0x10);
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x9574ea;
                iVar14 = func_0x00464fa0(iVar14,auVar21._8_8_,
                                         *(undefined8 *)((int)register0x00000020 + 0x10),
                                         iVar14 + 0x30);
              }
              *(int *)(iVar14 + 0x38) = *(int *)((int)register0x00000020 + -0x1f0) * 1000000;
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957505;
              func_0x00442300();
            }
            return;
          }
          *(undefined8 *)((int)register0x00000020 + -0x170) =
               *(undefined8 *)(*(int *)((int)register0x00000020 + 0x18) + 0x10);
          iVar14 = *(int *)(*(int *)((int)register0x00000020 + 0x18) + 0x18);
          if (0xffff < iVar14) {
            iVar14 = 0xffff;
          }
          *(int *)((int)register0x00000020 + -0x238) = iVar14;
          *(int *)((int)register0x00000020 + -0x230) = iVar14 + 3;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956690;
          auVar21 = func_0x0044af40(&UNK_00c42ea0,iVar14 + 3);
          uVar4 = auVar21._8_8_;
          puVar6 = auVar21._0_8_;
          uVar8 = *(uint *)((int)register0x00000020 + -0x230);
          if (uVar8 != 0) {
            *puVar6 = 0x8c;
            iVar14 = *(int *)((int)register0x00000020 + -0x238);
            uVar18 = iVar14 + 2;
            if (1 < uVar18) {
              *(ushort *)(puVar6 + ((dword)((int)-uVar18 >> 0x3f) & 1)) =
                   (ushort)iVar14 << 8 | (ushort)iVar14 >> 8;
              if (2 < uVar8) {
                if (*(undefined1 **)((int)register0x00000020 + -0x170) !=
                    puVar6 + ((dword)(-iVar14 >> 0x3f) & 3)) {
                  *(undefined1 **)((int)register0x00000020 + -0x120) = puVar6;
                  *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95671c;
                  func_0x00465cc0(puVar6 + ((dword)(-iVar14 >> 0x3f) & 3),
                                  *(undefined1 **)((int)register0x00000020 + -0x170),iVar14);
                  puVar6 = *(undefined1 **)((int)register0x00000020 + -0x120);
                  uVar8 = *(uint *)((int)register0x00000020 + -0x230);
                }
                uVar4 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x188) + 0x18);
                *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x956751;
                func_0x00800580(uVar4,puVar6,uVar8,uVar8,0,0,0,0);
                uVar19 = *(undefined1 *)((int)register0x00000020 + -0x26e);
                cVar3 = *(char *)((int)register0x00000020 + -0x26d);
                iVar14 = *(int *)((int)register0x00000020 + -0x188);
                iVar13 = *(int *)((int)register0x00000020 + 0x10);
                uVar4 = *(undefined8 *)((int)register0x00000020 + -400);
                uVar11 = extraout_RCX_00;
                uVar12 = extraout_RBX;
                uVar15 = extraout_RAX;
                psVar17 = *(sdword **)((int)register0x00000020 + -0x160);
                iVar10 = *(int *)((int)register0x00000020 + -0x218);
                goto LAB_0095679c;
              }
              *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957538;
              func_0x00465400(3);
              uVar4 = extraout_RBX_07;
              uVar18 = extraout_R11;
            }
            *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957545;
            func_0x00465340(1,uVar4,uVar18);
          }
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95754c;
          func_0x00465340(0);
LAB_0095754c:
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957556;
          func_0x00465400(5);
        }
        else {
          uVar8 = (uint)*(byte *)(puVar1 + 1);
          if (*(int *)(iVar14 + 0x18) + -5 < (int)uVar8) {
            uVar8 = 0;
            iVar14 = 0;
            iVar13 = 0;
            bVar20 = false;
            uVar16 = 0;
            goto LAB_0095628c;
          }
          uVar16 = *puVar1;
          if (uVar8 + 5 <= *(uint *)(iVar14 + 0x20)) {
            if (4 < uVar8 + 5) {
              iVar14 = *(uint *)(iVar14 + 0x20) - 5;
              iVar13 = (uint)((dword)(-iVar14 >> 0x3f) & 5) + (int)puVar1;
              bVar20 = true;
              goto LAB_0095628c;
            }
            goto LAB_0095754c;
          }
        }
        *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x95755b;
        func_0x004653c0();
        param_2 = extraout_RBX_08;
        uVar18 = extraout_R9;
LAB_0095755b:
        *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957568;
        auVar21 = func_0x00465400(5,param_2,uVar18);
        uVar18 = extraout_R9_00;
      }
      else {
        uVar8 = (uint)*(byte *)(*(int *)(param_3 + 0x10) + 4);
        if (iVar14 + -5 < (int)uVar8) {
          bVar20 = false;
          iVar13 = 0;
          uVar8 = 0;
          iVar10 = 0;
          goto LAB_00956092;
        }
        uVar18 = uVar8 + 5;
        if (uVar18 <= *(uint *)(param_3 + 0x20)) {
          if (4 < uVar18) {
            iVar13 = *(uint *)(param_3 + 0x20) - 5;
            iVar10 = (uint)((dword)(-iVar13 >> 0x3f) & 5) + *(int *)(param_3 + 0x10);
            bVar20 = true;
            goto LAB_00956092;
          }
          goto LAB_0095755b;
        }
      }
      puVar6 = (undefined1 *)((int)register0x00000020 + -0x2b0);
      *(undefined8 *)((int)register0x00000020 + -0x2b8) = 0x957570;
      func_0x004653c0(auVar21._0_8_,auVar21._8_8_,uVar18);
      param_1 = extraout_RAX_07;
      param_3 = extraout_RCX_09;
      param_2 = extraout_RBX_09;
    }
    *(undefined8 *)(puVar6 + 8) = param_1;
    *(int *)(puVar6 + 0x10) = param_2;
    *(int *)(puVar6 + 0x18) = param_3;
    *(undefined8 *)(puVar6 + -8) = 0x957585;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar6 + 8);
    param_2 = *(int *)(puVar6 + 0x10);
    param_3 = *(int *)(puVar6 + 0x18);
    register0x00000020 = (BADSPACEBASE *)puVar6;
  } while( true );
}

