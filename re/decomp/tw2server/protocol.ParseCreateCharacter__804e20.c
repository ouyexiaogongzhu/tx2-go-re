
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * func_804e20(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int extraout_RAX;
  undefined8 uVar2;
  undefined8 extraout_RAX_00;
  int iVar3;
  uint extraout_RCX;
  undefined8 extraout_RCX_00;
  int iVar4;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined1 *puVar5;
  undefined1 *unaff_RBP;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint extraout_RDI;
  uint uVar9;
  uint extraout_RDI_00;
  int iVar10;
  undefined8 extraout_R8;
  undefined8 uVar11;
  uint extraout_R8_00;
  undefined1 uVar12;
  uint uVar13;
  undefined1 uVar14;
  int unaff_R14;
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  
  do {
    puVar5 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -8)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x804e6a;
      auVar15 = func_0x0040d440(&UNK_00cb1b80);
      uVar2 = auVar15._8_8_;
      auVar15._0_8_ = auVar15._0_8_;
      auVar15._0_8_[1] = 0xf;
      *auVar15._0_8_ = &UNK_00cdd065;
      if (*(int *)((int)register0x00000020 + 0x10) == 0) {
        auVar15._0_8_[0xd] = 5;
        auVar15._0_8_[0xc] = &UNK_00cd1e0a;
        return auVar15._0_8_;
      }
      uVar7 = (uint)**(byte **)((int)register0x00000020 + 8);
      uVar9 = uVar7 + 1;
      if (*(int *)((int)register0x00000020 + 0x10) < (int)uVar9) {
        auVar15._0_8_[0xd] = 0xe;
        auVar15._0_8_[0xc] = &UNK_00cdbb70;
        return auVar15._0_8_;
      }
      if (uVar9 <= *(uint *)((int)register0x00000020 + 0x18)) {
        uVar11 = 0;
        if (uVar9 != 0) {
          *(undefined8 **)((int)register0x00000020 + -0x10) = auVar15._0_8_;
          *(uint *)((int)register0x00000020 + -0x20) = uVar9;
          *(uint *)((int)register0x00000020 + -0x28) = uVar7;
          *(uint *)((int)register0x00000020 + -0x30) = uVar7 << 1;
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x804ef2;
          iVar1 = func_0x0044af40(&UNK_00c42ea0,0);
          iVar8 = *(int *)((int)register0x00000020 + 0x18) + -1;
          *(int *)((int)register0x00000020 + -0x40) = iVar8;
          iVar10 = *(int *)((int)register0x00000020 + 8);
          iVar6 = (uint)((dword)(-iVar8 >> 0x3f) & 1) + iVar10;
          *(int *)((int)register0x00000020 + -0x18) = iVar6;
          iVar3 = *(int *)((int)register0x00000020 + -0x28);
          uVar9 = *(uint *)((int)register0x00000020 + -0x30);
          uVar7 = 0;
          for (iVar4 = 0; iVar4 < iVar3; iVar4 = iVar4 + 1) {
            uVar13 = uVar7 + 2;
            uVar12 = (&UNK_00cde343)[*(byte *)(iVar4 + iVar6) >> 4];
            uVar14 = (&UNK_00cde343)[*(byte *)(iVar4 + iVar6) & 0xf];
            if (uVar9 < uVar13) {
              *(int *)((int)register0x00000020 + -0x30) = iVar4;
              *(undefined1 *)((int)register0x00000020 + -0x41) = uVar12;
              *(undefined1 *)((int)register0x00000020 + -0x42) = uVar14;
              *(uint *)((int)register0x00000020 + -0x38) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x90) = 0x804fea;
              func_0x0044b020(&UNK_00c42ea0,iVar1,uVar7,uVar9,uVar13);
              uVar13 = extraout_RBX + 2;
              iVar4 = *(int *)((int)register0x00000020 + -0x30);
              iVar6 = *(int *)((int)register0x00000020 + -0x18);
              iVar8 = *(int *)((int)register0x00000020 + -0x40);
              iVar10 = *(int *)((int)register0x00000020 + 8);
              uVar7 = *(uint *)((int)register0x00000020 + -0x38);
              uVar12 = *(undefined1 *)((int)register0x00000020 + -0x41);
              uVar14 = *(undefined1 *)((int)register0x00000020 + -0x42);
              iVar3 = *(int *)((int)register0x00000020 + -0x28);
              iVar1 = extraout_RAX;
              uVar9 = extraout_RCX;
            }
            *(undefined1 *)(iVar1 + uVar7) = uVar12;
            *(undefined1 *)(iVar1 + 1 + uVar7) = uVar14;
            uVar7 = uVar13;
          }
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x805038;
          auVar15 = func_0x0044ee40(0,iVar1,uVar7,iVar8,iVar6,iVar10);
          iVar8 = *(int *)((int)register0x00000020 + -0x10);
          *(int *)(iVar8 + 0x18) = auVar15._8_8_;
          if (_runtime_writeBarrier == 0) {
            *(int *)(iVar8 + 0x10) = auVar15._0_8_;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x90) = 0x805059;
            func_0x00464ea0();
          }
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x80506d;
          auVar15 = func_7663c0(*(undefined8 *)((int)register0x00000020 + -0x18),
                                *(undefined8 *)((int)register0x00000020 + -0x28),
                                *(undefined8 *)((int)register0x00000020 + -0x40));
          uVar2 = auVar15._0_8_;
          auVar15._0_8_ = *(undefined8 **)((int)register0x00000020 + -0x10);
          auVar15._0_8_[5] = auVar15._8_8_;
          if (_runtime_writeBarrier == 0) {
            auVar15._0_8_[4] = uVar2;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x90) = 0x80508e;
            uVar2 = func_0x00464ea0();
          }
          iVar8 = *(int *)((int)register0x00000020 + -0x28);
          uVar9 = *(uint *)((int)register0x00000020 + 0x10);
          if ((int)uVar9 < iVar8 + 10) {
            auVar15._0_8_[0xd] = 10;
            if (_runtime_writeBarrier == 0) {
              auVar15._0_8_[0xc] = &UNK_00cd690a;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8050d3;
              func_0x00464fa0(uVar2,iVar8,&UNK_00cd690a,auVar15._0_8_ + 0xc);
            }
            return auVar15._0_8_;
          }
          if (*(uint *)((int)register0x00000020 + -0x20) < uVar9) {
            iVar4 = *(int *)((int)register0x00000020 + 8);
            auVar15._0_8_[6] = (uint)*(byte *)(iVar8 + 1 + iVar4);
            if (iVar8 + 2U < uVar9) {
              auVar15._0_8_[7] = (uint)*(byte *)(iVar8 + 2 + iVar4);
              if (iVar8 + 3U <= uVar9) {
                if (3 < (uVar9 - iVar8) - 3) {
                  auVar15._0_8_[8] =
                       (double)*(float *)(iVar4 + (iVar8 + 3U &
                                                  -((*(int *)((int)register0x00000020 + 0x18) -
                                                    iVar8) + -3) >> 0x3f));
                  auVar15._8_8_ = iVar8;
                  auVar15._0_8_ = iVar8 + 7U;
                  if (iVar8 + 7U < uVar9) {
                    auVar15._0_8_[9] = (uint)*(byte *)(iVar8 + 7 + iVar4);
                    auVar16._8_8_ = iVar8;
                    auVar16._0_8_ = iVar8 + 8U;
                    if (iVar8 + 8U < uVar9) {
                      auVar15._0_8_[10] = (uint)*(byte *)(iVar8 + 8 + iVar4);
                      if (iVar8 + 9U < uVar9) {
                        auVar15._0_8_[0xb] = (uint)*(byte *)(iVar8 + 9 + iVar4);
                        return auVar15._0_8_;
                      }
                      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051bc;
                      auVar16 = func_0x00465340(iVar8 + 9U,iVar8,uVar9);
                      uVar9 = extraout_RDI;
                    }
                    *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051c5;
                    auVar15 = func_0x00465340(auVar16._0_8_,auVar16._8_8_,uVar9);
                    uVar9 = extraout_RDI_00;
                  }
                  *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051cd;
                  func_0x00465340(auVar15._0_8_,auVar15._8_8_,uVar9);
                }
                *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051d7;
                func_0x00465340(3);
              }
              *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051dc;
              func_0x00465400();
            }
            *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051e5;
            func_0x00465340();
          }
          *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051ea;
          func_0x00465340();
          uVar2 = extraout_RBX_00;
          uVar11 = extraout_R8;
        }
        *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051f7;
        auVar15 = func_0x00465400(1,uVar2,uVar11);
        uVar9 = extraout_R8_00;
      }
      puVar5 = (undefined1 *)((int)register0x00000020 + -0x88);
      *(undefined8 *)((int)register0x00000020 + -0x90) = 0x8051ff;
      func_0x004653c0(auVar15._0_8_,auVar15._8_8_,uVar9);
      param_1 = extraout_RAX_00;
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX_01;
    }
    *(undefined8 *)(puVar5 + 8) = param_1;
    *(undefined8 *)(puVar5 + 0x10) = param_2;
    *(undefined8 *)(puVar5 + 0x18) = param_3;
    *(undefined8 *)(puVar5 + -8) = 0x805214;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar5 + 8);
    param_2 = *(undefined8 *)(puVar5 + 0x10);
    param_3 = *(undefined8 *)(puVar5 + 0x18);
    register0x00000020 = (BADSPACEBASE *)puVar5;
  } while( true );
}

