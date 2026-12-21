
void func_809ee0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  byte bVar1;
  undefined8 extraout_RAX;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 extraout_RAX_00;
  uint extraout_RCX;
  undefined8 extraout_RCX_00;
  uint extraout_RBX;
  uint uVar5;
  int iVar6;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  undefined8 extraout_RBX_07;
  undefined1 *puVar7;
  undefined8 unaff_RBP;
  int iVar8;
  uint uVar9;
  uint extraout_RDI;
  uint extraout_RDI_00;
  uint extraout_R8;
  uint extraout_R8_00;
  uint uVar10;
  sdword sVar11;
  uint extraout_R10;
  uint extraout_R11;
  uint uVar12;
  uint extraout_R11_00;
  uint extraout_R11_01;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar13 [16];
  
code_r0x00809ee0:
  puVar7 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x48)) {
    *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
    *(undefined8 *)((int)register0x00000020 + 0x60) = param_1;
    *(undefined8 *)((int)register0x00000020 + 8) = in_XMM15_Qa;
    *(undefined8 *)((int)register0x00000020 + 0x10) = in_XMM15_Qb;
    *(undefined1 **)((int)register0x00000020 + -0xd8) = (undefined1 *)((int)register0x00000020 + -8)
    ;
    *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x809f32;
    func_0x00465630();
    unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0xd8);
    uVar5 = extraout_RBX;
    if (0x40 < (int)extraout_RBX) {
      uVar5 = 0x40;
    }
    auVar13._8_8_ = uVar5;
    auVar13._0_8_ = extraout_RAX;
    if (uVar5 <= extraout_RCX) {
      *(uint *)((int)register0x00000020 + -0x90) = uVar5;
      *(uint *)((int)register0x00000020 + 0x70) = extraout_RCX;
      *(uint *)((int)register0x00000020 + -0x78) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + 0x60) = extraout_RAX;
      *(uint *)((int)register0x00000020 + -0x80) = uVar5 << 1;
      *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x809f85;
      iVar2 = func_0x0044af40(&UNK_00c42ea0,uVar5 << 1);
      iVar8 = *(int *)((int)register0x00000020 + -0x90);
      uVar5 = *(uint *)((int)register0x00000020 + -0x80);
      iVar3 = *(int *)((int)register0x00000020 + 0x60);
      uVar9 = 0;
      for (iVar6 = 0; iVar6 < iVar8; iVar6 = iVar6 + 1) {
        bVar1 = *(byte *)(iVar3 + iVar6);
        if (uVar5 <= uVar9) goto LAB_0080a371;
        *(undefined *)(iVar2 + uVar9) = (&UNK_00cde343)[bVar1 >> 4];
        uVar10 = uVar9 + 1;
        if (uVar5 <= uVar10) goto LAB_0080a366;
        *(undefined *)(uVar9 + 1 + iVar2) = (&UNK_00cde343)[bVar1 & 0xf];
        uVar9 = uVar9 + 2;
      }
      *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x809ffc;
      func_0x0044ee40(0,iVar2,uVar5);
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a01a;
      auVar13 = func_0x00465630();
      uVar4 = auVar13._8_8_;
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0xd8);
      *(undefined1 (*) [16])((int)register0x00000020 + -0x20) = auVar13;
      *(undefined8 *)((int)register0x00000020 + -0x10) = 0xffffffffffffffff;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x68) = 4;
      uVar5 = *(uint *)((int)register0x00000020 + -0x78);
      iVar8 = *(int *)((int)register0x00000020 + 0x60);
      iVar3 = 0;
      do {
        if (1 < iVar3) {
          *(undefined8 *)((int)register0x00000020 + 8) =
               *(undefined8 *)((int)register0x00000020 + -0x60);
          *(undefined8 *)((int)register0x00000020 + -0xd8) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a2f1;
          func_0x0046599a();
          return;
        }
        iVar6 = *(int *)((int)register0x00000020 + iVar3 * 8 + -0x70);
        if (iVar6 + 0x11 <= (int)uVar5) {
          uVar9 = iVar6 + 0xc;
          if (uVar5 <= uVar9) goto LAB_0080a35b;
          uVar9 = (uint)*(byte *)(iVar6 + 0xc + iVar8);
          if (uVar5 == uVar9 + iVar6 + 0x11) {
            uVar10 = uVar9 + iVar6 + 0xd;
            if ((int)uVar10 < 0) {
              sVar11 = 0;
            }
            else {
              if (uVar5 <= uVar10) goto LAB_0080a350;
              uVar12 = uVar9 + iVar6 + 0xe;
              if (uVar5 <= uVar12) goto LAB_0080a345;
              uVar12 = uVar9 + iVar6 + 0xf;
              if (uVar5 <= uVar12) goto LAB_0080a335;
              uVar12 = uVar9 + iVar6 + 0x10;
              if (uVar5 <= uVar12) goto LAB_0080a32a;
              sVar11 = *(sdword *)(uVar9 + iVar6 + 0xd + iVar8);
            }
            if (sVar11 == 0x15180) {
              iVar2 = 0;
            }
            else if (sVar11 == 0x2a300) {
              iVar2 = 1;
            }
            else if (sVar11 == 0x3f480) {
              iVar2 = 2;
            }
            else {
              iVar2 = -1;
            }
            if (-1 < iVar2) goto code_r0x0080a149;
          }
        }
        iVar3 = iVar3 + 1;
      } while( true );
    }
    goto LAB_0080a37c;
  }
  goto LAB_0080a388;
