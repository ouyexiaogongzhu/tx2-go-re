
void func_8000c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,
                undefined2 param_5,undefined1 *param_6,int param_7,undefined8 param_8,
                undefined8 param_9,undefined8 param_10,undefined8 param_11,byte param_12)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint extraout_RCX;
  uint extraout_RCX_00;
  undefined1 *extraout_RCX_01;
  undefined2 extraout_BX;
  uint uVar6;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  uint extraout_RBX_01;
  uint extraout_RBX_02;
  undefined8 extraout_RBX_03;
  uint extraout_RBX_04;
  uint extraout_RBX_05;
  undefined8 extraout_RBX_06;
  undefined8 uVar7;
  uint extraout_RBX_07;
  uint extraout_RBX_08;
  uint extraout_RBX_09;
  uint extraout_RBX_10;
  uint extraout_RBX_11;
  undefined1 *unaff_RBP;
  uint uVar8;
  undefined8 extraout_RSI;
  uint uVar9;
  int iVar10;
  int extraout_RDI;
  uint extraout_R8;
  undefined8 extraout_R8_00;
  uint extraout_R9;
  uint extraout_R9_00;
  uint extraout_R9_01;
  undefined8 extraout_R9_02;
  undefined8 extraout_R10;
  byte extraout_R11B;
  int unaff_R14;
  undefined8 extraout_XMM0_Qa;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x20)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined1 **)((int)register0x00000020 + 0x40) = param_6;
      *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined2 *)((int)register0x00000020 + 0x24) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x68) = param_11;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_10;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_9;
      *(undefined8 *)((int)register0x00000020 + -0x30) = param_2;
      *(undefined8 *)((int)register0x00000020 + -0x38) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x40) = param_1;
      if (param_6 == (undefined1 *)0x0) {
        *(undefined1 *)((int)register0x00000020 + -0x69) = 0;
        *(undefined1 *)((int)register0x00000020 + -0x69) = 0;
        param_7 = 1;
        param_6 = (undefined1 *)((int)register0x00000020 + -0x69);
      }
      *(int *)((int)register0x00000020 + -0x48) = param_7;
      *(undefined1 **)((int)register0x00000020 + -0x20) = param_6;
      *(uint *)((int)register0x00000020 + -0x60) = (uint)param_12;
      iVar1 = (uint)param_12 + param_7 + 0x15;
      *(int *)((int)register0x00000020 + -0x58) = iVar1;
      *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800172;
      puVar4 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,iVar1,iVar1);
      iVar1 = *(int *)((int)register0x00000020 + -0x60) + *(int *)((int)register0x00000020 + -0x48);
      if (*(int *)((int)register0x00000020 + -0x60) == 0) {
        uVar5 = *(uint *)((int)register0x00000020 + -0x58);
        uVar6 = 0;
LAB_008001a4:
        if (uVar6 <= uVar5) {
          uVar8 = (iVar1 - uVar6) + 0x15;
          if (3 < uVar8) {
            *(undefined4 *)(puVar4 + ((int)-uVar8 >> 0x3f & uVar6)) =
                 *(undefined4 *)((int)register0x00000020 + 0x20);
            uVar8 = uVar6 + 4;
            if (uVar8 <= uVar5) {
              uVar9 = (iVar1 - uVar6) + 0x11;
              if (1 < uVar9) {
                *(undefined2 *)(puVar4 + ((int)-uVar9 >> 0x3f & uVar8)) =
                     *(undefined2 *)((int)register0x00000020 + 0x24);
                uVar6 = uVar6 + 6;
                for (iVar10 = 0; iVar10 < 3; iVar10 = iVar10 + 1) {
                  if (uVar5 < uVar6) goto LAB_008004a8;
                  uVar8 = (iVar1 - uVar6) + 0x15;
                  if (uVar8 < 4) goto LAB_0080049b;
                  *(float *)(puVar4 + ((int)-uVar8 >> 0x3f & uVar6)) =
                       (float)*(double *)((int)register0x00000020 + iVar10 * 8 + 8);
                  uVar6 = uVar6 + 4;
                }
                *(undefined1 **)((int)register0x00000020 + -0x28) = puVar4;
                *(int *)((int)register0x00000020 + -0x50) = iVar1;
                *(uint *)((int)register0x00000020 + -0x68) = uVar6;
                *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800288;
                cVar2 = func_0x00805580();
                if (cVar2 == '\0') {
                  *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800326;
                  uVar3 = func_0x007fffe0(*(undefined8 *)((int)register0x00000020 + -0x38));
                  uVar6 = *(uint *)((int)register0x00000020 + -0x68);
                  uVar5 = *(uint *)((int)register0x00000020 + -0x58);
                  uVar7 = extraout_RBX_00;
                  if (uVar6 < uVar5) {
                    *(undefined1 *)(*(int *)((int)register0x00000020 + -0x28) + uVar6) = uVar3;
                    *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x80034c;
                    uVar3 = func_0x007fffe0(*(undefined8 *)((int)register0x00000020 + -0x30));
                    uVar5 = *(int *)((int)register0x00000020 + -0x68) + 1;
                    uVar6 = *(uint *)((int)register0x00000020 + -0x58);
                    if (uVar5 < uVar6) {
                      *(undefined1 *)
                       (*(int *)((int)register0x00000020 + -0x68) + 1 +
                       *(int *)((int)register0x00000020 + -0x28)) = uVar3;
                      *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x80037d;
                      uVar3 = func_0x007fffe0(*(undefined8 *)((int)register0x00000020 + -0x40));
                      iVar1 = *(int *)((int)register0x00000020 + -0x68);
                      uVar5 = iVar1 + 2;
                      uVar6 = *(uint *)((int)register0x00000020 + -0x58);
                      if (uVar5 < uVar6) {
                        uVar5 = *(uint *)((int)register0x00000020 + -0x28);
                        *(undefined1 *)(iVar1 + 2 + uVar5) = uVar3;
                        goto LAB_008003a1;
                      }
LAB_00800454:
                      *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x80045f;
                      func_0x00465340(uVar5,uVar6,uVar6);
                      uVar6 = extraout_RBX_02;
                    }
                    *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x80046a;
                    func_0x00465340(uVar5,uVar6,uVar6);
                    uVar6 = extraout_RCX;
                    uVar7 = extraout_RBX_03;
                  }
                  *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800475;
                  func_0x00465340(uVar6,uVar7,uVar5);
                  uVar6 = extraout_RBX_04;
LAB_00800475:
                  *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800485;
                  func_0x00465340(uVar5,uVar6,uVar6);
                  uVar6 = extraout_RBX_05;
LAB_00800485:
                  *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800490;
                  func_0x00465340(uVar5,uVar6,uVar6);
                  uVar6 = extraout_RCX_00;
                  uVar7 = extraout_RBX_06;
                }
                else {
                  *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x80029b;
                  uVar3 = func_0x007fffe0(*(undefined8 *)((int)register0x00000020 + -0x40));
                  uVar6 = *(uint *)((int)register0x00000020 + -0x68);
                  uVar5 = *(uint *)((int)register0x00000020 + -0x58);
                  uVar7 = extraout_RBX;
                  if (uVar6 < uVar5) {
                    *(undefined1 *)(*(int *)((int)register0x00000020 + -0x28) + uVar6) = uVar3;
                    *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8002c5;
                    uVar3 = func_0x007fffe0(*(undefined8 *)((int)register0x00000020 + -0x30));
                    uVar5 = *(int *)((int)register0x00000020 + -0x68) + 1;
                    uVar6 = *(uint *)((int)register0x00000020 + -0x58);
                    if (uVar5 < uVar6) {
                      *(undefined1 *)
                       (*(int *)((int)register0x00000020 + -0x68) + 1 +
                       *(int *)((int)register0x00000020 + -0x28)) = uVar3;
                      *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8002f0;
                      uVar3 = func_0x007fffe0(*(undefined8 *)((int)register0x00000020 + -0x38));
                      iVar1 = *(int *)((int)register0x00000020 + -0x68);
                      uVar5 = iVar1 + 2;
                      uVar6 = *(uint *)((int)register0x00000020 + -0x58);
                      if (uVar5 < uVar6) {
                        uVar5 = *(uint *)((int)register0x00000020 + -0x28);
                        *(undefined1 *)(iVar1 + 2 + uVar5) = uVar3;
LAB_008003a1:
                        uVar8 = iVar1 + 3;
                        if (uVar8 <= uVar6) {
                          iVar1 = (*(int *)((int)register0x00000020 + -0x50) - uVar8) + 0x15;
                          iVar10 = iVar1;
                          if (*(int *)((int)register0x00000020 + -0x48) < iVar1) {
                            iVar10 = *(int *)((int)register0x00000020 + -0x48);
                          }
                          iVar1 = uVar5 + (uVar8 & -iVar1 >> 0x3f);
                          if (*(int *)((int)register0x00000020 + -0x20) != iVar1) {
                            *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8003ed;
                            func_0x00465cc0(iVar1,*(int *)((int)register0x00000020 + -0x20),iVar10);
                          }
                          *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800405;
                          uVar5 = func_0x007fefe0(&UNK_00cd8c2f,0xc,10);
                          if (-1 < (int)*(uint *)((int)register0x00000020 + 0x68)) {
                            uVar5 = *(uint *)((int)register0x00000020 + 0x68) & 0xff;
                          }
                          *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800439;
                          func_7fe100(uVar5,*(undefined8 *)((int)register0x00000020 + -0x28),
                                      *(undefined8 *)((int)register0x00000020 + -0x58),
                                      *(undefined8 *)((int)register0x00000020 + -0x58),
                                      *(undefined8 *)((int)register0x00000020 + -0x18),
                                      *(undefined8 *)((int)register0x00000020 + -0x10));
                          return;
                        }
                        *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x800454;
                        func_0x00465400(uVar8,uVar6,uVar6);
                        uVar6 = extraout_RBX_01;
                        goto LAB_00800454;
                      }
                      goto LAB_00800475;
                    }
                    goto LAB_00800485;
                  }
                }
                *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x80049b;
                func_0x00465340(uVar6,uVar7,uVar5);
                uVar6 = extraout_RBX_07;
                uVar8 = extraout_R9;
LAB_0080049b:
                *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004a8;
                func_0x00465340(3,uVar6,uVar8);
                uVar6 = extraout_RBX_08;
LAB_008004a8:
                *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004b0;
                func_0x00465400(uVar6);
                uVar6 = extraout_RBX_09;
                uVar9 = extraout_R9_00;
              }
              *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004bd;
              func_0x00465340(1,uVar6,uVar9);
              uVar8 = extraout_R8;
            }
            *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004c5;
            func_0x00465400(uVar8);
            uVar6 = extraout_RBX_10;
            uVar8 = extraout_R9_01;
          }
          *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004d2;
          func_0x00465340(3,uVar6,uVar8);
          uVar6 = extraout_RBX_11;
        }
        *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004da;
        func_0x00465400(uVar6);
      }
      else {
        uVar5 = *(uint *)((int)register0x00000020 + -0x58);
        if (uVar5 != 0) {
          *puVar4 = 0;
          uVar6 = 1;
          goto LAB_008001a4;
        }
      }
      *(undefined8 *)((int)register0x00000020 + -0xa8) = 0x8004e5;
      param_4 = func_0x00465340(0);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xa0);
      param_6 = extraout_RCX_01;
      param_8 = extraout_RSI;
      param_7 = extraout_RDI;
      param_9 = extraout_R8_00;
      param_10 = extraout_R9_02;
      param_11 = extraout_R10;
      param_1 = extraout_XMM0_Qa;
      param_5 = extraout_BX;
      param_12 = extraout_R11B;
    }
    *(undefined4 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined2 *)((int)register0x00000020 + 0x24) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_1;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_3;
    *(undefined1 **)((int)register0x00000020 + 0x40) = param_6;
    *(int *)((int)register0x00000020 + 0x48) = param_7;
    *(undefined8 *)((int)register0x00000020 + 0x50) = param_8;
    *(undefined8 *)((int)register0x00000020 + 0x58) = param_9;
    *(undefined8 *)((int)register0x00000020 + 0x60) = param_10;
    *(undefined8 *)((int)register0x00000020 + 0x68) = param_11;
    *(byte *)((int)register0x00000020 + 0x70) = param_12;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x800529;
    func_0x00462c60();
    param_4 = *(undefined4 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined2 *)((int)register0x00000020 + 0x24);
    param_1 = *(undefined8 *)((int)register0x00000020 + 0x28);
    param_2 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x38);
    param_6 = *(undefined1 **)((int)register0x00000020 + 0x40);
    param_7 = *(int *)((int)register0x00000020 + 0x48);
    param_8 = *(undefined8 *)((int)register0x00000020 + 0x50);
    param_9 = *(undefined8 *)((int)register0x00000020 + 0x58);
    param_10 = *(undefined8 *)((int)register0x00000020 + 0x60);
    param_11 = *(undefined8 *)((int)register0x00000020 + 0x68);
    param_12 = *(byte *)((int)register0x00000020 + 0x70);
  } while( true );
}

