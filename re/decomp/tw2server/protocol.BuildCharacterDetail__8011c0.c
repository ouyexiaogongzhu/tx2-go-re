
undefined8 func_8011c0(undefined8 param_1,undefined8 param_2)

{
  undefined4 *puVar1;
  undefined8 uVar2;
  uint uVar3;
  int iVar4;
  undefined1 *unaff_RBP;
  int iVar5;
  uint extraout_R9;
  uint uVar6;
  uint extraout_R9_00;
  uint extraout_R9_01;
  int iVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  
  do {
    auVar8._8_8_ = param_2;
    auVar8._0_8_ = param_1;
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80120a;
      auVar8 = func_0x00805240(*(undefined8 *)((int)register0x00000020 + 0x10),
                               *(undefined8 *)((int)register0x00000020 + 0x18),
                               *(undefined8 *)((int)register0x00000020 + 0x20),
                               *(undefined8 *)((int)register0x00000020 + 0x28));
      if (*(int *)((int)register0x00000020 + 0x40) != 0xf) {
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8013fe;
        func_0x004c9b40(&UNK_00cf3228,0x1b,0,0,0);
        return 0;
      }
      if (*(int *)((int)register0x00000020 + 0x58) != 9) {
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8013cf;
        func_0x004c9b40(&UNK_00cee3c4,0x18,0,0,0);
        return 0;
      }
      *(int *)((int)register0x00000020 + -0x28) = auVar8._0_8_;
      *(int *)((int)register0x00000020 + -0x38) = auVar8._8_8_;
      iVar7 = auVar8._8_8_ + 0x1f;
      *(int *)((int)register0x00000020 + -0x30) = iVar7;
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80124a;
      puVar1 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,iVar7);
      uVar3 = *(uint *)((int)register0x00000020 + -0x30);
      if (3 < uVar3) {
        *puVar1 = *(undefined4 *)((int)register0x00000020 + 8);
        if (4 < uVar3) {
          *(undefined4 **)((int)register0x00000020 + -0x20) = puVar1;
          iVar4 = *(int *)((int)register0x00000020 + -0x38);
          *(char *)(puVar1 + 1) = (char)iVar4;
          iVar7 = iVar4 + 0x1a;
          iVar5 = iVar7;
          if (iVar4 < iVar7) {
            iVar5 = iVar4;
          }
          iVar7 = (uint)((dword)(-iVar7 >> 0x3f) & 5) + (int)puVar1;
          if (*(int *)((int)register0x00000020 + -0x28) != iVar7) {
            *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8012a8;
            func_0x00465cc0(iVar7,*(int *)((int)register0x00000020 + -0x28),iVar5);
            puVar1 = *(undefined4 **)((int)register0x00000020 + -0x20);
            uVar3 = *(uint *)((int)register0x00000020 + -0x30);
            iVar4 = *(int *)((int)register0x00000020 + -0x38);
          }
          uVar6 = iVar4 + 5;
          if (uVar6 < uVar3) {
            *(char *)(iVar4 + 5 + (int)puVar1) =
                 (char)*(undefined8 *)((int)register0x00000020 + 0x30);
            uVar6 = iVar4 + 6;
            if (uVar6 <= uVar3) {
              iVar7 = 0x19;
              if (*(int *)((int)register0x00000020 + 0x40) < 0x19) {
                iVar7 = *(int *)((int)register0x00000020 + 0x40);
              }
              iVar5 = (int)puVar1 + iVar4 + 6;
              if (*(int *)((int)register0x00000020 + 0x38) != iVar5) {
                *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801314;
                func_0x00465cc0(iVar5,*(int *)((int)register0x00000020 + 0x38),iVar7);
                puVar1 = *(undefined4 **)((int)register0x00000020 + -0x20);
                uVar3 = *(uint *)((int)register0x00000020 + -0x30);
                iVar4 = *(int *)((int)register0x00000020 + -0x38);
              }
              uVar6 = iVar4 + 0x15;
              if (uVar6 <= uVar3) {
                iVar7 = 10;
                if (*(int *)((int)register0x00000020 + 0x58) < 10) {
                  iVar7 = *(int *)((int)register0x00000020 + 0x58);
                }
                iVar5 = (int)puVar1 + iVar4 + 0x15;
                if (*(int *)((int)register0x00000020 + 0x50) != iVar5) {
                  *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801366;
                  func_0x00465cc0(iVar5,*(int *)((int)register0x00000020 + 0x50),iVar7);
                  puVar1 = *(undefined4 **)((int)register0x00000020 + -0x20);
                  uVar3 = *(uint *)((int)register0x00000020 + -0x30);
                  iVar4 = *(int *)((int)register0x00000020 + -0x38);
                }
                if (iVar4 + 0x1eU < uVar3) {
                  *(char *)(iVar4 + 0x1e + (int)puVar1) =
                       (char)*(undefined8 *)((int)register0x00000020 + 0x68);
                  *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8013a9;
                  uVar2 = func_7fe100(0xffffff82,puVar1,uVar3,uVar3,
                                      *(undefined8 *)((int)register0x00000020 + -0x18),
                                      *(undefined8 *)((int)register0x00000020 + -0x10));
                  return uVar2;
                }
                *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80141d;
                func_0x00465340(iVar4 + 0x1eU);
                uVar6 = extraout_R9;
              }
              *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801425;
              func_0x00465400(uVar6);
              uVar6 = extraout_R9_00;
            }
            *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80142d;
            func_0x00465400(uVar6);
            uVar6 = extraout_R9_01;
          }
          *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801435;
          func_0x00465340(uVar6);
        }
        *(undefined8 *)((int)register0x00000020 + -0x70) = 0x80143f;
        func_0x00465340(4);
      }
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x801449;
      auVar8 = func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x68);
    }
    *(undefined1 (*) [16])((int)register0x00000020 + 0x70) = auVar8;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x801459;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 0x70);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x78);
  } while( true );
}