code_r0x0080a149:
  *(int *)((int)register0x00000020 + -0x88) = iVar6;
  *(uint *)((int)register0x00000020 + -0x98) = uVar10;
  *(sdword *)((int)register0x00000020 + -0x9c) = sVar11;
  *(uint *)((int)register0x00000020 + -0x80) = uVar9;
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a170;
  uVar4 = func_0x008099c0(iVar8,uVar5,*(undefined8 *)((int)register0x00000020 + 0x70));
  *(undefined8 *)((int)register0x00000020 + -0x50) = uVar4;
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a17f;
  auVar13 = func_0x00477b60(uVar4,10);
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a198;
  auVar13 = func_0x0044eaa0(0,&UNK_0100ff18,1,auVar13._0_8_,auVar13._8_8_);
  *(undefined1 (*) [16])((int)register0x00000020 + -0x60) = auVar13;
  uVar5 = *(uint *)((int)register0x00000020 + -0x88);
  if ((int)(uVar5 + 8) < 0) {
    iVar8 = *(int *)((int)register0x00000020 + 0x60);
    uVar9 = 0;
LAB_0080a202:
    *(uint *)((int)register0x00000020 + -0x48) = uVar9;
    uVar9 = *(uint *)((int)register0x00000020 + 0x70);
    if (*(uint *)((int)register0x00000020 + -0x98) <= uVar9) {
      if (uVar5 + 0xd <= *(uint *)((int)register0x00000020 + -0x98)) {
        iVar3 = (uVar9 - uVar5) + -0xd;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a25a;
        auVar13 = func_7663c0((uVar5 + 0xd & -iVar3 >> 0x3f) + iVar8,
                              *(undefined8 *)((int)register0x00000020 + -0x80),iVar3);
        *(undefined1 (*) [16])((int)register0x00000020 + -0x40) = auVar13;
        *(uint *)((int)register0x00000020 + -0x30) =
             (uint)*(dword *)((int)register0x00000020 + -0x9c);
        *(undefined1 *)((int)register0x00000020 + -0x28) = 1;
        *(undefined8 *)((int)register0x00000020 + -0x10) =
             *(undefined8 *)((int)register0x00000020 + -0x88);
        *(undefined8 *)((int)register0x00000020 + 8) =
             *(undefined8 *)((int)register0x00000020 + -0x60);
        *(undefined8 *)((int)register0x00000020 + -0xd8) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a2b4;
        func_0x0046599a();
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a30a;
      func_0x00465400();
      uVar9 = extraout_RDI;
    }
    uVar5 = uVar9;
    *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a312;
    func_0x004653c0();
LAB_0080a312:
    *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a317;
    func_0x00465340();
LAB_0080a317:
    *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a31c;
    func_0x00465340();
  }
  else {
    uVar9 = *(uint *)((int)register0x00000020 + -0x78);
    if (uVar9 <= uVar5 + 8) goto LAB_0080a325;
    if (uVar5 + 9 < uVar9) {
      if (uVar5 + 10 < uVar9) {
        if (uVar5 + 0xb < uVar9) {
          iVar8 = *(int *)((int)register0x00000020 + 0x60);
          uVar9 = (uint)*(dword *)(uVar5 + 8 + iVar8);
          goto LAB_0080a202;
        }
        goto LAB_0080a312;
      }
      goto LAB_0080a317;
    }
  }
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a325;
  func_0x00465340();
LAB_0080a325:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a32a;
  func_0x00465340();
  uVar4 = extraout_RBX_00;
  uVar12 = extraout_R11;
LAB_0080a32a:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a335;
  func_0x00465340(uVar12,uVar4,uVar5);
  uVar4 = extraout_RBX_01;
  uVar12 = extraout_R11_00;
LAB_0080a335:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a345;
  func_0x00465340(uVar12,uVar4,uVar5);
  uVar4 = extraout_RBX_02;
  uVar12 = extraout_R11_01;
LAB_0080a345:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a350;
  func_0x00465340(uVar12,uVar4,uVar5);
  uVar4 = extraout_RBX_03;
  uVar10 = extraout_R10;
LAB_0080a350:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a35b;
  func_0x00465340(uVar10,uVar4,uVar5);
  uVar4 = extraout_RBX_04;
  uVar9 = extraout_R8;
LAB_0080a35b:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a366;
  func_0x00465340(uVar9,uVar4,uVar5);
  iVar6 = extraout_RBX_05;
  uVar10 = extraout_R8_00;
LAB_0080a366:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a371;
  func_0x00465340(uVar10,iVar6,uVar5);
  iVar6 = extraout_RBX_06;
  uVar9 = extraout_RDI_00;
LAB_0080a371:
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a37c;
  auVar13 = func_0x00465340(uVar9,iVar6,uVar5);
LAB_0080a37c:
  puVar7 = (undefined1 *)((int)register0x00000020 + -200);
  *(undefined8 *)((int)register0x00000020 + -0xd0) = 0x80a387;
  func_0x004653c0(auVar13._0_8_,auVar13._8_8_,auVar13._8_8_);
  param_1 = extraout_RAX_00;
  param_3 = extraout_RCX_00;
  param_2 = extraout_RBX_07;
LAB_0080a388:
  *(undefined8 *)(puVar7 + 0x60) = param_1;
  *(undefined8 *)(puVar7 + 0x68) = param_2;
  *(undefined8 *)(puVar7 + 0x70) = param_3;
  *(undefined8 *)(puVar7 + -8) = 0x80a39c;
  func_0x00462c60();
  param_1 = *(undefined8 *)(puVar7 + 0x60);
  param_2 = *(undefined8 *)(puVar7 + 0x68);
  param_3 = *(undefined8 *)(puVar7 + 0x70);
  register0x00000020 = (BADSPACEBASE *)puVar7;
  goto code_r0x00809ee0;
}

