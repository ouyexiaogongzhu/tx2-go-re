
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 *
func_802ce0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  byte bVar1;
  undefined1 uVar2;
  byte *pbVar3;
  code *pcVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  int extraout_RAX;
  int extraout_RAX_00;
  undefined8 *extraout_RAX_01;
  undefined8 *extraout_RAX_02;
  undefined8 *extraout_RAX_03;
  undefined8 extraout_RAX_04;
  undefined8 uVar7;
  undefined8 *puVar8;
  undefined8 extraout_RAX_05;
  undefined8 extraout_RAX_06;
  undefined8 extraout_RCX;
  undefined8 *extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  undefined8 *extraout_RCX_04;
  uint uVar9;
  undefined8 extraout_RCX_05;
  int iVar10;
  undefined8 extraout_RCX_06;
  undefined8 extraout_RCX_07;
  int extraout_RBX;
  uint extraout_RBX_00;
  int extraout_RBX_01;
  uint extraout_RBX_02;
  uint extraout_RBX_03;
  uint extraout_RBX_04;
  undefined8 extraout_RBX_05;
  uint uVar11;
  undefined8 extraout_RBX_06;
  undefined8 extraout_RBX_07;
  undefined1 *puVar12;
  undefined1 *unaff_RBP;
  int iVar13;
  undefined8 *extraout_RDI;
  undefined8 *extraout_RDI_00;
  undefined8 *extraout_RDI_01;
  undefined8 extraout_RDI_02;
  undefined8 uVar14;
  char extraout_R10B;
  char cVar15;
  int iVar16;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  
  do {
    puVar12 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x38)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802d32;
      puVar6 = (undefined8 *)func_0x0040d440(&UNK_00cbba40);
      if (*(int *)((int)register0x00000020 + 0x10) < 2) {
        puVar6[0x15] = 5;
        puVar6[0x14] = &UNK_00cd20b7;
        return puVar6;
      }
      *(undefined8 **)((int)register0x00000020 + -0x40) = puVar6;
      pbVar3 = *(byte **)((int)register0x00000020 + 8);
      bVar1 = *pbVar3;
      if ((bVar1 & 2) != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42ea0;
        *(undefined **)((int)register0x00000020 + -0x10) = &runtime_staticuint64s + (uint)bVar1 * 8;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x803058;
        auVar17 = func_0x004cc9c0(&UNK_00ce6905,0x14,(undefined1 *)((int)register0x00000020 + -0x18)
                                  ,1,1);
        puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
        puVar6[0x15] = auVar17._8_8_;
        if (_runtime_writeBarrier == 0) {
          puVar6[0x14] = auVar17._0_8_;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x803085;
          func_0x00464ea0();
        }
        return puVar6;
      }
      *(byte *)((int)register0x00000020 + -0x72) = bVar1;
      *(byte *)((int)register0x00000020 + -0x73) = pbVar3[1];
      *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802d88;
      func_0x007ee320(pbVar3,*(int *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + 0x18));
      if (extraout_RBX != 0) {
        pcVar4 = *(code **)(extraout_RBX + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802fcf;
        auVar17 = (*pcVar4)(extraout_RCX);
        puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
        puVar6[0x15] = auVar17._8_8_;
        if (_runtime_writeBarrier == 0) {
          puVar6[0x14] = auVar17._0_8_;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802ff9;
          func_0x00464ea0();
          puVar6 = extraout_RCX_04;
        }
        return puVar6;
      }
      bVar1 = *(byte *)((int)register0x00000020 + -0x72);
      uVar9 = (uint)bVar1;
      puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
      *(byte *)(puVar6 + 2) = bVar1;
      cVar15 = *(char *)((int)register0x00000020 + -0x73);
      *(char *)((int)puVar6 + 0x11) = cVar15;
      *(undefined1 *)((int)puVar6 + 0x12) = *(undefined1 *)(extraout_RAX + 0x2c);
      *(undefined4 *)((int)puVar6 + 0x14) = *(undefined4 *)(extraout_RAX + 0x28);
      puVar6[3] = *(undefined8 *)(extraout_RAX + 8);
      uVar7 = *(undefined8 *)(extraout_RAX + 0x10);
      uVar14 = *(undefined8 *)(extraout_RAX + 0x20);
      puVar6[5] = *(undefined8 *)(extraout_RAX + 0x18);
      puVar6[6] = uVar14;
      if (_runtime_writeBarrier == 0) {
        puVar6[4] = uVar7;
        iVar13 = extraout_RAX;
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802df8;
        func_0x00464fc0(extraout_RAX,bVar1,puVar6,puVar6 + 4);
        uVar9 = extraout_RBX_00 & 0xffffffff;
        iVar13 = extraout_RAX_00;
        puVar6 = extraout_RCX_00;
        cVar15 = extraout_R10B;
      }
      puVar6[7] = *(undefined8 *)(iVar13 + 0x48);
      if ((uVar9 & 1) == 0) {
        iVar10 = *(int *)((int)register0x00000020 + 0x10);
LAB_00802e8b:
        auVar17._8_8_ = iVar10;
        auVar17._0_8_ = iVar13;
        if ((cVar15 != '\x01') || (iVar10 < 6)) {
          puVar6[1] = 5;
          if (_runtime_writeBarrier == 0) {
            *puVar6 = &UNK_00cd201c;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802fb3;
            func_0x00464fa0(iVar13,iVar10,&UNK_00cd201c);
            puVar6 = extraout_RDI_01;
          }
          return puVar6;
        }
        puVar6[1] = 7;
        if (_runtime_writeBarrier == 0) {
          *puVar6 = &UNK_00cd3c6d;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802ec8;
          auVar17 = func_0x00464fc0();
          puVar6 = extraout_RDI_00;
        }
        if (3 < auVar17._8_8_ - 2U) {
          iVar13 = *(int *)((int)register0x00000020 + 0x18);
          iVar10 = *(int *)((int)register0x00000020 + 8);
          *(undefined4 *)(puVar6 + 9) =
               *(undefined4 *)(iVar10 + (uint)((dword)(-(iVar13 + -2) >> 0x3f) & 2));
          iVar16 = *(int *)(auVar17._0_8_ + 0x48);
          if (iVar16 < 7) {
            return puVar6;
          }
          *(int *)((int)register0x00000020 + -0x60) = iVar16;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802f2a;
          func_0x00802280(iVar10,auVar17._8_8_,iVar13,6,iVar16,0x40,
                          *(undefined8 *)((int)register0x00000020 + -0x20));
          puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
          puVar6[0xb] = extraout_RBX_02;
          puVar6[0xc] = extraout_RCX_01;
          if (_runtime_writeBarrier == 0) {
            puVar6[10] = extraout_RAX_01;
            puVar8 = extraout_RAX_01;
            uVar9 = extraout_RCX_01;
            uVar11 = extraout_RBX_02;
          }
          else {
            *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802f51;
            func_0x00464ea0();
            puVar8 = extraout_RAX_02;
            uVar9 = extraout_RCX_02;
            uVar11 = extraout_RBX_03;
          }
          if (uVar11 != 0) {
            if (_runtime_writeBarrier == 0) {
              puVar6[0xd] = *puVar8;
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802f71;
              func_0x00465020();
              puVar8 = extraout_RAX_03;
              uVar9 = extraout_RCX_03;
              uVar11 = extraout_RBX_04;
            }
          }
          *(uint *)((int)register0x00000020 + -0x68) = uVar9;
          *(undefined8 **)((int)register0x00000020 + -0x38) = puVar8;
          *(uint *)((int)register0x00000020 + -0x70) = uVar11;
          for (iVar13 = 0; iVar13 < (int)uVar11; iVar13 = iVar13 + 1) {
            *(int *)((int)register0x00000020 + -0x48) = iVar13;
            pbVar3 = (byte *)puVar8[iVar13];
            *(byte **)((int)register0x00000020 + -0x30) = pbVar3;
            bVar1 = *pbVar3;
            if (bVar1 < 0xc1) {
              if (bVar1 == 3) {
                uVar7 = *(undefined8 *)(pbVar3 + 0x10);
                uVar14 = *(undefined8 *)(pbVar3 + 0x18);
                uVar5 = *(undefined8 *)(pbVar3 + 0x20);
                *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8031d7;
                uVar7 = func_0x00803520(uVar7,uVar14,uVar5);
                if (_runtime_writeBarrier == 0) {
                  *(undefined8 *)(*(int *)((int)register0x00000020 + -0x30) + 0x58) = uVar7;
                }
                else {
                  *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x803205;
                  func_0x00464ea0();
                }
                puVar8 = *(undefined8 **)((int)register0x00000020 + -0x38);
                uVar9 = *(uint *)((int)register0x00000020 + -0x68);
                puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
                uVar11 = *(uint *)((int)register0x00000020 + -0x70);
                iVar13 = *(int *)((int)register0x00000020 + -0x48);
              }
              else if (bVar1 == 0xc0) {
                uVar7 = *(undefined8 *)(pbVar3 + 0x10);
                uVar14 = *(undefined8 *)(pbVar3 + 0x18);
                uVar5 = *(undefined8 *)(pbVar3 + 0x20);
                *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80312b;
                func_0x00804660(uVar7,uVar14,uVar5);
                *(undefined8 *)((int)register0x00000020 + -0x28) = extraout_RAX_04;
                *(undefined8 *)((int)register0x00000020 + -0x50) = extraout_RBX_05;
                *(undefined8 *)((int)register0x00000020 + -0x58) = extraout_RCX_05;
                *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x803149;
                puVar6 = (undefined8 *)func_0x0040d440(&UNK_00c6cec0);
                puVar6[1] = *(undefined8 *)((int)register0x00000020 + -0x50);
                puVar6[2] = *(undefined8 *)((int)register0x00000020 + -0x58);
                if (_runtime_writeBarrier == 0) {
                  *puVar6 = *(undefined8 *)((int)register0x00000020 + -0x28);
                  *(undefined8 **)(*(int *)((int)register0x00000020 + -0x30) + 0x40) = puVar6;
                }
                else {
                  *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80318d;
                  func_0x00465020();
                  *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8031a5;
                  func_0x00464ea0();
                }
                puVar8 = *(undefined8 **)((int)register0x00000020 + -0x38);
                uVar9 = *(uint *)((int)register0x00000020 + -0x68);
                puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
                uVar11 = *(uint *)((int)register0x00000020 + -0x70);
                iVar13 = *(int *)((int)register0x00000020 + -0x48);
              }
            }
            else if (bVar1 == 0xc2) {
              uVar7 = *(undefined8 *)(pbVar3 + 0x10);
              uVar14 = *(undefined8 *)(pbVar3 + 0x18);
              uVar5 = *(undefined8 *)(pbVar3 + 0x20);
              *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8032a5;
              uVar7 = func_0x00804e20(uVar7,uVar14,uVar5);
              if (_runtime_writeBarrier == 0) {
                *(undefined8 *)(*(int *)((int)register0x00000020 + -0x30) + 0x48) = uVar7;
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8032cd;
                func_0x00464ea0();
              }
              puVar8 = *(undefined8 **)((int)register0x00000020 + -0x38);
              uVar9 = *(uint *)((int)register0x00000020 + -0x68);
              puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
              uVar11 = *(uint *)((int)register0x00000020 + -0x70);
              iVar13 = *(int *)((int)register0x00000020 + -0x48);
            }
            else if (bVar1 == 0xc3) {
              uVar7 = *(undefined8 *)(pbVar3 + 0x10);
              uVar14 = *(undefined8 *)(pbVar3 + 0x18);
              uVar5 = *(undefined8 *)(pbVar3 + 0x20);
              *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x803247;
              uVar7 = func_0x00804b80(uVar7,uVar14,uVar5);
              if (_runtime_writeBarrier == 0) {
                *(undefined8 *)(*(int *)((int)register0x00000020 + -0x30) + 0x50) = uVar7;
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80326f;
                func_0x00464ea0();
              }
              puVar8 = *(undefined8 **)((int)register0x00000020 + -0x38);
              uVar9 = *(uint *)((int)register0x00000020 + -0x68);
              puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
              uVar11 = *(uint *)((int)register0x00000020 + -0x70);
              iVar13 = *(int *)((int)register0x00000020 + -0x48);
            }
          }
          if (uVar11 == 0) {
            iVar13 = 6;
          }
          else {
            iVar13 = *(int *)(puVar8[uVar11 - 1] + 0x30);
          }
          iVar10 = *(int *)((int)register0x00000020 + -0x60);
          puVar6[0xe] = iVar10 - iVar13;
          if (iVar10 - iVar13 < 0) {
            puVar6[0xe] = 0;
          }
          for (iVar13 = 0; iVar13 < (int)uVar11; iVar13 = iVar13 + 1) {
            if (*(char *)(puVar8[iVar13] + 0x3a) != '\0') {
              *(undefined1 *)(puVar6 + 0xf) = 1;
            }
          }
          puVar6[0x10] = uVar11;
          if ((int)uVar11 < 2) goto LAB_0080337a;
          if (9 < (int)uVar11) {
            uVar11 = 9;
          }
          auVar19._8_8_ = uVar11;
          auVar19._0_8_ = puVar8;
          if (uVar11 <= uVar9) {
            if (uVar11 != 0) {
              iVar13 = uVar11 - 1;
              *(int *)((int)register0x00000020 + -0x48) = iVar13;
              for (iVar10 = 0; iVar10 < iVar13; iVar10 = iVar10 + 1) {
                iVar16 = puVar6[0x12];
                uVar7 = *(undefined8 *)*(undefined1 (*) [16])(puVar6 + 0x11);
                auVar18 = *(undefined1 (*) [16])(puVar6 + 0x11);
                uVar2 = *(undefined1 *)puVar8[iVar10 + 1];
                uVar14 = *(undefined8 *)((undefined1 *)puVar8[iVar10 + 1] + 0x18);
                if ((uint)puVar6[0x13] < iVar16 + 1U) {
                  *(undefined8 *)((int)register0x00000020 + -0x50) = uVar14;
                  *(int *)((int)register0x00000020 + -0x58) = iVar10;
                  *(undefined1 *)((int)register0x00000020 + -0x71) = uVar2;
                  *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x80345a;
                  func_0x0044b020(&UNK_00c79280,uVar7,iVar16);
                  auVar18._8_8_ = extraout_RBX_06;
                  auVar18._0_8_ = extraout_RAX_05;
                  puVar6 = *(undefined8 **)((int)register0x00000020 + -0x40);
                  puVar6[0x13] = extraout_RCX_06;
                  if (_runtime_writeBarrier == 0) {
                    puVar6[0x11] = extraout_RAX_05;
                  }
                  else {
                    *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x803485;
                    auVar18 = func_0x00464ea0();
                  }
                  iVar10 = *(int *)((int)register0x00000020 + -0x58);
                  iVar13 = *(int *)((int)register0x00000020 + -0x48);
                  uVar14 = *(undefined8 *)((int)register0x00000020 + -0x50);
                  uVar2 = *(undefined1 *)((int)register0x00000020 + -0x71);
                  puVar8 = *(undefined8 **)((int)register0x00000020 + -0x38);
                }
                puVar6[0x12] = auVar18._8_8_ + 1;
                iVar16 = auVar18._8_8_ * 0x10;
                *(undefined1 *)(auVar18._0_8_ + iVar16) = uVar2;
                *(undefined8 *)(auVar18._0_8_ + 8 + iVar16) = uVar14;
              }
LAB_0080337a:
              if (puVar6[0xd] != 0) {
                *(undefined8 *)(puVar6[0xd] + 0x60) = puVar6[0xe];
                *(undefined1 *)(puVar6[0xd] + 0x3a) = *(undefined1 *)(puVar6 + 0xf);
                *(undefined8 *)(puVar6[0xd] + 0x68) = puVar6[0x10];
                iVar13 = puVar6[0xd];
                uVar7 = puVar6[0x11];
                uVar14 = puVar6[0x13];
                *(undefined8 *)(iVar13 + 0x78) = puVar6[0x12];
                *(undefined8 *)(iVar13 + 0x80) = uVar14;
                if (_runtime_writeBarrier == 0) {
                  *(undefined8 *)(iVar13 + 0x70) = uVar7;
                }
                else {
                  *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8033e5;
                  func_0x00464fe0();
                }
              }
              return puVar6;
            }
            *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8034ba;
            auVar19 = func_0x00465400(1,0,0);
          }
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8034c5;
          func_0x004653c0(auVar19._0_8_,auVar19._8_8_,auVar19._8_8_);
        }
        *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8034cf;
        func_0x00465340(3);
      }
      else {
        if (cVar15 != '\0') {
          iVar10 = *(int *)((int)register0x00000020 + 0x10);
          goto LAB_00802e8b;
        }
        iVar10 = *(int *)((int)register0x00000020 + 0x10);
        if (iVar10 < 10) goto LAB_00802e8b;
        puVar6[1] = 0xc;
        if (_runtime_writeBarrier == 0) {
          *puVar6 = &UNK_00cd8b63;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x802e46;
          func_0x00464fc0();
          iVar10 = extraout_RBX_01;
          puVar6 = extraout_RDI;
        }
        if (3 < iVar10 - 4U) {
          *(undefined4 *)(puVar6 + 8) = *(undefined4 *)(*(int *)((int)register0x00000020 + 8) + 4);
          *(undefined1 *)((int)puVar6 + 0x44) = 1;
          return puVar6;
        }
      }
      puVar12 = (undefined1 *)((int)register0x00000020 + -0xb8);
      *(undefined8 *)((int)register0x00000020 + -0xc0) = 0x8034d9;
      func_0x00465340(3);
      param_1 = extraout_RAX_06;
      param_3 = extraout_RCX_07;
      param_2 = extraout_RBX_07;
      param_4 = extraout_RDI_02;
    }
    *(undefined8 *)(puVar12 + 8) = param_1;
    *(undefined8 *)(puVar12 + 0x10) = param_2;
    *(undefined8 *)(puVar12 + 0x18) = param_3;
    *(undefined8 *)(puVar12 + 0x20) = param_4;
    *(undefined8 *)(puVar12 + -8) = 0x8034f3;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar12 + 8);
    param_2 = *(undefined8 *)(puVar12 + 0x10);
    param_3 = *(undefined8 *)(puVar12 + 0x18);
    param_4 = *(undefined8 *)(puVar12 + 0x20);
    register0x00000020 = (BADSPACEBASE *)puVar12;
  } while( true );
}

