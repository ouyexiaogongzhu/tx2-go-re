
void func_8007a0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined8 extraout_RCX;
  int iVar5;
  uint uVar6;
  int iVar7;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  undefined1 *unaff_RBP;
  undefined8 uVar8;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RSI_02;
  undefined8 extraout_RDI;
  undefined8 uVar9;
  uint extraout_R10;
  uint extraout_R10_00;
  uint extraout_R10_01;
  uint extraout_R10_02;
  uint extraout_R11;
  undefined1 *puVar10;
  int unaff_R14;
  uint in_R15;
  undefined1 auVar11 [16];
  
  do {
    puVar10 = (undefined1 *)((int)register0x00000020 + -0xa0);
    if (*(undefined1 **)(unaff_R14 + 0x10) < puVar10) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x38) = param_2;
      *(undefined4 *)((int)register0x00000020 + 0x30) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_4;
      puVar4 = *(undefined1 **)((int)register0x00000020 + 0x10);
      uVar9 = *(undefined8 *)((int)register0x00000020 + 0x18);
      if (puVar4 == (undefined1 *)0x0) {
        *(undefined1 **)((int)register0x00000020 + -0x130) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800811;
        func_0x00465622();
        unaff_RBP = *(undefined1 **)((int)register0x00000020 + -0x130);
        *(undefined8 *)((int)register0x00000020 + -0xb0) = 0x3ff0000000000000;
        *(undefined8 *)((int)register0x00000020 + -0x88) = 0x3ff0000000000000;
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x3ff0000000000000;
        *(undefined8 *)((int)register0x00000020 + -0x38) = 0x3ff0000000000000;
        uVar9 = 0x10;
        puVar4 = (undefined1 *)((int)register0x00000020 + -0xb0);
      }
      *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar9;
      *(undefined1 **)((int)register0x00000020 + -0x28) = puVar4;
      *(undefined8 *)((int)register0x00000020 + -0xd8) =
           *(undefined8 *)((int)register0x00000020 + 0x28);
      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x80086d;
      auVar11 = func_0x0044efe0((undefined1 *)((int)register0x00000020 + -0xd0));
      *(int *)((int)register0x00000020 + -0x30) = auVar11._0_8_;
      *(int *)((int)register0x00000020 + -0xf0) = auVar11._8_8_;
      iVar5 = auVar11._8_8_ + 0x4e;
      *(int *)((int)register0x00000020 + -0xe8) = iVar5;
      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800892;
      auVar11 = func_0x0044af40(&UNK_00c42ea0,iVar5);
      uVar9 = auVar11._8_8_;
      puVar3 = auVar11._0_8_;
      iVar5 = *(int *)((int)register0x00000020 + -0xd8);
      uVar8 = 1;
      if (iVar5 < 0) {
        iVar5 = 1;
      }
      puVar4 = *(undefined1 **)((int)register0x00000020 + -0xe8);
      if ((undefined1 *)0x3 < puVar4) {
        *puVar3 = *(undefined4 *)((int)register0x00000020 + 0x30);
        iVar1 = *(int *)((int)register0x00000020 + -0xf0);
        uVar6 = iVar1 + 0x4a;
        if (3 < uVar6) {
          *(undefined4 *)((int)puVar3 + (uint)((dword)((int)-uVar6 >> 0x3f) & 4)) =
               *(undefined4 *)((int)register0x00000020 + 8);
          if ((undefined1 *)0x7 < puVar4) {
            uVar6 = iVar1 + 0x46;
            if (1 < uVar6) {
              *(undefined2 *)((int)puVar3 + (uint)((dword)((int)-uVar6 >> 0x3f) & 8)) =
                   *(undefined2 *)((int)register0x00000020 + 0xc);
              if ((undefined1 *)0x9 < puVar4) {
                uVar6 = iVar1 + 0x44;
                if (1 < uVar6) {
                  *(undefined2 *)((int)puVar3 + (uint)((dword)((int)-uVar6 >> 0x3f) & 10)) =
                       *(undefined2 *)((int)register0x00000020 + 0xe);
                  if ((undefined1 *)0xb < puVar4) {
                    uVar6 = iVar1 + 0x42;
                    if (1 < uVar6) {
                      *(short *)((int)puVar3 + (uint)((dword)((int)-uVar6 >> 0x3f) & 0xc)) =
                           (short)iVar5;
                      uVar2 = *(uint *)((int)register0x00000020 + -0xe0);
                      iVar5 = *(int *)((int)register0x00000020 + -0x28);
                      for (uVar6 = 0; (int)uVar6 < 0x10; uVar6 = uVar6 + 1) {
                        iVar7 = uVar6 * 4;
                        puVar10 = (undefined1 *)(iVar7 + 0xe);
                        if (puVar4 < puVar10) goto LAB_00800a90;
                        in_R15 = iVar1 + uVar6 * -4 + 0x40;
                        if (uVar2 <= uVar6) goto LAB_00800a85;
                        if (in_R15 < 4) goto LAB_00800a75;
                        *(float *)((int)puVar3 + ((int)-in_R15 >> 0x3f & (uint)puVar10)) =
                             (float)*(double *)(iVar5 + uVar6 * 8);
                      }
                      if ((undefined1 *)0x4d < puVar4) {
                        iVar5 = (uint)((dword)(-iVar1 >> 0x3f) & 0x4e) + (int)puVar3;
                        if (*(int *)((int)register0x00000020 + -0x30) != iVar5) {
                          *(undefined4 **)((int)register0x00000020 + -0x20) = puVar3;
                          *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800a2e;
                          func_0x00465cc0(iVar5,*(int *)((int)register0x00000020 + -0x30),iVar1);
                          puVar3 = *(undefined4 **)((int)register0x00000020 + -0x20);
                          puVar4 = *(undefined1 **)((int)register0x00000020 + -0xe8);
                        }
                        *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800a5b;
                        func_7fe100(8,puVar3,puVar4,puVar4,
                                    *(undefined8 *)((int)register0x00000020 + -0x18),
                                    *(undefined8 *)((int)register0x00000020 + -0x10));
                        return;
                      }
                      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800a75;
                      func_0x00465400(0x4e);
                      iVar7 = extraout_RBX;
LAB_00800a75:
                      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800a85;
                      func_0x00465340(3,iVar7,in_R15);
                      iVar7 = extraout_RBX_00;
                      uVar6 = extraout_R11;
LAB_00800a85:
                      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800a90;
                      func_0x00465340(uVar6,iVar7,uVar2);
LAB_00800a90:
                      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800a98;
                      func_0x00465400(puVar10);
                      uVar9 = extraout_RBX_01;
                      uVar8 = extraout_RSI;
                      uVar6 = extraout_R10;
                    }
                    *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800aa5;
                    func_0x00465340(uVar8,uVar9,uVar6);
                  }
                  *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800aaf;
                  func_0x00465400(0xc);
                  uVar9 = extraout_RBX_02;
                  uVar8 = extraout_RSI_00;
                  uVar6 = extraout_R10_00;
                }
                *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800aba;
                func_0x00465340(uVar8,uVar9,uVar6);
              }
              *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800ac5;
              func_0x00465400(10);
              uVar9 = extraout_RBX_03;
              uVar8 = extraout_RSI_01;
              uVar6 = extraout_R10_01;
            }
            *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800ad0;
            func_0x00465340(uVar8,uVar9,uVar6);
          }
          *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800ada;
          func_0x00465400(8);
          uVar9 = extraout_RBX_04;
          uVar6 = extraout_R10_02;
        }
        *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800ae7;
        func_0x00465340(3,uVar9,uVar6);
      }
      *(undefined8 *)((int)register0x00000020 + -0x128) = 0x800af1;
      param_1 = func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x120);
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_05;
      param_5 = extraout_RSI_02;
      param_4 = extraout_RDI;
    }
    *(undefined4 *)((int)register0x00000020 + 0x30) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x50) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x800b0f;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 0x30);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x38);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x48);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x50);
  } while( true );
}

