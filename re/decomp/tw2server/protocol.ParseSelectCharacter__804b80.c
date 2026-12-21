
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * func_804b80(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  int iVar3;
  int extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar4;
  uint extraout_RCX;
  undefined8 extraout_RCX_00;
  int iVar5;
  int iVar6;
  int iVar7;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined1 *unaff_RBP;
  uint uVar8;
  uint uVar9;
  uint extraout_R8;
  undefined1 uVar10;
  uint uVar11;
  int unaff_R14;
  undefined1 auVar12 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804bbc;
      auVar12 = func_0x0040d440(&UNK_00c98760);
      puVar2 = auVar12._0_8_;
      puVar2[1] = 0xf;
      *puVar2 = &UNK_00cdd425;
      if (*(int *)((int)register0x00000020 + 0x10) == 0) {
        puVar2[7] = 5;
        puVar2[6] = &UNK_00cd1e0a;
        return puVar2;
      }
      uVar8 = (uint)**(byte **)((int)register0x00000020 + 8);
      uVar9 = uVar8 + 1;
      if (*(int *)((int)register0x00000020 + 0x10) < (int)uVar9) {
        puVar2[7] = 0xe;
        puVar2[6] = &UNK_00cdbb70;
        return puVar2;
      }
      if (uVar9 <= *(uint *)((int)register0x00000020 + 0x18)) {
        if (uVar9 != 0) {
          *(undefined8 **)((int)register0x00000020 + -0x10) = puVar2;
          *(uint *)((int)register0x00000020 + -0x20) = uVar8;
          *(uint *)((int)register0x00000020 + -0x28) = uVar8 << 1;
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804c36;
          iVar3 = func_0x0044af40(&UNK_00c42ea0,0);
          iVar5 = *(int *)((int)register0x00000020 + 0x18) + -1;
          *(int *)((int)register0x00000020 + -0x38) = iVar5;
          iVar6 = (uint)((dword)(-iVar5 >> 0x3f) & 1) + *(int *)((int)register0x00000020 + 8);
          *(int *)((int)register0x00000020 + -0x18) = iVar6;
          iVar4 = *(int *)((int)register0x00000020 + -0x20);
          uVar9 = *(uint *)((int)register0x00000020 + -0x28);
          uVar8 = 0;
          for (iVar7 = 0; iVar7 < iVar4; iVar7 = iVar7 + 1) {
            uVar11 = uVar8 + 2;
            uVar10 = (&UNK_00cde343)[*(byte *)(iVar7 + iVar6) >> 4];
            uVar1 = (&UNK_00cde343)[*(byte *)(iVar7 + iVar6) & 0xf];
            if (uVar9 < uVar11) {
              *(uint *)((int)register0x00000020 + -0x30) = uVar8;
              *(int *)((int)register0x00000020 + -0x28) = iVar7;
              *(undefined1 *)((int)register0x00000020 + -0x39) = uVar10;
              *(undefined1 *)((int)register0x00000020 + -0x3a) = uVar1;
              *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804d25;
              func_0x0044b020(&UNK_00c42ea0,iVar3,uVar8,uVar9,uVar11);
              uVar11 = extraout_RBX + 2;
              iVar6 = *(int *)((int)register0x00000020 + -0x18);
              iVar7 = *(int *)((int)register0x00000020 + -0x28);
              iVar5 = *(int *)((int)register0x00000020 + -0x38);
              uVar8 = *(uint *)((int)register0x00000020 + -0x30);
              uVar10 = *(undefined1 *)((int)register0x00000020 + -0x39);
              uVar1 = *(undefined1 *)((int)register0x00000020 + -0x3a);
              iVar4 = *(int *)((int)register0x00000020 + -0x20);
              iVar3 = extraout_RAX;
              uVar9 = extraout_RCX;
            }
            *(undefined1 *)(iVar3 + uVar8) = uVar10;
            *(undefined1 *)(iVar3 + 1 + uVar8) = uVar1;
            uVar8 = uVar11;
          }
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804d65;
          auVar12 = func_0x0044ee40(0,iVar3,uVar8,uVar9,iVar5);
          iVar6 = *(int *)((int)register0x00000020 + -0x10);
          *(int *)(iVar6 + 0x18) = auVar12._8_8_;
          if (_runtime_writeBarrier == 0) {
            *(int *)(iVar6 + 0x10) = auVar12._0_8_;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804d86;
            func_0x00464ea0();
          }
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804d9a;
          auVar12 = func_7663c0(*(undefined8 *)((int)register0x00000020 + -0x18),
                                *(undefined8 *)((int)register0x00000020 + -0x20),
                                *(undefined8 *)((int)register0x00000020 + -0x38));
          puVar2 = *(undefined8 **)((int)register0x00000020 + -0x10);
          puVar2[5] = auVar12._8_8_;
          if (_runtime_writeBarrier == 0) {
            puVar2[4] = auVar12._0_8_;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804dbb;
            func_0x00464ea0();
          }
          return puVar2;
        }
        *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804dd5;
        auVar12 = func_0x00465400(1,auVar12._8_8_,0);
        uVar9 = extraout_R8;
      }
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x804ddd;
      func_0x004653c0(auVar12._0_8_,auVar12._8_8_,uVar9);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x80);
      param_1 = extraout_RAX_00;
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX_00;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x804df2;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
  } while( true );
}

