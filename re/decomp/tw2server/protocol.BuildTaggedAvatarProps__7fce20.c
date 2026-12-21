
undefined1  [40] func_7fce20(undefined8 param_1,int param_2,undefined8 param_3)

{
  undefined8 uVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar9;
  int iVar8;
  uint extraout_RCX;
  uint extraout_RCX_00;
  undefined8 extraout_RCX_01;
  uint uVar10;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined1 *puVar11;
  undefined1 auVar5 [40];
  undefined1 auVar6 [40];
  undefined1 auVar7 [40];
  undefined8 unaff_RBP;
  undefined8 extraout_RSI;
  int iVar12;
  uint extraout_RSI_00;
  uint extraout_RSI_01;
  int extraout_RDI;
  uint uVar13;
  uint extraout_RDI_00;
  int extraout_R8;
  int iVar14;
  uint extraout_R9;
  uint uVar15;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar16 [16];
  
  do {
    puVar11 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x2d8)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x2e0) = param_1;
      if (param_2 == 0) {
        *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fcf3e;
        auVar16 = func_0x004c9b40(&UNK_00d1cc6c,0x41,0,0,0);
        auVar6._0_24_ = ZEXT824(0);
        auVar6._24_8_ = auVar16._0_8_;
        auVar6._32_8_ = auVar16._8_8_;
        return auVar6;
      }
      *(int *)((int)register0x00000020 + 0x2e8) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x2e0) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x358) =
           *(undefined8 *)((int)register0x00000020 + 8);
      *(undefined1 **)((int)register0x00000020 + -0x368) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fce93;
      func_0x0046576a();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x368);
      *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fce9c;
      auVar16 = func_0x007f0120();
      if (extraout_RDI != 0) {
        auVar5._0_24_ = ZEXT824(0);
        auVar5._24_8_ = extraout_RDI;
        auVar5._32_8_ = extraout_RSI;
        return auVar5;
      }
      *(int *)((int)register0x00000020 + -0x80) = auVar16._8_8_;
      *(int *)((int)register0x00000020 + -0x48) = auVar16._0_8_;
      *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fced6;
      uVar1 = func_0x0044b020(&UNK_00c42360,(undefined1 *)((int)register0x00000020 + -0x80),0,0,
                              *(undefined8 *)((int)register0x00000020 + 0x2e8));
      *(undefined8 *)((int)register0x00000020 + -0x30) = uVar1;
      *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fcef7;
      func_0x00465cc0(uVar1,*(undefined8 *)((int)register0x00000020 + 0x2e0),
                      *(int *)((int)register0x00000020 + 0x2e8) << 3);
      puVar11 = (undefined1 *)((int)register0x00000020 + -0x358);
      iVar9 = *(int *)((int)register0x00000020 + -0x30);
      uVar10 = *(uint *)((int)register0x00000020 + 0x2e8);
      uVar2 = 1;
      while( true ) {
        if ((int)uVar10 <= (int)uVar2) {
          iVar3 = 0;
          while( true ) {
            if ((int)uVar10 <= iVar3) {
              *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd04e;
              puVar4 = (undefined1 *)func_0x0040d440(&UNK_00c45360);
              iVar8 = *(int *)((int)register0x00000020 + 0x2e8);
              *puVar4 = (char)iVar8;
              iVar9 = *(int *)((int)register0x00000020 + -0x48);
              uVar10 = *(uint *)((int)register0x00000020 + -0x80);
              iVar12 = *(int *)((int)register0x00000020 + -0x30);
              iVar3 = 0;
              uVar2 = 1;
              iVar14 = 1;
              while( true ) {
                if (iVar8 <= iVar3) {
                  return ZEXT2440(CONCAT816(uVar2,CONCAT88(iVar14,puVar4)));
                }
                *(int *)((int)register0x00000020 + -0x50) = iVar3;
                uVar15 = *(uint *)(iVar12 + iVar3 * 8);
                uVar13 = iVar14 + 1;
                if (uVar2 < uVar13) {
                  *(int *)((int)register0x00000020 + -0x78) = iVar14;
                  *(uint *)((int)register0x00000020 + -0x68) = uVar15;
                  *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd146;
                  func_0x0044b020(&UNK_00c42ea0,puVar4,iVar14,uVar2,uVar13);
                  uVar13 = extraout_RBX + 1;
                  iVar9 = *(int *)((int)register0x00000020 + -0x48);
                  uVar10 = *(uint *)((int)register0x00000020 + -0x80);
                  iVar12 = *(int *)((int)register0x00000020 + -0x30);
                  iVar3 = *(int *)((int)register0x00000020 + -0x50);
                  iVar14 = *(int *)((int)register0x00000020 + -0x78);
                  uVar15 = *(uint *)((int)register0x00000020 + -0x68);
                  puVar4 = extraout_RAX;
                  uVar2 = extraout_RCX;
                }
                puVar4[iVar14] = (char)uVar15;
                if (uVar10 <= uVar15) break;
                iVar3 = *(int *)(iVar9 + 8 + uVar15 * 0x18);
                uVar10 = uVar13 + iVar3;
                *(uint *)((int)register0x00000020 + -0x78) = uVar10;
                uVar1 = *(undefined8 *)(iVar9 + uVar15 * 0x18);
                if (uVar2 < uVar10) {
                  *(undefined8 *)((int)register0x00000020 + -0x38) = uVar1;
                  *(int *)((int)register0x00000020 + -0x58) = iVar3;
                  *(uint *)((int)register0x00000020 + -0x60) = uVar13;
                  *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd1e5;
                  puVar4 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar4,uVar13,uVar2,uVar10);
                  uVar1 = *(undefined8 *)((int)register0x00000020 + -0x38);
                  iVar3 = *(int *)((int)register0x00000020 + -0x58);
                  uVar13 = *(uint *)((int)register0x00000020 + -0x60);
                  uVar2 = extraout_RCX_00;
                }
                *(uint *)((int)register0x00000020 + -0x70) = uVar2;
                *(undefined1 **)((int)register0x00000020 + -0x40) = puVar4;
                *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd0a5;
                func_0x00465cc0(puVar4 + uVar13,uVar1,iVar3);
                iVar3 = *(int *)((int)register0x00000020 + -0x50) + 1;
                iVar8 = *(int *)((int)register0x00000020 + 0x2e8);
                iVar9 = *(int *)((int)register0x00000020 + -0x48);
                uVar10 = *(uint *)((int)register0x00000020 + -0x80);
                iVar12 = *(int *)((int)register0x00000020 + -0x30);
                puVar4 = *(undefined1 **)((int)register0x00000020 + -0x40);
                iVar14 = *(int *)((int)register0x00000020 + -0x78);
                uVar2 = *(uint *)((int)register0x00000020 + -0x70);
              }
              *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd22a;
              auVar16 = func_0x00465340(uVar15,uVar10,uVar10,iVar3,iVar12);
              uVar10 = extraout_RSI_00;
              uVar13 = extraout_RDI_00;
              iVar3 = extraout_R8;
              goto LAB_007fd22a;
            }
            iVar8 = *(int *)(iVar9 + iVar3 * 8);
            if ((iVar8 < 0) || (*(int *)((int)register0x00000020 + -0x80) <= iVar8)) break;
            iVar3 = iVar3 + 1;
          }
          *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fcfc5;
          uVar1 = func_0x0040ab00(iVar8);
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar1;
          *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fcfed;
          uVar1 = func_0x0040ab00(*(int *)((int)register0x00000020 + -0x80) + -1);
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar1;
          *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd025;
          auVar16 = func_0x004c9b40(&UNK_00d180fb,0x3b,
                                    (undefined1 *)((int)register0x00000020 + -0x28),2,2);
          auVar7._0_24_ = ZEXT824(0);
          auVar7._24_8_ = auVar16._0_8_;
          auVar7._32_8_ = auVar16._8_8_;
          return auVar7;
        }
        auVar16._8_8_ = *(undefined8 *)(iVar9 + uVar2 * 8);
        auVar16._0_8_ = uVar2;
        while( true ) {
          iVar8 = auVar16._8_8_;
          uVar13 = uVar2 - 1;
          if (((int)uVar13 < 0) || (iVar3 = *(int *)(iVar9 + uVar13 * 8), iVar3 <= iVar8)) break;
          if (uVar10 <= uVar2) goto LAB_007fd25f;
LAB_007fd22a:
          *(int *)(iVar9 + 8 + uVar13 * 8) = iVar3;
          uVar2 = uVar13;
        }
        if (uVar10 <= uVar2) break;
        *(int *)(iVar9 + 8 + uVar13 * 8) = iVar8;
        uVar2 = auVar16._0_8_ + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd25f;
      func_0x00465340(uVar2,iVar8,uVar10);
      iVar8 = extraout_RBX_00;
      uVar10 = extraout_RSI_01;
      uVar2 = extraout_R9;
LAB_007fd25f:
      *(undefined8 *)((int)register0x00000020 + -0x360) = 0x7fd26a;
      func_0x00465340(uVar2,iVar8,uVar10);
      param_1 = extraout_RAX_00;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_01;
    }
    *(undefined8 *)(puVar11 + 0x2e0) = param_1;
    *(int *)(puVar11 + 0x2e8) = param_2;
    *(undefined8 *)(puVar11 + 0x2f0) = param_3;
    *(undefined8 *)(puVar11 + -8) = 0x7fd288;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar11 + 0x2e0);
    param_2 = *(int *)(puVar11 + 0x2e8);
    param_3 = *(undefined8 *)(puVar11 + 0x2f0);
    register0x00000020 = (BADSPACEBASE *)puVar11;
  } while( true );
}

