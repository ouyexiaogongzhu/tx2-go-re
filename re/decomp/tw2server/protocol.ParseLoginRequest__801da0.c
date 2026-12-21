
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * func_801da0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined1 uVar1;
  code *pcVar2;
  undefined8 uVar3;
  int extraout_RAX;
  int iVar4;
  int extraout_RAX_00;
  undefined8 uVar5;
  undefined1 *puVar6;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RCX;
  undefined1 *extraout_RCX_00;
  int iVar7;
  uint extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  int extraout_RBX;
  uint uVar8;
  int iVar9;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined1 *unaff_RBP;
  int extraout_RSI;
  uint uVar10;
  undefined8 uVar11;
  uint uVar12;
  undefined1 uVar13;
  undefined1 *extraout_R8;
  int iVar14;
  int extraout_R8_00;
  uint uVar15;
  undefined1 *extraout_R10;
  undefined1 *puVar16;
  int unaff_R14;
  undefined1 auVar17 [16];
  
  do {
    puVar6 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x10)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x801dea;
      uVar3 = func_0x0040d440(&UNK_00cb9380);
      *(undefined8 *)((int)register0x00000020 + -0x18) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x801e0c;
      func_0x007ee320(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + 0x18));
      if (extraout_RBX != 0) {
        pcVar2 = *(code **)(extraout_RBX + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x801f7e;
        auVar17 = (*pcVar2)(extraout_RCX);
        puVar6 = *(undefined1 **)((int)register0x00000020 + -0x18);
        *(int *)(puVar6 + 0x78) = auVar17._8_8_;
        if (_runtime_writeBarrier == 0) {
          *(int *)(puVar6 + 0x70) = auVar17._0_8_;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x801f9f;
          func_0x00464ea0();
          puVar6 = extraout_RCX_00;
        }
        return puVar6;
      }
      iVar14 = *(int *)((int)register0x00000020 + 0x10);
      if (iVar14 < 0xb) {
        puVar6 = *(undefined1 **)((int)register0x00000020 + -0x18);
        *(undefined8 *)(puVar6 + 0x78) = 5;
        if (_runtime_writeBarrier == 0) {
          *(undefined **)(puVar6 + 0x70) = &UNK_00cd20b7;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x801f65;
          puVar6 = (undefined1 *)func_0x00464fa0(puVar6,0,&UNK_00cd20b7,puVar6 + 0x70);
        }
        return puVar6;
      }
      puVar6 = *(undefined1 **)((int)register0x00000020 + 8);
      puVar16 = *(undefined1 **)((int)register0x00000020 + -0x18);
      *puVar16 = *puVar6;
      puVar16[1] = puVar6[1];
      if (1 < iVar14 - 2U) {
        *(uint *)(puVar16 + 8) =
             (uint)(ushort)(*(ushort *)(puVar6 + 2) << 8 | *(ushort *)(puVar6 + 2) >> 8);
        if (3 < iVar14 - 4U) {
          *(undefined4 *)(puVar16 + 0x10) = *(undefined4 *)(puVar6 + 4);
          puVar16[0x14] = 1;
          if (1 < iVar14 - 8U) {
            *(uint *)(puVar16 + 0x18) = (uint)*(ushort *)(puVar6 + 8);
            puVar16[0x20] = *(undefined1 *)(extraout_RAX + 0x2c);
            *(undefined4 *)(puVar16 + 0x24) = *(undefined4 *)(extraout_RAX + 0x28);
            *(undefined8 *)(puVar16 + 0x28) = *(undefined8 *)(extraout_RAX + 8);
            uVar3 = *(undefined8 *)(extraout_RAX + 0x10);
            uVar11 = *(undefined8 *)(extraout_RAX + 0x20);
            *(undefined8 *)(puVar16 + 0x38) = *(undefined8 *)(extraout_RAX + 0x18);
            *(undefined8 *)(puVar16 + 0x40) = uVar11;
            if (_runtime_writeBarrier == 0) {
              *(undefined8 *)(puVar16 + 0x30) = uVar3;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x98) = 0x801ede;
              func_0x00465040();
              iVar14 = extraout_RSI;
              puVar6 = extraout_R8;
              puVar16 = extraout_R10;
            }
            uVar10 = (uint)(byte)puVar6[10];
            if (uVar10 == 0) {
              return puVar16;
            }
            uVar12 = uVar10 + 0xb;
            if (iVar14 < (int)uVar12) {
              return puVar16;
            }
            if (uVar12 <= *(uint *)((int)register0x00000020 + 0x18)) {
              if (10 < uVar12) {
                uVar15 = *(uint *)((int)register0x00000020 + 0x18) - 0xb;
                puVar6 = puVar6 + ((dword)((int)-uVar15 >> 0x3f) & 0xb);
                for (uVar8 = 0; (int)uVar8 < (int)uVar10; uVar8 = uVar8 + 1) {
                  if (puVar6[uVar8] == '\0') goto LAB_00801fe0;
                }
                uVar8 = 0xffffffffffffffff;
LAB_00801fe0:
                if ((int)uVar8 < 0) {
                  uVar8 = uVar10;
                }
                if (uVar8 <= uVar15) {
                  *(uint *)((int)register0x00000020 + -0x28) = uVar10;
                  *(uint *)((int)register0x00000020 + -0x30) = uVar12;
                  *(undefined1 **)((int)register0x00000020 + -0x20) = puVar6;
                  *(uint *)((int)register0x00000020 + -0x40) = uVar8;
                  *(uint *)(puVar16 + 0x48) = uVar10;
                  *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802010;
                  auVar17 = func_7663c0(puVar6,uVar8,uVar15);
                  iVar14 = *(int *)((int)register0x00000020 + -0x18);
                  *(int *)(iVar14 + 0x58) = auVar17._8_8_;
                  if (_runtime_writeBarrier == 0) {
                    *(int *)(iVar14 + 0x50) = auVar17._0_8_;
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802031;
                    func_0x00464ea0();
                  }
                  *(int *)((int)register0x00000020 + -0x38) =
                       *(int *)((int)register0x00000020 + -0x40) << 1;
                  *(undefined8 *)((int)register0x00000020 + -0x98) = 0x80204c;
                  iVar4 = func_0x0044af40(&UNK_00c42ea0,0);
                  iVar7 = *(int *)((int)register0x00000020 + -0x40);
                  iVar14 = *(int *)((int)register0x00000020 + -0x20);
                  uVar10 = *(uint *)((int)register0x00000020 + -0x38);
                  uVar12 = 0;
                  for (iVar9 = 0; iVar9 < iVar7; iVar9 = iVar9 + 1) {
                    uVar15 = uVar12 + 2;
                    uVar13 = (&UNK_00cde343)[*(byte *)(iVar9 + iVar14) >> 4];
                    uVar1 = (&UNK_00cde343)[*(byte *)(iVar9 + iVar14) & 0xf];
                    if (uVar10 < uVar15) {
                      *(int *)((int)register0x00000020 + -0x38) = iVar9;
                      *(undefined1 *)((int)register0x00000020 + -0x49) = uVar13;
                      *(undefined1 *)((int)register0x00000020 + -0x4a) = uVar1;
                      *(uint *)((int)register0x00000020 + -0x48) = uVar12;
                      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8020d4;
                      func_0x0044b020(&UNK_00c42ea0,iVar4,uVar12,uVar10,uVar15);
                      uVar15 = extraout_RBX_00 + 2;
                      iVar14 = *(int *)((int)register0x00000020 + -0x20);
                      iVar9 = *(int *)((int)register0x00000020 + -0x38);
                      uVar12 = *(uint *)((int)register0x00000020 + -0x48);
                      uVar13 = *(undefined1 *)((int)register0x00000020 + -0x49);
                      uVar1 = *(undefined1 *)((int)register0x00000020 + -0x4a);
                      iVar7 = *(int *)((int)register0x00000020 + -0x40);
                      iVar4 = extraout_RAX_00;
                      uVar10 = extraout_RCX_01;
                    }
                    *(undefined1 *)(iVar4 + uVar12) = uVar13;
                    *(undefined1 *)(iVar4 + 1 + uVar12) = uVar1;
                    uVar12 = uVar15;
                  }
                  *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802112;
                  auVar17 = func_0x0044ee40(0,iVar4,uVar12);
                  iVar7 = *(int *)((int)register0x00000020 + -0x18);
                  *(int *)(iVar7 + 0x68) = auVar17._8_8_;
                  iVar14 = *(int *)((int)register0x00000020 + 0x10) -
                           *(int *)((int)register0x00000020 + -0x28);
                  iVar9 = *(int *)((int)register0x00000020 + 8) +
                          (-((*(int *)((int)register0x00000020 + 0x18) -
                             *(int *)((int)register0x00000020 + -0x28)) + -0xb) >> 0x3f &
                          *(uint *)((int)register0x00000020 + -0x30));
                  if (_runtime_writeBarrier == 0) {
                    *(int *)(iVar7 + 0x60) = auVar17._0_8_;
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0x98) = 0x80216d;
                    func_0x00464ea0();
                    iVar9 = extraout_RBX_01;
                    iVar14 = extraout_R8_00;
                  }
                  iVar14 = iVar14 + -0xb;
                  *(int *)((int)register0x00000020 + -0x28) = iVar14;
                  if (iVar14 == 0) {
                    uVar5 = 0;
                    uVar11 = 0;
                    uVar3 = 0;
                  }
                  else {
                    *(int *)((int)register0x00000020 + -0x10) = iVar9;
                    *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8021a5;
                    uVar5 = func_0x0044b020(&UNK_00c42ea0,0,0,0,iVar14);
                    iVar9 = *(int *)((int)register0x00000020 + -0x10);
                    uVar3 = *(undefined8 *)((int)register0x00000020 + -0x28);
                    uVar11 = extraout_RCX_02;
                  }
                  *(undefined8 *)((int)register0x00000020 + -0x30) = uVar11;
                  *(undefined8 *)((int)register0x00000020 + -0x10) = uVar5;
                  *(undefined8 *)((int)register0x00000020 + -0x98) = 0x8021c7;
                  func_0x00465cc0(uVar5,iVar9,uVar3);
                  puVar6 = *(undefined1 **)((int)register0x00000020 + -0x18);
                  *(undefined8 *)(puVar6 + 0x88) = *(undefined8 *)((int)register0x00000020 + -0x28);
                  *(undefined8 *)(puVar6 + 0x90) = *(undefined8 *)((int)register0x00000020 + -0x30);
                  if (_runtime_writeBarrier == 0) {
                    *(undefined8 *)(puVar6 + 0x80) =
                         *(undefined8 *)((int)register0x00000020 + -0x10);
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802212;
                    puVar6 = (undefined1 *)
                             func_0x00464fa0(puVar6,extraout_RBX_02,
                                             *(undefined8 *)((int)register0x00000020 + -0x10),
                                             puVar6 + 0x80);
                  }
                  return puVar6;
                }
                *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802225;
                func_0x004653c0(puVar6,uVar8,uVar8);
              }
              *(undefined8 *)((int)register0x00000020 + -0x98) = 0x80222f;
              func_0x00465400(0xb);
            }
            *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802234;
            func_0x004653c0();
          }
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x80223e;
          func_0x00465340(1);
        }
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802248;
        func_0x00465340(3);
      }
      puVar6 = (undefined1 *)((int)register0x00000020 + -0x90);
      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x802252;
      func_0x00465340(1);
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_03;
      param_2 = extraout_RBX_03;
    }
    *(undefined8 *)(puVar6 + 8) = param_1;
    *(undefined8 *)(puVar6 + 0x10) = param_2;
    *(undefined8 *)(puVar6 + 0x18) = param_3;
    *(undefined8 *)(puVar6 + -8) = 0x802267;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar6 + 8);
    param_2 = *(undefined8 *)(puVar6 + 0x10);
    param_3 = *(undefined8 *)(puVar6 + 0x18);
    register0x00000020 = (BADSPACEBASE *)puVar6;
  } while( true );
}

