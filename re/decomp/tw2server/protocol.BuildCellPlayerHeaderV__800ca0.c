
void func_800ca0(undefined4 param_1,undefined4 param_2,undefined8 param_3,int param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined8 extraout_RCX;
  int iVar4;
  undefined4 extraout_EBX;
  int iVar5;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 uVar6;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  int extraout_RDI;
  undefined8 extraout_R8;
  uint extraout_R9;
  uint uVar7;
  undefined8 extraout_R9_00;
  uint extraout_R10;
  uint in_R12;
  int unaff_R14;
  undefined1 auVar8 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined4 *)((int)register0x00000020 + 0x38) = param_1;
      *(undefined4 *)((int)register0x00000020 + 0x3c) = param_2;
      *(int *)((int)register0x00000020 + 0x48) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x40) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x10) = param_7;
      *(undefined8 *)((int)register0x00000020 + -0x18) = param_6;
      param_4 = param_4 + 0x20;
      *(int *)((int)register0x00000020 + -0x28) = param_4;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800cfb;
      auVar8 = func_0x0044af40(&UNK_00c42ea0,param_4,param_4);
      uVar6 = auVar8._8_8_;
      puVar2 = auVar8._0_8_;
      uVar3 = *(uint *)((int)register0x00000020 + -0x28);
      if (3 < uVar3) {
        *puVar2 = *(undefined4 *)((int)register0x00000020 + 0x38);
        iVar1 = *(int *)((int)register0x00000020 + 0x48);
        uVar7 = iVar1 + 0x1c;
        if (3 < uVar7) {
          *(undefined4 *)((int)puVar2 + (uint)((dword)((int)-uVar7 >> 0x3f) & 4)) =
               *(undefined4 *)((int)register0x00000020 + 0x3c);
          for (iVar4 = 0; iVar4 < 6; iVar4 = iVar4 + 1) {
            iVar5 = iVar4 * 4;
            uVar7 = iVar5 + 8;
            if (uVar3 < uVar7) goto LAB_00800e12;
            in_R12 = iVar1 + iVar4 * -4 + 0x18;
            if (in_R12 < 4) goto LAB_00800e05;
            *(float *)((int)puVar2 + ((int)-in_R12 >> 0x3f & uVar7)) =
                 (float)*(double *)((int)register0x00000020 + iVar4 * 8 + 8);
          }
          if (0x1f < uVar3) {
            iVar4 = (uint)((dword)(-iVar1 >> 0x3f) & 0x20) + (int)puVar2;
            if (*(int *)((int)register0x00000020 + 0x40) != iVar4) {
              *(undefined4 **)((int)register0x00000020 + -0x20) = puVar2;
              *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800dc8;
              func_0x00465cc0(iVar4,*(int *)((int)register0x00000020 + 0x40),iVar1);
              puVar2 = *(undefined4 **)((int)register0x00000020 + -0x20);
              uVar3 = *(uint *)((int)register0x00000020 + -0x28);
            }
            *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800dec;
            func_7fe100(7,puVar2,uVar3,uVar3,*(undefined8 *)((int)register0x00000020 + -0x18),
                        *(undefined8 *)((int)register0x00000020 + -0x10));
            return;
          }
          *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800e05;
          func_0x00465400(0x20);
          iVar5 = extraout_RBX;
LAB_00800e05:
          *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800e12;
          func_0x00465340(3,iVar5,in_R12);
          uVar7 = extraout_R10;
LAB_00800e12:
          *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800e1a;
          func_0x00465400(uVar7);
          uVar6 = extraout_RBX_00;
          uVar7 = extraout_R9;
        }
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800e27;
        func_0x00465340(3,uVar6,uVar7);
      }
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x800e31;
      param_1 = func_0x00465340(3);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x58);
      param_3 = extraout_RCX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9_00;
      param_2 = extraout_EBX;
    }
    *(undefined4 *)((int)register0x00000020 + 0x38) = param_1;
    *(undefined4 *)((int)register0x00000020 + 0x3c) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_3;
    *(int *)((int)register0x00000020 + 0x48) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x50) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x58) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x60) = param_7;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x800e58;
    func_0x00462c60();
    param_1 = *(undefined4 *)((int)register0x00000020 + 0x38);
    param_2 = *(undefined4 *)((int)register0x00000020 + 0x3c);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_4 = *(int *)((int)register0x00000020 + 0x48);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x50);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x58);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x60);
  } while( true );
}

